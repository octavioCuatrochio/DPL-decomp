// VU0 macro-mode vector / matrix helpers shared by the physics ports (model/, mixcollision).
// Each lane follows the VU float rules of vu0_math.h (vu0_add / vu0_sub / vu0_mul: truncate, flush).
#pragma once
#include "vu0_math.h"

// vadd 0 + x (vadd.xyz vfN, vf0, vfM: -0 becomes +0, denormals flush)
static inline float vu0_add0(float x) { return vu0_add(0.0f, x); }

// vmulax / vmadday / vmaddaz / vmaddw: out = c0 * v.x + c1 * v.y + c2 * v.z + c3 * v.w, lanes [0, n)
static inline void vu0_m4_apply(float out[4], const float *c0, const float *c1, const float *c2, const float *c3,
                                const float v[4], int n = 4) {
	float r[4];
	for (int i = 0; i < n; i++) {
		float acc = vu0_mul(c0[i], v[0]);
		acc = vu0_add(acc, vu0_mul(c1[i], v[1]));
		acc = vu0_add(acc, vu0_mul(c2[i], v[2]));
		r[i] = vu0_add(acc, vu0_mul(c3[i], v[3]));
	}
	for (int i = 0; i < n; i++) out[i] = r[i];
}

// vmulax / vmadday / vmaddz (three columns, no translation), lanes [0, n)
static inline void vu0_m3_apply(float out[4], const float *c0, const float *c1, const float *c2, const float v[4],
                                int n = 3) {
	float r[4];
	for (int i = 0; i < n; i++) {
		float acc = vu0_mul(c0[i], v[0]);
		acc = vu0_add(acc, vu0_mul(c1[i], v[1]));
		r[i] = vu0_add(acc, vu0_mul(c2[i], v[2]));
	}
	for (int i = 0; i < n; i++) out[i] = r[i];
}

// The rigid inverse the physics code builds inline (lane shuffles with vadd/vmove, then -R^T t):
//   r[0..2] = columns of R^T (w lanes: the source columns' w), r[3] = (-R^T t, 1)
// m = the 4 columns of the source matrix.
static inline void vu0_rigid_inverse(float r[4][4], const float *c0, const float *c1, const float *c2, const float *c3) {
	r[0][0] = c0[0];           r[0][1] = vu0_add0(c1[0]); r[0][2] = vu0_add0(c2[0]); r[0][3] = c0[3];
	r[1][0] = vu0_add0(c0[1]); r[1][1] = c1[1];           r[1][2] = vu0_add0(c2[1]); r[1][3] = c1[3];
	r[2][0] = vu0_add0(c0[2]); r[2][1] = vu0_add0(c1[2]); r[2][2] = c2[2];           r[2][3] = c2[3];
	float t[4] = {vu0_add0(c3[0]), vu0_add0(c3[1]), vu0_add0(c3[2]), 0.0f};
	float rt[4];
	vu0_m3_apply(rt, r[0], r[1], r[2], t);
	for (int i = 0; i < 3; i++) r[3][i] = vu0_mul(vu0_mul(rt[i], 1.0f), -1.0f);
	r[3][3] = 1.0f;
}
