// Real-input recorder (DPL_PC_RECORD): the arguments, reachable objects and globals of chosen game functions,
// saved in PS2 layout for the behaviour tester's replay mode (difftest --replay). See pc_record.cpp.
#pragma once
#include <stdint.h>
#include <string.h>
#include <type_traits>

namespace pcrec {

struct HookEntry {
	uint32_t ps2;
	void *hook;
	const void *(*target)();   // native address of the original (null: not in this build)
};
extern const HookEntry kHooks[];
extern const int kNumHooks;
extern const char *const kTypeNames[];
extern const unsigned char kTypePoly[];
extern const int kNumTypeNames;
// uint32 fields holding a PS2 in-place pointer (ps2_data.h dpl_ptr32): followed like pointers, saved as 32-bit
// pointer relocations (the tester gives each side its own address)
struct Ptr32Field { int tid; uint32_t poff; char kind; unsigned size; int pointee; };
extern const Ptr32Field kPtr32[];   // ends with tid -1

// One call of a hooked function: on = this call is sampled (records the arguments, end() writes the sample)
struct Rec {
	bool on;
	explicit Rec(uint32_t ps2);
	void pt(const void *p, int tid);                       // pointer / reference to a struct of type tid
	void pk(const void *p, char kind, unsigned size, int uns);   // pointer to a non-struct (kind as in TR)
	void val(const void *p, int tid);                      // struct by value
	void f(double x);
	void i(int64_t x);
	void q(const void *p);                                 // 128-bit value
	void x();                                              // an argument the recorder can't describe
	void end();
};

// The original's entry is a jump to the hook: put its first bytes back for the call, re-arm afterwards.
struct Unpatch {
	uint32_t a;
	const void *code;      // the original's entry (the hook calls it through a pointer of the hook's own type)
	explicit Unpatch(uint32_t ps2);
	~Unpatch();
};

// A parameter type as the hook takes it: a class passed by invisible reference (non-trivial copy constructor or
// destructor, Itanium ABI) by reference (same registers), anything else as it is.
template <class T, bool R = std::is_class_v<T> && !(std::is_trivially_copy_constructible_v<T> && std::is_trivially_destructible_v<T>)>
struct arg_ { using type = T; };
template <class T> struct arg_<T, true> { using type = T &; };
template <class T> using arg_t = typename arg_<T>::type;

template <class P> const void *pmf_addr(P p) { const void *r; memcpy(&r, &p, sizeof r); return r; }

// Native address of a virtual method: Itanium pointer to member = 1 + byte offset of its slot in the class's
// primary vtable; the address point is the word after the class's own type_info pointer.
template <class P> const void *vaddr(P p, const void *const *vtbl, const void *ti) {
	uintptr_t w; memcpy(&w, &p, sizeof w);
	if (!(w & 1)) return (const void *)w;
	if (!vtbl) return nullptr;
	for (int i = 0; i < 64; i++)
		if (vtbl[i] == ti) return vtbl[i + 1 + (w - 1) / sizeof(void *)];
	return nullptr;
}

}  // namespace pcrec
