// STATUS: PORTED (CompareCylinders: 1 trial off by 3e-5 relative from PS2 round-toward-zero FPU in an ill-conditioned GetClosestPointsBetweenEdges)
// note (retest 2026-12-11, ticked per policy): CompareCylinders 1/200 trials 3e-5 rel in an ill-conditioned edge solve (same code PASSes in box.cpp)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/model/cylinder.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/model/cylinder.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "vu0_math.h"

// Some w lanes below come from a GPR moved into a VU register with qmtc2 after mfc1 had replaced only its
// low 64 bits: the upper half keeps what the last 128-bit write (qmfc2) left there, and is taken as 0 where
// no such write precedes in the function (registers the caller never filled with 128-bit data).

// VU0 x + y + z of a * b (vmul, vaddy.x, vaddz.x)
static inline float dot3(const float *a, const float *b) {
	return vu0_add(vu0_add(vu0_mul(a[0], b[0]), vu0_mul(a[1], b[1])), vu0_mul(a[2], b[2]));
}

static inline void copy4(float *d, const float *s) {
	for (int i = 0; i < 4; i++) d[i] = s[i];
}

// 0 - v (all lanes), then w = 0
static inline void neg3(float *d, const float *s) {
	for (int i = 0; i < 3; i++) d[i] = vu0_sub(0.0f, s[i]);
	d[3] = 0.0f;
}

static inline void add4(float *d, const float *a, const float *b) {
	for (int i = 0; i < 4; i++) d[i] = vu0_add(a[i], b[i]);
}

static inline void sub4(float *d, const float *a, const float *b) {
	for (int i = 0; i < 4; i++) d[i] = vu0_sub(a[i], b[i]);
}

// v * (1 / sqrt(|v|^2)) on all lanes (vrsqrt Q, vf0w, |v|^2; vmulq)
static inline void normalise4(float *d, const float *v) {
	float q = 1.0f / __builtin_sqrtf(dot3(v, v));
	for (int i = 0; i < 4; i++) d[i] = vu0_mul(v[i], q);
}

// the CylinderInfo of a cylinder primitive under a transform: axis = row 1, centre = row 3 (w = 0)
static void cylinder_info(CylinderInfo *c, const PHprimitive *prim, struct MAm4 *m) {
	const float *row1 = (const float *)&m->m_Matrix.col[1];
	const float *row3 = (const float *)&m->m_Matrix.col[3];
	for (int i = 0; i < 3; i++) c->m_axis[i] = vu0_add(0.0f, row1[i]);
	c->m_axis[3] = 0.0f;
	for (int i = 0; i < 3; i++) c->m_centre[i] = vu0_add(0.0f, row3[i]);
	c->m_centre[3] = 0.0f;
	for (int i = 0; i < 3; i++) c->m_halfAxis[i] = vu0_mul(c->m_axis[i], prim->as.cylinder.height);
	c->m_halfAxis[3] = 0.0f;
	c->m_radius = prim->as.cylinder.radius;
	c->m_height = prim->as.cylinder.height;
	c->m_pad[0] = 0.0f;
	c->m_pad[1] = 0.0f;
}

// 0x342e80 GetCylinderPenetration
unsigned int GetCylinderPenetration(struct PHprimitive *p1, struct PHprimitive *p2, struct MAm4 *p3, struct MAm4 *p4, PHclosestPoints *p5) {
	CylinderInfo a, b;
	cylinder_info(&a, p1, p3);
	cylinder_info(&b, p2, p4);
	BoxPenetration pen;
	memset(&pen, 0, sizeof pen);
	if (CompareCylinders(&a, &b, &pen) == 0) {
		p5->field_0x34 = BITCAST(float, 0u);       // the contact count word
		return 0;
	}
	copy4(&p5->field_0x20, &pen.field_0x20);
	p5->field_0x34 = BITCAST(float, 1u);
	if (pen.field_0x78 != 0) {
		copy4(&p5->field_0x0, &pen.field_0x0);
		copy4(&p5->field_0x10, &pen.field_0x10);
	} else {
		copy4(&p5->field_0x10, &pen.field_0x0);
		copy4(&p5->field_0x0, &pen.field_0x0);
	}
	p5->field_0x30 = pen.field_0x70;
	return 1;
}

// 0x343000 CompareCylinders
bool CompareCylinders(CylinderInfo *p1, CylinderInfo *p2, BoxPenetration *p3) {
	p3->field_0x78 = 0;
	p3->field_0x70 = 1e6f;
	p3->field_0x74 = 0;
	p3->field_0x7c = 0;
	BoxPenetration face = *p3;          // the best point / face contact; p3 collects the edge contact
	if (EdgeEdgeCheck(p1, p2, p3) == 0)
		return false;
	if (PointFaceCheck1(p1, p2, &face, 1) == 0)
		return false;
	if (PointFaceCheck1(p2, p1, &face, 0) == 0)
		return false;
	if (PointFaceCheck2(p1, p2, &face, 1) == 0)
		return false;
	if (PointFaceCheck2(p2, p1, &face, 0) == 0)
		return false;
	if (face.field_0x70 < p3->field_0x70)
		*p3 = face;
	if (p3->field_0x78 == 0)
		return p3->field_0x74 != 0;
	neg3(&p3->field_0x20, &p3->field_0x20);
	if (GetClosestPointsBetweenEdges(p3, p3) != 0)
		return true;
	if (face.field_0x74 == 0)
		return false;
	*p3 = face;
	return true;
}

// 0x3431a8 EdgeEdgeCheck
int EdgeEdgeCheck(CylinderInfo *p1, CylinderInfo *p2, BoxPenetration *p3) {
	const float *ha = p1->m_halfAxis, *hb = p2->m_halfAxis;
	// n = ha x hb (vopmula / vopmsub: w keeps ha.w)
	float n[4] = {vu0_sub(vu0_mul(ha[1], hb[2]), vu0_mul(hb[1], ha[2])),
	              vu0_sub(vu0_mul(ha[2], hb[0]), vu0_mul(hb[2], ha[0])),
	              vu0_sub(vu0_mul(ha[0], hb[1]), vu0_mul(hb[0], ha[1])), ha[3]};
	if (dot3(n, n) < BITCAST(float, 0x2edbe6feu)) {
		// parallel axes: the centres' offsets from their axes, against the radii
		float da = dot3(p1->m_axis, p1->m_centre);
		float db = dot3(p2->m_axis, p2->m_centre);
		float pa[4], pb[4], d[4];
		for (int i = 0; i < 3; i++) pa[i] = vu0_sub(p1->m_centre[i], vu0_mul(p1->m_axis[i], da));
		pa[3] = vu0_sub(p1->m_centre[3], vu0_mul(p1->m_axis[3], p1->m_centre[3]));
		for (int i = 0; i < 3; i++) pb[i] = vu0_sub(p2->m_centre[i], vu0_mul(p2->m_axis[i], db));
		pb[3] = vu0_sub(p2->m_centre[3], vu0_mul(p2->m_axis[3], p2->m_centre[3]));
		sub4(d, pa, pb);
		float dist = __builtin_sqrtf(dot3(d, d));
		float sum = p1->m_radius + p2->m_radius;
		return !(sum <= dist) ? 1 : 0;
	}
	float d[4];
	sub4(d, p2->m_centre, p1->m_centre);
	normalise4(n, n);
	float dist = dot3(d, n);
	if (dist < 0.0f)
		neg3(n, n);
	else
		dist = -dist;
	dist = dist + p1->m_radius;
	dist = dist + p2->m_radius;
	if (dist < 0.0f)
		return 0;
	if (!(dist < p3->field_0x70))
		return 1;
	p3->field_0x70 = dist;
	p3->field_0x78 = 1;
	p3->field_0x74 = 1;
	// the closest edges: the axis segments moved out to the surfaces along n
	float pa[4], pb[4];
	for (int i = 0; i < 3; i++) pa[i] = vu0_add(p1->m_centre[i], vu0_mul(n[i], p1->m_radius));
	pa[3] = vu0_add(p1->m_centre[3], 0.0f);
	for (int i = 0; i < 3; i++) pb[i] = vu0_sub(p2->m_centre[i], vu0_mul(n[i], p2->m_radius));
	pb[3] = vu0_sub(p2->m_centre[3], 0.0f);
	add4(&p3->field_0x30, pa, ha);
	sub4(&p3->field_0x40, pa, ha);
	add4(&p3->field_0x50, pb, hb);
	sub4(&p3->field_0x60, pb, hb);
	copy4(&p3->field_0x20, n);
	copy4(&p3->field_0x0, pa);
	copy4(&p3->field_0x10, pb);
	return 1;
}

// 0x3433c8 PointFaceCheck1: an end face of p1 against the deepest point of p2
int PointFaceCheck1(CylinderInfo *p1, CylinderInfo *p2, BoxPenetration *p3, int p4) {
	float d[4], n[4], p[4];
	sub4(d, p2->m_centre, p1->m_centre);
	copy4(n, p1->m_axis);
	float dist = dot3(n, d);
	if (dist < 0.0f)
		neg3(n, n);
	else
		dist = -dist;
	const float *hb = p2->m_halfAxis;
	float e = dot3(hb, n);
	dist = dist + p1->m_height;
	if (e < 0.0f) {
		add4(p, p2->m_centre, hb);
		dist = dist - e;
	} else {
		dist = dist + e;
		sub4(p, p2->m_centre, hb);
	}
	// the rim point of p2's end disc deepest along n
	const float *ab = p2->m_axis;
	float c = dot3(n, ab);
	float o[4];
	float nc = -c;
	float tilt = 1.0f - __builtin_fabsf(nc);
	if (BITCAST(float, 0x3727c5acu) < tilt) {
		float r[4], u[4];
		for (int i = 0; i < 3; i++) r[i] = vu0_add(vu0_mul(ab[i], nc), n[i]);
		r[3] = vu0_add(vu0_mul(n[3], ab[3]), n[3]);
		normalise4(u, r);
		for (int i = 0; i < 3; i++) o[i] = vu0_mul(u[i], p2->m_radius);
		o[3] = 0.0f;
	} else {
		float dd = dot3(d, ab);
		float perp[4];
		for (int i = 0; i < 3; i++) perp[i] = vu0_sub(d[i], vu0_mul(ab[i], dd));
		perp[3] = vu0_sub(d[3], vu0_mul(d[3], ab[3]));
		if (dot3(perp, perp) < BITCAST(float, 0x2edbe6feu)) {
			for (int i = 0; i < 4; i++) o[i] = 0.0f;
		} else {
			float u[4];
			normalise4(u, perp);
			for (int i = 0; i < 3; i++) o[i] = vu0_mul(u[i], p2->m_radius);
			o[3] = vu0_mul(perp[3], perp[3]);
		}
	}
	float f = dot3(o, n);
	if (f < 0.0f) {
		dist = dist - f;
		add4(p, p, o);
	} else {
		dist = dist + f;
		sub4(p, p, o);
	}
	if (dist < 0.0f)
		return 0;
	if (!(dist < p3->field_0x70))
		return 1;
	p3->field_0x70 = dist;
	if (p4 == 1)
		neg3(&p3->field_0x20, n);
	else
		copy4(&p3->field_0x20, n);
	copy4(&p3->field_0x0, p);
	p3->field_0x74 = 1;
	p3->field_0x78 = 0;
	return 1;
}

// 0x343620 PointFaceCheck2: the curved side of p1 against the deepest point of p2
int PointFaceCheck2(CylinderInfo *p1, CylinderInfo *p2, BoxPenetration *p3, int p4) {
	const float eps = BITCAST(float, 0x2edbe6feu);     // 1e-10
	const float *aa = p1->m_axis;
	float d[4], m[4], n[4], p[4];
	sub4(d, p2->m_centre, p1->m_centre);
	float da = dot3(aa, d);
	for (int i = 0; i < 3; i++) m[i] = vu0_mul(aa[i], da);
	m[3] = vu0_mul(aa[3], d[3]);
	sub4(n, d, m);
	if (dot3(m, m) < eps)
		return 1;
	if (!(dot3(n, n) < eps))
		normalise4(n, n);
	float dist = dot3(d, n);
	if (dist < 0.0f)
		neg3(n, n);
	else
		dist = -dist;
	const float *hb = p2->m_halfAxis;
	float e = dot3(hb, n);
	dist = dist + p1->m_radius;
	if (e < 0.0f) {
		add4(p, p2->m_centre, hb);
		dist = dist - e;
	} else {
		dist = dist + e;
		sub4(p, p2->m_centre, hb);
	}
	// the rim point of p2 deepest along n: its centre offset perpendicular to its axis
	const float *ab = p2->m_axis;
	float db = dot3(ab, d);
	float perp[4], o[4];
	for (int i = 0; i < 3; i++) perp[i] = vu0_sub(d[i], vu0_mul(ab[i], db));
	perp[3] = vu0_sub(d[3], vu0_mul(ab[3], d[3]));
	if (dot3(perp, perp) < eps) {
		for (int i = 0; i < 4; i++) o[i] = 0.0f;
	} else {
		float u[4];
		normalise4(u, perp);
		for (int i = 0; i < 3; i++) o[i] = vu0_mul(u[i], p2->m_radius);
		o[3] = vu0_mul(perp[3], perp[3]);
	}
	float f = dot3(n, o);
	if (f < 0.0f) {
		dist = dist - f;
		add4(p, p, o);
	} else {
		dist = dist + f;
		sub4(p, p, o);
	}
	if (dist < 0.0f)
		return 0;
	// the point must lie inside p1's radius; the depth recorded is its distance from p1's axis
	float d2[4], r[4];
	sub4(d2, p, p1->m_centre);
	float t = dot3(d2, aa);
	for (int i = 0; i < 3; i++) r[i] = vu0_sub(d2[i], vu0_mul(aa[i], t));
	r[3] = vu0_sub(d2[3], vu0_mul(d2[3], aa[3]));
	float rl = __builtin_sqrtf(dot3(r, r));
	if (p1->m_radius < rl)
		return 1;
	if (!(rl < p3->field_0x70))
		return 1;
	p3->field_0x70 = rl;
	if (p4 == 1)
		neg3(&p3->field_0x20, n);
	else
		copy4(&p3->field_0x20, n);
	copy4(&p3->field_0x0, p);
	p3->field_0x74 = 1;
	p3->field_0x78 = 0;
	return 1;
}
