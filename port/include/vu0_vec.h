// VU0 macro-mode instructions on 128-bit registers, one function per instruction, for straight transcriptions
// of the physics multibody code (multibody.cpp, multidynamics.cpp, multiimpulse.cpp).
// Every lane follows the VU float rules of vu0_math.h (truncate toward zero, clamp, flush denormals).
// A destination is changed only in the lanes of its mask (VX | VY | VZ | VW, the asm's '.xyzw' suffix);
// sources are taken by value, so a destination may alias a source as in the asm.
// MADD / MSUB round the product, then the sum (the same rule as vu0_matrix.h).
#pragma once
#include "vu0_math.h"

struct VF { float v[4]; };
enum { VX = 1, VY = 2, VZ = 4, VW = 8, VXY = 3, VXYZ = 7, VXYZW = 15 };

static inline VF vf_ld(const float *p) { VF r; memcpy(r.v, p, 16); return r; }
static inline void vf_st(float *p, const VF &a) { memcpy(p, a.v, 16); }
static inline VF vf_zero() { VF r = {{0.0f, 0.0f, 0.0f, 0.0f}}; return r; }
static inline VF vf_make(float x, float y, float z, float w) { VF r = {{x, y, z, w}}; return r; }
static inline VF vf0() { return vf_make(0.0f, 0.0f, 0.0f, 1.0f); }   // $vf0

#define VU0_LANES(m) for (int i = 0; i < 4; i++) if (((m) >> i) & 1)

// arithmetic: d = a op b / d = a op b.bc / d = a op s (Q, I or a broadcast scalar)
static inline void vadd(VF &d, VF a, VF b, int m) { VU0_LANES(m) d.v[i] = vu0_add(a.v[i], b.v[i]); }
static inline void vsub(VF &d, VF a, VF b, int m) { VU0_LANES(m) d.v[i] = vu0_sub(a.v[i], b.v[i]); }
static inline void vmul(VF &d, VF a, VF b, int m) { VU0_LANES(m) d.v[i] = vu0_mul(a.v[i], b.v[i]); }
static inline void vadds(VF &d, VF a, float s, int m) { VU0_LANES(m) d.v[i] = vu0_add(a.v[i], s); }
static inline void vsubs(VF &d, VF a, float s, int m) { VU0_LANES(m) d.v[i] = vu0_sub(a.v[i], s); }
static inline void vmuls(VF &d, VF a, float s, int m) { VU0_LANES(m) d.v[i] = vu0_mul(a.v[i], s); }
static inline void vaddbc(VF &d, VF a, VF b, int bc, int m) { vadds(d, a, b.v[bc], m); }
static inline void vsubbc(VF &d, VF a, VF b, int bc, int m) { vsubs(d, a, b.v[bc], m); }
static inline void vmulbc(VF &d, VF a, VF b, int bc, int m) { vmuls(d, a, b.v[bc], m); }
static inline void vmove(VF &d, VF a, int m) { VU0_LANES(m) d.v[i] = a.v[i]; }
static inline void vmr32(VF &d, VF a, int m) { VF r = {{a.v[1], a.v[2], a.v[3], a.v[0]}}; vmove(d, r, m); }
static inline void vabs(VF &d, VF a, int m) { VU0_LANES(m) d.v[i] = __builtin_fabsf(a.v[i]); }
static inline void vmax(VF &d, VF a, VF b, int m) { VU0_LANES(m) d.v[i] = a.v[i] > b.v[i] ? a.v[i] : b.v[i]; }
static inline void vmini(VF &d, VF a, VF b, int m) { VU0_LANES(m) d.v[i] = a.v[i] < b.v[i] ? a.v[i] : b.v[i]; }
static inline void vmaxs(VF &d, VF a, float s, int m) { VU0_LANES(m) d.v[i] = a.v[i] > s ? a.v[i] : s; }
static inline void vminis(VF &d, VF a, float s, int m) { VU0_LANES(m) d.v[i] = a.v[i] < s ? a.v[i] : s; }

// accumulator: ACC = a * b, ACC += a * b, ACC -= a * b, ACC = a +- b
static inline void vmula(VF &acc, VF a, VF b, int m) { vmul(acc, a, b, m); }
static inline void vmulas(VF &acc, VF a, float s, int m) { vmuls(acc, a, s, m); }
static inline void vmulabc(VF &acc, VF a, VF b, int bc, int m) { vmuls(acc, a, b.v[bc], m); }
static inline void vmaddas(VF &acc, VF a, float s, int m) { VU0_LANES(m) acc.v[i] = vu0_add(acc.v[i], vu0_mul(a.v[i], s)); }
static inline void vmadda(VF &acc, VF a, VF b, int m) { VU0_LANES(m) acc.v[i] = vu0_add(acc.v[i], vu0_mul(a.v[i], b.v[i])); }
static inline void vmaddabc(VF &acc, VF a, VF b, int bc, int m) { vmaddas(acc, a, b.v[bc], m); }
static inline void vmsubas(VF &acc, VF a, float s, int m) { VU0_LANES(m) acc.v[i] = vu0_sub(acc.v[i], vu0_mul(a.v[i], s)); }
static inline void vmsuba(VF &acc, VF a, VF b, int m) { VU0_LANES(m) acc.v[i] = vu0_sub(acc.v[i], vu0_mul(a.v[i], b.v[i])); }
static inline void vmsubabc(VF &acc, VF a, VF b, int bc, int m) { vmsubas(acc, a, b.v[bc], m); }
static inline void vadda(VF &acc, VF a, VF b, int m) { vadd(acc, a, b, m); }
static inline void vsuba(VF &acc, VF a, VF b, int m) { vsub(acc, a, b, m); }
static inline void vaddas(VF &acc, VF a, float s, int m) { vadds(acc, a, s, m); }
// d = ACC + a * b, d = ACC - a * b
static inline void vmadds(VF &d, VF acc, VF a, float s, int m) { VU0_LANES(m) d.v[i] = vu0_add(acc.v[i], vu0_mul(a.v[i], s)); }
static inline void vmadd(VF &d, VF acc, VF a, VF b, int m) { VU0_LANES(m) d.v[i] = vu0_add(acc.v[i], vu0_mul(a.v[i], b.v[i])); }
static inline void vmaddbc(VF &d, VF acc, VF a, VF b, int bc, int m) { vmadds(d, acc, a, b.v[bc], m); }
static inline void vmsubs(VF &d, VF acc, VF a, float s, int m) { VU0_LANES(m) d.v[i] = vu0_sub(acc.v[i], vu0_mul(a.v[i], s)); }
static inline void vmsub(VF &d, VF acc, VF a, VF b, int m) { VU0_LANES(m) d.v[i] = vu0_sub(acc.v[i], vu0_mul(a.v[i], b.v[i])); }
static inline void vmsubbc(VF &d, VF acc, VF a, VF b, int bc, int m) { vmsubs(d, acc, a, b.v[bc], m); }
// vopmula.xyz ACC, a, b: ACC = (a.y b.z, a.z b.x, a.x b.y); vopmsub.xyz d, a, b: d = ACC - (a.y b.z, ...)
// (vopmula ACC, A, B then vopmsub D, B, A: D = A x B)
static inline void vopmula(VF &acc, VF a, VF b) {
	acc.v[0] = vu0_mul(a.v[1], b.v[2]); acc.v[1] = vu0_mul(a.v[2], b.v[0]); acc.v[2] = vu0_mul(a.v[0], b.v[1]);
}
static inline void vopmsub(VF &d, VF acc, VF a, VF b) {
	d.v[0] = vu0_sub(acc.v[0], vu0_mul(a.v[1], b.v[2]));
	d.v[1] = vu0_sub(acc.v[1], vu0_mul(a.v[2], b.v[0]));
	d.v[2] = vu0_sub(acc.v[2], vu0_mul(a.v[0], b.v[1]));
}
// a x b (xyz) the way the asm builds it (vopmula ACC, a, b; vopmsub d, b, a)
static inline void vcross(VF &d, VF a, VF b) { VF acc = a; vopmula(acc, a, b); vopmsub(d, acc, b, a); }

// Q register: vdiv Q, a, b / vsqrt Q, b / vrsqrt Q, a, b (division by 0: +-max)
static inline float vu0_div(float a, float b) {
	if (b == 0.0f) {
		bool neg = (__builtin_signbit(a) != 0) != (__builtin_signbit(b) != 0);
		return vu0_from_bits(neg ? 0xff7fffffu : 0x7f7fffffu);
	}
	return vu0_t((double)a / (double)b);
}
static inline float vu0_sqrt(float b) { return vu0_t(__builtin_sqrt(__builtin_fabs((double)b))); }
static inline float vu0_rsqrt(float a, float b) { return vu0_div(a, vu0_sqrt(b)); }

// helpers shared by the multibody files (objects/multibody.cpp, dynamics/multidynamics.cpp, impulse/multiimpulse.cpp)
// out_i = c0 * v_i.x + c1 * v_i.y + c2 * v_i.z + c3 * v_i.w (vmulax / vmadday / vmaddaz / vmaddw .xyzw)
static inline VF m4_mul(VF c0, VF c1, VF c2, VF c3, VF v) {
	VF acc = v, r = v;
	vmulabc(acc, c0, v, 0, VXYZW);
	vmaddabc(acc, c1, v, 1, VXYZW);
	vmaddabc(acc, c2, v, 2, VXYZW);
	vmaddbc(r, acc, c3, v, 3, VXYZW);
	return r;
}

// v * (1 / |v.xyz|), all four lanes (vmul, vaddy.x, vaddz.x, vrsqrt Q = 1 / sqrt, vmulq.xyzw); *sq gets the
// squares register (x = the sum)
static inline VF vnorm(VF v, VF *sq = nullptr) {
	VF t;
	vmul(t, v, v, VXYZW);
	vaddbc(t, t, t, 1, VX);
	vaddbc(t, t, t, 2, VX);
	if (sq != nullptr)
		*sq = t;
	vmuls(v, v, vu0_rsqrt(1.0f, t.v[0]), VXYZW);
	return v;
}
// b - a * (a . b): t = a * b, t.x = the sum, t.xyz = a.xyz * t.x (t.w stays a.w * b.w), b - t (xyzw)
static inline VF vproj_out(VF b, VF a) {
	VF t, r;
	vmul(t, a, b, VXYZW);
	vaddbc(t, t, t, 1, VX);
	vaddbc(t, t, t, 2, VX);
	vmulbc(t, a, t, 0, VXYZ);
	vsub(r, b, t, VXYZW);
	return r;
}
// a . b on the VU (vmul, vaddy.x, vaddz.x): the x lane
static inline float vdot3(VF a, VF b) {
	VF t;
	vmul(t, a, b, VXYZW);
	vaddbc(t, t, t, 1, VX);
	vaddbc(t, t, t, 2, VX);
	return t.v[0];
}

// the quaternion of a 3x3 rotation (rows m[0..2]), FPU code inlined in obLinkGround 0x347290 / obLinkJoin
static inline void mat_to_quat(float q[4], const float m[3][4]) {
	float t = m[0][0] + m[1][1];
	t = t + m[2][2];
	if (0.0f <= t) {
		float s = __builtin_sqrtf(t + 1.0f);
		q[3] = s * 0.5f;
		s = 0.5f / s;
		q[0] = (m[1][2] - m[2][1]) * s;
		q[1] = (m[2][0] - m[0][2]) * s;
		q[2] = (m[0][1] - m[1][0]) * s;
		return;
	}
	int i = (m[0][0] < m[1][1]) ? 1 : 0;
	if (m[i][i] < m[2][2])
		i = 2;
	int j = (1 < i) ? 0 : i + 1;
	int k = (1 < j) ? 0 : j + 1;
	float s = __builtin_sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
	q[i] = s * 0.5f;
	s = 0.5f / s;
	q[j] = (m[j][i] + m[i][j]) * s;
	q[k] = (m[k][i] + m[i][k]) * s;
	q[3] = (m[j][k] - m[k][j]) * s;
}

// The 3x3 rotation of quaternion q, row by row (the VU0 sequence inlined in obLinkUpdateX 0x349230 and
// obLeafLinkBreak 0x348558: starts from the identity rows, all lane operations in the asm's order per lane)
static inline void quat_rows(VF q, VF &r0, VF &r1, VF &r2) {
	const VF V0 = vf0();
	VF sq, qw;
	vmr32(r2, V0, VXYZW);
	vmr32(r1, r2, VXYZW);
	vmr32(r0, r1, VXYZW);
	vmul(sq, q, q, VXYZW);
	vsubbc(r0, V0, sq, 1, VX);
	qw = q;
	vmulbc(qw, q, q, 3, VXYZ);
	vsubbc(r1, V0, sq, 0, VY);
	vsubbc(r2, V0, sq, 0, VZ);
	vsubbc(r0, r0, sq, 2, VX);
	vsubbc(r1, r1, sq, 2, VY);
	vsubbc(r2, r2, sq, 1, VZ);
	vmulbc(r0, q, q, 0, VY | VZ);
	vmulbc(r1, q, q, 1, VX | VZ);
	vmulbc(r2, q, q, 2, VX | VY);
	vaddbc(r0, r0, qw, 2, VY);
	vsubbc(r1, r1, qw, 2, VX);
	vsubbc(r2, r2, qw, 0, VY);
	vsubbc(r0, r0, qw, 1, VZ);
	vaddbc(r1, r1, qw, 0, VZ);
	vaddbc(r2, r2, qw, 1, VX);
	vadd(r0, r0, r0, VXYZW);
	vadd(r1, r1, r1, VXYZW);
	vadd(r2, r2, r2, VXYZW);
	vaddbc(r0, r0, V0, 3, VX);
	vaddbc(r1, r1, V0, 3, VY);
	vaddbc(r2, r2, V0, 3, VZ);
}

// a * b (quaternions, xyz vector, w scalar) the way the multibody code builds it on the VU0:
// t = a * b, t.x = (x + y) + z, r.xyz = (b.xyz * a.w + a.xyz * b.w) + a x b, r.w = a.w * b.w - t.x
static inline VF quat_mul(VF a, VF b) {
	VF t, u = a, c = a, r = b;
	vmul(t, a, b, VXYZW);
	vaddbc(t, t, t, 1, VX);
	vaddbc(t, t, t, 2, VX);
	vmuls(u, a, b.v[3], VXYZ);
	vmuls(r, b, a.v[3], VXYZ);
	vadd(r, r, u, VXYZ);
	vcross(c, a, b);
	vadd(r, r, c, VXYZ);
	r.v[3] = vu0_sub(vu0_mul(a.v[3], b.v[3]), t.v[0]);
	return r;
}

#undef VU0_LANES
