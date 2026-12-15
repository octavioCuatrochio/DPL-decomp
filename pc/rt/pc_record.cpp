// Real-input recorder for the behaviour tester (difftest --replay).
//
// DPL_PC_RECORD=<hex addr>[,<hex addr>...] or @file (one hex PS2 address per line; more tokens on the line =
// tester global indices to save with every sample of that function). For each chosen function, the entry of its
// native code is patched with a jump to a generated hook (pc/gen/record_hooks.cpp) that hands the arguments to
// Rec and then calls the original. A sampled call saves, in PS2 layout:
//   the arguments; every object reachable from them (pointers followed breadth-first, typed by the field's
//   static type or, for a class with a vtable, by its dynamic type from RTTI); the listed globals and every
//   global a saved pointer points into, with what their pointers reach.
// Pointers are saved as references (object id or global index + PS2 offset), so the tester can rebuild the
// same graph in the emulator's memory and in its native world. Output: DPL_PC_RECORD_OUT/<addr>.rec (text).
//
// Limits: DPL_PC_RECORD_MAX samples per function (20), at least DPL_PC_RECORD_GAP frames apart (15),
// DPL_PC_RECORD_OBJS objects (2000) and DPL_PC_RECORD_BYTES native bytes (8 MB) per sample.
// The recorder allocates only on the system heap (sys_alloc.h) and writes with write(2): the game arena and its
// hash stay as without recording, so a recorded run plays exactly like a plain one.
#include "pc_record.h"
#include "dpl_test.h"
#include "pc_arena.h"
#include "sys_alloc.h"
#include "image_bounds.h"
#include <zlib.h>
#include <algorithm>
#include <dlfcn.h>
#include <stdarg.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <typeinfo>

using dpl::kGlobals;
using dpl::kNumGlobals;
using dpl::kTypes;
using dpl::NField;
using dpl::TR;

extern "C" const dpl::FnRef dpl_all_fns[];
extern "C" char __executable_start[], _end[], etext[];
namespace pcgl { uint64_t frame_number(); }

namespace pcrec {
namespace {

struct Fn {
	const HookEntry *h = nullptr;
	uint8_t *code = nullptr;
	uint8_t saved[5], jump[5];
	int depth = 0;            // nested Unpatch (recursion)
	int samples = 0;
	uint64_t next_frame = 0;
	pcrt::vector<int> globals;   // tester global indices to save with each sample
	bool armed = false;
};

pcrt::unordered_map<uint32_t, Fn> *g_fns;
const char *g_out = nullptr;
int g_max = 20, g_objs_max = 2000;
uint64_t g_gap = 15;
size_t g_bytes_max = 8u << 20;
int g_depth_max = 4;          // DPL_PC_RECORD_DEPTH: pointer hops from an argument (or a global) followed
size_t g_tail = 0;            // DPL_PC_RECORD_TAIL: raw bytes saved after each struct (data stored behind a header)
uintptr_t g_stack_lo = 0, g_stack_hi = 0;
bool g_busy = false;
uintptr_t g_text_lo = 0;      // start of the executable's code mapping
pcrt::unordered_map<uintptr_t, uint32_t> *g_fn_ps2;      // native function -> PS2 address
pcrt::unordered_map<uint64_t, int> *g_tid_by_ti;          // type_info address -> type id (cache)

size_t g_tail32 = 2048;   // DPL_PC_RECORD_TAIL32: raw bytes behind what an in-place 32-bit pointer points to (arrays)

const Ptr32Field *ptr32_of(int tid, uint32_t poff) {
	static pcrt::unordered_map<uint64_t, const Ptr32Field *> *m;
	if (!m) {
		m = new (__real_malloc(sizeof *m)) pcrt::unordered_map<uint64_t, const Ptr32Field *>();
		for (const Ptr32Field *p = kPtr32; p->tid >= 0; p++) (*m)[(uint64_t)p->tid << 32 | p->poff] = p;
	}
	auto it = m->find((uint64_t)tid << 32 | poff);
	return it == m->end() ? nullptr : it->second;
}

uint32_t g_arr_max = 512;        // DPL_PC_RECORD_ARRAY: most elements of an arena-block array
size_t g_arr_bytes = 65536;       // DPL_PC_RECORD_ARRAY_BYTES

// TR of struct type tid (one per type, kept)
const TR *struct_tr(int tid) {
	static pcrt::vector<TR *> *v;
	if (!v) v = new (__real_malloc(sizeof *v)) pcrt::vector<TR *>();
	if ((int)v->size() <= tid) v->resize(tid + 1, nullptr);
	if (!(*v)[tid]) { TR *t = (TR *)__real_malloc(sizeof(TR)); *t = TR{'s', 0, kTypes[tid].psize, tid, 0, nullptr}; (*v)[tid] = t; }
	return (*v)[tid];
}
// the one class that has plain class tid as its base at offset 0 on both sides, -1: none or several
int sole_derived(int tid) {
	static pcrt::vector<int> *m;
	if (!m) {
		m = new (__real_malloc(sizeof *m)) pcrt::vector<int>(kNumTypeNames, -2);
		for (int d = 0; d < kNumTypeNames; d++) {
			const dpl::NType &D = kTypes[d];
			for (int i = 0; i < D.nf; i++) {
				const NField &f = D.f[i];
				if (!f.base || f.noff || f.poff || !f.t || f.t->k != 's' || f.t->t < 0 || f.t->t >= kNumTypeNames) continue;
				int &x = (*m)[f.t->t];
				x = x == -2 ? d : -1;
			}
		}
	}
	int r = (*m)[tid];
	return r >= 0 ? r : -1;
}
// TR of an array of n structs of type tid (kept, one per (tid, n))
const TR *array_tr(int tid, uint32_t n) {
	static pcrt::unordered_map<uint64_t, TR *> *m;
	if (!m) m = new (__real_malloc(sizeof *m)) pcrt::unordered_map<uint64_t, TR *>();
	TR *&t = (*m)[(uint64_t)tid << 32 | n];
	if (!t) { t = (TR *)__real_malloc(sizeof(TR)); *t = TR{'a', 0, kTypes[tid].psize * n, -1, n, struct_tr(tid)}; }
	return t;
}

// The code pages stay writable while recording (made so once, at start-up): patching is then a 5-byte copy, not
// two mprotect calls per hooked call. x86 keeps instruction fetch coherent with stores to code.
void make_code_writable() {
	uintptr_t a = (uintptr_t)__executable_start & ~(uintptr_t)4095, e = ((uintptr_t)etext + 4095) & ~(uintptr_t)4095;
	if (mprotect((void *)a, e - a, PROT_READ | PROT_WRITE | PROT_EXEC))
		fprintf(stderr, "dpl_pc: record: cannot make the code writable\n");
}
void put(Fn &f, const uint8_t *b) { memcpy(f.code, b, 5); }

// ---- memory a pointer may point to -----------------------------------------------------------------
bool in_stack(uintptr_t a) { return a >= g_stack_lo && a < g_stack_hi; }
bool in_image(uintptr_t a) { return pcimg::in_image(a); }   // (image_bounds.h)
// the executable's PT_LOAD segments (page-rounded): the image range has holes (pinned data below the text)
struct Seg { uintptr_t lo, hi; };
Seg g_segs[32];
int g_nsegs = -1;
bool in_segment(uintptr_t a, uintptr_t e) {   // [a, e] inside one loaded segment
	if (g_nsegs < 0) {
		g_nsegs = 0;
		dl_iterate_phdr([](dl_phdr_info *info, size_t, void *) -> int {
			for (int i = 0; i < info->dlpi_phnum && g_nsegs < 32; i++) {
				const auto &ph = info->dlpi_phdr[i];
				if (ph.p_type != PT_LOAD) continue;
				uintptr_t lo = (info->dlpi_addr + ph.p_vaddr) & ~(uintptr_t)0xfff;
				uintptr_t hi = (info->dlpi_addr + ph.p_vaddr + ph.p_memsz + 0xfff) & ~(uintptr_t)0xfff;
				g_segs[g_nsegs++] = {lo, hi};
			}
			return 1;
		}, nullptr);
	}
	for (int i = 0; i < g_nsegs; i++)
		if (a >= g_segs[i].lo && e < g_segs[i].hi) return true;
	return false;
}
bool readable(const void *p, size_t n) {
	uintptr_t a = (uintptr_t)p;
	if (!a || a + n < a) return false;
	if (pcarena::contains(p) && pcarena::contains((const char *)p + n - 1)) return true;
	if (in_image(a) && in_image(a + n - 1)) return in_segment(a, a + n - 1);
	if (in_stack(a) && in_stack(a + n - 1)) return true;
	if (a >= 0x70000000u && a + n <= 0x70004000u) return true;   // EE scratchpad (ps2_scratchpad.h)
	return false;
}
int global_of(uintptr_t a) {   // index of the global holding a (one past the end counts), -1: none
	static pcrt::vector<std::pair<uintptr_t, int>> *idx;
	if (!idx) {
		idx = new (__real_malloc(sizeof *idx)) pcrt::vector<std::pair<uintptr_t, int>>();
		for (int i = 0; i < kNumGlobals; i++) idx->push_back({(uintptr_t)kGlobals[i].addr, i});
		std::sort(idx->begin(), idx->end());
	}
	auto it = std::upper_bound(idx->begin(), idx->end(), std::make_pair(a, 1 << 30));
	if (it == idx->begin()) return -1;
	--it;
	const auto &G = kGlobals[it->second];
	return a < it->first + (G.nsize ? G.nsize : 1) ? it->second : -1;
}

// dynamic type of a polymorphic object: (type id, native offset of p inside the complete object)
bool dyn_type(const void *p, int *tid, size_t *off) {
	if (!readable(p, 8)) return false;
	const void *const *vp = *(const void *const *const *)p;
	if (!in_image((uintptr_t)vp) || !readable(vp - 2, 16)) return false;
	long top = (long)(intptr_t)vp[-2];
	const std::type_info *ti = (const std::type_info *)vp[-1];
	if (!in_image((uintptr_t)ti) || !readable(ti, 16) || top > 0 || top < -(1 << 20)) return false;
	auto it = g_tid_by_ti->find((uint64_t)(uintptr_t)ti);
	int t = -1;
	if (it != g_tid_by_ti->end()) t = it->second;
	else {
		const char *n = ti->name();   // mangled: <len><name> for the flat dpl.h class names
		while (*n >= '0' && *n <= '9') n++;
		for (int i = 0; i < kNumTypeNames; i++)
			if (kTypeNames[i][0] && !strcmp(kTypeNames[i], n)) { t = i; break; }
		(*g_tid_by_ti)[(uint64_t)(uintptr_t)ti] = t;
	}
	if (t < 0) return false;
	*tid = t; *off = (size_t)(-top);
	return true;
}

// PS2 offset of native offset noff inside a value of type t (nsize native bytes)
// the PS2 offset of a subobject of class `want` that starts at native offset noff, -1: none. Native offsets are
// ambiguous where an empty PC base or member has size 0 in the layout (it shares its offset with the next field)
// while the PS2 gives it room: the pointer's static type says which one is meant.
long ps2_off_typed(const TR *t, size_t noff, size_t nsize, int want) {
	if (!t) return -1;
	if (t->k == 's' && t->t == want && noff == 0) return 0;
	if (t->k == 'a' && t->n) {
		size_t ne = nsize / t->n;
		if (!ne) return -1;
		size_t i = noff / ne;
		if (i >= t->n) return -1;
		long r = ps2_off_typed(t->of, noff - i * ne, ne, want);
		return r < 0 ? -1 : (long)(i * t->of->s) + r;
	}
	if (t->k == 's' && t->t >= 0) {
		const dpl::NType &T = kTypes[t->t];
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.get || f.skip || !f.t || (f.t->k != 's' && f.t->k != 'a')) continue;
			if (noff < f.noff || noff > f.noff + f.nsize || (noff == f.noff + f.nsize && f.nsize)) continue;
			long r = ps2_off_typed(f.t, noff - f.noff, f.nsize, want);
			if (r >= 0) return (long)f.poff + r;
		}
	}
	return -1;
}

uint32_t ps2_off(const TR *t, size_t noff, size_t nsize) {
	if (!t) return (uint32_t)noff;
	if (t->k == 'a' && t->n) {
		size_t ne = nsize / t->n;
		if (!ne) return 0;
		size_t i = noff / ne;
		if (i >= t->n) return t->s + (uint32_t)(noff - nsize);
		return (uint32_t)i * t->of->s + ps2_off(t->of, noff - i * ne, ne);
	}
	if (t->k == 's' && t->t >= 0) {
		const dpl::NType &T = kTypes[t->t];
		if (noff >= T.nsize) return T.psize + (uint32_t)(noff - T.nsize);
		const NField *best = nullptr;
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.get || !f.nsize) continue;
			if (noff >= f.noff && noff < f.noff + f.nsize) {
				if (f.t->k == 's' || f.t->k == 'a') return f.poff + ps2_off(f.t, noff - f.noff, f.nsize);
				best = &f;
				break;
			}
		}
		if (best) return best->poff + (uint32_t)(noff - best->noff < best->t->s ? noff - best->noff : 0);
		return 0;   // padding or vptr: the start of the struct
	}
	return (uint32_t)(noff < t->s ? noff : 0);
}

// ---- one sample ------------------------------------------------------------------------------------
struct Obj {
	const uint8_t *nat;
	size_t nsize;
	int tid;            // >= 0 struct; -1 bytes (kind below)
	const TR *t;        // value type (struct_tr, or a scalar TR for pointees of non-struct type)
	uint32_t psize;
	char kind;          // s struct, b raw bytes (string, unknown), v scalar of t
	int depth;
	size_t tail;        // raw bytes saved behind it
};
struct Ref { char k; int id; uint32_t off; };   // o object, g global, a absolute PS2 address, n null, u unknown

struct Sample {
	pcrt::vector<Obj> objs;
	pcrt::vector<int> globals;            // tester global indices saved
	pcrt::vector<char> out;
	size_t bytes = 0;
	int depth_cur = 0;
	int unknown = 0, truncated = 0;
	void s(const char *x) { out.insert(out.end(), x, x + strlen(x)); }
	void f(const char *fmt, ...) __attribute__((format(printf, 2, 3))) {
		char b[512];
		va_list ap; va_start(ap, fmt); int n = vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
		if (n > 0) out.insert(out.end(), b, b + (n < (int)sizeof b ? n : (int)sizeof b - 1));
	}
	void hex(const uint8_t *p, size_t n) {
		static const char H[] = "0123456789abcdef";
		size_t o = out.size(); out.resize(o + 2 * n);
		for (size_t i = 0; i < n; i++) { out[o + 2 * i] = H[p[i] >> 4]; out[o + 2 * i + 1] = H[p[i] & 15]; }
	}

	int find_obj(uintptr_t a, size_t *noff) {
		for (size_t i = 0; i < objs.size(); i++) {
			uintptr_t b = (uintptr_t)objs[i].nat;
			if (a >= b && a < b + (objs[i].nsize ? objs[i].nsize : 1)) { *noff = a - b; return (int)i; }
		}
		return -1;
	}
	int add_global(int gi) {
		for (int g : globals) if (g == gi) return gi;
		globals.push_back(gi);
		return gi;
	}
	int deep = 0;
	size_t next_tail = 0;   // tail of the next object added (set around a ref() call)
	int add(const uint8_t *nat, size_t nsize, int tid, const TR *t, uint32_t psize, char kind) {
		if (depth_cur >= g_depth_max) { deep++; return -1; }   // pointer left null: deeper than recorded
		if ((int)objs.size() >= g_objs_max || bytes + nsize > g_bytes_max) { truncated++; return -1; }
		objs.push_back({nat, nsize, tid, t, psize, kind, depth_cur + 1, next_tail});
		bytes += nsize;
		return (int)objs.size() - 1;
	}

	// where native pointer q (static pointee type `to`) points, capturing what it points to
	Ref ref(const void *q, const TR *to) {
		uintptr_t a = (uintptr_t)q;
		if (!a) return {'n', 0, 0};
		if (to && to->k == 'F') {
			if (g_fn_ps2->empty())   // built at the first use, after the game arena is mapped
				for (const dpl::FnRef *r = dpl_all_fns; r->nat; r++) (*g_fn_ps2)[(uintptr_t)r->nat] = r->ps2;
			auto it = g_fn_ps2->find(a);
			if (it != g_fn_ps2->end()) return {'a', 0, it->second};
			unknown++;
			return {'u', 0, 0};
		}
		size_t noff;
		int id = find_obj(a, &noff);
		int want = to && to->k == 's' ? to->t : -1;
		if (id >= 0) {
			long r = want >= 0 ? ps2_off_typed(objs[id].t, noff, objs[id].nsize, want) : -1;
			return {'o', id, r >= 0 ? (uint32_t)r : ps2_off(objs[id].t, noff, objs[id].nsize)};
		}
		int gi = global_of(a);
		if (gi >= 0) {
			add_global(gi);
			const auto &G = kGlobals[gi];
			long r = want >= 0 ? ps2_off_typed(G.t, a - (uintptr_t)G.addr, G.nsize, want) : -1;
			return {'g', gi, r >= 0 ? (uint32_t)r : ps2_off(G.t, a - (uintptr_t)G.addr, G.nsize)};
		}
		if (to && to->k == 's' && to->t >= 0) {
			int tid = to->t;
			const uint8_t *base = (const uint8_t *)q;
			size_t off = 0;
			int dt; size_t doff;
			if (kTypePoly[tid] && dyn_type(q, &dt, &doff)) { tid = dt; base -= doff; off = doff; }
			else if (!kTypePoly[tid]) {
				// a plain base that exactly one class derives from at offset 0 (an intrusive link<T> node of T):
				// that class, when the pointee's arena block is big enough for it
				int d = sole_derived(tid);
				size_t blk = d >= 0 ? pcarena::block_usable(q) : 0;
				if (d >= 0 && blk >= kTypes[d].nsize) tid = d;
			}
			const dpl::NType &T = kTypes[tid];
			if (!readable(base, T.nsize ? T.nsize : 1)) { unknown++; return {'u', 0, 0}; }
			// an arena block holding several of them (`new T[n]`, a pool): the whole array (the code indexes it);
			// a bigger block behind a smaller static type: its rest as a raw tail
			size_t blk = T.nsize ? pcarena::block_usable(base) : 0;
			if (blk >= 2 * T.nsize && T.psize) {
				uint32_t n = (uint32_t)(blk / T.nsize);
				if (n > g_arr_max) n = g_arr_max;
				if ((size_t)n * T.nsize > g_arr_bytes) n = (uint32_t)(g_arr_bytes / T.nsize);
				if (n >= 2) {
					int nid = add(base, (size_t)n * T.nsize, tid, array_tr(tid, n), n * T.psize, 's');
					if (nid < 0) return {'n', 0, 0};
					return {'o', nid, off ? ps2_off(objs[nid].t, off, objs[nid].nsize) : 0};
				}
			}
			if (blk > T.nsize) next_tail = blk - T.nsize < 4096 ? blk - T.nsize : 4096;
			int nid = add(base, T.nsize, tid, struct_tr(tid), T.psize, 's');
			next_tail = 0;
			if (nid < 0) return {'n', 0, 0};
			return {'o', nid, off ? ps2_off(struct_tr(tid), off, T.nsize) : 0};
		}
		if (to && to->k == 'i' && to->s == 1) {      // char *: a C string (or a byte buffer: up to 256 bytes)
			size_t n = 0;
			while (n < 4096 && readable((const char *)q + n, 1) && ((const char *)q)[n]) n++;
			if (!readable(q, n + 1)) { unknown++; return {'u', 0, 0}; }
			n++;
			if (n < 256 && readable(q, 256) && !in_image(a)) n = 256;
			int nid = add((const uint8_t *)q, n, -1, nullptr, (uint32_t)n, 'b');
			return nid < 0 ? Ref{'n', 0, 0} : Ref{'o', nid, 0};
		}
		if (to && (to->k == 'i' || to->k == 'f' || to->k == 'e' || to->k == 'b' || to->k == 'q' || to->k == 'p')) {
			size_t ns = to->k == 'p' ? 8 : to->s;
			if (!readable(q, ns)) { unknown++; return {'u', 0, 0}; }
			// a block of plain scalars (same bytes on both sides, pointers excluded): all of it, raw
			if (to->k != 'p' && ns) {
				size_t blk = pcarena::block_usable(q);
				if (blk > ns) {
					if (blk > g_arr_bytes) blk = g_arr_bytes;
					int nid = add((const uint8_t *)q, blk, -1, nullptr, (uint32_t)blk, 'b');
					return nid < 0 ? Ref{'n', 0, 0} : Ref{'o', nid, 0};
				}
			}
			int nid = add((const uint8_t *)q, ns, -1, to, to->s, 'v');
			return nid < 0 ? Ref{'n', 0, 0} : Ref{'o', nid, 0};
		}
		// void * or unknown pointee: a polymorphic object (its vtable says which class) as that class
		if (!to || to->k == 'v') {
			int dt; size_t doff;
			if (readable(q, 8) && dyn_type(q, &dt, &doff) && doff == 0) {
				TR st = {'s', 0, kTypes[dt].psize, dt, 0, nullptr};
				return ref(q, struct_tr(dt) ? struct_tr(dt) : &st);
			}
		}
		// else 64 raw bytes
		if (!readable(q, 64)) { unknown++; return {'u', 0, 0}; }
		int nid = add((const uint8_t *)q, 64, -1, nullptr, 64, 'b');
		return nid < 0 ? Ref{'n', 0, 0} : Ref{'o', nid, 0};
	}

	// PS2 bytes of a value; pointer fields -> relocation lines "<owner> <ps2 off> <ref>" in rel
	uint8_t *lim = nullptr;   // end of the PS2 buffer being filled: a field past it (layout extent > PS2 size) is dropped
	int overflow = 0;
	void ser(const TR *t, uint8_t *ps2, const uint8_t *n, size_t nsize, uint32_t pbase, pcrt::vector<char> &rel) {
		size_t span = t->k == 'p' || t->k == 'r' ? 4 : (t->k == 'b' ? 1 : (t->k == 's' || t->k == 'a' ? 0 : t->s));
		if (ps2 + span > lim || ps2 > lim) { overflow++; return; }
		switch (t->k) {
		case 'i': case 'e': memcpy(ps2, n, t->s < nsize ? t->s : nsize); break;
		case 'b': ps2[0] = n[0]; break;
		case 'f': case 'q': case 'o': memcpy(ps2, n, t->s < nsize ? t->s : nsize); break;
		case 'p': case 'r': {
			const void *q; memcpy(&q, n, sizeof q);
			Ref r = ref(q, t->of);
			if (r.k != 'n') {
				char b[64];
				int k = snprintf(b, sizeof b, " %x %c %d %x", pbase, r.k, r.id, r.off);
				rel.insert(rel.end(), b, b + k);
			}
			break;
		}
		case 'a': {
			size_t ne = nsize / (t->n ? t->n : 1);
			for (uint32_t i = 0; i < t->n; i++) ser(t->of, ps2 + i * t->of->s, n + i * ne, ne, pbase + i * t->of->s, rel);
			break;
		}
		case 's': {
			const dpl::NType &T = kTypes[t->t];
			for (int i = 0; i < T.nf; i++) {
				const NField &f = T.f[i];
				if (f.skip) continue;
				if (f.get) {
					uint64_t v = f.get((void *)n), mask = f.bfw >= 64 ? ~0ull : ((1ull << f.bfw) - 1);
					if (ps2 + f.poff + 8 > lim) { overflow++; continue; }
					uint64_t w = 0; memcpy(&w, ps2 + f.poff, 8);
					w = (w & ~(mask << f.bfoff)) | ((v & mask) << f.bfoff);
					unsigned nb = (f.bfoff + f.bfw + 7) / 8;
					memcpy(ps2 + f.poff, &w, nb > 8 ? 8 : nb);
				} else if (const Ptr32Field *pf = ptr32_of(t->t, f.poff); pf && f.nsize == 4) {
					// a PS2 in-place pointer kept as uint32: followed, saved as a 32-bit pointer relocation (upper-case
					// kind: the tester stores each side's own address of the target there)
					uint32_t v; memcpy(&v, n + f.noff, 4);
					const TR *pt = pf->kind == 's' && pf->pointee >= 0 ? struct_tr(pf->pointee) : nullptr;
					Ref r{'n', 0, 0};
					if (v) {
						next_tail = g_tail32;
						if (pt) r = ref((const void *)(uintptr_t)v, pt);
						else if (readable((const void *)(uintptr_t)v, 16)) {   // scalar / void data: raw bytes
							size_t len = 16;
							while (len < g_tail32 && readable((const uint8_t *)(uintptr_t)v + len, 16)) len += 16;
							size_t noff;
							int id = find_obj(v, &noff);
							if (id >= 0) r = {'o', id, ps2_off(objs[id].t, noff, objs[id].nsize)};
							else { int nid = add((const uint8_t *)(uintptr_t)v, len, -1, nullptr, (uint32_t)len, 'b'); if (nid >= 0) r = {'o', nid, 0}; }
						} else unknown++;
						next_tail = 0;
					}
					if (r.k == 'o' || r.k == 'g' || r.k == 'a') {
						char b[64];
						int k = snprintf(b, sizeof b, " %x %c %d %x", pbase + f.poff, r.k - 32, r.id, r.off);
						rel.insert(rel.end(), b, b + k);
					}
				} else {
					ser(f.t, ps2 + f.poff, n + f.noff, f.nsize, pbase + f.poff, rel);
				}
				if (T.is_union) break;
			}
			break;
		}
		default: break;
		}
	}

	// "<tag> <id> ... <hex>" + " R <rels>" for one captured object
	void emit_obj(int id) {
		Obj o = objs[id];
		depth_cur = o.depth;
		pcrt::vector<uint8_t> ps2(o.psize + 16, 0);
		pcrt::vector<char> rel;
		lim = ps2.data() + ps2.size();
		if (o.kind == 'b') memcpy(ps2.data(), o.nat, o.psize);
		else ser(o.t, ps2.data(), o.nat, o.nsize, 0, rel);
		char kind = o.kind;
		f("O %d %c %d %u ", id, kind, kind == 's' ? o.tid : (kind == 'v' ? o.t->k : 0), o.psize);
		if (kind == 'v') f("%u %d ", o.t->s, o.t->u);
		hex(ps2.data(), o.psize);
		if (!rel.empty()) { s(" R"); out.insert(out.end(), rel.begin(), rel.end()); }
		s("\n");
		size_t want = o.tail > g_tail ? o.tail : g_tail;
		if (kind == 's' && want) {   // what lies behind the struct, raw (a header followed by its data)
			size_t n = 0;
			while (n < want && readable(o.nat + o.nsize + n, 16)) n += 16;
			if (n) { f("T %d ", id); hex(o.nat + o.nsize, n); s("\n"); bytes += n; }
		}
	}
	void emit_global(int gi) {
		const auto &G = kGlobals[gi];
		pcrt::vector<uint8_t> ps2(G.t->s + 16, 0);
		pcrt::vector<char> rel;
		lim = ps2.data() + ps2.size();
		ser(G.t, ps2.data(), (const uint8_t *)G.addr, G.nsize, 0, rel);
		f("G %d ", gi);
		hex(ps2.data(), G.t->s);
		if (!rel.empty()) { s(" R"); out.insert(out.end(), rel.begin(), rel.end()); }
		s("\n");
	}
};

Sample *g_cur = nullptr;
pcrt::vector<char> *g_args;   // the ARG lines of the current sample (written after the objects)

// one gzip member per sample appended to <addr>.rec.gz (a multi-member gzip file reads back as the whole text);
// DPL_PC_RECORD_GZIP=0: plain <addr>.rec
int g_gzip = 1;
void *z_alloc(void *, unsigned n, unsigned sz) { return __real_malloc((size_t)n * sz); }
void z_free(void *, void *p) { __real_free(p); }
void flush(uint32_t ps2, Sample &S) {
	char path[1024];
	snprintf(path, sizeof path, g_gzip ? "%s/%x.rec.gz" : "%s/%x.rec", g_out, ps2);
	const char *p = S.out.data();
	size_t n = S.out.size();
	char *zbuf = nullptr;
	if (g_gzip) {
		z_stream z = {};
		z.zalloc = z_alloc; z.zfree = z_free;
		if (deflateInit2(&z, 6, Z_DEFLATED, 15 + 16, 8, Z_DEFAULT_STRATEGY) != Z_OK) return;
		size_t cap = deflateBound(&z, n);
		zbuf = (char *)__real_malloc(cap);
		z.next_in = (Bytef *)p; z.avail_in = (uInt)n;
		z.next_out = (Bytef *)zbuf; z.avail_out = (uInt)cap;
		int r = deflate(&z, Z_FINISH);
		size_t out = cap - z.avail_out;
		deflateEnd(&z);
		if (r != Z_STREAM_END) { __real_free(zbuf); return; }
		p = zbuf; n = out;
	}
	int fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd >= 0) {
		while (n) { ssize_t w = write(fd, p, n); if (w <= 0) break; p += w; n -= w; }
		close(fd);
	}
	if (zbuf) __real_free(zbuf);
}

pcrt::vector<char> slurp(const char *path) {   // whole file, NUL-terminated (empty if unreadable)
	pcrt::vector<char> v;
	int fd = open(path, O_RDONLY);
	if (fd >= 0) {
		char b[65536];
		ssize_t n;
		while ((n = read(fd, b, sizeof b)) > 0) v.insert(v.end(), b, b + n);
		close(fd);
	}
	v.push_back(0);
	return v;
}

void init() {
	const char *spec = getenv("DPL_PC_RECORD");
	g_out = getenv("DPL_PC_RECORD_OUT");
	if (!spec || !*spec) return;
	if (!g_out) g_out = ".";
	if (const char *v = getenv("DPL_PC_RECORD_MAX")) g_max = atoi(v);
	if (const char *v = getenv("DPL_PC_RECORD_GAP")) g_gap = strtoull(v, nullptr, 10);
	if (const char *v = getenv("DPL_PC_RECORD_OBJS")) g_objs_max = atoi(v);
	if (const char *v = getenv("DPL_PC_RECORD_BYTES")) g_bytes_max = strtoull(v, nullptr, 10);
	if (const char *v = getenv("DPL_PC_RECORD_TAIL")) g_tail = strtoull(v, nullptr, 10);
	if (const char *v = getenv("DPL_PC_RECORD_DEPTH")) g_depth_max = atoi(v);
	if (const char *v = getenv("DPL_PC_RECORD_TAIL32")) g_tail32 = strtoull(v, nullptr, 10);
	if (const char *v = getenv("DPL_PC_RECORD_GZIP")) g_gzip = atoi(v);
	if (const char *v = getenv("DPL_PC_RECORD_ARRAY")) g_arr_max = (uint32_t)strtoul(v, nullptr, 10);
	if (const char *v = getenv("DPL_PC_RECORD_ARRAY_BYTES")) g_arr_bytes = strtoull(v, nullptr, 10);
	g_fns = new (__real_malloc(sizeof *g_fns)) pcrt::unordered_map<uint32_t, Fn>();
	g_fn_ps2 = new (__real_malloc(sizeof *g_fn_ps2)) pcrt::unordered_map<uintptr_t, uint32_t>();
	g_tid_by_ti = new (__real_malloc(sizeof *g_tid_by_ti)) pcrt::unordered_map<uint64_t, int>();
	g_args = new (__real_malloc(sizeof *g_args)) pcrt::vector<char>();
	// the main thread's stack: [lowest address of its mapping, its top]
	{
		pcrt::vector<char> maps = slurp("/proc/self/maps");
		uintptr_t sp = (uintptr_t)__builtin_frame_address(0);
		for (const char *l = maps.data(); l && *l;) {
			unsigned long lo, hi;
			char perm[8] = {0};
			if (sscanf(l, "%lx-%lx %7s", &lo, &hi, perm) == 3) {
				if (sp >= lo && sp < hi) { g_stack_lo = lo; g_stack_hi = hi; }
				uintptr_t me = (uintptr_t)(void *)&slurp;
				if (perm[2] == 'x' && lo <= me && me < hi) g_text_lo = lo;
			}
			l = strchr(l, '\n');
			if (l) l++;
		}
	}
	make_code_writable();
	// kHooks is sorted by PS2 address (no map: start-up allocations here grow the brk heap toward the arena)
	auto want = [&](uint32_t a, const char *rest) {
		const HookEntry *lo = kHooks, *hi = kHooks + kNumHooks;
		const HookEntry *h = std::lower_bound(lo, hi, a, [](const HookEntry &e, uint32_t v) { return e.ps2 < v; });
		struct { const HookEntry *second; } it_{h};
		auto *it = &it_;
		if (h == hi || h->ps2 != a) { fprintf(stderr, "dpl_pc: record: 0x%x has no hook (ctor/dtor/variadic/not a function)\n", a); return; }
		const void *code = it->second->target();
		// the jump goes where a function symbol starts, in the code segment: a wrong address (a virtual slot looked up
		// past its vtable) would get 5 bytes written over data
		Dl_info di;
		if (!code || (uintptr_t)code >= (uintptr_t)etext || (uintptr_t)code < g_text_lo || !dladdr(code, &di) || di.dli_saddr != code) {
			fprintf(stderr, "dpl_pc: record: 0x%x: no native function entry found (%p)\n", a, code);
			return;
		}
		if (di.dli_sname && !strncmp(di.dli_sname, "__wrap_", 7)) {   // replaced by the PC renderer (--wrap)
			fprintf(stderr, "dpl_pc: record: 0x%x: replaced by a PC hook (%s), not recorded\n", a, di.dli_sname);
			return;
		}
		auto have = g_fns->find(a);
		if (have != g_fns->end()) {   // another plan line for it: more globals
			while (rest && *rest) {
				char *e; long gi = strtol(rest, &e, 10);
				if (e == rest) break;
				if (gi >= 0 && gi < kNumGlobals && std::find(have->second.globals.begin(), have->second.globals.end(), (int)gi) == have->second.globals.end())
					have->second.globals.push_back((int)gi);
				rest = e;
			}
			return;
		}
		for (auto &kv : *g_fns)
			if (kv.second.code == code) { fprintf(stderr, "dpl_pc: record: 0x%x shares code with 0x%x\n", a, kv.first); return; }
		Fn &f = (*g_fns)[a];
		f.h = it->second;
		f.code = (uint8_t *)code;
		memcpy(f.saved, f.code, 5);
		int32_t rel = (int32_t)((intptr_t)it->second->hook - ((intptr_t)code + 5));
		f.jump[0] = 0xe9; memcpy(f.jump + 1, &rel, 4);
		while (rest && *rest) {
			char *e; long gi = strtol(rest, &e, 10);
			if (e == rest) break;
			if (gi >= 0 && gi < kNumGlobals) f.globals.push_back((int)gi);
			rest = e;
		}
		put(f, f.jump);
		f.armed = true;
	};
	if (spec[0] == '@') {
		pcrt::vector<char> txt = slurp(spec + 1);
		for (char *l = txt.data(); l && *l;) {
			char *nl = strchr(l, '\n');
			if (nl) *nl = 0;
			char *e; unsigned long a = strtoul(l, &e, 16);
			if (e != l && a) want((uint32_t)a, e);
			l = nl ? nl + 1 : nullptr;
		}
	} else {
		for (const char *p = spec; *p;) {
			char *e; unsigned long a = strtoul(p, &e, 16);
			if (e == p) break;
			want((uint32_t)a, nullptr);
			p = *e == ',' ? e + 1 : e;
		}
	}
	fprintf(stderr, "dpl_pc: record: %zu functions hooked, output %s\n", g_fns->size(), g_out);
}

}  // namespace

// The recorder starts before the game's main: patching needs only the code and the generated table.
__attribute__((constructor(200))) static void pc_record_init() { init(); }

Rec::Rec(uint32_t ps2) : on(false) {
	if (g_busy || !g_fns) return;
	auto it = g_fns->find(ps2);
	if (it == g_fns->end()) return;
	Fn &f = it->second;
	if (f.samples >= g_max || pcgl::frame_number() < f.next_frame || f.depth) return;
	// the game runs on its own stack (pc_rt.cpp, fixed address): the readable stack range is the one we are on
	uintptr_t sp = (uintptr_t)__builtin_frame_address(0);
	if (!in_stack(sp)) {
		pcrt::vector<char> maps = slurp("/proc/self/maps");
		for (const char *l = maps.data(); l && *l;) {
			unsigned long lo, hi;
			if (sscanf(l, "%lx-%lx", &lo, &hi) == 2 && sp >= lo && sp < hi) { g_stack_lo = lo; g_stack_hi = hi; }
			l = strchr(l, '\n');
			if (l) l++;
		}
	}
	f.samples++;
	f.next_frame = pcgl::frame_number() + (g_gap ? g_gap : 1);
	on = true;
	g_busy = true;
	g_cur = new (__real_malloc(sizeof(Sample))) Sample();
	g_args->clear();
	g_cur->f("SAMPLE %x %llu %d\n", ps2, (unsigned long long)pcgl::frame_number(), f.samples);
	for (int gi : f.globals) g_cur->add_global(gi);
}

static int g_argk = 0;
static void arg_line(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void arg_line(const char *fmt, ...) {
	char b[256];
	va_list ap; va_start(ap, fmt); int n = vsnprintf(b, sizeof b, fmt, ap); va_end(ap);
	if (n > 0) g_args->insert(g_args->end(), b, b + (n < (int)sizeof b ? n : (int)sizeof b - 1));
}

void Rec::pt(const void *p, int tid) {
	TR to = {'s', 0, kTypes[tid].psize, tid, 0, nullptr};
	Ref r = g_cur->ref(p, &to);
	arg_line("A %d p %c %d %x\n", g_argk++, r.k, r.id, r.off);
}
void Rec::pk(const void *p, char kind, unsigned size, int uns) {
	// a scalar pointee needs a TR that outlives the sample: keep a few per kind/size
	static pcrt::vector<TR *> *pool;
	if (!pool) pool = new (__real_malloc(sizeof *pool)) pcrt::vector<TR *>();
	TR *t = nullptr;
	for (TR *x : *pool) if (x->k == kind && x->s == size && x->u == uns) t = x;
	if (!t) { t = (TR *)__real_malloc(sizeof(TR)); *t = TR{kind, (uint8_t)uns, size, -1, 0, nullptr}; pool->push_back(t); }
	Ref r = g_cur->ref(p, kind == 'v' ? nullptr : t);
	arg_line("A %d p %c %d %x\n", g_argk++, r.k, r.id, r.off);
}
void Rec::val(const void *p, int tid) {
	const dpl::NType &T = kTypes[tid];
	int id = g_cur->add((const uint8_t *)p, T.nsize, tid, struct_tr(tid), T.psize, 's');
	arg_line("A %d v %d\n", g_argk++, id);
}
void Rec::f(double x) { float v = (float)x; uint32_t b; memcpy(&b, &v, 4); arg_line("A %d f %x\n", g_argk++, b); }
void Rec::i(int64_t x) { arg_line("A %d i %llx\n", g_argk++, (unsigned long long)x); }
void Rec::q(const void *p) {
	const uint8_t *b = (const uint8_t *)p;
	arg_line("A %d q ", g_argk++);
	static const char H[] = "0123456789abcdef";
	for (int i = 0; i < 16; i++) { char c[2] = {H[b[i] >> 4], H[b[i] & 15]}; g_args->insert(g_args->end(), c, c + 2); }
	g_args->push_back('\n');
}
void Rec::x() { arg_line("A %d x\n", g_argk++); }

void Rec::end() {
	Sample &S = *g_cur;
	// objects breadth-first: emitting one captures what its pointers reach (appended to objs)
	pcrt::vector<char> body;
	size_t done_g = 0;
	for (size_t i = 0; i < S.objs.size() || done_g < S.globals.size();) {
		if (i < S.objs.size()) { S.emit_obj((int)i); i++; }
		else { S.depth_cur = 0; S.emit_global(S.globals[done_g++]); }
	}
	// globals reached from the last objects
	while (done_g < S.globals.size()) { S.depth_cur = 0; S.emit_global(S.globals[done_g++]); }
	S.out.insert(S.out.end(), g_args->begin(), g_args->end());
	S.f("END %d %d %zu %d %d\n", S.unknown, S.truncated, S.objs.size(), S.overflow, S.deep);
	uint32_t ps2 = 0;
	sscanf(S.out.data(), "SAMPLE %x", &ps2);
	flush(ps2, S);
	S.~Sample();
	__real_free(g_cur);
	g_cur = nullptr;
	g_argk = 0;
	g_busy = false;
}

Unpatch::Unpatch(uint32_t ps2) : a(ps2) {
	Fn &f = (*g_fns)[ps2];
	code = f.code;
	if (f.depth++ == 0) put(f, f.saved);
}
Unpatch::~Unpatch() {
	Fn &f = (*g_fns)[a];
	// all samples taken: the original stays as it is (no hook cost for the rest of the run)
	if (--f.depth == 0 && f.samples < g_max) put(f, f.jump);
}

}  // namespace pcrec
