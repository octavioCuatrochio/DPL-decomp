// Behaviour tester: native side (PS2 side and driver: tools/difftest-rs). Not part of the port.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <type_traits>

namespace dpl {

// PS2 type reference. k: i int, b bool, f float, e enum, q int128, p pointer, r reference,
// s struct, a array, o opaque bytes, v void, F function.
struct TR {
	char k;
	uint8_t u;        // unsigned
	uint32_t s;       // PS2 size in bytes
	int t;            // type id (s, e)
	uint32_t n;       // array count
	const TR *of;     // array element / pointee
};

struct NField {
	size_t noff, nsize;                     // native offset and size (0,0 for bitfields)
	uint64_t (*get)(void *);                // bitfields only
	void (*set)(void *, uint64_t);
	uint32_t poff;                          // PS2 offset
	const TR *t;
	uint8_t bfoff, bfw, skip, base;
};

struct NType {
	size_t nsize;
	bool (*create)(void *);                 // placement-new default construct (false: impossible)
	const NField *f;
	int nf;
	uint32_t psize;
	uint8_t is_union;
};

struct NGlobal {
	void *addr;
	size_t nsize;
	uint32_t ps2;
	const TR *t;
};

extern const NType kTypes[];
extern const int kNumTypes;
extern const NGlobal kGlobals[];
extern const int kNumGlobals;

template <class T> int tid();
template <class D, class B> size_t base_off() {
	alignas(64) static unsigned char buf[1];
	D *d = (D *)(void *)buf;
	return (size_t)((char *)static_cast<B *>(d) - (char *)d);
}

// A function the port can take the address of (thunks.cpp: dpl_fns, ends with {nullptr, 0})
struct FnRef { const void *nat; uint32_t ps2; };
// the code address of a non-virtual pointer to member function (Itanium ABI: {ptr, adj}, ptr = the function)
template <class P> const void *pmf_addr(P p) { const void *r; static_assert(sizeof(P) >= sizeof r); memcpy(&r, &p, sizeof r); return r; }

// ---- runtime services used by mocks and thunks ------------------------------------------------
void *ps2_to_native(uint32_t v);                 // pointer translation (0 -> nullptr)
uint32_t native_to_ps2(const void *p);
uint32_t native_to_ps2_elem(const void *p, int tid);   // pointer to element type tid (array arithmetic)
uint64_t int_arg(uint64_t v);                    // a 32-bit int holding a native pointer -> the PS2 address
bool recording();
void stop_recording();   // thunks: a by-value result's temporary is destroyed after the call under test
// Mocked destructors: after the mock body, C++ runs the object's member and base destructors, which the
// PS2 stub (one replayed call) never makes. dtor_mocked(this, n) marks [this, this+n) as being destroyed
// (until the next recorded call); in_mocked_dtor(this) tells a destructor mock it is part of that chain.
void dtor_mocked(const void *self, size_t n);
// Mocked constructors: before the mock body, C++ has already run the object's base and member constructors;
// mocked ones recorded calls the PS2 stub never makes. ctor_mocked(this, n) withdraws the latest recorded
// calls whose `this` lies in [this, this+n), and gives their replayed results back.
void ctor_mocked(const void *self, size_t n);
void ctor_replay(uint32_t addr, void *self, int tid);
bool in_mocked_dtor(const void *self);
void marshal_in(const TR *t, const uint8_t *ps2, void *nat, size_t nsize);
void marshal_out(const TR *t, uint8_t *ps2, const void *nat, size_t nsize);
const TR *struct_tr(int tid);

struct Replay { int kind; uint64_t v; const uint8_t *bytes; size_t n; bool found; };
Replay take_result(uint32_t addr);               // the PS2 stub's result for the next call to addr
Replay take_out(uint32_t addr);
void out_map_push(uint32_t ps2, size_t psize, int tid, void *nat, size_t nsize);
void out_map_pop();                  // the PS2 stub's next out-parameter write (ps2.rs mock_call)
void *alloc_like_ps2(size_t n);                  // rt.cpp: a PS2-heap allocation (the next ALLOC block)
void call_begin(uint32_t addr);
void call_arg(char kind, uint64_t v);
void call_self(const void *x);                   // native value of the call's first pointer argument (ctor_mocked)            // kind: i int, f float bits, p ps2 pointer, x unsupported
void call_end();
[[noreturn]] void unsupported(const char *what);

struct Mock {
	uint32_t a;
	explicit Mock(uint32_t addr, bool mute = false) : a(addr) { if (!mute) call_begin(addr); }   // mute: see dtor_mocked
	void p(const void *x) { call_self(x); call_arg('p', native_to_ps2(x)); }
	void ref(const void *x) { call_self(x); call_arg('p', native_to_ps2(x)); }
	void pt(const void *x, int tid) { call_self(x); call_arg('p', x ? native_to_ps2_elem(x, tid) : 0); }   // pointer to class tid
	void i(int64_t x) { call_arg('i', (uint64_t)x); }
	void f(double x) { float v = (float)x; uint32_t b; memcpy(&b, &v, 4); call_arg('f', b); }
	void val(const void *, int) { call_arg('x', 0); }
	void q(const void *x) { uint64_t lo; memcpy(&lo, x, 8); call_arg('q', lo); }
	template <class T> void arg(const T &x) {          // any by-value argument
		if constexpr (std::is_pointer_v<T> || std::is_null_pointer_v<T>) p((const void *)x);
		else if constexpr (std::is_floating_point_v<T>) f((double)x);
		else if constexpr (std::is_integral_v<T> && sizeof(T) == 4) i((int64_t)int_arg((uint64_t)(int64_t)x));
		else if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) i((int64_t)x);
		else if constexpr (sizeof(T) == 16 && std::is_trivially_copyable_v<T>) q(&x);
		else call_arg('x', 0);                           // other by-value aggregates: not compared
	}
	void done() { call_end(); }
	// a reference parameter the PS2 stub filled (a local of the caller): the same bytes, native layout
	template <class T> void out(T *p, int tid) {
		Replay r = take_out(a);
		if (!r.found || !r.bytes || !r.n || !p) return;
		using U = std::remove_cv_t<T>;
		U *q = const_cast<U *>(p);
		if constexpr (std::is_pointer_v<U>) {
			uint32_t v = 0; memcpy(&v, r.bytes, r.n < 4 ? r.n : 4);
			*q = (U)ps2_to_native(v);
		} else if constexpr (std::is_arithmetic_v<U> || std::is_enum_v<U>) {
			memcpy((void *)q, r.bytes, r.n < sizeof(U) ? r.n : sizeof(U));
		} else if constexpr (std::is_class_v<U> || std::is_union_v<U>) {
			if (tid >= 0) {
				if (r.v) out_map_push((uint32_t)r.v, r.n, tid, (void *)q, sizeof(U));
				marshal_in(struct_tr(tid), r.bytes, (void *)q, sizeof(U));
				if (r.v) out_map_pop();
			}
		}
	}
	// a mocked constructor: the object state the PS2 stub built (ps2.rs mock_call), written into self
	void ctor_state(void *self, int tid) { ctor_replay(a, self, tid); call_end(); }
	template <class R> R ret(int id = -1) {
		call_end();
		if constexpr (std::is_void_v<R>) {
			return;
		} else {
			Replay r = take_result(a);
			if constexpr (std::is_reference_v<R>) {
				using T = std::remove_reference_t<R>;
				T *p = (T *)ps2_to_native((uint32_t)r.v);
				if (!p) unsupported("reference result without an object");
				return *p;
			} else if constexpr (std::is_pointer_v<R>) {
				return (R)ps2_to_native((uint32_t)r.v);
			} else if constexpr (std::is_floating_point_v<R>) {
				float f; uint32_t b = (uint32_t)r.v; memcpy(&f, &b, 4);
				return (R)f;
			} else if constexpr (std::is_arithmetic_v<R> || std::is_enum_v<R>) {
				return (R)(int64_t)r.v;
			} else if constexpr (std::is_trivially_copyable_v<R> && (std::is_class_v<R> || std::is_union_v<R>)) {
				alignas(16) unsigned char buf[sizeof(R)];
				memset(buf, 0, sizeof buf);
				if (r.bytes && id >= 0) marshal_in(struct_tr(id), r.bytes, buf, sizeof(R));
				else if (r.bytes) memcpy(buf, r.bytes, r.n < sizeof(R) ? r.n : sizeof(R));
				return *(const R *)(const void *)buf;   // trivial copy: no constructor runs
			} else {
				unsupported("mock returning a non-trivial class by value");
			}
		}
	}
};

// ---- target call --------------------------------------------------------------------------------
enum { kMaxArgs = 48 };   // functions take up to 26 arguments (this included); 16 overflowed into bytes[]
struct Args {
	int64_t iv[kMaxArgs];
	uint32_t pv[kMaxArgs];
	const uint8_t *bytes[kMaxArgs];
	size_t nb[kMaxArgs];
	int64_t i(int k) const { return iv[k]; }
	template <class T> T raw(int k) const {      // by-value argument without a layout: raw PS2 bytes
		alignas(16) unsigned char buf[sizeof(T)];
		memset(buf, 0, sizeof buf);
		if (bytes[k]) memcpy(buf, bytes[k], nb[k] < sizeof(T) ? nb[k] : sizeof(T));
		return *(const T *)(const void *)buf;
	}
	float f(int k) const { float x; uint32_t b = (uint32_t)iv[k]; memcpy(&x, &b, 4); return x; }
	double d(int k) const { double x; memcpy(&x, &iv[k], 8); return x; }
	void *p(int k) const { return ps2_to_native(pv[k]); }
	void *v(int k, int tid) const;           // by-value struct: native temp built from PS2 bytes
};

struct Ret {
	char kind = 'v';
	uint64_t v = 0;
	uint8_t bytes[256];
	size_t n = 0;
	template <class R> void set(R &&x, int id = -1) {
		using T = std::remove_cv_t<std::remove_reference_t<R>>;
		if constexpr (std::is_reference_v<R> && !std::is_pointer_v<T> && !std::is_arithmetic_v<T>
		              && !std::is_enum_v<T>) {
			kind = 'p'; v = id >= 0 ? native_to_ps2_elem(&x, id) : native_to_ps2(&x);
		} else if constexpr (std::is_pointer_v<T>) {
			kind = 'p'; v = id >= 0 ? native_to_ps2_elem((const void *)x, id) : native_to_ps2((const void *)x);
		} else if constexpr (std::is_floating_point_v<T>) {
			float f = (float)x; uint32_t b; memcpy(&b, &f, 4); kind = 'f'; v = b;
		} else if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) {
			kind = 'i'; v = (uint64_t)(int64_t)x;
		} else if constexpr (std::is_class_v<T> || std::is_union_v<T>) {
			if (id < 0) unsupported("struct result of a type without layout");
			const TR *t = struct_tr(id);
			kind = 'b'; n = t->s;
			if (n > sizeof bytes) unsupported("struct result too large");
			memset(bytes, 0, n);
			marshal_out(t, bytes, &x, sizeof(T));
		}
	}
};

}  // namespace dpl

extern "C" int dpl_call(uint32_t addr, dpl::Args &a, dpl::Ret &r);   // generated per tested file
