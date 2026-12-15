// VU0 microprograms of the game (vcallms targets), in C++. Generated from the microcode that
// maLoadVu0MicroCode uploads; checked bit-for-bit against the tester's VU0 emulator (tools/difftest-rs/src/vu0.rs) (VU float rules: results truncate
// toward zero, clamp to +-max, tiny values flush to zero).
//
//   vcallms 0x478 (vcallms imm 0x8f):  vf21.x = sin(vf21.x)     -> vu0_micro_sin(vf21, vf22, vf23)
//   vcallms 0x530 (vcallms imm 0xa6):  vf21.x = cos(vf21.x)     -> vu0_micro_cos(vf21, vf22, vf23)
//
// Table method (32 steps of pi/16 + cubic): NOT the same values as sinf/cosf (differs ~1e-4), so a port
// of code that uses these microprograms must call these functions, not sinf/cosf.
// Bit-exact vs the emulator for |x| < 3e8 (beyond that the VU produces exponent-255 values that are
// ordinary numbers on the PS2 but Inf/NaN on a PC: meaningless angles anyway).
// Registers are float[4] (x,y,z,w); every register the program writes is updated (vf21.xyz, vf22.xyz,
// vf23 = {int bits, 1, 1, 1} -- lane x of vf23 holds an integer: read it with vu0_bits()).
#pragma once
// no <math.h>: dpl.h declares a global enum value named trunc (open_mode); compiler builtins instead
#include <stdint.h>
#include <string.h>

static inline float vu0_from_bits(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
static inline uint32_t vu0_bits(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }

// One VU float operation result: exact value -> VU float (truncate, clamp, flush).
static inline float vu0_t(double d) {
	const double MAXV = 3.4028234663852886e38;   // 0x7f7fffff
	if (d >= MAXV) return vu0_from_bits(0x7f7fffffu);
	if (d <= -MAXV) return vu0_from_bits(0xff7fffffu);
	float f = (float)d;
	if (__builtin_fabs((double)f) > __builtin_fabs(d)) f = __builtin_nextafterf(f, 0.0f);
	if (__builtin_fabsf(f) < 1.17549435e-38f) f = (d < 0 || __builtin_signbit(f)) ? -0.0f : 0.0f;
	return f;
}
// a + b as the reference computes it: the exact sum rounded to nearest in double, then vu0_t. The PC game runs with
// MXCSR rounding toward zero (pc/include/pc_fpmode.h), so the double sum is formed here without depending on the host
// rounding mode: two floats sum exactly in double unless their exponents are far apart; then only an opposite-sign
// operand within half a double ulp of the larger one matters (to nearest it vanishes, as the VU adder shifts it out;
// toward zero it would take the result one float ulp down: 1 - 1e-29 must stay 1, as in the table sine's last step).
static inline float vu0_add(float a, float b) {
	const double da = (double)a, db = (double)b;
	double s = da + db;
	const double fa = __builtin_fabs(da), fb = __builtin_fabs(db);
	const double hi = fa >= fb ? da : db, lo = fa >= fb ? db : da;
	if (lo != 0.0 && (hi < 0.0) != (lo < 0.0)) {
		int e;
		const double m = __builtin_frexp(__builtin_fabs(hi), &e);   // |hi| = m * 2^e, m in [0.5, 1)
		// half the double ulp of the values just below |hi| (a quarter of it below a power of two)
		const double half = __builtin_ldexp(1.0, e - (m == 0.5 ? 55 : 54));
		if (__builtin_fabs(lo) <= half) s = hi;
	}
	return vu0_t(s);
}
static inline float vu0_sub(float a, float b) { return vu0_add(a, -b); }
static inline float vu0_mul(float a, float b) { return vu0_t((double)a * (double)b); }

static const uint32_t kVu0SinTable[64][2] = {   // VU0 data memory qwords 0..63, lanes y and z
	{0x3e490fdb, 0x00000000}, {0x3e4532d6, 0x3e47c5c2}, {0x3e39c1ca, 0x3ec3ef15}, {0x3e272d48, 0x3f0e39d9},
	{0x3e0e2c18, 0x3f3504f3}, {0x3ddf6876, 0x3f54db31}, {0x3d99e2da, 0x3f6c835d}, {0x3d1ce6a6, 0x3f7b14be},
	{0xb2137329, 0x3f7fffff}, {0xbd1ce6a4, 0x3f7b14be}, {0xbd99e2d9, 0x3f6c835d}, {0xbddf6873, 0x3f54db31},
	{0xbe0e2c18, 0x3f3504f3}, {0xbe272d46, 0x3f0e39dc}, {0xbe39c1ca, 0x3ec3ef17}, {0xbe4532d6, 0x3e47c5c1},
	{0xbe490fda, 0xb3bbbd2e}, {0xbe4532d6, 0xbe47c5bd}, {0xbe39c1ca, 0xbec3ef15}, {0xbe272d46, 0xbf0e39db},
	{0xbe0e2c19, 0xbf3504f2}, {0xbddf687b, 0xbf54db2e}, {0xbd99e2dd, 0xbf6c835d}, {0xbd1ce6a7, 0xbf7b14be},
	{0x3120e721, 0xbf7fffff}, {0x3d1ce6a8, 0xbf7b14be}, {0x3d99e2d2, 0xbf6c8360}, {0x3ddf6870, 0xbf54db33},
	{0x3e0e2c17, 0xbf3504f5}, {0x3e272d47, 0xbf0e39da}, {0x3e39c1ca, 0xbec3ef14}, {0x3e4532d6, 0xbe47c5bb},
	{0x3aa55de8, 0x00000000}, {0x3aa23078, 0x3b76759e}, {0x3a98c76d, 0x3bf1b94a}, {0x3a897f5b, 0x3c2f76da},
	{0x3a69dd2e, 0x3c5f52db}, {0x3a37beea, 0x3c834ce8}, {0x39fd21ef, 0x3c91e4a9}, {0x39810bbf, 0x3c9ae120},
	{0xae728b99, 0x3c9de9e6}, {0xb9810bbd, 0x3c9ae120}, {0xb9fd21ee, 0x3c91e4a9}, {0xba37bee8, 0x3c834ce8},
	{0xba69dd2e, 0x3c5f52db}, {0xba897f59, 0x3c2f76dd}, {0xba98c76d, 0x3bf1b94d}, {0xbaa23078, 0x3b76759d},
	{0xbaa55de7, 0xb0e79d1b}, {0xbaa23078, 0xbb767598}, {0xba98c76d, 0xbbf1b94a}, {0xba897f59, 0xbc2f76dc},
	{0xba69dd30, 0xbc5f52da}, {0xba37beee, 0xbc834ce6}, {0xb9fd21f5, 0xbc91e4a9}, {0xb9810bc0, 0xbc9ae120},
	{0x2d845659, 0xbc9de9e6}, {0x39810bc1, 0xbc9ae120}, {0x39fd21e2, 0xbc91e4aa}, {0x3a37bee5, 0xbc834ce9},
	{0x3a69dd2c, 0xbc5f52de}, {0x3a897f5a, 0xbc2f76db}, {0x3a98c76d, 0xbbf1b949}, {0x3aa23078, 0xbb767595}
};

static inline void vu0_micro_sincos(float vf21[4], float vf22[4], float vf23[4], int phase) {
	const float I_half = vu0_from_bits(0x3f000000u), K1 = vu0_from_bits(0x40a2f983u),
	            K2 = vu0_from_bits(0x345c9c88u), BIG = vu0_from_bits(0x4b800000u);
	const float x = vf21[0];
	vf23[0] = vf23[1] = vf23[2] = vf23[3] = 1.0f;
	float acc = vu0_add(0.0f, I_half);
	acc = vu0_add(acc, vu0_mul(x, K1));
	acc = vu0_add(acc, vu0_mul(x, K2));
	acc = vu0_add(acc, vu0_mul(1.0f, BIG));          // round to an integer (floor of 0.5 + x*16/pi)
	vf22[0] = vu0_sub(acc, vu0_mul(1.0f, BIG));
	acc = vu0_sub(acc, vu0_mul(1.0f, BIG));
	acc = vu0_sub(acc, vu0_mul(x, K1));
	vf21[0] = vu0_sub(acc, vu0_mul(x, K2));          // -(fractional part), in pi/16 units
	double n = __builtin_trunc((double)vf22[0]);               // ftoi0, saturating
	int32_t ni = n >= 2147483647.0 ? 0x7fffffff : n <= -2147483648.0 ? (int32_t)0x80000000 : (int32_t)n;
	vf23[0] = vu0_from_bits((uint32_t)ni);
	vf22[0] = vu0_mul(vf21[0], vf21[0]);
	int i = (int)((((uint32_t)ni & 0xffffu) + (uint32_t)phase) & 31u);
	vf21[1] = vu0_from_bits(kVu0SinTable[i][0]);
	vf21[2] = vu0_from_bits(kVu0SinTable[i][1]);
	vf23[0] = vu0_mul(vf22[0], vf21[0]);
	vf22[1] = vu0_from_bits(kVu0SinTable[i + 32][0]);
	vf22[2] = vu0_from_bits(kVu0SinTable[i + 32][1]);
	acc = vu0_add(0.0f, vf21[2]);
	acc = vu0_sub(acc, vu0_mul(vf22[0], vf22[2]));
	acc = vu0_sub(acc, vu0_mul(vf21[0], vf21[1]));
	vf21[0] = vu0_add(acc, vu0_mul(vf23[0], vf22[1]));
}

static inline void vu0_micro_sin(float vf21[4], float vf22[4], float vf23[4]) { vu0_micro_sincos(vf21, vf22, vf23, 0); }
static inline void vu0_micro_cos(float vf21[4], float vf22[4], float vf23[4]) { vu0_micro_sincos(vf21, vf22, vf23, 8); }

// Just the result (when the caller reads only vf21.x afterwards and never vf22/vf23).
static inline float vu0_sin(float x) { float a[4] = {x, 0, 0, 0}, b[4] = {0}, c[4] = {0}; vu0_micro_sin(a, b, c); return a[0]; }
static inline float vu0_cos(float x) { float a[4] = {x, 0, 0, 0}, b[4] = {0}, c[4] = {0}; vu0_micro_cos(a, b, c); return a[0]; }

// vcallmsr with CMSAR0 = 4 (program at 0x20, branches to 0x68): two sine/cosine pairs at once.
//   in:  vf21.x = a, vf21.z = b     out: vf21 = {sin a, cos a, sin b, cos b}
// Range reduction to a quarter turn + odd polynomial of degree 9 (NOT the table method above, and not
// sinf/cosf). Every VU op is reproduced in order; also writes vf22..vf26 and ACC (unused by callers so
// far, so not exposed). Callers set CMSAR0 with `ctc2 4, $vi27` then `vcallmsr $vi27`.
// Shared tail of the CMSAR0 = 2 and CMSAR0 = 4 programs (micro addresses 0x88..0x130, E bit at 0x130):
// vf21.xyzw = cos(vf21.xyzw), each lane on its own.
static inline void vu0_micro_cos4_core(float v[4]) {
	const float INV_2PI_N = vu0_from_bits(0xbe22f983u),
	            BIG = vu0_from_bits(0x4b400000u), C3 = vu0_from_bits(0xc2255de0u),
	            C5 = vu0_from_bits(0x42a33457u), C7 = vu0_from_bits(0xc2992661u),
	            C9 = vu0_from_bits(0x421ed7b7u), TWO_PI = vu0_from_bits(0x40c90fdau);
	for (int k = 0; k < 4; k++) {
		float t = vu0_from_bits(vu0_bits(v[k]) & 0x7fffffffu);                      // vabs
		float acc = vu0_mul(t, INV_2PI_N);                                            // vmulai
		acc = vu0_sub(acc, vu0_mul(1.0f, BIG));                                       // vmsubai
		acc = vu0_add(acc, vu0_mul(1.0f, BIG));                                       // vmaddai
		acc = vu0_sub(acc, vu0_mul(t, INV_2PI_N));                                    // vmsubai
		t = vu0_sub(acc, vu0_mul(1.0f, vu0_from_bits(0x3f000000u)));                 // vmsubi 0.5
		t = vu0_from_bits(vu0_bits(t) & 0x7fffffffu);                                 // vabs
		t = vu0_sub(t, vu0_from_bits(0x3e800000u));                                   // vsubi 0.25
		float t2 = vu0_mul(t, t);
		float r7 = vu0_mul(t, C7);
		float r3 = vu0_mul(t, C3);
		float r5 = vu0_mul(t, C5);
		float t4 = vu0_mul(t2, t2);
		r7 = vu0_mul(r7, t2);
		acc = vu0_mul(r3, t2);                                                        // vmula
		float r9 = vu0_mul(t, C9);
		float t8 = vu0_mul(t4, t4);
		acc = vu0_add(acc, vu0_mul(r7, t4));                                          // vmadda
		acc = vu0_add(acc, vu0_mul(r5, t4));
		acc = vu0_add(acc, vu0_mul(t, TWO_PI));                                       // vmaddai
		v[k] = vu0_add(acc, vu0_mul(r9, t8));                                         // vmadd
	}
}

static inline void vu0_micro_sincos2(float vf21[4]) {
	const float PI_2 = vu0_from_bits(0x3fc90fdbu);
	float v[4];
	v[0] = vf21[0]; v[2] = vf21[2];
	v[1] = vu0_add(0.0f, v[0]);                 // vaddx.y  vf21, vf0, vf21x
	v[3] = vu0_mul(1.0f, v[2]);                 // vmulz.w  vf21, vf0, vf21z
	v[0] = vu0_sub(v[0], PI_2);                 // vsubi.xz vf21, vf21, I   (sin = cos(a - pi/2))
	v[2] = vu0_sub(v[2], PI_2);
	vu0_micro_cos4_core(v);                     // b 0x88
	for (int k = 0; k < 4; k++) vf21[k] = v[k];
}

// vcallmsr with CMSAR0 = 2 (program at 0x10: `b 0x78`; 0x78 loads I = pi/2, 0x80 `vsubi.xyzw vf21, vf21, I`,
// then falls into the shared tail at 0x88): four sines at once, same polynomial as vu0_micro_sincos2.
//   in:  vf21 = {a, b, c, d}     out: vf21 = {sin a, sin b, sin c, sin d}
// Microcode read from the ELF's .vutext (VIF0 DMA chain at 0x3da690 that maLoadVu0MicroCode sends: MPG at
// micro address 0). Also writes vf22..vf26 and ACC (not exposed). Callers: `ctc2 2, $vi27`, `vcallmsr $vi27`.
static inline void vu0_micro_sin4(float vf21[4]) {
	const float PI_2 = vu0_from_bits(0x3fc90fdbu);
	float v[4];
	for (int k = 0; k < 4; k++) v[k] = vu0_sub(vf21[k], PI_2);   // vsubi.xyzw vf21, vf21, I
	vu0_micro_cos4_core(v);
	for (int k = 0; k < 4; k++) vf21[k] = v[k];
}

// ---- exact VU float helpers on raw bits (exponent 255 = ordinary big number, exponent 0 = zero) --------
// Needed where a program builds a float from integer bits (vu0_micro_exp): the values may have exponent
// 255, which the float helpers above cannot represent.
static inline double vu0_val(uint32_t b) {
	uint32_t e = (b >> 23) & 0xffu;
	int neg = (int)(b >> 31);
	if (e == 0) return neg ? -0.0 : 0.0;
	uint64_t bits = ((uint64_t)(e + 1023 - 127) << 52) | ((uint64_t)(b & 0x7fffffu) << 29) | ((uint64_t)neg << 63);
	double d; memcpy(&d, &bits, 8); return d;
}
static inline uint32_t vu0_fbits(double x) {        // truncate toward zero, clamp to +-0x7fffffff, flush
	uint32_t s = (x < 0.0 || (x == 0.0 && __builtin_signbit(x))) ? 0x80000000u : 0u;
	double a = __builtin_fabs(x);
	if (a == 0.0) return s;
	if (__builtin_isinf(a) || __builtin_isnan(a)) return s | 0x7fffffffu;
	int e; double m = __builtin_frexp(a, &e);       // a = m * 2^e, m in [0.5, 1)
	int exp = e - 1 + 127;
	if (exp <= 0) return s;
	if (exp > 255) return s | 0x7fffffffu;
	uint64_t ab; memcpy(&ab, &a, 8);
	if (((ab >> 52) & 0x7ff) == 0) { double n = a * 18014398509481984.0; memcpy(&ab, &n, 8); }   // subnormal f64
	(void)m;
	return s | ((uint32_t)exp << 23) | (uint32_t)((ab >> 29) & 0x7fffffu);
}
static inline uint32_t vu0_bmul(uint32_t a, uint32_t b) { return vu0_fbits(vu0_val(a) * vu0_val(b)); }
static inline uint32_t vu0_badd(uint32_t a, uint32_t b) { return vu0_fbits(vu0_val(a) + vu0_val(b)); }
static inline uint32_t vu0_bsub(uint32_t a, uint32_t b) { return vu0_fbits(vu0_val(a) - vu0_val(b)); }
static inline int32_t vu0_ftoi0(uint32_t b) {      // ftoi0: truncate, saturate
	double v = __builtin_trunc(vu0_val(b));
	return v >= 2147483647.0 ? 0x7fffffff : v <= -2147483648.0 ? (int32_t)0x80000000 : (int32_t)v;
}
static inline uint32_t vu0_itof0(int32_t i) { return vu0_fbits((double)i); }

// VU0 data memory qwords 0..127, lane x: mathsTable[i].x = (float)pow(2, i/128) (maLoadVu0MicroCode).
static const uint32_t kVu0Exp2Table[128] = {
	0x3f800000, 0x3f80b1ed, 0x3f8164d2, 0x3f8218af, 0x3f82cd87, 0x3f838359, 0x3f843a29, 0x3f84f1f6,
	0x3f85aac3, 0x3f866491, 0x3f871f62, 0x3f87db35, 0x3f88980f, 0x3f8955ee, 0x3f8a14d5, 0x3f8ad4c6,
	0x3f8b95c2, 0x3f8c57ca, 0x3f8d1adf, 0x3f8ddf04, 0x3f8ea43a, 0x3f8f6a81, 0x3f9031dc, 0x3f90fa4d,
	0x3f91c3d3, 0x3f928e72, 0x3f935a2b, 0x3f9426ff, 0x3f94f4f0, 0x3f95c3ff, 0x3f96942d, 0x3f97657d,
	0x3f9837f0, 0x3f990b88, 0x3f99e046, 0x3f9ab62b, 0x3f9b8d3a, 0x3f9c6573, 0x3f9d3eda, 0x3f9e196e,
	0x3f9ef532, 0x3f9fd228, 0x3fa0b051, 0x3fa18faf, 0x3fa27043, 0x3fa3520f, 0x3fa43516, 0x3fa51958,
	0x3fa5fed7, 0x3fa6e595, 0x3fa7cd94, 0x3fa8b6d5, 0x3fa9a15b, 0x3faa8d26, 0x3fab7a3a, 0x3fac6897,
	0x3fad583f, 0x3fae4934, 0x3faf3b79, 0x3fb02f0e, 0x3fb123f6, 0x3fb21a32, 0x3fb311c4, 0x3fb40aaf,
	0x3fb504f3, 0x3fb60094, 0x3fb6fd92, 0x3fb7fbf0, 0x3fb8fbaf, 0x3fb9fcd2, 0x3fbaff5b, 0x3fbc034a,
	0x3fbd08a4, 0x3fbe0f68, 0x3fbf179a, 0x3fc0213b, 0x3fc12c4d, 0x3fc238d2, 0x3fc346cd, 0x3fc4563f,
	0x3fc5672a, 0x3fc67991, 0x3fc78d75, 0x3fc8a2d8, 0x3fc9b9be, 0x3fcad226, 0x3fcbec15, 0x3fcd078c,
	0x3fce248c, 0x3fcf4319, 0x3fd06334, 0x3fd184df, 0x3fd2a81e, 0x3fd3ccf1, 0x3fd4f35b, 0x3fd61b5e,
	0x3fd744fd, 0x3fd87039, 0x3fd99d16, 0x3fdacb94, 0x3fdbfbb8, 0x3fdd2d82, 0x3fde60f5, 0x3fdf9613,
	0x3fe0ccdf, 0x3fe2055b, 0x3fe33f89, 0x3fe47b6d, 0x3fe5b907, 0x3fe6f85b, 0x3fe8396a, 0x3fe97c38,
	0x3feac0c7, 0x3fec0719, 0x3fed4f30, 0x3fee9910, 0x3fefe4ba, 0x3ff13231, 0x3ff28177, 0x3ff3d290,
	0x3ff5257d, 0x3ff67a41, 0x3ff7d0df, 0x3ff9295a, 0x3ffa83b3, 0x3ffbdfed, 0x3ffd3e0c, 0x3ffe9e11,
};

// vcallmsr with CMSAR0 = 0x79 (program at 0x3c8): vf21.x = exp(vf21.x).
//   n = ftoi0(0.5 + x * 128/ln2); r = x - float(n) * ln2/128;
//   result = (1 + r + r*r/2) * bits((sext16(n & 0xff80) + 127*128) * 65536) * 2^((n & 127)/128)
// i.e. 2^(n>>7) is built in the exponent field from the low 16 bits of n only (vi registers are
// 16-bit): large |x| wraps around (exp(721.036) = 77134 on the PS2), the exponent field can reach 255
// or go negative. Every VU op in order, on raw bits; returns the bits of vf21.x. Also writes
// vf22..vf27.x, vi1/2/3/5, ACC.x, I (not exposed: callers read only vf21.x).
static inline uint32_t vu0_micro_exp_bits(uint32_t x) {
	const uint32_t HALF = 0x3f000000u, K = 0x4338aa3bu /* 128/ln2 */, L = 0x3bb17218u /* ln2/128 */,
	               BIAS = 0x467e0000u /* 16256 */, SH = 0x47800000u /* 65536 */, ONE = 0x3f800000u;
	uint32_t acc = vu0_badd(0u, HALF);                          // vaddi.x   ACC, vf0, I(0.5)
	uint32_t vf22 = vu0_badd(acc, vu0_bmul(x, K));              // vmaddi.x  vf22, vf21, I
	vf22 = (uint32_t)vu0_ftoi0(vf22);                           // vftoi0.x
	uint32_t vi1 = vf22 & 0xffffu;                              // vmtir vi1, vf22x (integer bits, same pair as itof)
	vf22 = vu0_itof0((int32_t)vf22);                            // vitof0.x
	acc = vu0_badd(0u, x);                                      // vadda.x   ACC, vf0, vf21
	uint32_t r = vu0_bsub(acc, vu0_bmul(vf22, L));              // vmsubi.x  vf21, vf22, I
	uint32_t vi5 = vi1 & 0xff80u;                               // viand vi5, vi1, vi2(-128)
	int32_t e = (int32_t)(int16_t)(uint16_t)vi5;                // vmfir.x vf23, vi5 (sign-extended)
	uint32_t vf23 = vu0_itof0(e);                               // vitof0.x
	uint32_t vi3 = vi1 & 127u;                                  // viand vi3, vi1, vi3(127)
	vf23 = vu0_badd(vf23, BIAS);                                // vaddi.x vf23, vf23, I(16256)
	uint32_t vf25 = vu0_bmul(r, r);                             // vmul.x
	uint32_t vf24 = kVu0Exp2Table[vi3];                         // vlq.x vf24, 0(vi3)
	uint32_t vf27 = vu0_bmul(vf23, SH);                         // vmuli.x vf27, vf23, I(65536)
	acc = vu0_badd(0u, ONE);                                    // vaddai.x  ACC, vf0, I(1)
	acc = vu0_badd(acc, vu0_bmul(r, ONE));                      // vmaddai.x ACC, vf21, I(1)
	vf25 = vu0_badd(acc, vu0_bmul(vf25, HALF));                 // vmaddi.x  vf25, vf25, I(0.5)
	uint32_t vf26 = (uint32_t)vu0_ftoi0(vf27);                  // vftoi0.x (float bits of 2^(n>>7))
	uint32_t res = vu0_bmul(vf25, vf26);                        // vmul.x vf21, vf25, vf26
	return vu0_bmul(res, vf24);                                 // vmul.x vf21, vf21, vf24
}
static inline float vu0_exp(float x) { return vu0_from_bits(vu0_micro_exp_bits(vu0_bits(x))); }
