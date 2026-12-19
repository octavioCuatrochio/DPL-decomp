// STATUS: PORTED untested: 0x3591c0 0x3593b0(PS2 crashed on random g_ThePhysicsEngine/links; reviewed by hand vs asm 2026-12-11: VU0 column build/transpose, ACC chains, cross product, call order match; only the PS2's stale vf1.w / upper GPR lane in w is not reproducible)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/objects/obapply.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/objects/obapply.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// spatial vector (linear, angular) handed to dyMultiImpulseResponse: 2 x 4 floats
static void obSetSpatial(MAvs *sv, const float *lin, const float *ang) {
	memset(sv, 0, sizeof(*sv));
	memcpy(sv, lin, 16);
	memcpy((unsigned char *)sv + 16, ang, 16);
}
// d.xyz = col0 * v.x + col1 * v.y + col2 * v.z: vsuba ACC=0 is dead, vmulax overwrites ACC, so no 0+ term
// (asm 0x3592b0, 0x359494)
static void obMulCols(float *d, const float *c0, const float *c1, const float *c2, const float *v) {
	for (int i = 0; i < 3; i++) {
		d[i] = vu0_add(vu0_add(vu0_mul(c0[i], v[0]), vu0_mul(c1[i], v[1])), vu0_mul(c2[i], v[2]));
	}
}
static bool obIsMultiBody(OBobject *o) {
	return o->field_0x0 != 1 && o->field_0x1d8 != nullptr;
}

// 0x3591c0 obApplyImpulseAtCOG
void obApplyImpulseAtCOG(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3) {
	DYdynamics *dyn = &p1->m_dynamics;
	if (obIsMultiBody(p1)) {
		OBmulti *multi = p1->field_0x1d8->field_0x324;
		obMultiWakeUp(multi);
		// columns of the 3x3 orientation rows at 0x10 / 0x20 / 0x30
		const float c0[4] = {p1->field_0x10, p1->field_0x20, p1->field_0x30, 0.0f};
		const float c1[4] = {p1->field_0x14, p1->field_0x24, p1->field_0x34, 0.0f};
		const float c2[4] = {p1->field_0x18, p1->field_0x28, p1->field_0x38, 0.0f};
		float lin[4], ang[4];
		obMulCols(lin, c0, c1, c2, AP_F4(p2->m_Vector));
		lin[3] = AP_F4(p2->m_Vector)[3];
		obMulCols(ang, c0, c1, c2, AP_F4(p3->m_Vector));
		ang[3] = AP_F4(p3->m_Vector)[3];
		MAvs sv;
		obSetSpatial(&sv, lin, ang);
		dyMultiImpulseInit(multi);
		dyMultiImpulseResponse(p1, &sv);
	}
	else {
		if (p2 != nullptr) {
			float invMass = 1.0f / dyn->field_0x140;
			float *vel = &dyn->field_0x10;
			float nv[4];
			for (int i = 0; i < 3; i++) nv[i] = vu0_add(vel[i], vu0_mul(AP_F4(p2->m_Vector)[i], invMass));
			nv[3] = vel[3]; // w: + upper GPR lane on the PS2 (0)
			for (int i = 0; i < 4; i++) vel[i] = nv[i];
			_dyWakeUp(dyn);
		}
		if (p3 != nullptr) {
			float *angMom = &dyn->field_0x30;
			for (int i = 0; i < 4; i++) angMom[i] = vu0_add(angMom[i], AP_F4(p3->m_Vector)[i]);
			dyDeriveOrientationChange(dyn);
			_dyWakeUp(dyn);
		}
	}
	g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectNotImmuneToCollisions(p1);
}

// 0x3593b0 obApplyImpulse
void obApplyImpulse(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3) {
	DYdynamics *dyn = &p1->m_dynamics;
	int type = dyn->field_0x144;
	if (type == 0x6e || type == 0x96 || type == 0xa0) return;
	const float *imp = AP_F4(p2->m_Vector);
	const float *pt = AP_F4(p3->m_Vector);
	// torque = point x impulse (vopmula/vopmsub), w = point.w
	float torque[4];
	torque[0] = vu0_sub(vu0_mul(pt[1], imp[2]), vu0_mul(imp[1], pt[2]));
	torque[1] = vu0_sub(vu0_mul(pt[2], imp[0]), vu0_mul(imp[2], pt[0]));
	torque[2] = vu0_sub(vu0_mul(pt[0], imp[1]), vu0_mul(imp[0], pt[1]));
	torque[3] = pt[3];
	if (obIsMultiBody(p1)) {
		OBmulti *multi = p1->field_0x1d8->field_0x324;
		obMultiWakeUp(multi);
		const float *r0 = &dyn->field_0x70;
		const float *r1 = &dyn->field_0x80;
		const float *r2 = &dyn->field_0x90;
		// transpose: the off-diagonal moves are vadd/vaddx vf0+ (-0 -> +0; asm 0x359438-0x359484)
		const float c0[4] = {r0[0], vu0_add(0.0f, r1[0]), vu0_add(0.0f, r2[0]), r0[3]};
		const float c1[4] = {vu0_add(0.0f, r0[1]), r1[1], vu0_add(0.0f, r2[1]), r1[3]};
		const float c2[4] = {vu0_add(0.0f, r0[2]), vu0_add(0.0f, r1[2]), r2[2], r2[3]};
		float lin[4], ang[4];
		obMulCols(lin, c0, c1, c2, imp);
		lin[3] = imp[3];
		obMulCols(ang, c0, c1, c2, torque);
		ang[3] = 0.0f; // w: stale vf1.w on the PS2
		MAvs sv;
		obSetSpatial(&sv, lin, ang);
		dyMultiImpulseInit(multi);
		dyMultiImpulseResponse(p1, &sv);
	}
	else {
		float invMass = 1.0f / dyn->field_0x140;
		float *vel = &dyn->field_0x10;
		float nv[4];
		for (int i = 0; i < 3; i++) nv[i] = vu0_add(vel[i], vu0_mul(imp[i], invMass));
		nv[3] = vel[3]; // w: + upper GPR lane on the PS2 (0)
		for (int i = 0; i < 4; i++) vel[i] = nv[i];
		_dyWakeUp(dyn);
		float *angMom = &dyn->field_0x30;
		for (int i = 0; i < 4; i++) angMom[i] = vu0_add(angMom[i], torque[i]);
		dyDeriveOrientationChange(dyn);
		_dyWakeUp(dyn);
	}
	g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectNotImmuneToCollisions(p1);
}

// 0x359590 obApplyTorqueCG
void obApplyTorqueCG(OBobject *p1, struct MAv3 *p2) {
  dyApplyTorqueCG(&p1->m_dynamics,p2);
  return;
}

