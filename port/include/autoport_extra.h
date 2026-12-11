// Extra helpers for the rules in tools/autoport_rules.py (proposed for port/include/autoport.h).
#pragma once
#include <string.h>
#include <type_traits>

// A 16-byte vector struct (MAv4, MAv3...: one long128 m_Vector) built from the raw 128-bit register value Ghidra
// shows: the same 16 bytes, reinterpreted. Ghidra's '(MAv4)v.m_Vector'.
template <class T, class = typename std::enable_if<sizeof(T) == 16 && std::is_trivially_copyable<T>::value>::type>
static inline T AP_VEC(unsigned __int128 v) {          // 16-byte PODs only
	T t; memcpy((void *)&t, &v, 16); return t;
}

// Ghidra's sub-register pieces of a 128-bit value: 'auVar1._8_4_' is the 4 bytes at byte offset 8 (little endian).
// Reading yields a proxy that converts to whatever the context needs: a same-size bit copy (float <-> int), or, for
// integer targets, a zero-extension / truncation of the lane (Ghidra's pieces are unsigned 'undefined').
// A conversion that would be ambiguous (float from a different-size lane) does not compile: the function stays a stub.
#include <stdint.h>
template <int O, int N> struct ApLane {
	const uint8_t *p;
	template <class T, class = typename std::enable_if<std::is_integral<T>::value ||
		(std::is_floating_point<T>::value && sizeof(T) == N)>::type>
	operator T() const {
		if (std::is_integral<T>::value) { unsigned long long v = 0; memcpy(&v, p, N); return (T)v; }
		T t; memcpy((void *)&t, p, N); return t;
	}
};
template <int O, int N, class X, class = typename std::enable_if<(O + N <= (int)sizeof(X))>::type>
static inline ApLane<O, N> AP_LN(const X &x) {          // a piece outside the value: no match, the function stays a stub
	return ApLane<O, N>{(const uint8_t *)&x + O};
}
template <int O, int N, class X, class E> static inline typename std::enable_if<(O + N <= (int)sizeof(X)) &&
	(std::is_integral<E>::value || (std::is_floating_point<E>::value && sizeof(E) == N)), void>::type
AP_LNSET(X &x, E e) {
	if (std::is_integral<E>::value) { unsigned long long v = (unsigned long long)e; memcpy((uint8_t *)&x + O, &v, N); }
	else memcpy((uint8_t *)&x + O, &e, N);
}
template <int O, int N, class X, int O2, int N2> static inline typename std::enable_if<(O + N <= (int)sizeof(X)), void>::type
AP_LNSET(X &x, ApLane<O2, N2> e) {
	unsigned long long v = 0; memcpy(&v, e.p, N2 < N ? N2 : N); memcpy((uint8_t *)&x + O, &v, N);
}
// 'if (v._0_4_ == 0)': an integer comparison of the lane's bytes (the rhs reduced to the lane's width)
template <int O, int N, class E, class = typename std::enable_if<std::is_integral<E>::value>::type>
static inline bool operator==(ApLane<O, N> a, E b) {
	unsigned long long v = 0; memcpy(&v, a.p, N);
	unsigned long long m = N >= 8 ? ~0ULL : ((1ULL << (8 * N)) - 1);
	return v == ((unsigned long long)b & m);
}
template <int O, int N, class E, class = typename std::enable_if<std::is_integral<E>::value>::type>
static inline bool operator!=(ApLane<O, N> a, E b) { return !(a == b); }
// A lane combined with a float (double) operand: Ghidra typed the piece float (double), so it is that float's bits.
#define AP_LANE_OP(OP) \
	template <int O, class F, class = typename std::enable_if<std::is_floating_point<F>::value && sizeof(F) == 4>::type> \
	static inline auto operator OP(ApLane<O, 4> a, F b) -> decltype(b OP b) { F t; memcpy((void *)&t, a.p, 4); return t OP b; } \
	template <int O, class F, class = typename std::enable_if<std::is_floating_point<F>::value && sizeof(F) == 4>::type> \
	static inline auto operator OP(F a, ApLane<O, 4> b) -> decltype(a OP a) { F t; memcpy((void *)&t, b.p, 4); return a OP t; } \
	template <int O, class F, class = typename std::enable_if<std::is_floating_point<F>::value && sizeof(F) == 8>::type> \
	static inline auto operator OP(ApLane<O, 8> a, F b) -> decltype(b OP b) { F t; memcpy((void *)&t, a.p, 8); return t OP b; } \
	template <int O, class F, class = typename std::enable_if<std::is_floating_point<F>::value && sizeof(F) == 8>::type> \
	static inline auto operator OP(F a, ApLane<O, 8> b) -> decltype(a OP a) { F t; memcpy((void *)&t, b.p, 8); return a OP t; }
AP_LANE_OP(+) AP_LANE_OP(-) AP_LANE_OP(*) AP_LANE_OP(/) AP_LANE_OP(<) AP_LANE_OP(>) AP_LANE_OP(<=) AP_LANE_OP(>=)
#undef AP_LANE_OP

// The game's VU0 microprograms (vcallms 0x478 / 0x530) as Ghidra shows them once vcallms is modelled as
// vf21 = _vcallms(addr, vf21): the whole 16-byte register in, the whole register out (vu0_math.h updates
// vf21.xyz; vf22/vf23 are scratch that none of these functions reads).
#include "vu0_math.h"
template <class T> static inline T AP_VU0_SIN(T v) {
	static_assert(sizeof(T) == 16, "vf21 is 16 bytes");
	float r[4], b[4] = {0, 0, 0, 0}, c[4] = {0, 0, 0, 0}; memcpy(r, &v, 16); vu0_micro_sin(r, b, c); memcpy((void *)&v, r, 16); return v;
}
template <class T> static inline T AP_VU0_COS(T v) {
	static_assert(sizeof(T) == 16, "vf21 is 16 bytes");
	float r[4], b[4] = {0, 0, 0, 0}, c[4] = {0, 0, 0, 0}; memcpy(r, &v, 16); vu0_micro_cos(r, b, c); memcpy((void *)&v, r, 16); return v;
}

// A read of read-only data 'DAT_xxxxxxxx' (.rodata, constant for the whole run): its N bytes from the PS2 ELF, converted
// like ApLane (a same-size bit copy to a float/double, a zero-extension/truncation to an integer). Anything else (a
// pointer, a struct, an ambiguous comparison) does not compile: the function stays a stub.
template <int N, unsigned char... B> struct ApRo {
	static_assert(sizeof...(B) == N, "ApRo: N bytes");
	template <class T, class = typename std::enable_if<std::is_integral<T>::value ||
		(std::is_floating_point<T>::value && sizeof(T) == N)>::type>
	operator T() const {
		static const unsigned char b[N] = {B...};
		if (std::is_integral<T>::value) { unsigned long long v = 0; memcpy(&v, b, N); return (T)v; }
		T t; memcpy((void *)&t, b, N); return t;
	}
};

// The R5900's COP0 Count register ('mfc0 $x, $9', which Ghidra shows as a bare 'Count'): CPU cycles at 294.912 MHz,
// wrapping at 32 bits. On the PC: the same rate from the host's steady clock.
#include <time.h>          // not <chrono>: dpl.h's '__gthread_mutex_t' typedef breaks the C++ thread headers
// Behaviour test build (port/test): the emulator's deterministic count, +1000 per read from the call under test.
extern "C" unsigned int dpl_cop0_count() __attribute__((weak));
static inline unsigned int AP_COP0_COUNT() {
	if (dpl_cop0_count) return dpl_cop0_count();
	struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
	unsigned long long ns = (unsigned long long)ts.tv_sec * 1000000000ull + (unsigned long long)ts.tv_nsec;
	return (unsigned int)(ns * 294912ull / 1000000ull);
}

// A writable global Ghidra only knows by address ('DAT_xxxxxxxx', tools/gen_autoport_data.py): its N bytes. Reads convert
// like ApRo; a store takes an integer's low N bytes (the R5900's sb/sh/sw/sd) or a float/double of exactly N bytes.
// Pointers never fit (a PC pointer is 8 bytes): such code does not compile and stays a stub.
template <int N> struct ApVar {
	unsigned char b[N];
	template <class T, class = typename std::enable_if<std::is_integral<T>::value ||
		(std::is_floating_point<T>::value && sizeof(T) == N)>::type>
	operator T() const {
		if (std::is_integral<T>::value) { unsigned long long v = 0; memcpy(&v, b, N); return (T)v; }
		T t; memcpy((void *)&t, b, N); return t;
	}
	template <class T, class = typename std::enable_if<std::is_integral<T>::value ||
		(std::is_floating_point<T>::value && sizeof(T) == N)>::type>
	ApVar &operator=(T v) {
		if (std::is_integral<T>::value) { unsigned long long u = (unsigned long long)v; memcpy(b, &u, N); }
		else memcpy(b, &v, N);
		return *this;
	}
};
#include "autoport_data.h"
