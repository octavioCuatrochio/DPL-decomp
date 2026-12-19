// STATUS: PORTED untested: 0x34f3a8(dyLinkYaDown: PS2 crashed on every input, OBlink.field_0x32c parent never valid) | 0x34f3a8 asm-reviewed line by line 2026-12-12 (fixed tiny() threshold bits 0x2edbe6fe)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/impulse/multiimpulse.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/impulse/multiimpulse.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_vec.h"
#include <stdio.h>

// Policy for unknown register contents (upper GPR bits moved into a VU lane by qmtc2, never-written stack lanes):
// 0 here, noted where it happens.

// r0 * v.x + r1 * v.y + r2 * v.z (vmulax / vmadday / vmaddz .xyz); w = 0 (vsub.w)
static VF rot3(VF r0, VF r1, VF r2, VF v) {
	VF acc = v, r = v;
	vmulabc(acc, r0, v, 0, VXYZ);
	vmaddabc(acc, r1, v, 1, VXYZ);
	vmaddbc(r, acc, r2, v, 2, VXYZ);
	r.v[3] = 0.0f;
	return r;
}

// r0 * s.x + r1 * s.y + r2 * s.z (xyz, ACC chain); w = the destination register's old lane, passed in
static VF cols3(VF r0, VF r1, VF r2, VF s, float w) {
	VF acc = s, r = r0;
	vmulabc(acc, r0, s, 0, VXYZ);
	vmaddabc(acc, r1, s, 1, VXYZ);
	vmaddbc(r, acc, r2, s, 2, VXYZ);
	r.v[3] = w;
	return r;
}

// (r0 . s, r1 . s, r2 . s) with the asm's lane sums: x = (x + y) + z of r0 * s, y = (y + x) + z of r1 * s,
// z = (z + x) + y of r2 * s; w = r0.w * s.w
static VF rows_dot(VF r0, VF r1, VF r2, VF s) {
	VF a, b, c;
	vmul(a, r0, s, VXYZW);
	vmul(b, r1, s, VXYZW);
	vmul(c, r2, s, VXYZW);
	VF r = a;
	r.v[0] = vu0_add(vu0_add(a.v[0], a.v[1]), a.v[2]);
	r.v[1] = vu0_add(vu0_add(b.v[1], b.v[0]), b.v[2]);
	r.v[2] = vu0_add(vu0_add(c.v[2], c.v[0]), c.v[1]);
	return r;
}

// (v.xyz, 0): vadd.xyz 0 + v then vsub.w 0 - 0
static VF xyz0(VF v) {
	VF r = vf_zero();
	vadds(r, v, 0.0f, VXYZ);
	return r;
}

// q* = (0 - q.xyz, 1 * q.w)
static VF quat_conj(VF q) {
	const VF V0 = vf0();
	VF c = q;
	vsub(c, V0, q, VXYZ);
	vmul(c, V0, q, VW);
	return c;
}

// |v|^2 < 1e-10 (vmul.xyzw, vaddy.x, vaddz.x, then c.olt.s)
static bool tiny(const float *p) {
	VF v = vf_ld(p);
	return vdot3(v, v) < BITCAST(float, 0x2edbe6feu); // PS2 constant (1e-10f rounds to 0x2edbe6ff)
}

// element (r, c) of a 6x6 matrix kept as 12 quadwords: column c is quadword c (rows 0..2) / 6 + c (rows 3..5)
static float *m6(VF *m, int r, int c) {
	return r < 3 ? &m[c].v[r] : &m[6 + c].v[r - 3];
}

// element i of a spatial vector kept as two quadwords
static float *six(float *lo, float *hi, int i) {
	return i < 3 ? &lo[i] : &hi[i - 3];
}

static void zero16(float *p) {
	memset(p, 0, 16);
}

// a = S qdd at 0x280 / 0x290; w = the upper bits of the GPR qdd went through (qmtc2), passed in
static void link_s_qdd(OBlink *L, float qdd, float w) {
	VF a = vf_make(0.0f, 0.0f, 0.0f, w), l = vf_make(0.0f, 0.0f, 0.0f, w);
	vmuls(a, vf_ld(L->field_0x260), qdd, VXYZ);
	vmuls(l, vf_ld(L->field_0x270), qdd, VXYZ);
	vf_st(L->field_0x290, l);
	vf_st(L->field_0x280, a);
}

// The parent's velocity change carried into p1's link frame and the projection of the bias impulse
// (shared code of dyLinkYaUp 0x34f7c8 and dyLinkJointImpulseUp 0x350948): returns S^T (I^A dv + Y) in *dot.
static void link_parent_dv(OBobject *p1, VF &ang, VF &lin, float &dot) {
	OBlink *L = p1->field_0x1d8;
	OBlink *PL = L->field_0x32c->field_0x1d8;
	VF r0 = vf_ld(L->field_0xc0), r1 = vf_ld(L->field_0xd0), r2 = vf_ld(L->field_0xe0);
	ang = rot3(r0, r1, r2, vf_ld(PL->field_0x280));
	lin = rot3(r0, r1, r2, vf_ld(PL->field_0x290));
	VF t = xyz0(vf_ld(L->field_0xf0));
	VF c = t;
	vcross(c, t, ang);
	c.v[3] = 0.0f;
	vadd(lin, lin, c, VXYZW);
	VF top = cols3(vf_ld(L->field_0x160), vf_ld(L->field_0x170), vf_ld(L->field_0x180), ang, L->field_0x160[3]);
	VF tmp = cols3(vf_ld(L->field_0x190), vf_ld(L->field_0x1a0), vf_ld(L->field_0x1b0), lin, L->field_0x190[3]);
	vadd(top, top, tmp, VXYZW);
	VF bot = cols3(vf_ld(L->field_0x1c0), vf_ld(L->field_0x1d0), vf_ld(L->field_0x1e0), ang, L->field_0x1c0[3]);
	tmp = cols3(vf_ld(L->field_0x1f0), vf_ld(L->field_0x200), vf_ld(L->field_0x210), lin, L->field_0x1f0[3]);
	vadd(bot, bot, tmp, VXYZW);
	if (!(tiny(L->field_0x220) && tiny(L->field_0x230))) {
		L = p1->field_0x1d8;
		vadd(top, vf_ld(L->field_0x220), top, VXYZW);
		vadd(bot, vf_ld(L->field_0x230), bot, VXYZW);
	}
	L = p1->field_0x1d8;
	dot = vdot3(vf_ld(L->field_0x300), bot) + vdot3(vf_ld(L->field_0x310), top);
}

// qdd stored: a = S qdd (+ the parent's dv) when the link has children or when forced
static void link_finish_up(OBobject *p1, int force, const VF *ang, const VF *lin, float w) {
	OBlink *L = p1->field_0x1d8;
	if (!(L->field_0x338 > 0) && force == 0)
		return;
	link_s_qdd(L, L->field_0x37c, w);
	if (ang == nullptr)
		return;
	L = p1->field_0x1d8;
	VF a = vf_ld(L->field_0x280);
	vadd(a, a, *ang, VXYZW);
	VF l = vf_ld(L->field_0x290);
	vf_st(L->field_0x280, a);
	vadd(l, l, *lin, VXYZW);
	vf_st(L->field_0x290, l);
}

// The free base's velocity change (link 0x280 / 0x290, body frame) rotated to the world frame and added to the
// body's linear (dynamics 0x10) and angular (0xd0) velocity; always on links[0] (dyMultiImpulseResponse 0x34e1e0,
// dyMultiJointImpulseResponse 0x350348)
static void free_base_dv(OBobject *b) {
	OBlink *L = b->field_0x1d8;
	VF q = vf_ld(&b->m_dynamics.field_0x20);
	VF qc = quat_conj(q);
	VF dv = vf_make(L->field_0x290[0], L->field_0x290[1], L->field_0x290[2], 0.0f);
	vmuls(dv, dv, 1.0f, VXYZW);
	VF a = quat_mul(q, dv);
	VF lin = quat_mul(a, qc);
	lin.v[3] = 0.0f;
	L = b->field_0x1d8;
	VF q2 = vf_ld(&b->m_dynamics.field_0x20);
	VF qc2 = quat_conj(q2);
	VF dw = vf_make(L->field_0x280[0], L->field_0x280[1], L->field_0x280[2], 0.0f);
	vmuls(dw, dw, 1.0f, VXYZW);
	dw.v[3] = 0.0f;
	VF v = vf_ld(&b->m_dynamics.field_0x10);
	vadd(v, v, lin, VXYZW);
	vf_st(&b->m_dynamics.field_0x10, v);
	VF c = quat_mul(q2, dw);
	VF ang = quat_mul(c, qc2);
	ang.v[3] = 0.0f;
	VF w = vf_ld(&b->m_dynamics.field_0xd0);
	vadd(w, w, ang, VXYZW);
	vf_st(&b->m_dynamics.field_0xd0, w);
}

// The parent's bias impulse from a joint impulse on p1: Y_parent = X^T (h * f), with h = I^A S at 0x2e0 / 0x2f0
// (dyMultiJointImpulseResponse 0x350348, dyMultiJointDvResponse 0x350768)
static void joint_bias_to_parent(OBobject *p1, OBobject *parent, float f) {
	OBlink *L = p1->field_0x1d8;
	VF v1 = vf_zero(), v2 = vf_zero();       // w: upper GPR bits on the PS2 (0 here)
	vmuls(v1, vf_ld(L->field_0x2e0), f, VXYZ);
	vmuls(v2, vf_ld(L->field_0x2f0), f, VXYZ);
	OBlink *PL = parent->field_0x1d8;
	VF m0 = vf_ld(L->field_0x100), m1 = vf_ld(L->field_0x110), m2 = vf_ld(L->field_0x120);
	VF a = rot3(m0, m1, m2, v1);
	vf_st(PL->field_0x220, a);
	VF b = rot3(m0, m1, m2, v2);
	vf_st(PL->field_0x230, b);
	VF t = xyz0(vf_ld(L->field_0x130));
	VF c = t;
	VF pa = vf_ld(PL->field_0x220);
	vcross(c, t, pa);
	c.v[3] = 0.0f;
	VF pb = vf_ld(PL->field_0x230);
	vadd(pb, pb, c, VXYZW);
	vf_st(PL->field_0x230, pb);
}

// chain[0] = start; dyLinkYaDown(chain[k], flag) up to the root; returns the number of calls
static int chain_down(OBobject **chain, int flag) {
	int count = 0;
	if (chain[0]->field_0x1d8->field_0x32c == nullptr)
		return 0;
	OBobject **c = chain;
	do {
		dyLinkYaDown(c[0], flag);
		count++;
		c[1] = c[0]->field_0x1d8->field_0x32c;
		c++;
	} while (c[0]->field_0x1d8->field_0x32c != nullptr);
	return count;
}

// 0x34d888 dyLinkCollisionMatrix
void dyLinkCollisionMatrix(struct MAm3 *p1, MAms *p2, OBobject *p3, struct MAm3 *p4, struct MAm3 *p5, struct MAv3 *p6) {
	dyMultiImpulseInit(p3->field_0x1d8->field_0x324);
	// C = A B (columns, A = p4, B = p5); the dest w lanes follow the PS2 registers
	VF a0 = vf_ld(p4->m_Matrix.f[0]), a1 = vf_ld(p4->m_Matrix.f[1]), a2 = vf_ld(p4->m_Matrix.f[2]);
	VF b0 = vf_ld(p5->m_Matrix.f[0]), b1 = vf_ld(p5->m_Matrix.f[1]), b2 = vf_ld(p5->m_Matrix.f[2]);
	VF C2 = cols3(a0, a1, a2, b2, b2.v[3]);
	VF C0 = cols3(a0, a1, a2, b0, b0.v[3]);
	VF C1 = cols3(a0, a1, a2, b1, a0.v[3]);
	// vadd vf0+ off-diagonal (asm 0x34d970-0x34d9a4)
	VF Ct0 = vf_make(C0.v[0], vu0_add(0.0f, C1.v[0]), vu0_add(0.0f, C2.v[0]), C0.v[3]),
	   Ct1 = vf_make(vu0_add(0.0f, C0.v[1]), C1.v[1], vu0_add(0.0f, C2.v[1]), C1.v[3]),
	   Ct2 = vf_make(vu0_add(0.0f, C0.v[2]), vu0_add(0.0f, C1.v[2]), C2.v[2], C2.v[3]);
	VF r;
	memcpy(r.v, &p6->m_Vector, 16);
	// K = the cross-product matrix of s = C^T r, KCt = K C^T
	VF s = cols3(Ct0, Ct1, Ct2, r, b1.v[3]);
	// vadd vf0+ (asm 0x34d9cc, 0x34d9e0, 0x34da00)
	VF K0 = vf_make(0.0f, vu0_add(0.0f, s.v[2]), vu0_sub(0.0f, s.v[1]), 0.0f);
	VF K1 = vf_make(vu0_sub(0.0f, s.v[2]), 0.0f, vu0_add(0.0f, s.v[0]), 0.0f);
	VF K2 = vf_make(vu0_add(0.0f, s.v[1]), vu0_sub(0.0f, s.v[0]), 0.0f, 0.0f);
	VF KCt2 = cols3(K0, K1, K2, Ct2, r.v[3]);
	VF KCt1 = cols3(K0, K1, K2, Ct1, s.v[3]);
	VF KCt0 = cols3(K0, K1, K2, Ct0, C2.v[3]);
	// N = the cross-product matrix of -r times C
	VF nr = vf_zero();                      // w: upper GPR bits on the PS2 (0 here)
	vmuls(nr, r, -1.0f, VXYZ);
	// vadd vf0+ (asm 0x34db04, 0x34db18, 0x34db3c)
	VF L0 = vf_make(0.0f, vu0_add(0.0f, nr.v[2]), vu0_sub(0.0f, nr.v[1]), 0.0f);
	VF L1 = vf_make(vu0_sub(0.0f, nr.v[2]), 0.0f, vu0_add(0.0f, nr.v[0]), 0.0f);
	VF L2 = vf_make(vu0_add(0.0f, nr.v[1]), vu0_sub(0.0f, nr.v[0]), 0.0f, 0.0f);
	VF N2 = cols3(L0, L1, L2, C2, nr.v[3]);
	VF N0 = cols3(L0, L1, L2, C0, 0.0f);
	VF N1 = cols3(L0, L1, L2, C1, nr.v[3]);
	const VF Z = vf_zero();
	// one unit impulse per axis: the contact-point velocity change -r x (C top) + C bottom
	VF e[3] = {vf_make(1.0f, 0.0f, 0.0f, 0.0f), vf_make(0.0f, 1.0f, 0.0f, 0.0f), vf_make(0.0f, 0.0f, 1.0f, 0.0f)};
	VF out[3];
	for (int k = 0; k < 3; k++) {
		MAvs in;
		VF top = cols3(Ct0, Ct1, Ct2, e[k], 0.0f);
		VF z = cols3(Z, Z, Z, Z, 0.0f);
		vadd(top, top, z, VXYZW);
		VF bot = cols3(KCt0, KCt1, KCt2, e[k], KCt0.v[3]);
		VF z2 = cols3(Ct0, Ct1, Ct2, Z, Ct0.v[3]);
		vadd(bot, bot, z2, VXYZW);
		vf_st(in.field_0x0, top);
		vf_st(in.field_0x10, bot);
		MAvs res = dyLinkImpulseResponse(p3, &in);
		VF rt = vf_ld(res.field_0x0), rb = vf_ld(res.field_0x10);
		VF v = cols3(N0, N1, N2, rt, N0.v[3]);
		VF w = cols3(C0, C1, C2, rb, C0.v[3]);
		vadd(v, v, w, VXYZW);
		out[k] = vf_make(v.v[0], v.v[1], v.v[2], 0.0f);
	}
	vf_st(p1->m_Matrix.f[0], out[0]);
	vf_st(p1->m_Matrix.f[1], out[1]);
	vf_st(p1->m_Matrix.f[2], out[2]);
	// the spatial transform [[C^T, 0], [K C^T, C^T]]
	const VF rows[12] = {Ct0, Ct1, Ct2, Z, Z, Z, KCt0, KCt1, KCt2, Ct0, Ct1, Ct2};
	for (int i = 0; i < 6; i++) {
		vf_st(p2->field_0x0[i].field_0x0, rows[2 * i]);
		vf_st(p2->field_0x0[i].field_0x10, rows[2 * i + 1]);
	}
}

// 0x34e0e0 dyLinkImpulseResponse
MAvs dyLinkImpulseResponse(OBobject *p1, MAvs *p2) {
	OBlink *L = p1->field_0x1d8;
	VF a = vf_zero(), b = vf_zero();         // w: upper GPR bits on the PS2 (0 here)
	vmuls(a, vf_ld(p2->field_0x0), -1.0f, VXYZ);
	vf_st(L->field_0x220, a);
	vmuls(b, vf_ld(p2->field_0x10), -1.0f, VXYZ);
	vf_st(L->field_0x230, b);
	OBobject *chain[200];
	chain[0] = p1;
	int count = chain_down(chain, 0);
	for (int i = count; i >= 0; i--)
		dyLinkYaUp(chain[i], 1);
	L = p1->field_0x1d8;
	MAvs ret;
	memcpy(ret.field_0x0, L->field_0x280, 16);
	memcpy(ret.field_0x10, L->field_0x290, 16);
	return ret;
}

// 0x34e1e0 dyMultiImpulseResponse
void dyMultiImpulseResponse(OBobject *p1, MAvs *p2) {
	OBlink *L = p1->field_0x1d8;
	OBmulti *multi = L->field_0x324;
	VF a = vf_zero(), b = vf_zero();         // w: upper GPR bits on the PS2 (0 here)
	vmuls(a, vf_ld(p2->field_0x0), -1.0f, VXYZ);
	vf_st(L->field_0x220, a);
	vmuls(b, vf_ld(p2->field_0x10), -1.0f, VXYZ);
	vf_st(L->field_0x230, b);
	OBobject *chain[200];
	chain[0] = p1;
	int count = chain_down(chain, 1);
	for (int i = 0; i < multi->field_0x0; i++) {
		if (count >= 0 && multi->field_0x28[i] == chain[count])
			count--;
		else {
			OBlink *LL = multi->field_0x28[i]->field_0x1d8;
			zero16(LL->field_0x230);
			zero16(LL->field_0x220);
		}
		dyLinkYaUp(multi->field_0x28[i], 0);
		OBlink *LL = multi->field_0x28[i]->field_0x1d8;
		if (LL->field_0x330 != 0)
			multi->field_0x24[i] = multi->field_0x24[i] + LL->field_0x37c;
		else
			free_base_dv(multi->field_0x28[0]);
	}
	obMultiVelocity(multi);
}

// 0x34e508 dyLinkIaInit
void dyLinkIaInit(OBobject *p1) {
	// the 6x6 articulated inertia starts as the body's own: [[0, m 1], [I, 0]]
	DYdynamics *dyn = &p1->m_dynamics;
	VF i0 = vf_make(dyn->field_0xf0, 0.0f, 0.0f, 0.0f), i1 = vf_make(0.0f, dyn->field_0xf4, 0.0f, 0.0f),
	   i2 = vf_make(0.0f, 0.0f, dyn->field_0xf8, 0.0f);
	float mass = dyn->field_0x140;
	VF e0 = vf_make(1.0f, 0.0f, 0.0f, 0.0f), e1 = vf_make(0.0f, 1.0f, 0.0f, 0.0f), e2 = vf_make(0.0f, 0.0f, 1.0f, 0.0f);
	vmuls(e0, e0, mass, VXYZ);
	vmuls(e1, e1, mass, VXYZ);
	vmuls(e2, e2, mass, VXYZ);
	OBlink *L = p1->field_0x1d8;
	zero16(L->field_0x160);
	zero16(L->field_0x170);
	zero16(L->field_0x180);
	vf_st(L->field_0x190, e0);
	vf_st(L->field_0x1a0, e1);
	vf_st(L->field_0x1b0, e2);
	vf_st(L->field_0x1c0, i0);
	vf_st(L->field_0x1d0, i1);
	vf_st(L->field_0x1e0, i2);
	zero16(L->field_0x1f0);
	zero16(L->field_0x200);
	zero16(L->field_0x210);
}

// 0x34e670 dyLinkIaDown
void dyLinkIaDown(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	OBobject *parent = L->field_0x32c;
	// h = I^A S at 0x2e0 / 0x2f0
	VF S0 = vf_ld(L->field_0x260), S1 = vf_ld(L->field_0x270);
	VF h0 = cols3(vf_ld(L->field_0x160), vf_ld(L->field_0x170), vf_ld(L->field_0x180), S0, L->field_0x160[3]);
	VF t = cols3(vf_ld(L->field_0x190), vf_ld(L->field_0x1a0), vf_ld(L->field_0x1b0), S1, L->field_0x190[3]);
	vadd(h0, h0, t, VXYZW);
	vf_st(L->field_0x2e0, h0);
	VF h1 = cols3(vf_ld(L->field_0x1c0), vf_ld(L->field_0x1d0), vf_ld(L->field_0x1e0), S0, L->field_0x1c0[3]);
	vf_st(L->field_0x2f0, h1);
	t = cols3(vf_ld(L->field_0x1f0), vf_ld(L->field_0x200), vf_ld(L->field_0x210), vf_ld(L->field_0x270),
	          L->field_0x1f0[3]);
	vadd(h1, vf_ld(L->field_0x2f0), t, VXYZW);
	vf_st(L->field_0x2f0, h1);
	// S / (S^T h) at 0x300 / 0x310
	L = p1->field_0x1d8;
	float d = 1.0f / (vdot3(vf_ld(L->field_0x260), vf_ld(L->field_0x2f0)) +
	                  vdot3(vf_ld(L->field_0x270), vf_ld(L->field_0x2e0)));
	// w: $2 still holds the upper lanes of the 0x270 * 0x2e0 product (qmfc2 before the mfc1 / qmtc2)
	float uw = vu0_mul(L->field_0x270[3], L->field_0x2e0[3]);
	VF u1 = vf_make(0.0f, 0.0f, 0.0f, uw), u0 = vf_make(0.0f, 0.0f, 0.0f, uw);
	vmuls(u1, vf_ld(L->field_0x270), d, VXYZ);
	vmuls(u0, vf_ld(L->field_0x260), d, VXYZ);
	vf_st(L->field_0x310, u1);
	vf_st(L->field_0x300, u0);
	L = p1->field_0x1d8;
	if (L->field_0x32c == nullptr)
		return;
	// U' = I^A^T (S / d) in the asm's row form
	VF w400 = rows_dot(vf_ld(L->field_0x160), vf_ld(L->field_0x170), vf_ld(L->field_0x180), vf_ld(L->field_0x310));
	t = rows_dot(vf_ld(L->field_0x1c0), vf_ld(L->field_0x1d0), vf_ld(L->field_0x1e0), vf_ld(L->field_0x300));
	vadd(w400, w400, t, VXYZW);
	VF w384 = rows_dot(vf_ld(L->field_0x190), vf_ld(L->field_0x1a0), vf_ld(L->field_0x1b0), vf_ld(L->field_0x310));
	t = rows_dot(vf_ld(L->field_0x1f0), vf_ld(L->field_0x200), vf_ld(L->field_0x210), vf_ld(L->field_0x300));
	vadd(w384, w384, t, VXYZW);
	// P = h U'^T (FPU products); w lanes never written (stale stack on the PS2, 0 here)
	VF P[12];
	for (int j = 0; j < 12; j++)
		P[j] = vf_zero();
	for (int rr = 0; rr < 6; rr++) {
		float hv = *six(L->field_0x2e0, L->field_0x2f0, rr);
		for (int c = 0; c < 6; c++) {
			int k = c < 3 ? c + 3 : c - 3;
			float u = k < 3 ? w384.v[k] : w400.v[k - 3];
			*m6(P, rr, c) = hv * u;
		}
	}
	// Ia = I^A - h U'^T
	L = p1->field_0x1d8;
	float *IA[12] = {L->field_0x160, L->field_0x170, L->field_0x180, L->field_0x190, L->field_0x1a0, L->field_0x1b0,
	                 L->field_0x1c0, L->field_0x1d0, L->field_0x1e0, L->field_0x1f0, L->field_0x200, L->field_0x210};
	VF R[12];
	for (int j = 0; j < 12; j++)
		vsub(R[j], vf_ld(IA[j]), P[j], VXYZW);
	// X = the rotation rows of the link's 0x100 transform (w 0) and its transpose T
	VF x0 = xyz0(vf_ld(L->field_0x100)), x1 = xyz0(vf_ld(L->field_0x110)), x2 = xyz0(vf_ld(L->field_0x120));
	VF T0 = vf_make(x0.v[0], x1.v[0], x2.v[0], 0.0f), T1 = vf_make(x0.v[1], x1.v[1], x2.v[1], 0.0f),
	   T2 = vf_make(x0.v[2], x1.v[2], x2.v[2], 0.0f);
	// A_j = X R_j; the dest w lanes follow the PS2 registers (unknown ones 0)
	VF A0 = cols3(x0, x1, x2, R[0], R[11].v[3]), A3 = cols3(x0, x1, x2, R[3], R[10].v[3]);
	VF A4 = cols3(x0, x1, x2, R[4], 0.0f), A1 = cols3(x0, x1, x2, R[1], R[1].v[3]);
	VF A2 = cols3(x0, x1, x2, R[2], R[2].v[3]), A8 = cols3(x0, x1, x2, R[8], R[8].v[3]);
	VF B0 = cols3(A0, A1, A2, T0, A0.v[3]), B2 = cols3(A0, A1, A2, T2, A0.v[3]), B1 = cols3(A0, A1, A2, T1, 0.0f);
	VF A5 = cols3(x0, x1, x2, R[5], B2.v[3]);
	VF C2 = cols3(A3, A4, A5, T2, A5.v[3]);
	VF C0 = cols3(A3, A4, A5, T0, C2.v[3]);
	VF C1 = cols3(A3, A4, A5, T1, A3.v[3]);
	VF A6 = cols3(x0, x1, x2, R[6], R[6].v[3]), A7 = cols3(x0, x1, x2, R[7], 0.0f);
	VF D2 = cols3(A6, A7, A8, T2, A3.v[3]), D0 = cols3(A6, A7, A8, T0, 0.0f), D1 = cols3(A6, A7, A8, T1, 0.0f);
	// K = the cross-product matrix of the translation 0x130
	VF tr = xyz0(vf_ld(L->field_0x130));
	VF K0 = vf_make(0.0f, tr.v[2], vu0_sub(0.0f, tr.v[1]), 0.0f);
	VF K1 = vf_make(vu0_sub(0.0f, tr.v[2]), 0.0f, tr.v[0], 0.0f);
	VF K2 = vf_make(tr.v[1], vu0_sub(0.0f, tr.v[0]), 0.0f, 0.0f);
	VF E0 = cols3(C0, C1, C2, K0, 0.0f), E1 = cols3(C0, C1, C2, K1, 0.0f), E2 = cols3(C0, C1, C2, K2, C0.v[3]);
	VF F0, F1, F2;
	vsub(F0, B0, E0, VXYZW);
	vsub(F1, B1, E1, VXYZW);
	vsub(F2, B2, E2, VXYZW);
	// vadd vf0+ off-diagonal (asm 0x34efc0-0x34eff8)
	VF Ft0 = vf_make(F0.v[0], vu0_add(0.0f, F1.v[0]), vu0_add(0.0f, F2.v[0]), F0.v[3]),
	   Ft1 = vf_make(vu0_add(0.0f, F0.v[1]), F1.v[1], vu0_add(0.0f, F2.v[1]), F1.v[3]),
	   Ft2 = vf_make(vu0_add(0.0f, F0.v[2]), vu0_add(0.0f, F1.v[2]), F2.v[2], F2.v[3]);
	VF H0 = cols3(K0, K1, K2, B0, B0.v[3]), H1 = cols3(K0, K1, K2, B1, B1.v[3]), H2 = cols3(K0, K1, K2, B2, B2.v[3]);
	VF J0 = cols3(K0, K1, K2, E0, E0.v[3]), J1 = cols3(K0, K1, K2, E1, E1.v[3]), J2 = cols3(K0, K1, K2, E2, 0.0f);
	// vadd vf0+ off-diagonal (asm 0x34f0e8-0x34f120)
	VF Ht0 = vf_make(H0.v[0], vu0_add(0.0f, H1.v[0]), vu0_add(0.0f, H2.v[0]), H0.v[3]),
	   Ht1 = vf_make(vu0_add(0.0f, H0.v[1]), H1.v[1], vu0_add(0.0f, H2.v[1]), H1.v[3]),
	   Ht2 = vf_make(vu0_add(0.0f, H0.v[2]), vu0_add(0.0f, H1.v[2]), H2.v[2], H2.v[3]);
	VF N0, N1, N2;
	vadd(N0, Ht0, H0, VXYZW);
	vadd(N1, Ht1, H1, VXYZW);
	vadd(N2, Ht2, H2, VXYZW);
	vsub(N0, N0, J0, VXYZW);
	vsub(N1, N1, J1, VXYZW);
	vsub(N2, N2, J2, VXYZW);
	vadd(N0, N0, D0, VXYZW);
	vadd(N1, N1, D1, VXYZW);
	vadd(N2, N2, D2, VXYZW);
	// the parent's articulated inertia += X^T Ia X
	OBlink *PL = parent->field_0x1d8;
	const VF add[12] = {F0, F1, F2, C0, C1, C2, N0, N1, N2, Ft0, Ft1, Ft2};
	float *PIA[12] = {PL->field_0x160, PL->field_0x170, PL->field_0x180, PL->field_0x190, PL->field_0x1a0,
	                  PL->field_0x1b0, PL->field_0x1c0, PL->field_0x1d0, PL->field_0x1e0, PL->field_0x1f0,
	                  PL->field_0x200, PL->field_0x210};
	for (int j = 0; j < 12; j++) {
		VF v = vf_ld(PIA[j]);
		vadd(v, v, add[j], VXYZW);
		vf_st(PIA[j], v);
	}
}

// 0x34f3a8 dyLinkYaDown
void dyLinkYaDown(OBobject *p1, int p2) {
	OBlink *L = p1->field_0x1d8;
	OBobject *parent = L->field_0x32c;
	if ((p2 != 0 && L->field_0x36c != 0) || (tiny(L->field_0x220) && tiny(L->field_0x230))) {
		OBlink *PL = parent->field_0x1d8;
		zero16(PL->field_0x230);
		zero16(PL->field_0x220);
		return;
	}
	// M = 1 - h U'^T with U' = (0x300, 0x310); w lanes of the products: stale stack on the PS2 (0 here)
	VF M[12];
	for (int j = 0; j < 12; j++)
		M[j] = vf_zero();
	for (int rr = 0; rr < 6; rr++) {
		float hv = *six(L->field_0x2e0, L->field_0x2f0, rr);
		for (int c = 0; c < 6; c++) {
			int k = c < 3 ? c + 3 : c - 3;
			*m6(M, rr, c) = hv * *six(L->field_0x300, L->field_0x310, k);
		}
	}
	const VF e0 = vf_make(1.0f, 0.0f, 0.0f, 0.0f), e1 = vf_make(0.0f, 1.0f, 0.0f, 0.0f),
	         e2 = vf_make(0.0f, 0.0f, 1.0f, 0.0f), z = vf_zero();
	const VF I6[12] = {e0, e1, e2, z, z, z, z, z, z, e0, e1, e2};
	for (int j = 0; j < 12; j++)
		vsub(M[j], I6[j], M[j], VXYZW);
	L = p1->field_0x1d8;
	VF b0 = vf_ld(L->field_0x220), b1 = vf_ld(L->field_0x230);
	VF top = cols3(M[0], M[1], M[2], b0, M[0].v[3]);
	VF t = cols3(M[3], M[4], M[5], b1, M[3].v[3]);
	vadd(top, top, t, VXYZW);
	VF bot = cols3(M[6], M[7], M[8], b0, M[6].v[3]);
	t = cols3(M[9], M[10], M[11], b1, M[9].v[3]);
	vadd(bot, bot, t, VXYZW);
	// the parent's bias impulse = X^T (M Y)
	OBlink *PL = parent->field_0x1d8;
	VF m0 = vf_ld(L->field_0x100), m1 = vf_ld(L->field_0x110), m2 = vf_ld(L->field_0x120);
	vf_st(PL->field_0x220, rot3(m0, m1, m2, top));
	vf_st(PL->field_0x230, rot3(m0, m1, m2, bot));
	VF tr = xyz0(vf_ld(L->field_0x130));
	VF c = tr;
	vcross(c, tr, vf_ld(PL->field_0x220));
	c.v[3] = 0.0f;
	VF pb = vf_ld(PL->field_0x230);
	vadd(pb, pb, c, VXYZW);
	vf_st(PL->field_0x230, pb);
}

// 0x34f7c8 dyLinkYaUp
void dyLinkYaUp(OBobject *p1, int p2) {
	OBlink *L = p1->field_0x1d8;
	if (L->field_0x32c != nullptr) {
		VF ang, lin;
		float dot;
		link_parent_dv(p1, ang, lin, dot);
		L = p1->field_0x1d8;
		L->field_0x37c = -dot;
		link_finish_up(p1, p2, &ang, &lin, 0.0f);   // upper GPR bits from the caller on the PS2 (0 here)
		return;
	}
	if (L->field_0x330 != 0) {
		// a fixed joint at the root
		float dot = vdot3(vf_ld(L->field_0x300), vf_ld(L->field_0x230)) +
		            vdot3(vf_ld(L->field_0x310), vf_ld(L->field_0x220));
		L->field_0x37c = -dot;
		// w: $2 still holds the upper lanes of the 0x300 * 0x230 product (qmfc2 before the lw / mfc1)
		link_finish_up(p1, p2, nullptr, nullptr, vu0_mul(L->field_0x300[3], L->field_0x230[3]));
		return;
	}
	// the free base: solve I^A dv = -Y on a copy (Gaussian elimination, partial pivoting); dv at 0x280 / 0x290
	VF b0 = vf_zero(), b1 = vf_zero();       // w: upper GPR bits on the PS2 (0 here)
	vmuls(b0, vf_ld(L->field_0x220), -1.0f, VXYZ);
	vmuls(b1, vf_ld(L->field_0x230), -1.0f, VXYZ);
	VF A[12];
	float *IA[12] = {L->field_0x160, L->field_0x170, L->field_0x180, L->field_0x190, L->field_0x1a0, L->field_0x1b0,
	                 L->field_0x1c0, L->field_0x1d0, L->field_0x1e0, L->field_0x1f0, L->field_0x200, L->field_0x210};
	for (int j = 0; j < 12; j++)
		A[j] = vf_ld(IA[j]);
	L = p1->field_0x1d8;
	for (int k = 0; k < 6; k++) {
		float best = 0.0f;
		int piv = 0;
		for (int rr = k; rr < 6; rr++)
			if (best < __builtin_fabsf(*m6(A, rr, k))) {
				best = __builtin_fabsf(*m6(A, rr, k));
				piv = rr;
			}
		if (best < 1e-5f) {
			printf("\n\nGAUSSIAN ERROR!!!!!!!\n\n");
			return;
		}
		if (piv != k) {
			float inv = 1.0f / *m6(A, piv, k);
			*m6(A, piv, k) = *m6(A, k, k);
			float bp = *six(b0.v, b1.v, piv) * inv;
			*six(b0.v, b1.v, piv) = *six(b0.v, b1.v, k);
			*six(b0.v, b1.v, k) = bp;
			for (int c = k + 1; c < 6; c++) {
				float v = *m6(A, piv, c) * inv;
				*m6(A, piv, c) = *m6(A, k, c);
				*m6(A, k, c) = v;
			}
		}
		else {
			float inv = 1.0f / *m6(A, k, k);
			for (int c = k + 1; c < 6; c++)
				*m6(A, k, c) = *m6(A, k, c) * inv;
			*six(b0.v, b1.v, k) = *six(b0.v, b1.v, k) * inv;
		}
		for (int rr = k + 1; rr < 6; rr++) {
			float *br = six(b0.v, b1.v, rr);
			*br = *br - *six(b0.v, b1.v, k) * *m6(A, rr, k);
			float f = *m6(A, rr, k);
			for (int c = k + 1; c < 6; c++)
				*m6(A, rr, c) = *m6(A, rr, c) - *m6(A, k, c) * f;
		}
	}
	for (int i = 5; i >= 0; i--) {
		float sum = *six(b0.v, b1.v, i);
		for (int c = i + 1; c < 6; c++)
			sum = sum - *m6(A, i, c) * *six(L->field_0x280, L->field_0x290, c);
		*six(L->field_0x280, L->field_0x290, i) = sum;
	}
}

// 0x350348 dyMultiJointImpulseResponse
void dyMultiJointImpulseResponse(OBobject *p1, float p2) {
	OBlink *L = p1->field_0x1d8;
	OBmulti *multi = L->field_0x324;
	OBobject *chain[200];
	int count = -1;
	if (L->field_0x32c != nullptr) {
		zero16(L->field_0x230);
		zero16(L->field_0x220);
		L = p1->field_0x1d8;
		chain[0] = L->field_0x32c;
		joint_bias_to_parent(p1, chain[0], p2 * L->field_0x370);
		count = chain_down(chain, 0);
	}
	for (int i = 0; i < multi->field_0x0; i++) {
		if (count >= 0 && multi->field_0x28[i] == chain[count])
			count--;
		else {
			OBlink *LL = multi->field_0x28[i]->field_0x1d8;
			zero16(LL->field_0x230);
			zero16(LL->field_0x220);
		}
		if (multi->field_0x28[i] == p1)
			dyLinkJointImpulseUp(multi->field_0x28[i], p2, 0);
		else
			dyLinkYaUp(multi->field_0x28[i], 0);
		OBlink *LL = multi->field_0x28[i]->field_0x1d8;
		if (LL->field_0x330 != 0)
			multi->field_0x24[i] = multi->field_0x24[i] + LL->field_0x37c;
		else
			free_base_dv(multi->field_0x28[0]);
	}
	obMultiVelocity(multi);
}

// 0x350768 dyMultiJointDvResponse
void dyMultiJointDvResponse(OBobject *p1, float p2) {
	OBlink *L = p1->field_0x1d8;
	zero16(L->field_0x230);
	zero16(L->field_0x220);
	L = p1->field_0x1d8;
	if (L->field_0x32c != nullptr) {
		OBobject *chain[200];
		chain[0] = L->field_0x32c;
		joint_bias_to_parent(p1, chain[0], L->field_0x370);
		int count = chain_down(chain, 0);
		for (int i = count; i >= 0; i--)
			dyLinkYaUp(chain[i], 0);
	}
	dyLinkJointImpulseUp(p1, 1.0f, 0);
	float f = p2 / p1->field_0x1d8->field_0x37c;
	if (500000.0f < __builtin_fabsf(f))
		phAddItemToLog((char *)"MB error", 8);
	else
		dyMultiJointImpulseResponse(p1, f);
}

// 0x350948 dyLinkJointImpulseUp
void dyLinkJointImpulseUp(OBobject *p1, float p2, int p3) {
	OBlink *L = p1->field_0x1d8;
	if (L->field_0x32c == nullptr) {
		L->field_0x37c = p2 * L->field_0x370;
		link_finish_up(p1, p3, nullptr, nullptr, 0.0f);   // upper GPR bits from the caller on the PS2 (0 here)
		return;
	}
	VF ang, lin;
	float dot;
	link_parent_dv(p1, ang, lin, dot);
	L = p1->field_0x1d8;
	float w = vu0_mul(L->field_0x220[3], L->field_0x220[3]);   // $2 upper lanes: the 0x220 square (qmfc2)
	L->field_0x37c = p2 * L->field_0x370 - dot;
	link_finish_up(p1, p3, &ang, &lin, w);
}

// 0x350c20 dyMultiImpulseInit
void dyMultiImpulseInit(OBmulti *p1) {
	for (int i = 0; i < p1->field_0x0; i++)
		dyLinkIaInit(p1->field_0x28[i]);
	for (int i = p1->field_0x0 - 1; i >= 0; i--)
		dyLinkIaDown(p1->field_0x28[i]);
}
