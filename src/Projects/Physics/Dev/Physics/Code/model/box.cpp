// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x342b70 (PS2 crashes on random input; reviewed vs asm)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/model/box.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/model/box.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "vu0_math.h"
#include "ps2_scratchpad.h"

// The model scratchpad (gModelScratchpadAddress, 0x70000000 in the ELF data, never changed): the two boxes
// mmCollisionDetection set up, the best penetration found, and PointFaceCheck's work vectors. Every member
// is floats, so the PC layout is the PS2 one.
struct BoxScratch {
	BoxInfo a;                       // 0x0
	BoxInfo b;                       // 0x80
	unsigned char other[0xd0];       // 0x100: mmCollisionDetection's own data
	BoxPenetration pen;              // 0x1d0
	float point[4];                  // 0x250: the deepest point of the face test
	float axis[4];                   // 0x260: the face normal being tested
	float diff[4];                   // 0x270: centre(b) - centre(a) (negated for the b faces)
};
static_assert(offsetof(BoxScratch, pen) == 0x1d0 && offsetof(BoxScratch, diff) == 0x270, "PS2 scratchpad layout");

static inline BoxScratch *box_scratch() {
	return (BoxScratch *)PS2_SPR(0);
}

// VU0 x + y + z of a * b (vmul, vaddy.x, vaddz.x)
static inline float dot3(const float *a, const float *b) {
	return vu0_add(vu0_add(vu0_mul(a[0], b[0]), vu0_mul(a[1], b[1])), vu0_mul(a[2], b[2]));
}

static inline void copy4(float *d, const float *s) {
	for (int i = 0; i < 4; i++) d[i] = s[i];
}

// 0 - v (xyz), w = 0
static inline void neg3(float *d, const float *s) {
	for (int i = 0; i < 3; i++) d[i] = vu0_sub(0.0f, s[i]);
	d[3] = 0.0f;
}

// 0x342648 GetClosestPointsBetweenEdges
int GetClosestPointsBetweenEdges(BoxPenetration *p1, BoxPenetration *p2) {
	const float eps = BITCAST(float, 0x2edbe6feu);     // 1e-10
	const float *b0 = &p2->field_0x50, *b1 = &p2->field_0x60;
	const float *a0 = &p2->field_0x30, *a1 = &p2->field_0x40;
	float db[4], w[4], da[4];
	for (int i = 0; i < 4; i++) db[i] = vu0_sub(b1[i], b0[i]);
	if (dot3(db, db) < eps)
		return 0;
	for (int i = 0; i < 4; i++) w[i] = vu0_sub(a0[i], b0[i]);
	for (int i = 0; i < 4; i++) da[i] = vu0_sub(a1[i], a0[i]);
	if (dot3(da, da) < eps)
		return 0;
	float dab = dot3(db, da);
	float dbb = dot3(db, db);
	float daa = dot3(da, da);
	// FPU mul.s / sub.s / div.s, one rounding each (separate statements: no contraction into a fused multiply-add)
	float dab2 = dab * dab;
	float daadbb = daa * dbb;
	float det = daadbb - dab2;
	float wda = dot3(w, da);
	float wdb = dot3(w, db);
	if (__builtin_fabsf(det) < BITCAST(float, 0x3727c5acu))   // 1e-5
		return 0;
	float m1 = wda * dbb;
	float m2 = wdb * dab;
	float s = (m2 - m1) / det;
	float m3 = dab * s;
	float t = (wdb + m3) / dbb;
	if (s < 0.0f || 1.0f < s || t < 0.0f || 1.0f < t)
		return 0;
	// the w lanes keep the products the registers held before s / t were moved in (qmtc2 of a GPR whose
	// upper half still had w * db / w * da from the dot products)
	float p[4], q[4];
	for (int i = 0; i < 3; i++) p[i] = vu0_add(a0[i], vu0_mul(da[i], s));
	p[3] = vu0_add(a0[3], vu0_mul(w[3], db[3]));
	copy4(&p1->field_0x0, p);
	for (int i = 0; i < 3; i++) q[i] = vu0_add(b0[i], vu0_mul(db[i], t));
	q[3] = vu0_add(b0[3], vu0_mul(w[3], da[3]));
	copy4(&p1->field_0x10, q);
	float d[4];
	for (int i = 0; i < 4; i++) d[i] = vu0_sub(p[i], q[i]);
	p1->field_0x70 = __builtin_sqrtf(dot3(d, d));
	return 1;
}

// 0x342810 CompareBoxes
int CompareBoxes(BoxInfo *p1, BoxInfo *p2, BoxPenetration *p3) {
	BoxScratch *s = box_scratch();
	p3->field_0x70 = 1e6f;
	p3->field_0x78 = 0;
	p3->field_0x74 = 0;
	for (int i = 0; i < 4; i++) s->diff[i] = vu0_sub(p2->m_centre[i], p1->m_centre[i]);
	for (int i = 0; i < 3; i++)
		if (PointFaceCheck(p1, p2, i, p3, 1) == 0)
			return 0;
	neg3(s->diff, s->diff);
	for (int i = 0; i < 3; i++)
		if (PointFaceCheck(p2, p1, i, p3, -1) == 0)
			return 0;
	BoxPenetration edge;
	memset(&edge, 0, sizeof edge);
	edge.field_0x74 = 0;
	edge.field_0x70 = p3->field_0x74 != 0 ? p3->field_0x70 : 1e6f;
	int found = 0;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++)
			if (EdgeEdgeCheck(p1, p2, i, j, &edge) == 0)
				return 0;
		if (edge.field_0x74 != 0)
			found = 1;
	}
	if (found != 0 && GetClosestPointsBetweenEdges(p3, &edge) != 0) {
		p3->field_0x78 = 1;
		neg3(&p3->field_0x20, &edge.field_0x20);
		return 1;
	}
	return p3->field_0x74;
}

// 0x342a20 PointFaceCheck
int PointFaceCheck(BoxInfo *p1, BoxInfo *p2, int p3, BoxPenetration *p4, int p5) {
	BoxScratch *s = box_scratch();
	const float *ax = p1->m_axis[p3];
	float dist = dot3(s->diff, ax);
	copy4(s->axis, ax);
	copy4(s->point, p2->m_centre);
	if (dist < 0.0f)
		neg3(s->axis, ax);
	else
		dist = -dist;
	dist = dist + p1->m_extent[p3];
	// the corner of p2 deepest along the face normal
	for (int k = 0; k < 3; k++) {
		const float *h = p2->m_halfAxis[k];
		float d = dot3(h, s->axis);
		if (d < 0.0f) {
			dist = dist - d;
			for (int i = 0; i < 4; i++) s->point[i] = vu0_add(s->point[i], h[i]);
		} else {
			dist = dist + d;
			for (int i = 0; i < 4; i++) s->point[i] = vu0_sub(s->point[i], h[i]);
		}
	}
	if (dist < 0.0f)
		return 0;                    // a separating axis
	if (!(dist < p4->field_0x70))
		return 1;
	p4->field_0x70 = dist;
	if (!(0.0f <= dist))
		return 1;
	p4->field_0x74 = 1;
	copy4(&p4->field_0x0, s->point);
	if (p5 > 0)
		neg3(&p4->field_0x20, s->axis);
	else
		copy4(&p4->field_0x20, s->axis);
	return 1;
}

// 0x342b70 EdgeEdgeCheck
int EdgeEdgeCheck(BoxInfo *p1, BoxInfo *p2, int p3, int p4, BoxPenetration *p5) {
	const float *ea = p1->m_axis[p3], *eb = p2->m_axis[p4];
	// n = ea x eb (vopmula / vopmsub: w keeps ea.w)
	float n[4] = {vu0_sub(vu0_mul(ea[1], eb[2]), vu0_mul(eb[1], ea[2])),
	              vu0_sub(vu0_mul(ea[2], eb[0]), vu0_mul(eb[2], ea[0])),
	              vu0_sub(vu0_mul(ea[0], eb[1]), vu0_mul(eb[0], ea[1])), ea[3]};
	float lenSq = dot3(n, n);
	if (lenSq < BITCAST(float, 0x2edbe6feu))   // parallel edges: no separating axis here
		return 1;
	float pa[4], pb[4], d[4];
	copy4(pa, p1->m_centre);
	copy4(pb, p2->m_centre);
	for (int i = 0; i < 4; i++) d[i] = vu0_sub(pb[i], pa[i]);
	float q = 1.0f / __builtin_sqrtf(lenSq);       // vrsqrt Q, vf0w, |n|^2
	for (int i = 0; i < 4; i++) n[i] = vu0_mul(n[i], q);
	float dist = dot3(d, n);
	if (dist < 0.0f)
		neg3(n, n);
	else
		dist = -dist;
	for (int k = 0; k < 3; k++) {
		if (k != p3) {
			const float *h = p1->m_halfAxis[k];
			float dd = dot3(h, n);
			if (dd < 0.0f) {
				dist = dist - dd;
				for (int i = 0; i < 4; i++) pa[i] = vu0_sub(pa[i], h[i]);
			} else {
				dist = dist + dd;
				for (int i = 0; i < 4; i++) pa[i] = vu0_add(pa[i], h[i]);
			}
		}
		if (k != p4) {
			const float *h = p2->m_halfAxis[k];
			float dd = dot3(h, n);
			if (dd < 0.0f) {
				dist = dist - dd;
				for (int i = 0; i < 4; i++) pb[i] = vu0_add(pb[i], h[i]);
			} else {
				dist = dist + dd;
				for (int i = 0; i < 4; i++) pb[i] = vu0_sub(pb[i], h[i]);
			}
		}
	}
	if (dist < 0.0f)
		return 0;
	if (!(dist < p5->field_0x70))
		return 1;
	p5->field_0x70 = dist;
	if (!(0.0f < dist))
		return 1;
	p5->field_0x74 = 1;
	const float *ha = p1->m_halfAxis[p3], *hb = p2->m_halfAxis[p4];
	for (int i = 0; i < 4; i++) (&p5->field_0x30)[i] = vu0_add(pa[i], ha[i]);
	for (int i = 0; i < 4; i++) (&p5->field_0x40)[i] = vu0_sub(pa[i], ha[i]);
	for (int i = 0; i < 4; i++) (&p5->field_0x50)[i] = vu0_add(pb[i], hb[i]);
	for (int i = 0; i < 4; i++) (&p5->field_0x60)[i] = vu0_sub(pb[i], hb[i]);
	copy4(&p5->field_0x20, n);
	copy4(&p5->field_0x0, pa);
	copy4(&p5->field_0x10, pb);
	return 1;
}

// 0x342d88 GetBoxPenetration
unsigned int GetBoxPenetration(PHclosestPoints *p1) {
	BoxScratch *s = box_scratch();
	BoxInfo *boxes[2] = {&s->a, &s->b};
	for (int b = 0; b < 2; b++) {
		BoxInfo *bx = boxes[b];
		for (int k = 0; k < 3; k++)
			for (int i = 0; i < 4; i++) bx->m_halfAxis[k][i] = vu0_mul(bx->m_axis[k][i], bx->m_extent[k]);
	}
	if (CompareBoxes(&s->a, &s->b, &s->pen) == 0) {
		p1->field_0x34 = BITCAST(float, 0u);       // the contact count word
		return 0;
	}
	p1->field_0x34 = BITCAST(float, 1u);
	copy4(&p1->field_0x20, &s->pen.field_0x20);
	copy4(&p1->field_0x0, &s->pen.field_0x0);
	copy4(&p1->field_0x10, s->pen.field_0x78 != 0 ? &s->pen.field_0x10 : &s->pen.field_0x0);
	p1->field_0x30 = s->pen.field_0x70;
	return 1;
}
