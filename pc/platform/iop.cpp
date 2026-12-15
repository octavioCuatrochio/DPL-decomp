// The PS2's IOP for the PC build: the game's own sound/music module (SOUNDM.IRX, "Reflections AV module", MIPS
// R3000 code) runs in an interpreter, its imports (IOP kernel, SIF RPC, ioman, libsd) are reimplemented here, and
// libsd drives the SPU2 emulation (spu2.cpp). The EE side talks to it through sceSifCallRpc -> pc_iop_rpc, as on
// the console. Time advances with the presented frames (pc_iop_frame), which also mixes the audio out to SDL.
//
// Threads are scheduled as on the IOP kernel: the highest priority ready thread runs until it waits (WaitSema,
// DelayThread, SleepThread, the RPC loop) or a higher priority thread becomes ready. Interrupt handlers (SPU2 IRQ,
// SPU2 DMA end) run to completion in their own context.
#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <type_traits>
#include <vector>

#include "spu2.h"
#include "pc_fpmode.h"
#include "../rt/sys_alloc.h"
#include "../rt/pc_snapshot.h"

extern "C" unsigned char *pc_iop_ram();
extern "C" uint32_t pc_iop_heap_alloc(uint32_t size);
extern "C" void pc_iop_heap_free(uint32_t addr);
extern "C" const char *pc_disc_dir();
extern "C" bool pc_host_path(const char *ps2name, char *out, size_t size);

namespace {

bool verbose() { static int v = getenv("DPL_PC_VERBOSE") ? 1 : 0; return v; }
bool trace_iop() { static int v = getenv("DPL_PC_TRACE_IOP") ? 1 : 0; return v; }

// ---- memory ------------------------------------------------------------------------------------------------
constexpr uint32_t kRamSize = 2 * 1024 * 1024;
uint8_t *g_ram;

bool bad_addr(uint32_t a, const char *what) {
	static int n = 0;
	if (n++ < 16) fprintf(stderr, "dpl_pc: iop %s outside RAM 0x%08x\n", what, a);
	return true;
}
inline uint32_t phys(uint32_t a) { return a & 0x1fffffff; }
inline uint8_t r8(uint32_t a) { a = phys(a); return a < kRamSize ? g_ram[a] : (bad_addr(a, "read"), 0); }
inline uint16_t r16(uint32_t a) { a = phys(a); uint16_t v = 0; if (a + 2 <= kRamSize) memcpy(&v, g_ram + a, 2); else bad_addr(a, "read"); return v; }
inline uint32_t r32(uint32_t a) { a = phys(a); uint32_t v = 0; if (a + 4 <= kRamSize) memcpy(&v, g_ram + a, 4); else bad_addr(a, "read"); return v; }
inline void w8(uint32_t a, uint8_t v) { a = phys(a); if (a < kRamSize) g_ram[a] = v; else bad_addr(a, "write"); }
inline void w16(uint32_t a, uint16_t v) { a = phys(a); if (a + 2 <= kRamSize) memcpy(g_ram + a, &v, 2); else bad_addr(a, "write"); }
inline void w32(uint32_t a, uint32_t v) { a = phys(a); if (a + 4 <= kRamSize) memcpy(g_ram + a, &v, 4); else bad_addr(a, "write"); }
uint8_t *ptr(uint32_t a, uint32_t size) {
	a = phys(a);
	if ((uint64_t)a + size > kRamSize) { bad_addr(a, "block"); return nullptr; }
	return g_ram + a;
}
std::string cstr(uint32_t a) {
	std::string s;
	for (uint32_t i = 0; i < 256; i++) { char c = (char)r8(a + i); if (!c) break; s += c; }
	return s;
}

// the module, thread stacks and the interrupt stack live in the lower MB (the EE's IOP heap is [1 MB, 2 MB))
constexpr uint32_t kModuleBase = 0x20000;
uint32_t g_lowTop = 0x60000;
constexpr uint32_t kLowEnd = 0xf0000;
constexpr uint32_t kIntrStackTop = 0xfff00;
uint32_t low_alloc(uint32_t size) {
	uint32_t a = (g_lowTop + 15) & ~15u;
	if (a + size > kLowEnd) { fprintf(stderr, "dpl_pc: iop low memory exhausted\n"); return 0; }
	g_lowTop = a + size;
	return a;
}

// magic return addresses
constexpr uint32_t kRetThreadExit = 0xfffff000, kRetRpc = 0xfffff010, kRetIntr = 0xfffff020, kRetBoot = 0xfffff030;

// ---- CPU ---------------------------------------------------------------------------------------------------
struct Ctx {
	uint32_t r[32] = {};
	uint32_t hi = 0, lo = 0, pc = 0, npc = 0;
};

enum class TS { Dormant, Ready, WaitSema, WaitDelay, WaitRpc, Sleep, Dead };
struct Thread {
	int id;
	Ctx c;
	int prio;
	TS state = TS::Dormant;
	uint32_t entry = 0, stack = 0, stackSize = 0, gp = 0;
	int sema = -1;
	uint64_t wake = 0, seq = 0;
	int wakeups = 0;
	bool inRpc = false;
	uint32_t rpcResult = 0;
};

struct Sema { int count, max; uint32_t attr; bool used; };
struct RpcServer { uint32_t sid, func, buf, cfunc, cbuf, qd; };

std::vector<Thread> g_threads;           // id = index + 1
std::vector<Sema> g_semas;               // id = index + 1
std::vector<RpcServer> g_servers;
std::map<uint32_t, int> g_queues;        // queue data (IOP address) -> thread id
uint64_t g_now = 0;                      // IOP time, microseconds
uint64_t g_seq = 0;
Thread *g_cur = nullptr;                 // running thread (null in an interrupt handler)
bool g_resched = false;
uint32_t g_gp = 0;
bool g_booted = false, g_bootFailed = false;
struct Intr { uint32_t func, a0, a1; };
std::deque<Intr, pcrt::sys_allocator<Intr>> g_pendingIntr;   // (system heap, sys_alloc.h; built before main)
uint32_t g_transHandler[2] = {0, 0}, g_transArg[2] = {0, 0};
uint32_t g_spuHandler = 0, g_spuArg = 0;

// import stubs: address -> (library, index)
struct Import { std::string lib; int index; };
std::map<uint32_t, Import> g_imports;

void make_ready(Thread &t) {
	t.state = TS::Ready;
	t.seq = ++g_seq;
	if (g_cur && t.prio < g_cur->prio) g_resched = true;
}

// HLE: returns false when the calling thread blocked (it resumes at $ra later)
bool hle(Ctx &c, const Import &im);

// execute until the context reaches `stopPc`, blocks, or (thread) yields; budget = max instructions
enum class Exit { Stop, Blocked, Yield, Budget, Fault };
uint64_t g_executed = 0;   // instructions executed by run()
Exit run(Ctx &c, uint32_t stopPc, uint64_t budget) {
	for (uint64_t n = 0; n < budget; n++, g_executed++) {
		uint32_t pc = c.pc;
		if (pc == stopPc) return Exit::Stop;
		if (pc >= 0xfffff000) return Exit::Stop;   // another magic return (handled by the caller)
		auto im = g_imports.find(pc);
		if (im != g_imports.end()) {
			bool cont = hle(c, im->second);
			c.pc = c.r[31];
			c.npc = c.pc + 4;
			if (!cont) return Exit::Blocked;
			if (g_resched && g_cur) { g_resched = false; return Exit::Yield; }
			continue;
		}
		uint32_t op = r32(pc);
		c.pc = c.npc;
		c.npc += 4;
		uint32_t rs = op >> 21 & 31, rt = op >> 16 & 31, rd = op >> 11 & 31, sa = op >> 6 & 31;
		uint32_t imm = op & 0xffff;
		int32_t simm = (int16_t)imm;
		uint32_t *R = c.r;
		auto branch = [&](bool cond) { if (cond) c.npc = pc + 4 + (uint32_t)(simm << 2); };
		switch (op >> 26) {
		case 0x00:
			switch (op & 63) {
			case 0x00: if (rd) R[rd] = R[rt] << sa; break;
			case 0x02: if (rd) R[rd] = R[rt] >> sa; break;
			case 0x03: if (rd) R[rd] = (uint32_t)((int32_t)R[rt] >> sa); break;
			case 0x04: if (rd) R[rd] = R[rt] << (R[rs] & 31); break;
			case 0x06: if (rd) R[rd] = R[rt] >> (R[rs] & 31); break;
			case 0x07: if (rd) R[rd] = (uint32_t)((int32_t)R[rt] >> (R[rs] & 31)); break;
			case 0x08: c.npc = R[rs]; break;
			case 0x09: { uint32_t t = R[rs]; if (rd) R[rd] = pc + 8; c.npc = t; break; }
			case 0x0c: fprintf(stderr, "dpl_pc: iop syscall at 0x%x\n", pc); return Exit::Fault;
			case 0x0d: fprintf(stderr, "dpl_pc: iop break %u at 0x%x\n", op >> 6 & 0xfffff, pc); return Exit::Fault;
			case 0x10: if (rd) R[rd] = c.hi; break;
			case 0x11: c.hi = R[rs]; break;
			case 0x12: if (rd) R[rd] = c.lo; break;
			case 0x13: c.lo = R[rs]; break;
			case 0x18: { int64_t p = (int64_t)(int32_t)R[rs] * (int32_t)R[rt]; c.lo = (uint32_t)p; c.hi = (uint32_t)(p >> 32); break; }
			case 0x19: { uint64_t p = (uint64_t)R[rs] * R[rt]; c.lo = (uint32_t)p; c.hi = (uint32_t)(p >> 32); break; }
			case 0x1a: {
				int32_t a = (int32_t)R[rs], b = (int32_t)R[rt];
				if (b == 0) { c.lo = a >= 0 ? 0xffffffffu : 1u; c.hi = (uint32_t)a; }
				else if (a == INT32_MIN && b == -1) { c.lo = (uint32_t)a; c.hi = 0; }
				else { c.lo = (uint32_t)(a / b); c.hi = (uint32_t)(a % b); }
				break;
			}
			case 0x1b: {
				uint32_t a = R[rs], b = R[rt];
				if (b == 0) { c.lo = 0xffffffffu; c.hi = a; } else { c.lo = a / b; c.hi = a % b; }
				break;
			}
			case 0x20: case 0x21: if (rd) R[rd] = R[rs] + R[rt]; break;
			case 0x22: case 0x23: if (rd) R[rd] = R[rs] - R[rt]; break;
			case 0x24: if (rd) R[rd] = R[rs] & R[rt]; break;
			case 0x25: if (rd) R[rd] = R[rs] | R[rt]; break;
			case 0x26: if (rd) R[rd] = R[rs] ^ R[rt]; break;
			case 0x27: if (rd) R[rd] = ~(R[rs] | R[rt]); break;
			case 0x2a: if (rd) R[rd] = (int32_t)R[rs] < (int32_t)R[rt]; break;
			case 0x2b: if (rd) R[rd] = R[rs] < R[rt]; break;
			default: fprintf(stderr, "dpl_pc: iop bad SPECIAL op 0x%08x at 0x%x\n", op, pc); return Exit::Fault;
			}
			break;
		case 0x01: {
			bool link = (rt & 0x1e) == 0x10;
			bool cond = (rt & 1) ? (int32_t)R[rs] >= 0 : (int32_t)R[rs] < 0;
			if (link) R[31] = pc + 8;
			branch(cond);
			break;
		}
		case 0x02: c.npc = (pc & 0xf0000000) | (op & 0x3ffffff) << 2; break;
		case 0x03: R[31] = pc + 8; c.npc = (pc & 0xf0000000) | (op & 0x3ffffff) << 2; break;
		case 0x04: branch(R[rs] == R[rt]); break;
		case 0x05: branch(R[rs] != R[rt]); break;
		case 0x06: branch((int32_t)R[rs] <= 0); break;
		case 0x07: branch((int32_t)R[rs] > 0); break;
		case 0x08: case 0x09: if (rt) R[rt] = R[rs] + (uint32_t)simm; break;
		case 0x0a: if (rt) R[rt] = (int32_t)R[rs] < simm; break;
		case 0x0b: if (rt) R[rt] = R[rs] < (uint32_t)simm; break;
		case 0x0c: if (rt) R[rt] = R[rs] & imm; break;
		case 0x0d: if (rt) R[rt] = R[rs] | imm; break;
		case 0x0e: if (rt) R[rt] = R[rs] ^ imm; break;
		case 0x0f: if (rt) R[rt] = imm << 16; break;
		case 0x10: break;   // COP0 (mfc0/mtc0/rfe): not used by the module
		case 0x20: { uint32_t v = (uint32_t)(int8_t)r8(R[rs] + simm); if (rt) R[rt] = v; break; }
		case 0x21: { uint32_t v = (uint32_t)(int16_t)r16(R[rs] + simm); if (rt) R[rt] = v; break; }
		case 0x22: {   // lwl
			uint32_t a = R[rs] + simm, w = r32(a & ~3u), sh = (a & 3) * 8;
			if (rt) R[rt] = (R[rt] & (0x00ffffffu >> sh)) | (w << (24 - sh));
			break;
		}
		case 0x23: { uint32_t v = r32(R[rs] + simm); if (rt) R[rt] = v; break; }
		case 0x24: { uint32_t v = r8(R[rs] + simm); if (rt) R[rt] = v; break; }
		case 0x25: { uint32_t v = r16(R[rs] + simm); if (rt) R[rt] = v; break; }
		case 0x26: {   // lwr
			uint32_t a = R[rs] + simm, w = r32(a & ~3u), sh = (a & 3) * 8;
			if (rt) R[rt] = (R[rt] & ~(0xffffffffu >> sh)) | (w >> sh);
			break;
		}
		case 0x28: w8(R[rs] + simm, (uint8_t)R[rt]); break;
		case 0x29: w16(R[rs] + simm, (uint16_t)R[rt]); break;
		case 0x2a: {   // swl
			uint32_t a = R[rs] + simm, w = r32(a & ~3u), sh = (a & 3) * 8;
			w32(a & ~3u, (w & ~(0xffffffffu >> (24 - sh))) | (R[rt] >> (24 - sh)));
			break;
		}
		case 0x2b: w32(R[rs] + simm, R[rt]); break;
		case 0x2e: {   // swr
			uint32_t a = R[rs] + simm, w = r32(a & ~3u), sh = (a & 3) * 8;
			w32(a & ~3u, (w & ~(0xffffffffu << sh)) | (R[rt] << sh));
			break;
		}
		default: fprintf(stderr, "dpl_pc: iop bad op 0x%08x at 0x%x\n", op, pc); return Exit::Fault;
		}
	}
	return Exit::Budget;
}

// run a function to completion in a fresh context (module start, interrupt handlers)
uint32_t call(uint32_t func, uint32_t a0, uint32_t a1, uint32_t stackTop, uint32_t magic) {
	Ctx c;
	c.r[4] = a0;
	c.r[5] = a1;
	c.r[28] = g_gp;
	c.r[29] = stackTop - 0x20;
	c.r[31] = magic;
	c.pc = func;
	c.npc = func + 4;
	Thread *saved = g_cur;
	g_cur = nullptr;
	Exit e = run(c, magic, 50000000);
	g_cur = saved;
	if (e != Exit::Stop) fprintf(stderr, "dpl_pc: iop call 0x%x did not return (%d)\n", func, (int)e);
	return c.r[2];
}

void service_interrupts() {
	while (!g_pendingIntr.empty()) {
		Intr in = g_pendingIntr.front();
		g_pendingIntr.pop_front();
		call(in.func, in.a0, in.a1, kIntrStackTop, kRetIntr);
	}
}

void wake_timers() {
	for (auto &t : g_threads)
		if (t.state == TS::WaitDelay && t.wake <= g_now) { t.c.r[2] = 0; make_ready(t); }
}

// run ready threads until none is ready (or the instruction budget is spent)
void schedule(uint64_t budget = 20000000) {
	uint64_t spent = 0;
	for (;;) {
		service_interrupts();
		wake_timers();
		Thread *best = nullptr;
		for (auto &t : g_threads)
			if (t.state == TS::Ready && (!best || t.prio < best->prio || (t.prio == best->prio && t.seq < best->seq))) best = &t;
		if (!best) return;
		g_cur = best;
		g_resched = false;
		const uint64_t slice = 200000;
		uint64_t before = g_executed;
		Exit e = run(best->c, 0xffffffff, slice);
		g_cur = nullptr;
		spent += g_executed - before + 1;
		Thread &t = *best;
		if (e == Exit::Stop) {
			uint32_t pc = t.c.pc;
			if (pc == kRetThreadExit) t.state = TS::Dead;
			else if (pc == kRetRpc) { t.rpcResult = t.c.r[2]; t.inRpc = false; t.state = TS::WaitRpc; }
			else { fprintf(stderr, "dpl_pc: iop thread %d stopped at 0x%x\n", t.id, pc); t.state = TS::Dead; }
		} else if (e == Exit::Fault) {
			fprintf(stderr, "dpl_pc: iop thread %d faulted\n", t.id);
			t.state = TS::Dead;
		} else if (e == Exit::Budget) {
			t.seq = ++g_seq;   // round robin within its priority
		}
		if (spent > budget) {
			static int warned = 0;
			if (warned++ < 4) fprintf(stderr, "dpl_pc: iop scheduler budget spent (thread %d at 0x%x)\n", t.id, t.c.pc);
			return;
		}
	}
}

uint64_t next_timer() {
	uint64_t w = UINT64_MAX;
	for (auto &t : g_threads)
		if (t.state == TS::WaitDelay) w = std::min(w, t.wake);
	return w;
}

// ---- HLE -----------------------------------------------------------------------------------------------------
uint32_t stack_arg(Ctx &c, int i) { return r32(c.r[29] + 0x10 + 4 * (i - 4)); }

struct FileSlot { FILE *f = nullptr; };
pcrt::vector<FileSlot> g_files(16);

void trans_done(int channel) {
	if (channel >= 0 && channel < 2 && g_transHandler[channel])
		g_pendingIntr.push_back({g_transHandler[channel], (uint32_t)channel, g_transArg[channel]});
}

// libsd's SPU2 interrupt handler acknowledges the IRQ by clearing the IRQ enable bit of each core that raised it,
// then calls the handler set by sceSdSetSpu2IntrHandler: drivers re-enable it (often only with a new address)
void spu_irq(int coreBits) {
	for (int core = 0; core < 2; core++)
		if (coreBits & (1 << core)) spu2::set_core_attr((uint32_t)core | 2 << 1, 0);
	if (g_spuHandler) call(g_spuHandler, (uint32_t)coreBits, g_spuArg, kIntrStackTop, kRetIntr);
}

bool wait_sema(Ctx &c, int id) {
	if (id < 1 || id > (int)g_semas.size() || !g_semas[id - 1].used) { c.r[2] = (uint32_t)-408; return true; }
	Sema &s = g_semas[id - 1];
	c.r[2] = 0;
	if (s.count > 0) { s.count--; return true; }
	if (!g_cur) { fprintf(stderr, "dpl_pc: iop WaitSema in an interrupt handler\n"); return true; }
	g_cur->state = TS::WaitSema;
	g_cur->sema = id;
	g_cur->seq = ++g_seq;
	return false;
}

int signal_sema(int id) {
	if (id < 1 || id > (int)g_semas.size() || !g_semas[id - 1].used) return -408;
	Thread *first = nullptr;
	for (auto &t : g_threads)
		if (t.state == TS::WaitSema && t.sema == id && (!first || t.seq < first->seq)) first = &t;
	if (first) { first->sema = -1; first->c.r[2] = 0; make_ready(*first); return 0; }
	Sema &s = g_semas[id - 1];
	if (s.max > 0 && s.count >= s.max) return -420;   // KE_SEMA_OVF
	s.count++;
	return 0;
}

void sd_batch(uint32_t batch, uint32_t rets, uint32_t num) {
	for (uint32_t i = 0; i < num; i++) {
		uint16_t func = r16(batch + 8 * i), entry = r16(batch + 8 * i + 2);
		uint32_t value = r32(batch + 8 * i + 4), ret = 0;
		switch (func) {
		case 0x01: spu2::set_param(entry, value); break;
		case 0x02: spu2::set_switch(entry, value); break;
		case 0x03: spu2::set_addr(entry, value); break;
		case 0x04: spu2::set_core_attr(entry, value); break;
		case 0x05: w32(value, entry); break;   // WRITEIOP: *(u32 *)value = entry
		case 0x10: ret = spu2::get_param(entry); break;
		case 0x12: ret = spu2::get_switch(entry); break;
		case 0x13: ret = spu2::get_addr(entry); break;
		case 0x14: ret = spu2::get_core_attr(entry); break;
		default: if (verbose()) fprintf(stderr, "dpl_pc: iop sceSdProcBatch func 0x%x (ignored)\n", func);
		}
		if (rets) w32(rets + 4 * i, ret);
	}
}

bool hle(Ctx &c, const Import &im) {
	uint32_t *R = c.r;
	uint32_t a0 = R[4], a1 = R[5], a2 = R[6], a3 = R[7];
	uint32_t &v0 = R[2];
	const std::string &lib = im.lib;
	int i = im.index;
	if (trace_iop()) fprintf(stderr, "dpl_pc: iop %s.%d(0x%x, 0x%x, 0x%x, 0x%x) thread %d\n", lib.c_str(), i, a0, a1, a2, a3, g_cur ? g_cur->id : 0);
	v0 = 0;
	if (lib == "sysmem") {
		if (i == 4) { v0 = pc_iop_heap_alloc(a1); return true; }   // AllocSysMemory(mode, size, addr)
		if (i == 5) { pc_iop_heap_free(a0); return true; }
	} else if (lib == "intrman") {
		if (i == 17) { if (a0) w32(a0, 0); return true; }   // CpuSuspendIntr(&state)
		if (i == 18) return true;                           // CpuResumeIntr
	} else if (lib == "loadcore") {
		return true;   // FlushDcache / FlushIcache
	} else if (lib == "sifman") {
		if (i == 29) { v0 = 1; return true; }   // sceSifCheckInit
		return true;                            // sceSifInit
	} else if (lib == "sifcmd") {
		switch (i) {
		case 14: return true;                                   // sceSifInitRpc
		case 17: {                                              // sceSifRegisterRpc(sd, sid, func, buf, cfunc, cbuf, qd)
			RpcServer s{a1, a2, a3, stack_arg(c, 4), stack_arg(c, 5), stack_arg(c, 6)};
			g_servers.push_back(s);
			if (verbose()) fprintf(stderr, "dpl_pc: iop RPC server 0x%x: func 0x%x buf 0x%x\n", s.sid, s.func, s.buf);
			return true;
		}
		case 19: g_queues[a0] = (int)a1; return true;          // sceSifSetRpcQueue(qd, thread)
		case 22:                                                // sceSifRpcLoop(qd): wait for requests
			if (g_cur) { g_cur->state = TS::WaitRpc; return false; }
			return true;
		}
	} else if (lib == "sysclib") {
		if (i == 12) { uint8_t *d = ptr(a0, a2), *s = ptr(a1, a2); if (d && s) memmove(d, s, a2); v0 = a0; return true; }
		if (i == 14) { uint8_t *d = ptr(a0, a2); if (d) memset(d, (int)(a1 & 0xff), a2); v0 = a0; return true; }
		if (i == 27) { v0 = (uint32_t)cstr(a0).size(); return true; }
	} else if (lib == "thbase") {
		switch (i) {
		case 4: {   // CreateThread(param {attr, option, thread, stacksize, priority})
			if (g_threads.size() >= g_threads.capacity()) { v0 = (uint32_t)-400; return true; }   // (references into g_threads stay valid)
			Thread t;
			t.id = (int)g_threads.size() + 1;
			t.entry = r32(a0 + 8);
			t.stackSize = r32(a0 + 12);
			t.prio = (int)r32(a0 + 16);
			t.stack = low_alloc(t.stackSize);
			t.gp = R[28];
			g_threads.push_back(t);
			v0 = (uint32_t)t.id;
			return true;
		}
		case 5: if (a0 >= 1 && a0 <= g_threads.size()) g_threads[a0 - 1].state = TS::Dead; return true;
		case 6: {   // StartThread(id, arg)
			if (a0 < 1 || a0 > g_threads.size()) { v0 = (uint32_t)-407; return true; }
			Thread &t = g_threads[a0 - 1];
			t.c = Ctx{};
			t.c.r[4] = a1;
			t.c.r[28] = t.gp;
			t.c.r[29] = t.stack + t.stackSize - 0x10;
			t.c.r[31] = kRetThreadExit;
			t.c.pc = t.entry;
			t.c.npc = t.entry + 4;
			make_ready(t);
			return true;
		}
		case 8: case 9: if (g_cur) { g_cur->state = TS::Dead; return false; } return true;   // ExitThread
		case 20: v0 = g_cur ? (uint32_t)g_cur->id : 0; return true;                        // GetThreadId
		case 23:   // SleepThread
			if (!g_cur) return true;
			if (g_cur->wakeups > 0) { g_cur->wakeups--; return true; }
			g_cur->state = TS::Sleep;
			return false;
		case 24: case 25:   // (i)WakeupThread
			if (a0 >= 1 && a0 <= g_threads.size()) {
				Thread &t = g_threads[a0 - 1];
				if (t.state == TS::Sleep) make_ready(t); else t.wakeups++;
			}
			return true;
		case 33:   // DelayThread(usec)
			if (!g_cur) return true;
			g_cur->state = TS::WaitDelay;
			g_cur->wake = g_now + a0;
			return false;
		}
	} else if (lib == "thsemap") {
		switch (i) {
		case 4:   // CreateSema(param {attr, option, initial, max})
			g_semas.push_back({(int)r32(a0 + 8), (int)r32(a0 + 12), r32(a0), true});
			v0 = (uint32_t)g_semas.size();
			return true;
		case 5: if (a0 >= 1 && a0 <= g_semas.size()) g_semas[a0 - 1].used = false; return true;
		case 6: case 7: v0 = (uint32_t)signal_sema((int)a0); return true;
		case 8: return wait_sema(c, (int)a0);
		case 9: {   // PollSema
			if (a0 >= 1 && a0 <= g_semas.size() && g_semas[a0 - 1].count > 0) { g_semas[a0 - 1].count--; v0 = 0; }
			else v0 = (uint32_t)-419;   // KE_SEMA_ZERO
			return true;
		}
		}
	} else if (lib == "ioman") {
		switch (i) {
		case 4: {   // open(name, flags)
			std::string name = cstr(a0);
			char path[1024];
			FILE *f = nullptr;
			if (pc_host_path(name.c_str(), path, sizeof path)) f = fopen(path, (a1 & 3) == 1 ? "rb" : "r+b");
			int fd = -1;
			for (int k = 0; f && k < (int)g_files.size(); k++)
				if (!g_files[k].f) { g_files[k].f = f; fd = k + 3; break; }
			if (verbose()) fprintf(stderr, "dpl_pc: iop open %s -> %d\n", name.c_str(), fd);
			v0 = (uint32_t)(fd >= 0 ? fd : -2);
			return true;
		}
		case 5: { int k = (int)a0 - 3; if (k >= 0 && k < (int)g_files.size() && g_files[k].f) { fclose(g_files[k].f); g_files[k].f = nullptr; } return true; }
		case 6: {   // read(fd, buf, size)
			int k = (int)a0 - 3;
			uint8_t *d = ptr(a1, a2);
			v0 = (uint32_t)-9;
			if (k >= 0 && k < (int)g_files.size() && g_files[k].f && d) v0 = (uint32_t)fread(d, 1, a2, g_files[k].f);
			return true;
		}
		case 8: {   // lseek(fd, offset, whence)
			int k = (int)a0 - 3;
			v0 = (uint32_t)-9;
			if (k >= 0 && k < (int)g_files.size() && g_files[k].f) {
				fseek(g_files[k].f, (long)(int32_t)a1, a2 == 0 ? SEEK_SET : a2 == 1 ? SEEK_CUR : SEEK_END);
				v0 = (uint32_t)ftell(g_files[k].f);
			}
			return true;
		}
		}
	} else if (lib == "libsd") {
		switch (i) {
		case 4: spu2::reset(); return true;                                      // sceSdInit
		case 5: spu2::set_param(a0, a1); return true;
		case 6: v0 = spu2::get_param(a0); return true;
		case 7: spu2::set_switch(a0, a1); return true;
		case 8: v0 = spu2::get_switch(a0); return true;
		case 9: spu2::set_addr(a0, a1); return true;
		case 10: v0 = spu2::get_addr(a0); return true;
		case 11: spu2::set_core_attr(a0, a1); return true;
		case 12: v0 = spu2::get_core_attr(a0); return true;
		case 15: case 16: sd_batch(a0, a1, a2); v0 = a2; return true;           // sceSdProcBatch(Ex)
		case 17: {   // sceSdVoiceTrans(channel, mode, iopAddr, spuAddr, size)
			uint32_t size = stack_arg(c, 4);
			uint32_t spu = a3 & 0x1fffff;
			size = std::min<uint32_t>(size, 0x200000 - spu);
			uint8_t *iop = ptr(a2, size);
			if (iop) {
				if ((a1 & 3) == 1) memcpy(iop, spu2::ram() + spu, size);   // read
				else if ((a1 & 3) != 2) memcpy(spu2::ram() + spu, iop, size);
			}
			trans_done((int)(a0 & 1));
			v0 = size;
			return true;
		}
		case 19: v0 = 1; return true;   // sceSdVoiceTransStatus: done
		case 25: return true;           // sceSdClearEffectWorkArea
		case 26: g_transHandler[a0 & 1] = a1; g_transArg[a0 & 1] = a2; return true;   // sceSdSetTransIntrHandler
		case 27: g_spuHandler = a0; g_spuArg = a1; return true;                       // sceSdSetSpu2IntrHandler
		// sceSdSetEffectMode(core, attr*) / sceSdSetEffectModeParams: attr {int core, int mode, short depth_L,
		// short depth_R, int delay, int feedback}
		case 32: spu2::set_effect_mode((int)(a0 & 1), r32(a1 + 4), (int16_t)r32(a1 + 8), (int16_t)(r32(a1 + 8) >> 16), (int)r32(a1 + 12), (int)r32(a1 + 16)); return true;
		case 33: spu2::set_effect_params((int)(a0 & 1), (int16_t)r32(a1 + 8), (int16_t)(r32(a1 + 8) >> 16), (int)r32(a1 + 12), (int)r32(a1 + 16)); return true;
		}
	}
	static std::map<std::string, bool> warned;
	std::string key = lib + "." + std::to_string(i);
	if (!warned[key]) { warned[key] = true; fprintf(stderr, "dpl_pc: iop import %s not emulated\n", key.c_str()); }
	return true;
}

// ---- module loading -------------------------------------------------------------------------------------------
bool load_irx(const std::string &path) {
	FILE *f = fopen(path.c_str(), "rb");
	if (!f) return false;
	std::vector<uint8_t> d;
	uint8_t chunk[65536];
	size_t n;
	while ((n = fread(chunk, 1, sizeof chunk, f)) > 0) d.insert(d.end(), chunk, chunk + n);
	fclose(f);
	auto u16 = [&](size_t o) { uint16_t v; memcpy(&v, &d[o], 2); return v; };
	auto u32 = [&](size_t o) { uint32_t v; memcpy(&v, &d[o], 4); return v; };
	if (d.size() < 0x34 || u32(0) != 0x464c457f || u16(0x10) != 0xff80) return false;
	uint32_t shoff = u32(0x20), shnum = u16(0x30);
	struct Sec { uint32_t name, type, flags, addr, off, size, link, info, align, entsize; };
	std::vector<Sec> secs(shnum);
	for (uint32_t k = 0; k < shnum; k++) memcpy(&secs[k], &d[shoff + k * 40], 40);
	uint32_t modinfo = 0, entry = 0, gp = 0, textSize = 0;
	for (auto &s : secs) {
		if (s.type == 0x70000080) {   // .iopmod: module_info, entry, gp, text, data, bss sizes
			modinfo = u32(s.off);
			entry = u32(s.off + 4);
			gp = u32(s.off + 8);
			textSize = u32(s.off + 12);
		} else if ((s.type == 1 || s.type == 8) && (s.flags & 2)) {   // PROGBITS / NOBITS, allocated
			uint8_t *dst = ptr(kModuleBase + s.addr, s.size);
			if (!dst) return false;
			if (s.type == 1) memcpy(dst, &d[s.off], s.size); else memset(dst, 0, s.size);
			g_lowTop = std::max(g_lowTop, kModuleBase + s.addr + s.size);
		}
	}
	(void)modinfo;
	// relocations: the base is 64 KB aligned, so LO16 needs nothing and HI16 adds base >> 16
	for (auto &s : secs) {
		if (s.type != 9) continue;   // SHT_REL
		for (uint32_t k = 0; k < s.size / 8; k++) {
			uint32_t off = u32(s.off + 8 * k), type = u32(s.off + 8 * k + 4) & 0xff;
			uint32_t a = kModuleBase + off, w = r32(a);
			switch (type) {
			case 2: w32(a, w + kModuleBase); break;
			case 4: w32(a, (w & 0xfc000000) | ((((w & 0x3ffffff) << 2) + kModuleBase) >> 2 & 0x3ffffff)); break;
			case 5: w32(a, (w & 0xffff0000) | ((w + (kModuleBase >> 16)) & 0xffff)); break;
			case 6: break;
			default: fprintf(stderr, "dpl_pc: iop relocation type %u\n", type);
			}
		}
	}
	// import tables: 0x41e00000, 0, version, name[8], then (jr $ra; addiu $0, $0, index) stubs
	for (uint32_t o = 0; o + 20 <= textSize; o += 4) {
		if (r32(kModuleBase + o) != 0x41e00000) continue;
		char name[9] = {};
		memcpy(name, ptr(kModuleBase + o + 12, 8), 8);
		uint32_t s = o + 20;
		while (r32(kModuleBase + s) != 0) {
			g_imports[kModuleBase + s] = {name, (int)(r32(kModuleBase + s + 4) & 0xffff)};
			s += 8;
		}
		o = s;
	}
	g_gp = kModuleBase + gp;
	if (verbose()) fprintf(stderr, "dpl_pc: iop loaded %s at 0x%x (%zu imports)\n", path.c_str(), kModuleBase, g_imports.size());
	uint32_t res = call(kModuleBase + entry, 0, 0, kIntrStackTop, kRetBoot);
	if (verbose()) fprintf(stderr, "dpl_pc: iop module start -> %u\n", res);
	return true;
}

// ---- audio out -----------------------------------------------------------------------------------------------
SDL_AudioStream *g_stream = nullptr;
bool g_fastFrame = false;
FILE *g_wav = nullptr;
uint32_t g_wavBytes = 0;
double g_sampleFrac = 0;

void wav_close() {
	if (!g_wav) return;
	uint32_t riff = 36 + g_wavBytes;
	fseek(g_wav, 4, SEEK_SET); fwrite(&riff, 4, 1, g_wav);
	fseek(g_wav, 40, SEEK_SET); fwrite(&g_wavBytes, 4, 1, g_wav);
	fclose(g_wav);
	g_wav = nullptr;
}

void audio_open() {
	if (const char *w = getenv("DPL_PC_WAV")) {
		g_wav = fopen(w, "wb");
		if (g_wav) {
			const uint8_t hdr[44] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 2, 0,
					0x80, 0xbb, 0, 0, 0, 0xee, 2, 0, 4, 0, 16, 0, 'd', 'a', 't', 'a', 0, 0, 0, 0};
			fwrite(hdr, 1, 44, g_wav);
			atexit(wav_close);
		}
	}
	if (getenv("DPL_PC_NO_AUDIO")) return;
	pcfp::HostFp hostFp;   // SDL's audio thread starts in the host FP mode (pc_fpmode.h)
	if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
		fprintf(stderr, "dpl_pc: SDL audio: %s\n", SDL_GetError());
		return;
	}
	SDL_AudioSpec spec{SDL_AUDIO_S16, 2, 48000};
	g_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
	if (!g_stream) { fprintf(stderr, "dpl_pc: SDL audio stream: %s\n", SDL_GetError()); return; }
	SDL_ResumeAudioStreamDevice(g_stream);
}

void boot() {
	if (g_booted || g_bootFailed) return;
	g_ram = pc_iop_ram();
	g_threads.reserve(64);
	std::string path = std::string(pc_disc_dir()) + "/MODULES/SOUNDM.IRX";
	spu2::set_irq_callback(spu_irq);
	if (!load_irx(path)) {
		g_bootFailed = true;
		fprintf(stderr, "dpl_pc: iop: cannot load %s: no sound\n", path.c_str());
		return;
	}
	g_booted = true;
	schedule();   // the server threads register and wait
	audio_open();
}

RpcServer *find_server(uint32_t sid) {
	for (auto &s : g_servers) if (s.sid == sid) return &s;
	return nullptr;
}

}  // namespace

// ---- entry points ------------------------------------------------------------------------------------------------
// true when the server is emulated; the reply is in recv
extern "C" bool pc_iop_call(uint32_t sid, uint32_t fno, const void *send, int ssize, void *recv, int rsize) {
	pcrt::SysHeapScope sysHeap;   // the IOP's containers: not in the game arena (sys_alloc.h)
	static const bool traceRpc = getenv("DPL_PC_TRACE_RPC") != nullptr;
	if (traceRpc) {
		fprintf(stderr, "dpl_pc: rpc 0x%x fno 0x%x send %d recv %d:", sid, fno, ssize, rsize);
		for (int k = 0; send && k < std::min(ssize, 64); k += 4) { uint32_t w; memcpy(&w, (const uint8_t *)send + k, 4); fprintf(stderr, " %08x", w); }
		fprintf(stderr, "\n");
	}
	boot();
	if (!g_booted) return false;
	RpcServer *s = find_server(sid);
	if (!s) { schedule(); s = find_server(sid); }
	if (!s) return false;
	auto q = g_queues.find(s->qd);
	if (q == g_queues.end() || q->second < 1 || q->second > (int)g_threads.size()) return false;
	Thread &t = g_threads[q->second - 1];
	// a request still running (blocked): let the IOP time run until the server waits again
	for (int k = 0; t.state != TS::WaitRpc && k < 1000; k++) {
		schedule();
		uint64_t w = next_timer();
		if (t.state != TS::WaitRpc && w != UINT64_MAX) g_now = std::max(g_now, w);
	}
	if (t.state != TS::WaitRpc) { fprintf(stderr, "dpl_pc: iop server 0x%x busy\n", sid); return false; }
	if (send && ssize > 0) {
		uint8_t *b = ptr(s->buf, (uint32_t)ssize);
		if (b) memcpy(b, send, (size_t)ssize);
	}
	Ctx saved = t.c;
	t.c.r[4] = fno;
	t.c.r[5] = s->buf;
	t.c.r[6] = (uint32_t)ssize;
	t.c.r[28] = t.gp;
	t.c.r[31] = kRetRpc;
	t.c.pc = s->func;
	t.c.npc = s->func + 4;
	t.inRpc = true;
	make_ready(t);
	for (int k = 0; t.inRpc && k < 1000; k++) {
		schedule();
		if (!t.inRpc) break;
		uint64_t w = next_timer();
		if (w != UINT64_MAX) g_now = std::max(g_now, w);   // the handler waits on a delay: let IOP time pass
		else if (t.state != TS::Ready) break;               // blocked for good
	}
	if (t.inRpc) {
		fprintf(stderr, "dpl_pc: iop server 0x%x request 0x%x did not finish\n", sid, fno);
		for (auto &th : g_threads)
			fprintf(stderr, "dpl_pc:   iop thread %d prio %d state %d sema %d pc 0x%x ra 0x%x\n", th.id, th.prio, (int)th.state, th.sema, th.c.pc, th.c.r[31]);
		return false;
	}
	uint32_t res = t.rpcResult;
	t.c = saved;
	t.state = TS::WaitRpc;
	if (recv && rsize > 0) {
		uint8_t *r = res ? ptr(res, (uint32_t)rsize) : nullptr;
		if (r) memcpy(recv, r, (size_t)rsize); else memset(recv, 0, (size_t)rsize);
	}
	if (traceRpc && recv) {
		fprintf(stderr, "dpl_pc: rpc reply 0x%x:", res);
		for (int k = 0; k < std::min(rsize, 96); k += 4) { uint32_t w; memcpy(&w, (const uint8_t *)recv + k, 4); fprintf(stderr, " %08x", w); }
		fprintf(stderr, "\n");
	}
	schedule();   // threads the request woke
	return true;
}

// one presented frame: IOP time passes in 1 ms steps (threads run, audio mixed), the audio goes out
extern "C" void pc_iop_frame(double seconds) {
	if (!g_booted) return;
	pcrt::SysHeapScope sysHeap;
	if (seconds < 0) {   // DPL_PC_FAST_UNTIL (gl_device.cpp): the IOP runs, the mix is not sent to the audio device
		seconds = -seconds;
		g_fastFrame = true;
	} else {
		g_fastFrame = false;
	}
	seconds = std::min(seconds, 0.1);
	g_sampleFrac += seconds * 48000.0;
	int total = (int)g_sampleFrac;
	g_sampleFrac -= total;
	static std::vector<int16_t> buf;
	buf.resize((size_t)total * 2);
	int done = 0;
	while (done < total) {
		int n = std::min(48, total - done);
		g_now += (uint64_t)n * 1000000 / 48000;
		schedule();
		spu2::mix(buf.data() + 2 * done, n);
		done += n;
	}
	static const bool traceStream = getenv("DPL_PC_TRACE_STREAM") != nullptr;
	if (traceStream) {   // SOUNDM.IRX stream state (module data 0xa030..0xa088), core 1 IRQ, voices 22/23
		static uint64_t n = 0;
		fprintf(stderr, "dpl_pc: stream %llu: flags %08x st %x/%x a040 %x a078 %x a074 %x a060 %x a068 %x a070 %x irqa %x attr %x nax %x %x\n",
				(unsigned long long)n++, r32(0x2a030), r32(0x2a084), r32(0x2a088), r32(0x2a040), r32(0x2a078), r32(0x2a074),
				r32(0x2a060), r32(0x2a068), r32(0x2a070), spu2::get_addr(0x1f01), spu2::get_core_attr(5),
				spu2::get_addr(0x2200 | 1 | 22 << 1), spu2::get_addr(0x2200 | 1 | 23 << 1));
	}
	if (g_wav && total) { fwrite(buf.data(), 4, (size_t)total, g_wav); g_wavBytes += (uint32_t)total * 4; }
	if (g_stream && total && !g_fastFrame) {
		// keep the device queue short: drop when more than ~150 ms is waiting
		if (SDL_GetAudioStreamQueued(g_stream) < 48000 * 4 * 15 / 100) SDL_PutAudioStreamData(g_stream, buf.data(), total * 4);
	}
}

// ---- snapshots (pc/rt/pc_snapshot.cpp) ------------------------------------------------------------------------
// The IOP's plain state (clock, sequence, gp, handlers, g_lowTop...) is restored raw with the executable's data
// (pc_snapshot.cpp kPcKeep); its containers (system heap) are saved here: threads (between two frames none is
// running: g_cur is null), semaphores, RPC servers and queues, pending interrupts, the import table, the open
// ioman files. IOP RAM is sdk.cpp's g_iop_ram.
static_assert(std::is_trivially_copyable<Thread>::value && std::is_trivially_copyable<Sema>::value &&
		std::is_trivially_copyable<RpcServer>::value && std::is_trivially_copyable<Intr>::value, "snapshot");
void pc_snap_save_iop(pcsnap::Writer &w) {
	if (g_cur) fprintf(stderr, "dpl_pc: snapshot: an IOP thread is running (not restorable)\n");
	w.vec(g_threads);
	w.vec(g_semas);
	w.vec(g_servers);
	w.put<uint64_t>(g_queues.size());
	for (auto &q : g_queues) { w.put(q.first); w.put(q.second); }
	w.put<uint64_t>(g_pendingIntr.size());
	for (auto &in : g_pendingIntr) w.put(in);
	w.put<uint64_t>(g_imports.size());
	for (auto &im : g_imports) { w.put(im.first); w.str(im.second.lib); w.put(im.second.index); }
	w.put<uint64_t>(g_files.size());
	for (auto &f : g_files) pcsnap::put_file(w, f.f);
}
bool pc_snap_load_iop(pcsnap::Reader &r) {
	g_threads.clear();
	g_threads.reserve(64);   // CreateThread's limit (boot)
	r.vec(g_threads);
	r.vec(g_semas);
	r.vec(g_servers);
	g_queues.clear();
	for (uint64_t n = r.get<uint64_t>(); n-- && !r.bad;) { uint32_t k = r.get<uint32_t>(); g_queues[k] = r.get<int>(); }
	g_pendingIntr.clear();
	for (uint64_t n = r.get<uint64_t>(); n-- && !r.bad;) g_pendingIntr.push_back(r.get<Intr>());
	g_imports.clear();
	for (uint64_t n = r.get<uint64_t>(); n-- && !r.bad;) {
		uint32_t k = r.get<uint32_t>();
		Import im;
		im.lib = r.str();
		im.index = r.get<int>();
		g_imports[k] = im;
	}
	for (auto &f : g_files) if (f.f) fclose(f.f);
	g_files.assign(r.get<uint64_t>(), FileSlot{});
	for (auto &f : g_files) f.f = pcsnap::get_file(r);
	g_cur = nullptr;
	g_stream = nullptr;   // (host handles: the raw-restored values were the saving process's)
	g_wav = nullptr;
	g_wavBytes = 0;
	if (g_booted) audio_open();   // what boot() did on the host side
	return !r.bad;
}
