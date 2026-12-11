// Support for files filled by tools/autoport.py (deterministic Ghidra C -> port C++, no hand edits).
#pragma once
#include <stdint.h>
#include <new>

// Ghidra's basic type names (PS2 sizes: long = 64 bits, like the x86-64 host).
typedef uint8_t byte;
typedef int8_t sbyte;
typedef unsigned char uchar;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef uint16_t word;
typedef uint32_t dword;
typedef uint64_t qword;

// A function autoport could not translate: calling it stops the program (difftest reports FAIL).
[[noreturn]] static inline void autoport_fail(const char *) { __builtin_trap(); }
#define AUTOPORT_FAIL(why) autoport_fail(why)

// MAv4::m_Vector & co. are long128 in dpl.h; Ghidra indexes them as float[4].
#define AP_F4(v) ((float *)&(v))

// tools/tidy.py: whole-vector statements for lane-by-lane float code (d, a, b: long128 / float[4] lvalues)
#define AP_SET4(d, a, b, c, e) do { float *_d = AP_F4(d); _d[0] = (a); _d[1] = (b); _d[2] = (c); _d[3] = (e); } while (0)
#define AP_SET3(d, a, b, c) do { float *_d = AP_F4(d); _d[0] = (a); _d[1] = (b); _d[2] = (c); } while (0)
#define AP_LANES_(n, d, expr) do { float *_d = AP_F4(d); for (int _i = 0; _i < (n); _i++) _d[_i] = (expr); } while (0)
#define AP_COPY4(d, s) AP_LANES_(4, d, AP_F4(s)[_i])
#define AP_COPY3(d, s) AP_LANES_(3, d, AP_F4(s)[_i])
#define AP_NEG4(d, s) AP_LANES_(4, d, -AP_F4(s)[_i])
#define AP_NEG3(d, s) AP_LANES_(3, d, -AP_F4(s)[_i])
#define AP_ADD4(d, a, b) AP_LANES_(4, d, AP_F4(a)[_i] + AP_F4(b)[_i])
#define AP_ADD3(d, a, b) AP_LANES_(3, d, AP_F4(a)[_i] + AP_F4(b)[_i])
#define AP_SUB4(d, a, b) AP_LANES_(4, d, AP_F4(a)[_i] - AP_F4(b)[_i])
#define AP_SUB3(d, a, b) AP_LANES_(3, d, AP_F4(a)[_i] - AP_F4(b)[_i])
#define AP_MUL4(d, a, b) AP_LANES_(4, d, AP_F4(a)[_i] * AP_F4(b)[_i])
#define AP_MUL3(d, a, b) AP_LANES_(3, d, AP_F4(a)[_i] * AP_F4(b)[_i])
#define AP_SCALE4(d, a, k) AP_LANES_(4, d, AP_F4(a)[_i] * (k))
#define AP_SCALE3(d, a, k) AP_LANES_(3, d, AP_F4(a)[_i] * (k))
