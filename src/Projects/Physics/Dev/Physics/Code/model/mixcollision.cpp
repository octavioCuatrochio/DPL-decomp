// STATUS: PORTED
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/model/mixcollision.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/model/mixcollision.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "vu0_matrix.h"

static inline float *mcol(struct MAm4 *m, int i) {
	return AP_F4(m->m_Matrix.col[i]);
}

static inline void copy4(float *d, const float *s) {
	for (int i = 0; i < 4; i++) d[i] = s[i];
}

static inline void add4(float *d, const float *a, const float *b) {
	for (int i = 0; i < 4; i++) d[i] = vu0_add(a[i], b[i]);
}

static inline void sub4(float *d, const float *a, const float *b) {
	for (int i = 0; i < 4; i++) d[i] = vu0_sub(a[i], b[i]);
}

// 0 - v on x..z, w = 0 (vsub.xyzw vfN, vf0, v; vsub.w vfN, vf0, vf0)
static inline void neg3(float *d, const float *s) {
	for (int i = 0; i < 3; i++) d[i] = vu0_sub(0.0f, s[i]);
	d[3] = 0.0f;
}

// VU0 x + y + z of a * b (vmul, vaddy.x, vaddz.x)
static inline float dot3(const float *a, const float *b) {
	return vu0_add(vu0_add(vu0_mul(a[0], b[0]), vu0_mul(a[1], b[1])), vu0_mul(a[2], b[2]));
}

// 1 / sqrt(x . x) (vrsqrt Q, vf0w, |x|^2)
static inline float rsqrt3(const float *v) {
	return 1.0f / __builtin_sqrtf(dot3(v, v));
}

// a x b on x..z (vopmula.xyz ACC, a, b; vopmsub.xyz d, b, a); w is left to the caller
static inline void cross3(float *d, const float *a, const float *b) {
	float x = vu0_sub(vu0_mul(a[1], b[2]), vu0_mul(b[1], a[2]));
	float y = vu0_sub(vu0_mul(a[2], b[0]), vu0_mul(b[2], a[0]));
	float z = vu0_sub(vu0_mul(a[0], b[1]), vu0_mul(b[0], a[1]));
	d[0] = x;
	d[1] = y;
	d[2] = z;
}

// (0 + m.col[k] * s) on x..z, w = 0 (vmulx.xyzw, vadd.xyz vf0, vsub.w)
static inline void scaled_col(float *d, struct MAm4 *m, int k, float s) {
	const float *c = mcol(m, k);
	for (int i = 0; i < 3; i++) d[i] = vu0_add0(vu0_mul(c[i], s));
	d[3] = 0.0f;
}

// Note on w lanes: a few w lanes below come from the upper half of a GPR moved with qmtc2 (see cylinder.cpp);
// where no 128-bit write to that GPR precedes in the function, or the caller's VU registers would be read,
// they are taken as 0.

// 0x343908 GetBoxCylinderPenetration
unsigned int GetBoxCylinderPenetration(struct PHprimitive *p1, struct PHprimitive *p2, struct MAm4 *p3, struct MAm4 *p4, PHclosestPoints *p5) {
	const float *boxSize = p1->as.primitivebox.boxSize;
	BoxInfo box;
	CylinderInfo cyl;
	BoxPenetration pen;
	memset(&box, 0, sizeof box);
	memset(&cyl, 0, sizeof cyl);
	memset(&pen, 0, sizeof pen);
	// the box in world space: unit axes, centre, extents, axes * extents
	for (int i = 0; i < 3; i++) {
		const float *c = mcol(p3, i);
		for (int k = 0; k < 3; k++) box.m_axis[i][k] = vu0_add0(c[k]);
		box.m_axis[i][3] = 0.0f;
	}
	for (int k = 0; k < 3; k++) box.m_centre[k] = vu0_add0(mcol(p3, 3)[k]);
	box.m_centre[3] = 0.0f;
	copy4(box.m_extent, boxSize);
	for (int i = 0; i < 3; i++) {
		for (int k = 0; k < 3; k++) box.m_halfAxis[i][k] = vu0_mul(box.m_axis[i][k], boxSize[i]);
		box.m_halfAxis[i][3] = boxSize[3];   // w: upper lane of the GPR that still held the lq of the box size
	}
	// the cylinder in world space
	const float *k0 = mcol(p4, 0), *k1 = mcol(p4, 1), *k2 = mcol(p4, 2), *k3 = mcol(p4, 3);
	for (int k = 0; k < 3; k++) cyl.m_centre[k] = vu0_add0(k3[k]);
	cyl.m_centre[3] = 0.0f;
	for (int k = 0; k < 3; k++) cyl.m_axis[k] = vu0_add0(k1[k]);
	cyl.m_axis[3] = 0.0f;
	float height = p2->as.cylinder.height;
	for (int k = 0; k < 3; k++) cyl.m_halfAxis[k] = vu0_mul(cyl.m_axis[k], height);
	cyl.m_halfAxis[3] = boxSize[3];
	cyl.m_radius = p2->as.cylinder.radius;
	cyl.m_height = height;
	// the box matrix in cylinder space: inverse(p4) * p3
	float inv[4][4];
	vu0_rigid_inverse(inv, k0, k1, k2, k3);
	struct MAm4 rel;
	for (int j = 0; j < 4; j++) {
		float v[4];
		copy4(v, mcol(p3, j));
		vu0_m4_apply(mcol(&rel, j), inv[0], inv[1], inv[2], inv[3], v);
	}
	if (CompareBoxCylinder(&box, &cyl, &pen, &rel) == 0) {
		p5->field_0x34 = BITCAST(float, 0u);
		return 0;
	}
	p5->field_0x34 = BITCAST(float, 1u);
	p5->field_0x30 = pen.field_0x70;
	if (pen.field_0x7c == 0) {
		copy4(&p5->field_0x10, &pen.field_0x0);
		copy4(&p5->field_0x20, &pen.field_0x20);
		copy4(&p5->field_0x0, &pen.field_0x0);
		return 1;
	}
	// the results are in cylinder space: back to world space
	float v[4], r[4];
	copy4(v, &pen.field_0x20);
	v[3] = 1.0f;
	vu0_m4_apply(r, k0, k1, k2, k3, v);
	r[3] = 0.0f;
	for (int i = 0; i < 4; i++) (&p5->field_0x20)[i] = vu0_sub(r[i], cyl.m_centre[i]);
	float a[4];
	copy4(v, &pen.field_0x0);
	v[3] = 1.0f;
	vu0_m4_apply(a, k0, k1, k2, k3, v);
	a[3] = 0.0f;
	copy4(&p5->field_0x0, a);
	if (pen.field_0x78 != 0) {
		copy4(v, &pen.field_0x10);
		v[3] = 1.0f;
		vu0_m4_apply(r, k0, k1, k2, k3, v);
		r[3] = 0.0f;
		copy4(&p5->field_0x10, r);
	} else {
		copy4(&p5->field_0x10, a);
	}
	return 1;
}

// 0x343cb0 CompareBoxCylinder
int CompareBoxCylinder(BoxInfo *p1, CylinderInfo *p2, BoxPenetration *p3, struct MAm4 *p4) {
	p3->field_0x78 = 0;
	p3->field_0x70 = 1e6f;
	p3->field_0x74 = 0;
	p3->field_0x7c = 0;
	for (int i = 0; i < 3; i++)
		if (PointFaceCheck1(p1, p2, i, p3) == 0)
			return 0;
	if (PointFaceCheck2(p1, p2, p3, p4) == 0)
		return 0;
	if (PointFaceCheck3(p1, p2, p3, p4) == 0)
		return 0;
	for (int i = 0; i < 3; i++)
		if (EdgeEdgeCheck2(p1, p2, i, p3, p4) == 0)
			return 0;
	// (two empty one-iteration loops in the original)
	BoxPenetration edge;   // only 0x70 / 0x74 set up, as on the PS2 (the rest is stack garbage there)
	memset(&edge, 0, sizeof edge);
	edge.field_0x74 = 0;
	edge.field_0x70 = p3->field_0x74 != 0 ? p3->field_0x70 : 1e6f;
	int found = 0;
	for (int i = 0; i < 3; i++) {
		if (EdgeEdgeCheck(p1, p2, i, &edge, p4) == 0)
			return 0;
		if (edge.field_0x74 != 0)
			found = 1;
	}
	if (found == 0)
		return p3->field_0x74;
	if (GetClosestPointsBetweenEdges(p3, &edge) != 0) {
		p3->field_0x7c = 1;
		p3->field_0x20 = edge.field_0x20;
		p3->field_0x24 = edge.field_0x24;
		p3->field_0x28 = edge.field_0x28;
		p3->field_0x2c = edge.field_0x2c;
		p3->field_0x78 = 1;
	}
	return 1;
}

// 0x343ea0 PointFaceCheck1: box face p3 against the deepest point of the cylinder
int PointFaceCheck1(BoxInfo *p1, CylinderInfo *p2, int p3, BoxPenetration *p4) {
	const float eps = BITCAST(float, 0x3727c5acu);   // 1e-5
	float n[4], d[4], p[4];
	copy4(n, p1->m_axis[p3]);
	sub4(d, p2->m_centre, p1->m_centre);
	float dist = dot3(d, n);
	if (dist < 0.0f)
		neg3(n, n);
	else
		dist = -dist;
	const float *hb = p2->m_halfAxis;
	float e = dot3(hb, n);
	dist = dist + p1->m_extent[p3];
	if (e < 0.0f) {
		add4(p, p2->m_centre, hb);
		dist = dist - e;
	} else {
		dist = dist + e;
		sub4(p, p2->m_centre, hb);
	}
	const float *ab = p2->m_axis;
	float nc = -dot3(n, ab);
	if (eps < 1.0f - __builtin_fabsf(nc)) {
		float r[4], u[4], o[4];
		for (int i = 0; i < 3; i++) r[i] = vu0_add(vu0_mul(ab[i], nc), n[i]);
		r[3] = vu0_add(vu0_mul(n[3], ab[3]), n[3]);   // w: upper lane of the qmfc2'd n * axis
		float q = rsqrt3(r);
		for (int i = 0; i < 4; i++) u[i] = vu0_mul(r[i], q);
		for (int i = 0; i < 3; i++) o[i] = vu0_mul(u[i], p2->m_radius);
		o[3] = 0.0f;
		float f = dot3(o, n);
		if (f < 0.0f) {
			dist = dist - f;
			add4(p, p, o);
		} else {
			dist = dist + f;
			sub4(p, p, o);
		}
	}
	if (dist < 0.0f)
		return 0;
	if (!(dist < p4->field_0x70))
		return 1;
	p4->field_0x70 = dist;
	if (!(0.0f <= dist))
		return 1;
	float m[4];
	neg3(m, n);
	copy4(&p4->field_0x0, p);
	copy4(&p4->field_0x20, m);
	p4->field_0x74 = 1;
	return 1;
}

// 0x344068 PointFaceCheck2: the deepest box corner against the cylinder's curved side (cylinder space)
int PointFaceCheck2(BoxInfo *p1, CylinderInfo *p2, BoxPenetration *p3, struct MAm4 *p4) {
	const float eps = BITCAST(float, 0x3727c5acu);   // 1e-5
	const float *t = mcol(p4, 3);
	float P[4] = {vu0_add0(t[0]), vu0_add0(t[1]), vu0_add0(t[2]), 0.0f};
	float r[4] = {P[0], 0.0f, P[2], 0.0f};
	if (__builtin_fabsf(r[0]) < eps && __builtin_fabsf(r[2]) < eps)
		return 1;
	float n[4], h[4];
	float q = rsqrt3(r);
	for (int i = 0; i < 4; i++) n[i] = vu0_mul(r[i], q);
	float dist = p2->m_radius - dot3(n, r);
	for (int k = 0; k < 3; k++) {
		scaled_col(h, p4, k, p1->m_extent[k]);
		float e = dot3(n, h);
		if (e < 0.0f) {
			dist = dist - e;
			add4(P, P, h);
		} else {
			dist = dist + e;
			sub4(P, P, h);
		}
	}
	if (dist < 0.0f)
		return 0;
	float R = p2->m_radius;
	float rad2 = P[0] * P[0] + P[2] * P[2];
	if (rad2 < R * R && __builtin_fabsf(P[1]) < p2->m_height) {
		float len = __builtin_sqrtf(rad2);
		float depth = R - len;
		if (depth < p3->field_0x70) {
			p3->field_0x70 = depth;
			copy4(&p3->field_0x0, P);
			p3->field_0x74 = 1;
			if (eps < __builtin_fabsf(len)) {
				float v[4] = {P[0], 0.0f, P[2], 0.0f};
				p3->field_0x7c = 1;
				float q2 = rsqrt3(v);
				for (int i = 0; i < 4; i++) (&p3->field_0x20)[i] = vu0_mul(v[i], q2);
			} else {
				p3->field_0x20 = 0.0f;
				p3->field_0x24 = 1.0f;
				p3->field_0x28 = 0.0f;
				p3->field_0x2c = 0.0f;
			}
		}
	}
	// the corner's radial direction: is the box separated from the cylinder along it?
	float v[4] = {P[0], 0.0f, P[2], P[3]};
	float q3 = rsqrt3(v);
	float n2[4];
	for (int i = 0; i < 4; i++) n2[i] = vu0_mul(v[i], q3);
	float dist2 = R - dot3(n2, t);
	for (int k = 0; k < 3; k++) {
		scaled_col(h, p4, k, p1->m_extent[k]);
		float e = dot3(n2, h);
		if (e < 0.0f)
			dist2 = dist2 - e;
		else
			dist2 = dist2 + e;
	}
	if (dist2 < 0.0f)
		return 0;
	return 1;
}

// 0x3443a0 PointFaceCheck3: the deepest box corner against the cylinder's end faces (cylinder space)
int PointFaceCheck3(BoxInfo *p1, CylinderInfo *p2, BoxPenetration *p3, struct MAm4 *p4) {
	const float *t = mcol(p4, 3);
	float P[4] = {vu0_add0(t[0]), vu0_add0(t[1]), vu0_add0(t[2]), 0.0f};
	float s, dist;
	if (P[1] < 0.0f) {
		s = -1.0f;
		dist = P[1];
	} else {
		dist = -P[1];
		s = 1.0f;
	}
	dist = dist + p2->m_height;
	for (int k = 0; k < 3; k++) {
		float v[4], h[4];
		const float *c = mcol(p4, k);
		for (int i = 0; i < 3; i++) v[i] = vu0_add0(c[i]);
		v[3] = 0.0f;
		for (int i = 0; i < 3; i++) h[i] = vu0_mul(v[i], p1->m_extent[k]);
		h[3] = 0.0f;
		float e = h[1];
		if (e < 0.0f) {
			dist = dist - e;
			add4(P, P, h);
		} else {
			dist = dist + e;
			sub4(P, P, h);
		}
	}
	if (dist < 0.0f)
		return 0;
	if (!(dist < p3->field_0x70))
		return 1;
	copy4(&p3->field_0x0, P);
	p3->field_0x70 = dist;
	p3->field_0x7c = 1;
	p3->field_0x20 = 0.0f;
	p3->field_0x24 = s;
	p3->field_0x28 = 0.0f;
	p3->field_0x2c = 0.0f;
	p3->field_0x74 = 1;
	return 1;
}

// 0x3444f0 EdgeEdgeCheck: box edge p3 against the cylinder's curved side (cylinder space)
int EdgeEdgeCheck(BoxInfo *p1, CylinderInfo *p2, int p3, BoxPenetration *p4, struct MAm4 *p5) {
	const float eps = BITCAST(float, 0x3727c5acu);   // 1e-5
	const float *c = mcol(p5, p3);
	float E[4] = {vu0_add0(c[0]), vu0_add0(c[1]), vu0_add0(c[2]), 0.0f};
	if (__builtin_fabsf(E[(p3 + 1) % 3]) < eps && __builtin_fabsf(E[(p3 + 2) % 3]) < eps)
		return 1;
	const float Y[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	float A[4];
	cross3(A, Y, E);
	A[3] = 0.0f;
	if (dot3(A, A) < BITCAST(float, 0x2edbe6feu))   // 1e-10
		return 1;
	const float *t = mcol(p5, 3);
	float C[4] = {vu0_add0(t[0]), vu0_add0(t[1]), vu0_add0(t[2]), 0.0f};
	float n[4];
	float q = rsqrt3(A);
	for (int i = 0; i < 4; i++) n[i] = vu0_mul(A[i], q);
	float d = dot3(C, n);
	float ext = p1->m_extent[p3];
	float H[4];
	for (int i = 0; i < 3; i++) H[i] = vu0_mul(E[i], ext);
	H[3] = 0.0f;
	float dist;
	if (d < 0.0f) {
		neg3(n, n);
		dist = d;
	} else {
		dist = -d;
	}
	dist = dist + p2->m_radius;
	for (int k = 0; k < 3; k++) {
		if (k == p3)
			continue;
		float h[4];
		scaled_col(h, p5, k, p1->m_extent[k]);
		float e = dot3(n, h);
		if (e < 0.0f) {
			dist = dist - e;
			add4(C, C, h);
		} else {
			dist = dist + e;
			sub4(C, C, h);
		}
	}
	if (dist < 0.0f)
		return 0;
	if (!(dist < p4->field_0x70))
		return 1;
	p4->field_0x70 = dist;
	if (!(0.0f < dist))
		return 1;
	p4->field_0x74 = 1;
	float o[4], lo[4], hi[4];
	for (int i = 0; i < 3; i++) o[i] = vu0_add0(vu0_mul(n[i], p2->m_radius));
	o[3] = 0.0f;
	sub4(lo, C, H);
	add4(hi, C, H);
	copy4(&p4->field_0x30, o);
	copy4(&p4->field_0x40, o);
	p4->field_0x34 = p2->m_height;
	copy4(&p4->field_0x50, hi);
	copy4(&p4->field_0x60, lo);
	copy4(&p4->field_0x0, o);
	copy4(&p4->field_0x10, C);
	copy4(&p4->field_0x20, n);
	p4->field_0x7c = 1;
	p4->field_0x44 = -p2->m_height;
	return 1;
}

// 0x3447d0 EdgeEdgeCheck2: box edge p3 against the cylinder's end rims (cylinder space)
int EdgeEdgeCheck2(BoxInfo *p1, CylinderInfo *p2, int p3, BoxPenetration *p4, struct MAm4 *p5) {
	const float *c = mcol(p5, p3);
	float E[4] = {vu0_add0(c[0]), vu0_add0(c[1]), vu0_add0(c[2]), 0.0f};
	const float Y[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const float *t = mcol(p5, 3);
	float C[4] = {vu0_add0(t[0]), vu0_add0(t[1]), vu0_add0(t[2]), 0.0f};
	float A[4];
	cross3(A, Y, E);
	A[3] = 0.0f;
	if (dot3(A, A) < BITCAST(float, 0x2edbe6feu))   // 1e-10
		return 1;
	float B[4], n[4];
	cross3(B, A, E);
	B[3] = 0.0f;
	float q = rsqrt3(B);
	for (int i = 0; i < 4; i++) n[i] = vu0_mul(B[i], q);
	float d = dot3(n, C);
	float dist;
	if (d < 0.0f) {
		neg3(n, n);
		dist = d;
	} else {
		dist = -d;
	}
	float G[4], g[4], V[4], acc[4];
	cross3(G, Y, A);
	G[3] = 0.0f;
	float q2 = rsqrt3(G);
	for (int i = 0; i < 4; i++) g[i] = vu0_mul(G[i], q2);
	for (int i = 0; i < 3; i++) V[i] = vu0_mul(g[i], p2->m_radius);
	V[3] = 0.0f;
	float e = dot3(V, n);
	float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	if (e < 0.0f) {
		dist = dist - e;
		sub4(acc, zero, V);
	} else {
		dist = dist + e;
		add4(acc, zero, V);
	}
	float W[4];
	for (int i = 0; i < 3; i++) W[i] = vu0_mul(Y[i], p2->m_height);
	W[3] = 0.0f;
	float e2 = dot3(W, n);
	// the PS2 moves the point by the rim offset V again here, not by W
	if (e2 < 0.0f) {
		dist = dist - e2;
		sub4(acc, acc, V);
	} else {
		dist = dist + e2;
		add4(acc, acc, V);
	}
	for (int k = 0; k < 3; k++) {
		if (k == p3)
			continue;
		float h[4];
		scaled_col(h, p5, k, p1->m_extent[k]);
		float f = dot3(h, n);
		if (f < 0.0f)
			dist = dist - f;
		else
			dist = dist + f;
	}
	if (dist < 0.0f)
		return 0;
	if (!(dist < p4->field_0x70))
		return 1;
	p4->field_0x70 = dist;
	if (!(0.0f < dist))
		return 1;
	copy4(&p4->field_0x10, acc);
	copy4(&p4->field_0x20, n);
	copy4(&p4->field_0x0, acc);
	p4->field_0x7c = 1;
	p4->field_0x74 = 1;
	return 1;
}

// 0x344a88 ClipLineToBox
unsigned int ClipLineToBox(PHbox *p1, struct MAv3 *p2, struct MAv3 *p3, float *p4, float *p5, struct MAv3 *p6, float p7) {
	const float *half = &p1->field_0x0;
	const float *org = AP_F4(p2->m_Vector), *dir = AP_F4(p3->m_Vector);
	float normal[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // stack garbage on the PS2 if no axis clips
	float tmin = 0.0f, tmax = 0.0f;
	int started = 0;
	for (int i = 0; i < 3; i++) {
		float d = dir[i];
		float o = org[i];
		float h = half[i] + p7;
		if (__builtin_fabsf(d) < BITCAST(float, 0x3727c5acu)) {   // 1e-5
			if (h < __builtin_fabsf(o))
				return 0;
			continue;
		}
		float t0 = (h - o) / d;
		float t1 = (-h - o) / d;
		float lo = t0, hi = t1;
		if (t1 < t0) {
			lo = t1;
			hi = t0;
		}
		if (started == 0) {
			tmin = lo;
			normal[0] = normal[1] = normal[2] = normal[3] = 0.0f;
			normal[i] = d < 0.0f ? 1.0f : -1.0f;
			tmax = hi;
			started = 1;
		} else {
			if (tmax < lo)
				return 0;
			if (hi < tmin)
				return 0;
			if (tmin < lo) {
				normal[0] = normal[1] = normal[2] = normal[3] = 0.0f;
				normal[i] = d < 0.0f ? 1.0f : -1.0f;
				tmin = lo;
			}
			if (hi < tmax)
				tmax = hi;
		}
	}
	copy4(AP_F4(p6->m_Vector), normal);
	*p4 = tmin;
	*p5 = tmax;
	return 1;
}

// 0x344c00 ClipLineToCylinder (cylinder space: axis = y)
int ClipLineToCylinder(struct PHcylinder *p1, struct MAv3 *p2, struct MAv3 *p3, float *p4, float *p5, struct MAv3 *p6, float p7) {
	const float eps = BITCAST(float, 0x3727c5acu);   // 1e-5
	const float *org = AP_F4(p2->m_Vector), *dir = AP_F4(p3->m_Vector);
	// the normal is built in a GPR ($3); with no y-slab and a parallel line it is never set on the PS2
	// (whatever the caller left in $3): taken as 0 here
	float normal[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	float tmin = 0.0f, tmax = 0.0f;
	int started = 0;
	float dy = dir[1], oy = org[1];
	float hh = p1->height + p7;
	if (__builtin_fabsf(dy) < eps) {
		if (hh < __builtin_fabsf(oy))
			return 0;
	} else {
		float t0 = (hh - oy) / dy;
		float t1 = (-hh - oy) / dy;
		if (t1 < t0) {
			float x = t0;
			t0 = t1;
			t1 = x;
		}
		tmin = t0;
		tmax = t1;
		float s = dy < 0.0f ? 1.0f : -1.0f;
		normal[0] = 0.0f;
		normal[1] = s;
		normal[2] = 0.0f;
		normal[3] = 0.0f;
		started = 1;
	}
	float dx = dir[0], dz = dir[2], ox = org[0], oz = org[2];
	float r = p1->radius + p7;
	float a = dx * dx + dz * dz;
	float b = ox * dx + oz * dz;
	b = b + b;
	float c = (ox * ox + oz * oz) - r * r;
	if (__builtin_fabsf(a) < eps) {
		if (r * r < ox * ox + oz * oz)
			return 0;
		copy4(AP_F4(p6->m_Vector), normal);
		*p4 = tmin;
		*p5 = tmax;
		return 1;
	}
	float disc = b * b - a * (c * 4.0f);
	if (disc < 0.0f)
		return 0;
	float sq = __builtin_sqrtf(disc);
	float qq = b < 0.0f ? b - sq : b + sq;
	qq = qq * -0.5f;
	float r1 = qq / a;
	float r2 = c / qq;
	float lo = r1, hi = r2;
	if (r2 < r1) {
		hi = r1;
		lo = r2;
	}
	if (started == 0) {
		tmin = lo;
		tmax = hi;
		float inv = 1.0f / r;
		normal[0] = (dx * tmin + ox) * inv;
		normal[1] = 0.0f;
		normal[2] = (dz * tmin + oz) * inv;
		normal[3] = 0.0f;
	} else {
		if (tmax < lo)
			return 0;
		if (hi < tmin)
			return 0;
		if (tmin < lo) {
			tmin = lo;
			float inv = 1.0f / r;
			normal[0] = (dx * tmin + ox) * inv;
			normal[1] = 0.0f;
			normal[2] = (dz * tmin + oz) * inv;
			normal[3] = 0.0f;
		}
		if (hi < tmax)
			tmax = hi;
	}
	copy4(AP_F4(p6->m_Vector), normal);
	*p4 = tmin;
	*p5 = tmax;
	return 1;
}

// 0x344ef0 ClipLineToSphere
int ClipLineToSphere(struct PHsphere *p1, struct MAv3 *p2, struct MAv3 *p3, float *p4, float *p5, struct MAv3 *p6, float p7) {
	const float *O = AP_F4(p2->m_Vector), *D = AP_F4(p3->m_Vector);
	float t = dot3(O, D);
	float r = p1->radius + p7;
	float v[4], m[4];
	for (int i = 0; i < 3; i++) v[i] = vu0_mul(D[i], t);
	v[3] = vu0_mul(O[3], D[3]);   // upper lane of the qmfc2'd O * D
	sub4(m, O, v);                 // closest point to the centre
	float dist2 = dot3(m, m);
	float r2 = r * r;
	if (r2 < dist2)
		return 0;
	float dd = dot3(D, D);
	float ww = vu0_mul(D[3], D[3]);   // upper lane of the qmfc2'd D * D
	float inv = 1.0f / r;
	float s = __builtin_sqrtf((r2 - dist2) / dd);
	float h[4], a[4], b[4], nrm[4], e[4];
	for (int i = 0; i < 3; i++) h[i] = vu0_mul(D[i], s);
	h[3] = ww;
	sub4(a, m, h);
	for (int i = 0; i < 3; i++) nrm[i] = vu0_mul(a[i], inv);
	nrm[3] = ww;
	add4(b, m, h);
	sub4(e, a, O);
	*p4 = dot3(e, D);
	sub4(e, b, O);
	*p5 = dot3(e, D);
	copy4(AP_F4(p6->m_Vector), nrm);
	return 1;
}

// 0x344ff0 GetSpherePenetration
int GetSpherePenetration(struct PHprimitive *p1, struct PHprimitive *p2, struct MAm4 *p3, struct MAm4 *p4, PHclosestPoints *p5) {
	const float *c3 = mcol(p3, 3), *c4 = mcol(p4, 3);
	float d[4];
	sub4(d, c3, c4);
	float len = __builtin_sqrtf(dot3(d, d));
	float depth = (p1->as.sphere.radius + p2->as.sphere.radius) - len;
	p5->field_0x30 = depth;
	if (depth <= 0.0f) {
		p5->field_0x34 = BITCAST(float, 0u);
		return 0;
	}
	p5->field_0x34 = BITCAST(float, 1u);
	float inv = 1.0f / len;
	float n[4], o[4];
	for (int i = 0; i < 3; i++) n[i] = vu0_mul(d[i], inv);
	n[3] = 0.0f;
	copy4(&p5->field_0x20, n);
	for (int i = 0; i < 3; i++) o[i] = vu0_mul(n[i], p1->as.sphere.radius);
	o[3] = 0.0f;
	float q[4];
	sub4(q, c3, o);
	copy4(&p5->field_0x0, q);
	for (int i = 0; i < 3; i++) o[i] = vu0_mul(n[i], p2->as.sphere.radius);
	add4(q, c4, o);
	copy4(&p5->field_0x10, q);
	return 1;
}

// 0x3450a8 GetBoxSpherePenetration
// Returns the hit word it stores at 0x34 (0 / 1), or 0 when the centre is (almost) on the box surface.
int GetBoxSpherePenetration(struct PHprimitive *p1, struct PHprimitive *p2, struct MAm4 *p3, struct MAm4 *p4, PHclosestPoints *p5) {
	const float *box = p1->as.primitivebox.boxSize;
	const float radius = p2->as.sphere.radius;
	// the sphere centre in box space
	float inv[4][4];
	vu0_rigid_inverse(inv, mcol(p3, 0), mcol(p3, 1), mcol(p3, 2), mcol(p3, 3));
	float c[4], local[4];
	copy4(c, mcol(p4, 3));
	vu0_m4_apply(c, inv[0], inv[1], inv[2], inv[3], c);
	for (int k = 0; k < 3; k++) local[k] = vu0_add0(c[k]);
	local[3] = 0.0f;
	float sign[4] = {1.0f, 1.0f, 1.0f, 0.0f};   // w: never written on the PS2 (only lanes x..z are read)
	for (int k = 0; k < 3; k++)
		if (local[k] < 0.0f)
			sign[k] = -1.0f;
	float absl[4], d[4];
	for (int k = 0; k < 3; k++) absl[k] = vu0_mul(local[k], sign[k]);
	for (int k = 0; k < 3; k++) d[k] = vu0_sub(absl[k], box[k]);
	// which region of the box the centre is in: 0 = facing one face (axis), 1 = an edge (axis = the edge
	// direction), 2 = a corner
	int type = 0, axis = 0;
	if (d[1] <= 0.0f) {
		if (!(d[2] <= 0.0f)) {
			if (d[0] <= 0.0f) {
				axis = 2;
			} else {
				type = 1;
				axis = 1;
			}
		}
	} else if (d[2] <= 0.0f) {
		if (d[0] <= 0.0f) {
			axis = 1;
		} else {
			type = 1;
			axis = 2;
		}
	} else {
		type = d[0] <= 0.0f ? 1 : 2;
	}
	int a1 = (axis + 1) % 3;
	int a2 = (a1 + 1) % 3;
	p5->field_0x34 = BITCAST(float, 0u);
	float v[4];
	float len;
	if (type == 0) {
		float depth = (box[axis] + radius) - absl[axis];
		if (!(0.0f < depth))
			return BITCAST(int, p5->field_0x34);
		p5->field_0x30 = depth;
		p5->field_0x34 = BITCAST(float, 1u);
		const float *ax = mcol(p3, axis);
		float s = -sign[axis];
		float n[4];
		for (int k = 0; k < 3; k++) n[k] = vu0_mul(vu0_add0(ax[k]), s);
		n[3] = 0.0f;
		copy4(&p5->field_0x20, n);
		float q[4];
		for (int k = 0; k < 3; k++) q[k] = vu0_sub(vu0_add0(mcol(p4, 3)[k]), vu0_mul(n[k], radius));
		q[3] = 0.0f;
		copy4(&p5->field_0x10, q);
		copy4(&p5->field_0x0, q);
		return BITCAST(int, p5->field_0x34);
	}
	float tgt[4];
	if (type == 1) {
		tgt[a1] = sign[a1] * box[a1];
		tgt[a2] = sign[a2] * box[a2];
		tgt[axis] = local[axis];
	} else {
		for (int k = 0; k < 3; k++) tgt[k] = sign[k] * box[k];
	}
	for (int k = 0; k < 3; k++) v[k] = vu0_sub(tgt[k], local[k]);
	len = __builtin_sqrtf(vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(v[2], v[2])));
	if (len < BITCAST(float, 0x3727c5acu))   // 1e-5
		return 0;
	float depth = radius - len;
	if (!(0.0f < depth))
		return BITCAST(int, p5->field_0x34);
	p5->field_0x34 = BITCAST(float, 1u);
	float inv_len = 1.0f / len;
	p5->field_0x30 = depth;
	float n[4];
	for (int k = 0; k < 3; k++) n[k] = vu0_mul(v[k], inv_len);
	vu0_m3_apply(n, mcol(p3, 0), mcol(p3, 1), mcol(p3, 2), n);
	n[3] = 0.0f;
	copy4(&p5->field_0x20, n);
	float q[4];
	for (int k = 0; k < 3; k++) q[k] = vu0_add(vu0_add0(mcol(p4, 3)[k]), vu0_mul(n[k], radius));
	// w: 0 + the upper lane of a GPR (0 for a corner; for an edge the square of an uninitialised stack word)
	q[3] = 0.0f;
	copy4(&p5->field_0x10, q);
	copy4(&p5->field_0x0, q);
	return BITCAST(int, p5->field_0x34);
}

// the sphere side of a cylinder / sphere contact: points = sphere centre + n * radius (w = 0)
static void cs_points(PHclosestPoints *p5, struct MAm4 *p4, const float *n, float rs) {
	const float *c = mcol(p4, 3);
	float o[4];
	for (int i = 0; i < 3; i++) o[i] = vu0_add(vu0_add0(c[i]), vu0_mul(n[i], rs));
	o[3] = 0.0f;
	copy4(&p5->field_0x10, o);
	copy4(&p5->field_0x0, o);
}

// n = (0 + cylinder axis) * k on x..z, w = 0
static void cs_axis(float *n, struct MAm4 *p3, float k) {
	const float *c = mcol(p3, 1);
	for (int i = 0; i < 3; i++) n[i] = vu0_mul(vu0_add0(c[i]), k);
	n[3] = 0.0f;
}

// 0x3455f0 GetCylinderSpherePenetration
int GetCylinderSpherePenetration(struct PHprimitive *p1, struct PHprimitive *p2, struct MAm4 *p3, struct MAm4 *p4, PHclosestPoints *p5) {
	const float eps = BITCAST(float, 0x3727c5acu);   // 1e-5
	p5->field_0x34 = BITCAST(float, 0u);
	// the sphere centre in cylinder space
	float inv[4][4];
	vu0_rigid_inverse(inv, mcol(p3, 0), mcol(p3, 1), mcol(p3, 2), mcol(p3, 3));
	float P[4], c[4];
	copy4(c, mcol(p4, 3));
	vu0_m4_apply(P, inv[0], inv[1], inv[2], inv[3], c);
	float s = P[1] < 0.0f ? -1.0f : 1.0f;
	float ay = P[1] * s;
	float H = p1->as.cylinder.height;
	float rs = p2->as.sphere.radius;
	float rad2 = P[0] * P[0] + P[2] * P[2];
	float depthY = (H + rs) - ay;
	float n[4];
	float rlen = 0.0f;
	bool onAxis = rad2 <= eps;
	if (!onAxis) {
		rlen = __builtin_sqrtf(rad2);
		onAxis = rlen <= eps;
	}
	if (onAxis) {
		p5->field_0x34 = BITCAST(float, 1u);
		p5->field_0x30 = depthY;
		cs_axis(n, p3, -s);
		copy4(&p5->field_0x20, n);
		cs_points(p5, p4, n, rs);
		return 1;
	}
	float R = p1->as.cylinder.radius;
	if (ay <= H) {
		float depth = (R + rs) - rlen;
		if (!(0.0f < depth))
			return BITCAST(int, p5->field_0x34);
		if (depthY < depth) {
			p5->field_0x34 = BITCAST(float, 1u);
			p5->field_0x30 = depthY;
			cs_axis(n, p3, -s);
			copy4(&p5->field_0x20, n);
			cs_points(p5, p4, n, rs);
			return BITCAST(int, p5->field_0x34);
		}
		float k = 1.0f / -rlen;
		p5->field_0x34 = BITCAST(float, 1u);
		p5->field_0x30 = depth;
		float v[4] = {P[0], 0.0f, P[2], P[3]};
		for (int i = 0; i < 3; i++) n[i] = vu0_mul(v[i], k);
		n[3] = 0.0f;
	} else {
		if (rlen <= R) {
			if (!(0.0f < depthY))
				return BITCAST(int, p5->field_0x34);
			p5->field_0x34 = BITCAST(float, 1u);
			p5->field_0x30 = depthY;
			cs_axis(n, p3, -s);
			copy4(&p5->field_0x20, n);
			cs_points(p5, p4, n, rs);
			return BITCAST(int, p5->field_0x34);
		}
		float a = rlen - R;
		float b = ay - H;
		float d2 = a * a + b * b;
		if (!(d2 < rs * rs))
			return BITCAST(int, p5->field_0x34);
		float dist = __builtin_sqrtf(d2);
		if (dist <= eps) {
			p5->field_0x34 = BITCAST(float, 1u);
			p5->field_0x30 = rs;
			float k = 1.0f / -__builtin_sqrtf(rad2 + ay * ay);
			for (int i = 0; i < 3; i++) n[i] = vu0_mul(P[i], k);
			n[3] = 0.0f;
		} else {
			if (!(dist < rs))
				return BITCAST(int, p5->field_0x34);
			p5->field_0x34 = BITCAST(float, 1u);
			p5->field_0x30 = rs - dist;
			float k = 1.0f / -dist;
			// the nearest rim point (its w lane is stack garbage, never used)
			float rim[4] = {(R * P[0]) / rlen, s * H, (R * P[2]) / rlen, 0.0f};
			float v[4];
			sub4(v, P, rim);
			for (int i = 0; i < 3; i++) n[i] = vu0_mul(v[i], k);
			n[3] = 0.0f;
		}
	}
	// the normal back to world space (the cylinder's rotation)
	float w[4];
	vu0_m3_apply(w, mcol(p3, 0), mcol(p3, 1), mcol(p3, 2), n);
	w[3] = 0.0f;
	copy4(&p5->field_0x20, w);
	cs_points(p5, p4, w, rs);
	return BITCAST(int, p5->field_0x34);
}
