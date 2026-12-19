// STATUS: PORTED untested: 0x34bf80(obAnalyticForce) 0x34c080(obSpringForce) 0x34d7e0(obPIDForce) (PS2 crashed on every input: OBlink.field_0x324 multi never valid) | all untested asm-reviewed line by line 2026-12-12
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/objects/dynamics/multidynamics.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/objects/dynamics/multidynamics.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_vec.h"

// v.xyz -> rows r0 * v.x + r1 * v.y + r2 * v.z (vmulax / vmadday / vmaddz .xyz); w = 0
static VF rot3(VF r0, VF r1, VF r2, VF v) {
	VF acc = v, r = v;
	vmulabc(acc, r0, v, 0, VXYZ);
	vmaddabc(acc, r1, v, 1, VXYZ);
	vmaddbc(r, acc, r2, v, 2, VXYZ);
	r.v[3] = 0.0f;
	return r;
}

// The parent's spatial velocity carried into p1's link frame (inlined in obLinkVelocity 0x34a8e0 and
// obSpringForce 0x34c080): the parent's (angular, linear) velocity, first into the parent's own frame when the
// parent is the free base (its link 0xc0..0xe0 rows), then by p1's link 0xc0..0xe0 rows; linear += t x angular
// with t = the link's 0xf0 translation. No parent: both zero.
static VF xyz0(VF v);
static void link_parent_vel(OBobject *p1, VF &ang, VF &lin) {
	OBobject *parent = p1->field_0x1d8->field_0x32c;
	if (parent == nullptr) {
		ang = vf_zero();
		lin = vf_zero();
		return;
	}
	OBlink *PL = parent->field_0x1d8;
	VF pw, pv;
	if (PL->field_0x330 == 0) {
		VF r0 = vf_ld(PL->field_0xc0), r1 = vf_ld(PL->field_0xd0), r2 = vf_ld(PL->field_0xe0);
		pw = rot3(r0, r1, r2, vf_ld(&parent->m_dynamics.field_0xd0));
		pv = rot3(r0, r1, r2, vf_ld(&parent->m_dynamics.field_0x10));
	}
	else {
		pw = vf_ld(&parent->m_dynamics.field_0xd0);
		pv = vf_ld(&parent->m_dynamics.field_0x10);
	}
	OBlink *L = p1->field_0x1d8;
	VF r0 = vf_ld(L->field_0xc0), r1 = vf_ld(L->field_0xd0), r2 = vf_ld(L->field_0xe0);
	ang = rot3(r0, r1, r2, pw);
	lin = rot3(r0, r1, r2, pv);
	VF t = xyz0(vf_ld(L->field_0xf0));   // vadd.xyz vf0+ (asm 0x34c1a8 obSpringForce, 0x34a9bc obLinkVelocity), w = 0
	VF c = t;
	vcross(c, t, ang);
	c.v[3] = 0.0f;
	vadd(lin, lin, c, VXYZW);
}

// q = (-xyz, w): conj built as vsub.xyz 0 - q then vmul.w 1 * q.w
static VF quat_conj(VF q) {
	const VF V0 = vf0();
	VF c = q;
	vsub(c, V0, q, VXYZ);
	vmul(c, V0, q, VW);
	return c;
}

// (r0 . s, r1 . s, r2 . s) with the asm's lane sums: x = (x + y) + z of r0 * s, y = (y + x) + z of r1 * s,
// z = (z + x) + y of r2 * s; w = r0.w * s.w (obMultiFeatherstone 0x34ccc0)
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

// r0 * s.x + r1 * s.y + r2 * s.z (xyz, ACC chain); w = r0.w
static VF cols_mul(VF r0, VF r1, VF r2, VF s) {
	VF acc = s, r = r0;
	vmulabc(acc, r0, s, 0, VXYZ);
	vmaddabc(acc, r1, s, 1, VXYZ);
	vmaddbc(r, acc, r2, s, 2, VXYZ);
	return r;
}

// (v.xyz, 0): vadd.xyz 0 + v then vsub.w 0 - 0
static VF xyz0(VF v) {
	VF r = vf_zero();
	vadds(r, v, 0.0f, VXYZ);
	return r;
}

// r0 * s.x + r1 * s.y + r2 * s.z (xyz, ACC chain); w = the destination register's old lane, passed in
static VF cols3(VF r0, VF r1, VF r2, VF s, float w) {
	VF r = cols_mul(r0, r1, r2, s);
	r.v[3] = w;
	return r;
}

// element (r, c) of the 6x6 articulated inertia: column c is quadword c of 0x160..0x1b0 (rows 0..2) and of
// 0x1c0..0x210 (rows 3..5), the row picks the lane (obLinkIterateUp 0x34c270)
static float *ia_elem(OBlink *L, int r, int c) {
	float *rows[12] = {L->field_0x160, L->field_0x170, L->field_0x180, L->field_0x190, L->field_0x1a0,
	                   L->field_0x1b0, L->field_0x1c0, L->field_0x1d0, L->field_0x1e0, L->field_0x1f0,
	                   L->field_0x200, L->field_0x210};
	return &rows[(r >= 3 ? 6 : 0) + c][r % 3];
}

// element i of a spatial vector kept as two quadwords (lanes 0..2 of lo, then of hi)
static float *six(float *lo, float *hi, int i) {
	return i < 3 ? &lo[i] : &hi[i - 3];
}

// a = S qdd + c (+ the parent's acceleration) at 0x280 / 0x290, only for a link with children
// (obLinkIterateUp 0x34c270; w of S qdd: upper GPR bits on the PS2, 0 here)
static void link_joint_accel(OBobject *p1, const VF *pang, const VF *plin) {
	OBlink *L = p1->field_0x1d8;
	if (L->field_0x338 <= 0)
		return;
	float acc = L->field_0x37c;
	VF a = vf_zero(), l = vf_zero();
	vmuls(a, vf_ld(L->field_0x260), acc, VXYZ);
	vmuls(l, vf_ld(L->field_0x270), acc, VXYZ);
	vf_st(L->field_0x290, l);
	vf_st(L->field_0x280, a);
	L = p1->field_0x1d8;
	a = vf_ld(L->field_0x280);
	l = vf_ld(L->field_0x290);
	vadd(a, a, vf_ld(L->field_0x240), VXYZW);
	vadd(l, l, vf_ld(L->field_0x250), VXYZW);
	vf_st(L->field_0x280, a);
	vf_st(L->field_0x290, l);
	if (pang == nullptr)
		return;
	L = p1->field_0x1d8;
	a = vf_ld(L->field_0x280);
	vadd(a, a, *pang, VXYZW);
	vf_st(L->field_0x280, a);
	l = vf_ld(L->field_0x290);
	vadd(l, l, *plin, VXYZW);
	vf_st(L->field_0x290, l);
}

// 0x34a308 obLinkPosition
void obLinkPosition(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	float *m = &p1->field_0x10;               // the object's 4x4 transform, rows at 0x10 / 0x20 / 0x30 / 0x40
	DYdynamics *dyn = &p1->m_dynamics;
	VF r0, r1, r2;
	if (L->field_0x330 == 0) {
		// the free base: its rotation matrix from its quaternion, its transform from the link's
		quat_rows(vf_ld(&dyn->field_0x20), r0, r1, r2);
		vf_st(&dyn->field_0x70, r0);
		vf_st(&dyn->field_0x80, r1);
		vf_st(&dyn->field_0x90, r2);
		memcpy(m, L->field_0x100, 16);
		memcpy(m + 4, L->field_0x110, 16);
		memcpy(m + 8, L->field_0x120, 16);
		memcpy(m + 12, L->field_0x130, 16);
		return;
	}
	OBobject *parent = L->field_0x32c;
	if (parent != nullptr) {
		float *pm = &parent->field_0x10;
		VF c0 = vf_ld(pm), c1 = vf_ld(pm + 4), c2 = vf_ld(pm + 8), c3 = vf_ld(pm + 12);
		VF x0 = m4_mul(c0, c1, c2, c3, vf_ld(L->field_0x100));
		VF x1 = m4_mul(c0, c1, c2, c3, vf_ld(L->field_0x110));
		VF x2 = m4_mul(c0, c1, c2, c3, vf_ld(L->field_0x120));
		VF x3 = m4_mul(c0, c1, c2, c3, vf_ld(L->field_0x130));
		vf_st(m, x0);
		vf_st(m + 4, x1);
		vf_st(m + 8, x2);
		vf_st(m + 12, x3);
	}
	else {
		memcpy(m, L->field_0x100, 16);
		memcpy(m + 4, L->field_0x110, 16);
		memcpy(m + 8, L->field_0x120, 16);
		memcpy(m + 12, L->field_0x130, 16);
	}
	// position = the translation row (w 0)
	dyn->field_0x0 = vu0_add(0.0f, m[12]);   // vadd vf0+ (asm 0x34a56c)
	dyn->field_0x4 = vu0_add(0.0f, m[13]);
	dyn->field_0x8 = vu0_add(0.0f, m[14]);
	dyn->field_0xc = 0.0f;
	_dyWakeUp(dyn);
	// orientation = the quaternion of the rotation rows, normalised (FPU rsqrt.s), then its matrix
	float rm[3][4];
	memcpy(rm[0], m, 16);
	memcpy(rm[1], m + 4, 16);
	memcpy(rm[2], m + 8, 16);
	float qa[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	mat_to_quat(qa, rm);
	VF q = vf_ld(qa), sq;
	vmul(sq, q, q, VXYZW);
	vaddbc(sq, sq, sq, 1, VX);
	vaddbc(sq, sq, sq, 2, VX);
	vaddbc(sq, sq, sq, 3, VX);
	float inv = 1.0f / __builtin_sqrtf(sq.v[0]);
	vmuls(q, q, inv, VXYZW);
	vf_st(&dyn->field_0x20, q);
	quat_rows(q, r0, r1, r2);
	vf_st(&dyn->field_0x70, r0);
	vf_st(&dyn->field_0x80, r1);
	vf_st(&dyn->field_0x90, r2);
}

// 0x34a8e0 obLinkVelocity
void obLinkVelocity(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	OBmulti *multi = L->field_0x324;
	int idx = L->field_0x328;
	if (L->field_0x330 == 0)
		return;
	VF ang, lin;
	link_parent_vel(p1, ang, lin);
	L = p1->field_0x1d8;
	// the joint's own contribution. Its w lanes are the upper bits of the GPR the joint velocity went through:
	// for a revolute joint whose parent is a joint link, the parent's angular velocity w lane (lq before the
	// mfc1); otherwise caller bits (0 here)
	VF jang = vf_zero(), jlin = vf_zero();
	if (L->field_0x330 == 1) {
		OBobject *parent = L->field_0x32c;
		float w = 0.0f;
		if (parent != nullptr && parent->field_0x1d8->field_0x330 != 0)
			w = (&parent->m_dynamics.field_0xd0)[3];
		float vel = multi->field_0x24[idx];
		jang = vf_make(0.0f, 0.0f, 0.0f, w);
		jlin = vf_make(0.0f, 0.0f, 0.0f, w);
		vmuls(jang, xyz0(vf_ld(L->field_0xa0)), vel, VXYZ);
		vmuls(jlin, vf_ld(L->field_0x140), vel, VXYZ);
	}
	else if (L->field_0x330 == 2) {
		float vel = multi->field_0x24[idx];
		vmuls(jlin, xyz0(vf_ld(L->field_0xa0)), vel, VXYZ);
	}
	// other joint kinds: uninitialised stack on the PS2 (zero here)
	vadd(ang, ang, jang, VXYZW);
	vadd(lin, lin, jlin, VXYZW);
	vf_st(&p1->m_dynamics.field_0xd0, ang);
	vf_st(&p1->m_dynamics.field_0x10, lin);
}

// 0x34aac0 obLinkInit
void obLinkInit(OBobject *p1) {
	DYdynamics *dyn = &p1->m_dynamics;
	VF q = vf_ld(&dyn->field_0x20);
	VF qc = quat_conj(q);
	VF qq = q;                                // 0 - (0 - q.xyz), w = 1 * q.w
	{
		const VF V0 = vf0();
		vsub(qq, V0, qc, VXYZ);
		vmul(qq, V0, qc, VW);
	}
	// the external force (-m * gravity term at 0x60 - force at 0x40) into the body frame: q* (f, 0) q
	VF f = vf_ld(&dyn->field_0x60);
	vmuls(f, f, -dyn->field_0x140, VXYZ);
	vsub(f, f, vf_ld(&dyn->field_0x40), VXYZ);
	f.v[3] = 0.0f;
	VF fb = quat_mul(quat_mul(qc, f), qq);
	fb.v[3] = 0.0f;
	// body-frame angular velocity (the free base keeps it in the world frame)
	VF w;
	if (p1->field_0x1d8->field_0x330 == 0) {
		VF ww = vf_ld(&dyn->field_0xd0);
		ww.v[3] = 0.0f;
		w = quat_mul(quat_mul(qc, ww), qq);
		w.v[3] = 0.0f;
	}
	else
		w = vf_ld(&dyn->field_0xd0);
	// torque at 0x50 to the world frame (q (t, 0) q*), plus the gyroscopic term w x I w
	VF t = vf_ld(&dyn->field_0x50);
	t.v[3] = 0.0f;
	VF tw = quat_mul(quat_mul(q, t), qc);
	tw.v[3] = 0.0f;
	VF i0 = vf_make(dyn->field_0xf0, 0.0f, 0.0f, 0.0f), i1 = vf_make(0.0f, dyn->field_0xf4, 0.0f, 0.0f),
	   i2 = vf_make(0.0f, 0.0f, dyn->field_0xf8, 0.0f);
	VF iw = rot3(i0, i1, i2, w);
	VF g = w;
	vcross(g, w, iw);
	g.v[3] = 0.0f;
	VF bias = g;
	vadd(bias, g, tw, VXYZW);
	OBlink *L = p1->field_0x1d8;
	vf_st(L->field_0x220, fb);
	vf_st(L->field_0x230, bias);
	// the 6x6 articulated inertia starts as the body's own: [[0, m 1], [I, 0]]
	float mass = p1->m_dynamics.field_0x140;
	L = p1->field_0x1d8;
	memset(L->field_0x160, 0, 16);
	memset(L->field_0x170, 0, 16);
	memset(L->field_0x180, 0, 16);
	VF e0 = vf_make(1.0f, 0.0f, 0.0f, 0.0f), e1 = vf_make(0.0f, 1.0f, 0.0f, 0.0f), e2 = vf_make(0.0f, 0.0f, 1.0f, 0.0f);
	vmuls(e0, e0, mass, VXYZ);
	vmuls(e1, e1, mass, VXYZ);
	vmuls(e2, e2, mass, VXYZ);
	vf_st(L->field_0x190, e0);
	vf_st(L->field_0x1a0, e1);
	vf_st(L->field_0x1b0, e2);
	vf_st(L->field_0x1c0, i0);
	vf_st(L->field_0x1d0, i1);
	vf_st(L->field_0x1e0, i2);
	memset(L->field_0x1f0, 0, 16);
	memset(L->field_0x200, 0, 16);
	memset(L->field_0x210, 0, 16);
	// the velocity-product (Coriolis) terms at 0x240 (angular) / 0x250 (linear)
	L = p1->field_0x1d8;
	OBobject *parent = L->field_0x32c;
	if (parent == nullptr) {
		if (L->field_0x330 == 1) {
			float vel = L->field_0x324->field_0x24[L->field_0x328];
			memset(L->field_0x240, 0, 16);
			VF c = vf_ld(L->field_0x150);
			vmuls(c, c, vel * vel, VXYZ);
			c.v[3] = 0.0f;
			vf_st(L->field_0x250, c);
		}
		else if (L->field_0x330 == 2) {
			memset(L->field_0x250, 0, 16);
			memset(L->field_0x240, 0, 16);
		}
		return;
	}
	OBlink *PL = parent->field_0x1d8;
	int idx = L->field_0x328;
	OBmulti *multi = L->field_0x324;
	VF pw;
	if (PL->field_0x330 == 0)
		pw = rot3(vf_ld(PL->field_0xc0), vf_ld(PL->field_0xd0), vf_ld(PL->field_0xe0),
		          vf_ld(&parent->m_dynamics.field_0xd0));
	else
		pw = vf_ld(&parent->m_dynamics.field_0xd0);
	L = p1->field_0x1d8;
	VF om = rot3(vf_ld(L->field_0xc0), vf_ld(L->field_0xd0), vf_ld(L->field_0xe0), pw);
	float vel = multi->field_0x24[idx];
	VF axv = vf_ld(L->field_0xa0);
	vmuls(axv, axv, vel, VXYZ);
	axv.v[3] = 0.0f;
	VF nt = vf_ld(L->field_0xf0);
	vmuls(nt, nt, -1.0f, VXYZ);
	nt.v[3] = 0.0f;
	if (L->field_0x330 == 1) {
		VF a = axv, b = nt, c = nt;
		vcross(a, om, axv);
		vf_st(L->field_0x240, a);
		vcross(b, om, nt);
		b.v[3] = 0.0f;
		vcross(c, om, b);
		c.v[3] = 0.0f;
		vf_st(L->field_0x250, c);
		L = p1->field_0x1d8;
		VF arm = vf_ld(L->field_0x140), ca = arm, s = vf_zero();
		vcross(ca, om, arm);
		vmuls(s, ca, vel + vel, VXYZ);
		VF lin = vf_ld(L->field_0x250);
		vadd(lin, lin, s, VXYZW);
		vf_st(L->field_0x250, lin);
		L = p1->field_0x1d8;
		VF sq = vf_zero();
		vmuls(sq, vf_ld(L->field_0x150), vel * vel, VXYZ);
		lin = vf_ld(L->field_0x250);
		vadd(lin, lin, sq, VXYZW);
		vf_st(L->field_0x250, lin);
	}
	else if (L->field_0x330 == 2) {
		VF b = nt, c = nt, d = axv;
		vcross(b, om, nt);
		vcross(c, om, b);
		memset(L->field_0x250, 0, 16);
		memset(L->field_0x240, 0, 16);
		vcross(d, om, axv);
		vf_st(L->field_0x250, c);
		VF s = vf_zero();
		vmuls(s, d, 2.0f, VXYZ);
		vadd(c, c, s, VXYZW);
		vf_st(L->field_0x250, c);
	}
}

// 0x34b098 obLinkIterateDown
void obLinkIterateDown(OBobject *p1) {
	const VF V0 = vf0();
	OBlink *L = p1->field_0x1d8;
	OBobject *parent = L->field_0x32c;
	if (parent == nullptr)
		return;
	// h = I^A S (column form), the 8-float vector (a0, a1)
	VF S0 = vf_ld(L->field_0x260), S1 = vf_ld(L->field_0x270);
	VF a0 = cols3(vf_ld(L->field_0x160), vf_ld(L->field_0x170), vf_ld(L->field_0x180), S0, L->field_0x160[3]);
	VF t = cols3(vf_ld(L->field_0x190), vf_ld(L->field_0x1a0), vf_ld(L->field_0x1b0), S1, L->field_0x190[3]);
	vadd(a0, a0, t, VXYZW);
	VF a1 = cols3(vf_ld(L->field_0x1c0), vf_ld(L->field_0x1d0), vf_ld(L->field_0x1e0), vf_ld(L->field_0x260),
	              L->field_0x1c0[3]);
	t = cols3(vf_ld(L->field_0x1f0), vf_ld(L->field_0x200), vf_ld(L->field_0x210), vf_ld(L->field_0x270),
	          L->field_0x1f0[3]);
	vadd(a1, a1, t, VXYZW);
	// P = h U^T (FPU products) as 12 rows; their w lanes are never written (stale stack on the PS2, 0 here)
	float hv[6] = {a0.v[0], a0.v[1], a0.v[2], a1.v[0], a1.v[1], a1.v[2]};
	float uv[6] = {L->field_0x2a0[0], L->field_0x2a0[1], L->field_0x2a0[2],
	               L->field_0x2b0[0], L->field_0x2b0[1], L->field_0x2b0[2]};
	VF P[12];
	for (int j = 0; j < 12; j++)
		P[j] = vf_zero();
	for (int r = 0; r < 6; r++)
		for (int c = 0; c < 6; c++) {
			float u = uv[c < 3 ? c + 3 : c - 3];
			if (r < 3)
				P[c].v[r] = hv[r] * u;
			else
				P[6 + c].v[r - 3] = hv[r] * u;
		}
	// Ia = I^A - h U^T / d
	L = p1->field_0x1d8;
	float s = -L->field_0x370;
	float *IA[12] = {L->field_0x160, L->field_0x170, L->field_0x180, L->field_0x190, L->field_0x1a0, L->field_0x1b0,
	                 L->field_0x1c0, L->field_0x1d0, L->field_0x1e0, L->field_0x1f0, L->field_0x200, L->field_0x210};
	VF R[12];
	for (int j = 0; j < 12; j++) {
		vmuls(P[j], P[j], s, VXYZ);
		vadd(R[j], P[j], vf_ld(IA[j]), VXYZW);
	}
	// X = the rotation rows of the link's 0x100 transform (w 0) and its transpose T
	VF x0 = xyz0(vf_ld(L->field_0x100)), x1 = xyz0(vf_ld(L->field_0x110)), x2 = xyz0(vf_ld(L->field_0x120));
	VF T0 = vf_make(x0.v[0], x1.v[0], x2.v[0], 0.0f), T1 = vf_make(x0.v[1], x1.v[1], x2.v[1], 0.0f),
	   T2 = vf_make(x0.v[2], x1.v[2], x2.v[2], 0.0f);
	// A_j = X R_j; the dest w lanes follow the PS2 registers (unknown ones 0)
	VF A0 = cols3(x0, x1, x2, R[0], 0.0f), A1 = cols3(x0, x1, x2, R[1], 0.0f), A2 = cols3(x0, x1, x2, R[2], 0.0f);
	VF A3 = cols3(x0, x1, x2, R[3], 0.0f), A4 = cols3(x0, x1, x2, R[4], R[4].v[3]);
	VF A5 = cols3(x0, x1, x2, R[5], R[5].v[3]), A6 = cols3(x0, x1, x2, R[6], R[6].v[3]);
	VF A7 = cols3(x0, x1, x2, R[7], 0.0f), A8 = cols3(x0, x1, x2, R[8], 0.0f);
	// B = [A0 A1 A2] T, C = [A3 A4 A5] T, D = [A6 A7 A8] T
	VF B0 = cols3(A0, A1, A2, T0, A0.v[3]), B1 = cols3(A0, A1, A2, T1, 0.0f), B2 = cols3(A0, A1, A2, T2, A0.v[3]);
	VF C0 = cols3(A3, A4, A5, T0, A2.v[3]), C1 = cols3(A3, A4, A5, T1, A1.v[3]), C2 = cols3(A3, A4, A5, T2, A3.v[3]);
	VF D0 = cols3(A6, A7, A8, T0, 0.0f), D2 = cols3(A6, A7, A8, T2, 0.0f), D1 = cols3(A6, A7, A8, T1, 0.0f);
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
	VF Ft0 = vf_make(F0.v[0], F1.v[0], F2.v[0], F0.v[3]), Ft1 = vf_make(F0.v[1], F1.v[1], F2.v[1], F1.v[3]),
	   Ft2 = vf_make(F0.v[2], F1.v[2], F2.v[2], F2.v[3]);
	VF H0 = cols3(K0, K1, K2, B0, B0.v[3]), H2 = cols3(K0, K1, K2, B2, B2.v[3]), H1 = cols3(K0, K1, K2, B1, 0.0f);
	VF J0 = cols3(K0, K1, K2, E0, E0.v[3]), J1 = cols3(K0, K1, K2, E1, E1.v[3]), J2 = cols3(K0, K1, K2, E2, 0.0f);
	VF Ht0 = vf_make(H0.v[0], H1.v[0], H2.v[0], H0.v[3]), Ht1 = vf_make(H0.v[1], H1.v[1], H2.v[1], H1.v[3]),
	   Ht2 = vf_make(H0.v[2], H1.v[2], H2.v[2], H2.v[3]);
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
	// the parent's articulated inertia += X^T Ia X (spatial transform)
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
	// the parent's bias force += X^T (Ia c + p + h (Q - S.(I^A c + p)) / d)
	L = p1->field_0x1d8;
	float f = (L->field_0x378 - L->field_0x374) * L->field_0x370;
	VF z0 = vf_zero(), z1 = vf_zero();       // w: upper GPR bits on the PS2 (0 here)
	vmuls(z1, a1, f, VXYZ);
	vmuls(z0, a0, f, VXYZ);
	vadd(z0, z0, vf_ld(L->field_0x2c0), VXYZW);
	vadd(z1, z1, vf_ld(L->field_0x2d0), VXYZW);
	vadd(z0, z0, vf_ld(L->field_0x220), VXYZW);
	vadd(z1, z1, vf_ld(L->field_0x230), VXYZW);
	VF m0 = vf_ld(L->field_0x100), m1 = vf_ld(L->field_0x110), m2 = vf_ld(L->field_0x120);
	VF pa = rot3(m0, m1, m2, z0);
	VF pl = rot3(m0, m1, m2, z1);
	VF tt = xyz0(vf_ld(L->field_0x130));
	VF c = tt;
	vcross(c, tt, pa);
	c.v[3] = 0.0f;
	vadd(pl, pl, c, VXYZW);
	PL = parent->field_0x1d8;
	VF ba = vf_ld(PL->field_0x220);
	vadd(ba, ba, pa, VXYZW);
	VF bl = vf_ld(PL->field_0x230);
	vf_st(PL->field_0x220, ba);
	vadd(bl, bl, pl, VXYZW);
	vf_st(PL->field_0x230, bl);
	(void)V0;
}

// 0x34bf80 obAnalyticForce
float obAnalyticForce(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	OBmulti *multi = L->field_0x324;
	int idx = L->field_0x328;
	float err = L->field_0x384 - multi->field_0x20[idx];
	float vel = multi->field_0x24[idx];
	float k = (0.0f < err) ? L->field_0x388 : L->field_0x38c;
	float f = err * k;
	float k2 = k + k;
	f = f - vel;
	k2 = k2 * f;
	float d1 = vdot3(vf_ld(L->field_0x260), vf_ld(L->field_0x230));
	k2 = k2 / L->field_0x370;
	float d2 = vdot3(vf_ld(L->field_0x270), vf_ld(L->field_0x220));
	float sum = k2 + (d1 + d2);
	if (L->field_0x398 != 0.0f) {
		L->field_0x398 = 0.0f;
		L->field_0x390 = L->field_0x390 * 0.25f;
	}
	float gain = L->field_0x390 + 0.05f;
	gain = (gain < 1.0f) ? gain : 1.0f;       // min.s
	L->field_0x390 = gain;
	return -(sum * gain);
}

// 0x34c080 obSpringForce
float obSpringForce(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	OBmulti *multi = L->field_0x324;
	int idx = L->field_0x328;
	float f = (multi->field_0x20[idx] - L->field_0x360) * L->field_0x350;
	float d = multi->field_0x24[idx] * L->field_0x354;
	float force = f + d;
	if (!(0.0f < L->field_0x368))
		return force;
	VF arm = vf_ld(L->field_0x140);
	VF lin = vf_zero();
	if (L->field_0x32c != nullptr) {
		VF ang;
		link_parent_vel(p1, ang, lin);
	}
	// PS2: the w lane of the stacked vector is stale stack, but only x / y / z are summed
	float speed = __builtin_sqrtf(vdot3(lin, lin));
	if (!(10.0f < speed))
		return force;
	float s = (speed - 10.0f) / speed;
	float along = vdot3(lin, arm) * s;
	along = along * p1->field_0x1d8->field_0x368;
	along = along * __builtin_fabsf(along);
	return force + along;
}

// 0x34c270 obLinkIterateUp
void obLinkIterateUp(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	OBobject *parent = L->field_0x32c;
	if (parent == nullptr) {
		if (L->field_0x330 == 0) {
			// the free base: solve I^A a = -bias in place (Gaussian elimination, partial pivoting); a at 0x280/0x290
			VF n0 = vf_zero(), n1 = vf_zero();   // w: upper GPR bits on the PS2 (0 here)
			vmuls(n0, vf_ld(L->field_0x220), -1.0f, VXYZ);
			vmuls(n1, vf_ld(L->field_0x230), -1.0f, VXYZ);
			vf_st(L->field_0x230, n1);
			vf_st(L->field_0x220, n0);
			L = p1->field_0x1d8;
			for (int k = 0; k < 6; k++) {
				float best = 0.0f;
				int piv = 0;
				for (int r = k; r < 6; r++)
					if (best < __builtin_fabsf(*ia_elem(L, r, k))) {
						best = __builtin_fabsf(*ia_elem(L, r, k));
						piv = r;
					}
				if (best < 1e-5f)
					return;
				if (piv != k) {
					float inv = 1.0f / *ia_elem(L, piv, k);
					*ia_elem(L, piv, k) = *ia_elem(L, k, k);
					float bp = *six(L->field_0x220, L->field_0x230, piv) * inv;
					*six(L->field_0x220, L->field_0x230, piv) = *six(L->field_0x220, L->field_0x230, k);
					*six(L->field_0x220, L->field_0x230, k) = bp;
					for (int c = k + 1; c < 6; c++) {
						float v = *ia_elem(L, piv, c) * inv;
						*ia_elem(L, piv, c) = *ia_elem(L, k, c);
						*ia_elem(L, k, c) = v;
					}
				}
				else {
					float inv = 1.0f / *ia_elem(L, k, k);
					for (int c = k + 1; c < 6; c++)
						*ia_elem(L, k, c) = *ia_elem(L, k, c) * inv;
					*six(L->field_0x220, L->field_0x230, k) = *six(L->field_0x220, L->field_0x230, k) * inv;
				}
				for (int r = k + 1; r < 6; r++) {
					float *br = six(L->field_0x220, L->field_0x230, r);
					*br = *br - *six(L->field_0x220, L->field_0x230, k) * *ia_elem(L, r, k);
					float f = *ia_elem(L, r, k);
					for (int c = k + 1; c < 6; c++)
						*ia_elem(L, r, c) = *ia_elem(L, r, c) - *ia_elem(L, k, c) * f;
				}
			}
			for (int i = 5; i >= 0; i--) {
				float sum = *six(L->field_0x220, L->field_0x230, i);
				for (int c = i + 1; c < 6; c++)
					sum = sum - *ia_elem(L, i, c) * *six(L->field_0x280, L->field_0x290, c);
				*six(L->field_0x280, L->field_0x290, i) = sum;
			}
			return;
		}
		// a fixed joint at the root: qdd = (Q - S.p) / d, a = S qdd + c (only when it has children)
		L->field_0x37c = L->field_0x378;
		L = p1->field_0x1d8;
		L->field_0x37c = L->field_0x37c - L->field_0x374;
		L = p1->field_0x1d8;
		L->field_0x37c = L->field_0x37c * L->field_0x370;
		link_joint_accel(p1, nullptr, nullptr);
		return;
	}
	// the parent's acceleration into this link's frame
	OBlink *PL = parent->field_0x1d8;
	VF r0 = vf_ld(L->field_0xc0), r1 = vf_ld(L->field_0xd0), r2 = vf_ld(L->field_0xe0);
	VF ang = rot3(r0, r1, r2, vf_ld(PL->field_0x280));
	VF lin = rot3(r0, r1, r2, vf_ld(PL->field_0x290));
	VF t = xyz0(vf_ld(L->field_0xf0));
	VF c = t;
	vcross(c, t, ang);
	c.v[3] = 0.0f;
	vadd(lin, lin, c, VXYZW);
	L->field_0x37c = L->field_0x378;
	L = p1->field_0x1d8;
	float d1 = vdot3(vf_ld(L->field_0x2a0), lin);
	float d2 = vdot3(vf_ld(L->field_0x2b0), ang);
	L->field_0x37c = L->field_0x37c - (d1 + d2);
	L = p1->field_0x1d8;
	L->field_0x37c = L->field_0x37c - L->field_0x374;
	L = p1->field_0x1d8;
	L->field_0x37c = L->field_0x37c * L->field_0x370;
	link_joint_accel(p1, &ang, &lin);
}

// 0x34ccc0 obMultiFeatherstone
void obMultiFeatherstone(OBmulti *p1) {
	for (int i = 0; i < p1->field_0x0; i++)
		obLinkVelocity(p1->field_0x28[i]);
	for (int i = 0; i < p1->field_0x0; i++)
		obLinkInit(p1->field_0x28[i]);
	for (int i = p1->field_0x0 - 1; i >= 0; i--) {
		OBlink *L = p1->field_0x28[i]->field_0x1d8;
		// U = I^A S (0x2a0 linear, 0x2b0 angular half), S = (0x260, 0x270)
		VF s1 = vf_ld(L->field_0x270), s0 = vf_ld(L->field_0x260);
		VF ub = rows_dot(vf_ld(L->field_0x160), vf_ld(L->field_0x170), vf_ld(L->field_0x180), s1);
		vf_st(L->field_0x2b0, ub);
		VF t = rows_dot(vf_ld(L->field_0x1c0), vf_ld(L->field_0x1d0), vf_ld(L->field_0x1e0), s0);
		ub = vf_ld(L->field_0x2b0);
		vadd(ub, ub, t, VXYZW);
		vf_st(L->field_0x2b0, ub);
		VF ut = rows_dot(vf_ld(L->field_0x190), vf_ld(L->field_0x1a0), vf_ld(L->field_0x1b0), vf_ld(L->field_0x270));
		vf_st(L->field_0x2a0, ut);
		t = rows_dot(vf_ld(L->field_0x1f0), vf_ld(L->field_0x200), vf_ld(L->field_0x210), vf_ld(L->field_0x260));
		vadd(ut, ut, t, VXYZW);
		vf_st(L->field_0x2a0, ut);
		// 1 / (S . U)
		L = p1->field_0x28[i]->field_0x1d8;
		float d1 = vdot3(vf_ld(L->field_0x2a0), vf_ld(L->field_0x270));
		float d0 = vdot3(vf_ld(L->field_0x2b0), vf_ld(L->field_0x260));
		L->field_0x370 = 1.0f / (d1 + d0);
		// I^A c (c = the velocity-product terms 0x240 / 0x250) into 0x2c0 / 0x2d0
		L = p1->field_0x28[i]->field_0x1d8;
		VF ca = vf_ld(L->field_0x240);
		VF a = cols_mul(vf_ld(L->field_0x160), vf_ld(L->field_0x170), vf_ld(L->field_0x180), ca);
		vf_st(L->field_0x2c0, a);
		VF cl = vf_ld(L->field_0x250);
		VF b = cols_mul(vf_ld(L->field_0x190), vf_ld(L->field_0x1a0), vf_ld(L->field_0x1b0), cl);
		vadd(a, a, b, VXYZW);
		vf_st(L->field_0x2c0, a);
		a = cols_mul(vf_ld(L->field_0x1c0), vf_ld(L->field_0x1d0), vf_ld(L->field_0x1e0), ca);
		vf_st(L->field_0x2d0, a);
		cl = vf_ld(L->field_0x250);
		b = cols_mul(vf_ld(L->field_0x1f0), vf_ld(L->field_0x200), vf_ld(L->field_0x210), cl);
		VF a2 = vf_ld(L->field_0x2d0);
		vadd(a2, a2, b, VXYZW);
		vf_st(L->field_0x2d0, a2);
		// S . (I^A c + bias)
		L = p1->field_0x28[i]->field_0x1d8;
		VF z0 = vf_ld(L->field_0x2c0), z1 = vf_ld(L->field_0x2d0);
		vadd(z0, z0, vf_ld(L->field_0x220), VXYZW);
		vadd(z1, z1, vf_ld(L->field_0x230), VXYZW);
		L = p1->field_0x28[i]->field_0x1d8;
		float e0 = vdot3(vf_ld(L->field_0x260), z1);
		float e1 = vdot3(vf_ld(L->field_0x270), z0);
		L->field_0x374 = e0 + e1;
		// the joint's driving force
		OBobject *o = p1->field_0x28[i];
		float force;
		switch (o->field_0x1d8->field_0x380) {
		case 0:
			force = obSpringForce(o);
			break;
		case 1:
			force = obPIDForce(o);
			break;
		case 2:
			force = obAnalyticForce(o);
			break;
		default:
			force = 0.0f;
			break;
		}
		p1->field_0x28[i]->field_0x1d8->field_0x378 = -force;
		obLinkIterateDown(p1->field_0x28[i]);
	}
	for (int i = 0; i < p1->field_0x0; i++)
		obLinkIterateUp(p1->field_0x28[i]);
}

// 0x34d0f8 obMultiForward
void obMultiForward(OBmulti *p1, float p2) {
	if (p1->field_0x8 != 0) {
		obMultiFeatherstone(p1);
		p1->field_0x8 = 0;
	}
	else
		p1->field_0x8 = 1;
	OBobject *base = p1->field_0x28[0];
	OBlink *BL = base->field_0x1d8;
	int first = 0;
	if (BL->field_0x330 == 0) {
		DYdynamics *dyn = &base->m_dynamics;
		first = 1;
		if (dyn->field_0x144 == 0x78) {
			// asleep: stop the base, every joint asleep with no velocity
			memset(&dyn->field_0xd0, 0, 16);
			memset(&dyn->field_0x30, 0, 16);
			memset(&dyn->field_0x10, 0, 16);
			for (int i = 1; i < p1->field_0x0; i++) {
				p1->field_0x28[i]->m_dynamics.field_0x144 = 0x78;
				p1->field_0x24[i] = 0.0f;
			}
			return;
		}
		for (int i = 0; i < p1->field_0x0; i++)
			p1->field_0x28[i]->m_dynamics.field_0x144 = 0x65;
		// integrate the free base: accelerations 0x280 (angular) / 0x290 (linear) in its body frame go to the
		// world frame (q a q*). PS2: the w lanes of the dt-scaled terms are upper GPR bits (taken as 0 here)
		VF w = vf_ld(&dyn->field_0xd0);
		w.v[3] = 0.0f;
		VF q = vf_ld(&dyn->field_0x20);
		VF la = vf_ld(BL->field_0x290), aa = vf_ld(BL->field_0x280);
		la.v[3] = 0.0f;
		aa.v[3] = 0.0f;
		VF wq = quat_mul(w, q);
		VF tla = quat_mul(q, la), taa = quat_mul(q, aa);
		VF qc = quat_conj(q);
		VF qdot = wq;
		vmuls(qdot, wq, 0.5f, VXYZW);
		VF dq = qdot;
		vmuls(dq, qdot, p2, VXYZW);
		VF lacc = quat_mul(tla, qc);
		lacc.v[3] = 0.0f;
		VF nq = q;
		vadd(nq, q, dq, VXYZW);
		VF aacc = quat_mul(taa, qc);
		aacc.v[3] = 0.0f;
		VF n2;
		vmul(n2, nq, nq, VXYZW);
		vaddbc(n2, n2, n2, 1, VX);
		vaddbc(n2, n2, n2, 2, VX);
		vaddbc(n2, n2, n2, 3, VX);
		VF v = vf_ld(&dyn->field_0x10);
		VF dv = vf_zero();
		vmuls(dv, lacc, p2, VXYZ);
		VF pos = vf_ld(&dyn->field_0x0);
		VF dp = vf_zero();
		vmuls(dp, v, p2, VXYZ);
		float half = p2 * 0.5f;
		float inv = 1.0f / __builtin_sqrtf(n2.v[0]);
		vadd(pos, pos, dp, VXYZW);
		VF dp2 = vf_zero();
		vmuls(dp2, dv, half, VXYZ);
		VF dw = vf_zero();
		vmuls(dw, aacc, p2, VXYZ);
		vadd(pos, pos, dp2, VXYZW);
		VF nw = vf_ld(&dyn->field_0xd0);
		vadd(nw, nw, dw, VXYZW);
		vadd(v, v, dv, VXYZW);
		vmuls(nq, nq, inv, VXYZW);
		vf_st(&dyn->field_0xd0, nw);
		vf_st(&dyn->field_0x10, v);
		vf_st(&dyn->field_0x0, pos);
		vf_st(&dyn->field_0x20, nq);
		vf_st(&dyn->field_0xe0, qdot);
		obLinkUpdateX(p1->field_0x28[0]);
	}
	// integrate the joints
	float half = p2 * 0.5f;
	float half2 = p2 * half;
	for (int i = first; i < p1->field_0x0; i++) {
		OBobject *o = p1->field_0x28[i];
		float pos = p1->field_0x20[i] + p2 * p1->field_0x24[i];
		obLinkSetJointPos(o, pos + half2 * o->field_0x1d8->field_0x37c);
		o = p1->field_0x28[i];
		obLinkSetJointVel(o, p1->field_0x24[i] + p2 * o->field_0x1d8->field_0x37c);
	}
	// joint limits: bounce (an impulse above 0.05 speed, else a restitution-scaled reversal and a 0.001 nudge)
	for (int i = first; i < p1->field_0x0; i++) {
		OBlink *L = p1->field_0x28[i]->field_0x1d8;
		float d = p1->field_0x20[i] - L->field_0x360;
		if (L->field_0x35c < d) {
			float vel = p1->field_0x24[i];
			if (0.0f < vel) {
				if (0.05f < vel) {
					dyMultiImpulseInit(p1);
					OBobject *o = p1->field_0x28[i];
					float v2 = p1->field_0x24[i];
					dyMultiJointDvResponse(o, -(o->field_0x1d8->field_0x364 + 1.0f) * v2);
				}
				else {
					p1->field_0x24[i] = vel * -L->field_0x364;
					p1->field_0x20[i] = p1->field_0x20[i] - 0.001f;
				}
			}
		}
		L = p1->field_0x28[i]->field_0x1d8;
		d = p1->field_0x20[i] - L->field_0x360;
		if (d < L->field_0x358) {
			float vel = p1->field_0x24[i];
			if (vel < 0.0f) {
				if (vel < -0.05f) {
					dyMultiImpulseInit(p1);
					OBobject *o = p1->field_0x28[i];
					float v2 = p1->field_0x24[i];
					dyMultiJointDvResponse(o, -(o->field_0x1d8->field_0x364 + 1.0f) * v2);
				}
				else {
					p1->field_0x24[i] = vel * -L->field_0x364;
					p1->field_0x20[i] = p1->field_0x20[i] + 0.001f;
				}
			}
		}
	}
	for (int i = 0; i < p1->field_0x0; i++)
		obLinkPosition(p1->field_0x28[i]);
}

// 0x34d720 obMultiPosition
void obMultiPosition(OBmulti *p1) {
	for (int i = 0; i < p1->field_0x0; i++)
		obLinkPosition(p1->field_0x28[i]);
}

// 0x34d780 obMultiVelocity
void obMultiVelocity(OBmulti *p1) {
	for (int i = 0; i < p1->field_0x0; i++)
		obLinkVelocity(p1->field_0x28[i]);
}

// 0x34d7e0 obPIDForce
float obPIDForce(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	OBmulti *multi = L->field_0x324;
	int idx = L->field_0x328;
	float err = L->field_0x384 - multi->field_0x20[idx];
	float damp = -multi->field_0x24[idx];
	L->field_0x394 = err;
	damp = damp * L->field_0x38c;
	err = err * L->field_0x388;
	float f = p1->field_0x1d8->field_0x378 + err;
	f = f + damp;
	return -f;
}

// 0x34d840 obMultiWakeUp
void obMultiWakeUp(OBmulti *p1) {
	for (int i = 0; i < p1->field_0x0; i++)
		p1->field_0x28[i]->m_dynamics.field_0x144 = 0x65;
}

