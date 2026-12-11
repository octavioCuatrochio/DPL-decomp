// STATUS: PORTED
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/objects/dynamics/impulse.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/objects/dynamics/impulse.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// VU0 quaternion product a (x) b as dyCollision spells it: xyz = (b * a.w + a * b.w) + a x b
// (vopmula / vopmsub), w = a.w * b.w - ((a.x b.x + a.y b.y) + a.z b.z)
static void dy_qmul(const float *a, const float *b, float *r) {
	float t[4];
	for (int i = 0; i < 4; i++) t[i] = vu0_mul(a[i], b[i]);
	float dot = vu0_add(vu0_add(t[0], t[1]), t[2]);
	float cr[3] = {vu0_sub(vu0_mul(a[1], b[2]), vu0_mul(b[1], a[2])),
	               vu0_sub(vu0_mul(a[2], b[0]), vu0_mul(b[2], a[0])),
	               vu0_sub(vu0_mul(a[0], b[1]), vu0_mul(b[0], a[1]))};
	float w = vu0_mul(a[3], b[3]);
	for (int i = 0; i < 3; i++)
		r[i] = vu0_add(vu0_add(vu0_mul(b[i], a[3]), vu0_mul(a[i], b[3])), cr[i]);
	r[3] = vu0_sub(w, dot);
}

// v (w dropped) rotated by the body's orientation q: q (x) v (x) conj(q), w = 0
static void dy_rotate(const float *q, const float *v, float *out) {
	float vv[4] = {v[0], v[1], v[2], 0.0f};
	float c[4] = {vu0_sub(0.0f, q[0]), vu0_sub(0.0f, q[1]), vu0_sub(0.0f, q[2]), q[3]};
	float p[4];
	dy_qmul(q, vv, p);
	dy_qmul(p, c, out);
	out[3] = 0.0f;
}

// the rotation matrix of the body's orientation (+0x20) into its rows at +0x70 / +0x80 / +0x90 (inlined)
static void dy_orientation_rows(DYdynamics *d) {
	const float *q = &d->field_0x20;
	float *r0 = &d->field_0x70, *r1 = &d->field_0x80, *r2 = &d->field_0x90;
	float sq[4], qw[3];
	for (int i = 0; i < 4; i++) sq[i] = vu0_mul(q[i], q[i]);
	for (int i = 0; i < 3; i++) qw[i] = vu0_mul(q[i], q[3]);
	r0[0] = vu0_sub(0.0f, sq[1]); r0[1] = 0.0f; r0[2] = 0.0f; r0[3] = 0.0f;
	r1[0] = 0.0f; r1[1] = 1.0f; r1[2] = 0.0f; r1[3] = 0.0f;
	r2[0] = 0.0f; r2[1] = 0.0f; r2[2] = 1.0f; r2[3] = 0.0f;
	r1[1] = vu0_sub(0.0f, sq[0]);
	r2[2] = vu0_sub(0.0f, sq[0]);
	r0[0] = vu0_sub(r0[0], sq[2]);
	r1[1] = vu0_sub(r1[1], sq[2]);
	r2[2] = vu0_sub(r2[2], sq[1]);
	r0[1] = vu0_mul(q[1], q[0]); r0[2] = vu0_mul(q[2], q[0]);
	r1[0] = vu0_mul(q[0], q[1]); r1[2] = vu0_mul(q[2], q[1]);
	r2[0] = vu0_mul(q[0], q[2]); r2[1] = vu0_mul(q[1], q[2]);
	r0[1] = vu0_add(r0[1], qw[2]);
	r1[0] = vu0_sub(r1[0], qw[2]);
	r2[1] = vu0_sub(r2[1], qw[0]);
	r0[2] = vu0_sub(r0[2], qw[1]);
	r1[2] = vu0_add(r1[2], qw[0]);
	r2[0] = vu0_add(r2[0], qw[1]);
	for (int i = 0; i < 4; i++) {
		r0[i] = vu0_add(r0[i], r0[i]);
		r2[i] = vu0_add(r2[i], r2[i]);
		r1[i] = vu0_add(r1[i], r1[i]);
	}
	r0[0] = vu0_add(r0[0], 1.0f);
	r1[1] = vu0_add(r1[1], 1.0f);
	r2[2] = vu0_add(r2[2], 1.0f);
}

// a jointed (multibody) object: not a terrain dummy (type 1) and linked
static inline bool dy_is_multi(OBobject *o) {
	return o->field_0x0 != 1 && o->field_0x1d8 != nullptr;
}

static inline float dy_len3(const float *v) {
	float t[3];
	for (int i = 0; i < 3; i++) t[i] = vu0_mul(v[i], v[i]);
	return __builtin_sqrtf(vu0_add(vu0_add(t[0], t[1]), t[2]));
}

// 0x359908 dyCollision
int dyCollision(DYcollisionInput *p1, struct MAv3 *p2, float p3, float p4, float p5, float p6, float p7, float p8) {
	sPHcollisionFrameInfo frame;
	memset(&frame, 0, sizeof frame);
	_DYcollisionOutput out;
	memset(&out, 0, sizeof out);
	frame.flags = 0;
	DYdynamics *dynA = &p1->field_0x4->m_dynamics;
	DYdynamics *dynB = p1->field_0x14->field_0x0 != 0 ? nullptr : &p1->field_0x14->m_dynamics;
	float velA[4] = {0, 0, 0, 0}, angA[4] = {0, 0, 0, 0}, velB[4] = {0, 0, 0, 0}, angB[4] = {0, 0, 0, 0};
	struct MAv3 *vA, *wA, *vB, *wB;
	// a jointed body's velocities in its local frame (the link's flag +0x330)
	if (dy_is_multi(p1->field_0x4) && p1->field_0x4->field_0x1d8->field_0x330 != 0) {
		dy_rotate(&dynA->field_0x20, &dynA->field_0x10, velA);
		dy_rotate(&dynA->field_0x20, &dynA->field_0xd0, angA);
		vA = (struct MAv3 *)velA;
		wA = (struct MAv3 *)angA;
	} else {
		vA = (struct MAv3 *)&dynA->field_0x10;
		wA = (struct MAv3 *)&dynA->field_0xd0;
	}
	if (dy_is_multi(p1->field_0x4))
		dy_orientation_rows(dynA);
	if (dy_is_multi(p1->field_0x14) && p1->field_0x14->field_0x1d8->field_0x330 != 0) {
		dy_rotate(&dynB->field_0x20, &dynB->field_0x10, velB);
		dy_rotate(&dynB->field_0x20, &dynB->field_0xd0, angB);
		vB = (struct MAv3 *)velB;
		wB = (struct MAv3 *)angB;
	} else if (p1->field_0x14->field_0x0 != 0) {
		vB = (struct MAv3 *)velB;         // a static object: no motion
		wB = (struct MAv3 *)angB;
	} else {
		vB = (struct MAv3 *)&dynB->field_0x10;
		wB = (struct MAv3 *)&dynB->field_0xd0;
	}
	if (dy_is_multi(p1->field_0x14))
		dy_orientation_rows(dynB);
	dyCollisionFrameInfoGet(&frame, vA, wA, p1->field_0x0, vB, wB, p1->field_0x10, p2, p8);
	frame.object[0].materialIndex = p1->field_0x8;
	frame.object[1].materialIndex = p1->field_0x18;
	frame.object[0].primitive = p1->field_0xc;
	frame.object[1].primitive = p1->field_0x1c;
	if (frame.movingApart != 0)
		return 6;

	OBobject *objA = p1->field_0x4;
	OBobject *objB = p1->field_0x14;
	int verdict = 10;
	typedef int (*PreCb)(PHbaseObj *, PHbaseObj *, struct sPHcollisionFrameInfo *);
	PreCb pre = (PreCb)phEnginePreCollisionCallBack(g_ThePhysicsEngine);
	if (pre != nullptr && (objA->field_0x74 != nullptr || objB->field_0x74 != nullptr))
		verdict = pre((PHbaseObj *)objA, (PHbaseObj *)objB, &frame);
	float friction = p4, elasticity = p5, eT = p6;
	// the callback changed a material: the engine's material table gives the pair's coefficients again
	if (p1->field_0x8 != frame.object[0].materialIndex || p1->field_0x18 != frame.object[1].materialIndex) {
		typedef void (*MatCb)(int, struct PHmaterialData *);
		MatCb mat = (MatCb)g_ThePhysicsEngine->field_0x214;
		if (mat != nullptr) {
			PHmaterialData m = {};
			mat(frame.object[0].materialIndex, &m);
			float e = m.elasticity, f = m.friction, t = m.eT;
			mat(frame.object[1].materialIndex, &m);
			eT = (t + m.eT) * 0.5f;
			elasticity = e * m.elasticity;
			friction = f * m.friction;
		}
	}
	if (verdict != 10)
		return 6;

	// a resting (0x96) body hit by something moving wakes up; by a fixed one it turns dynamic again
	int restA = 0, restB = 0;
	if (dynA->field_0x144 == 0x96) {
		if (dynB == nullptr) {
			restA = 1;
			dynA->field_0x144 = 0x65;
		} else {
			int t = dynB->field_0x144;
			if (t == 0x6e || t == 0x8c || t == 0xa0) {
				restA = 1;
				dynA->field_0x144 = 0x65;
			} else {
				dynA->field_0x144 = 0x6e;
				restA = 1;
				obWakeUp(p1->field_0x14);
			}
		}
	}
	if (dynB != nullptr && dynB->field_0x144 == 0x96) {
		int t = dynA->field_0x144;
		if (t == 0x6e || t == 0x8c || t == 0xa0) {
			restB = 1;
			dynB->field_0x144 = 0x65;
		} else {
			dynB->field_0x144 = 0x6e;
			restB = 1;
			obWakeUp(p1->field_0x4);
		}
	}
	dyCollisionResolve(&frame, (PHbaseObj *)p1->field_0x4, (PHbaseObj *)p1->field_0x14, friction, elasticity, p7, eT, &out);

	const float *u = (const float *)&frame.uInit;
	float uu[3];
	for (int i = 0; i < 3; i++) uu[i] = vu0_mul(u[i], u[i]);
	float uLenSq = vu0_add(vu0_add(uu[0], uu[1]), uu[2]);
	if (uLenSq < p8 * p8) {
		// a slow contact: the sleep counters of bodies that are slow and pushed towards the ground
		objA = p1->field_0x4;
		if (!(dy_is_multi(objA) && objA->field_0x1d8->field_0x330 != 0) && dynA->field_0x144 == 0x65) {
			float push = -1.0f;
			if (!dy_is_multi(p1->field_0x4)) {
				float px = out.field_0x0 * dynA->field_0x10;
				float pz = out.field_0x8 * dynA->field_0x18;
				push = px + pz;
			}
			float speed = dy_len3(&dynA->field_0x10);
			if (push < 0.0f && speed < p8 && 0.0f < out.field_0x44) {
				_dyNewSleepCounterIncrement(dynA, dynB, p1->field_0x0);
				if (dyImmuneToCollisions(dynA) != 0)
					g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectImmuneToCollisions(p1->field_0x4);
			}
		}
		objB = p1->field_0x14;
		if (!(dy_is_multi(objB) && objB->field_0x1d8->field_0x330 != 0) && dynB != nullptr &&
		    dynB->field_0x144 == 0x65) {
			float push = -1.0f;
			if (!dy_is_multi(p1->field_0x14)) {
				float px = out.field_0x20 * dynB->field_0x10;
				float pz = out.field_0x28 * dynB->field_0x18;
				push = px + pz;
			}
			float speed = dy_len3(&dynB->field_0x10);
			if (push < 0.0f && speed < p8 && out.field_0x44 < 0.0f) {
				_dyNewSleepCounterIncrement(dynB, dynA, p1->field_0x10);
				if (dyImmuneToCollisions(dynB) != 0)
					g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectImmuneToCollisions(p1->field_0x14);
			}
		}
	} else {
		_dySleepCounterReset(dynA);
		if (dynB != nullptr)
			_dySleepCounterReset(dynB);
	}

	// the impulses: velocity / angular momentum changes of the free (0x65) rigid bodies
	if (!dy_is_multi(p1->field_0x4) && dynA->field_0x144 == 0x65) {
		float *v = &dynA->field_0x10;
		const float *dv = &out.field_0x0;
		for (int i = 0; i < 4; i++) v[i] = vu0_add(v[i], dv[i]);
		_dyWakeUp(dynA);
		float *w = &dynA->field_0x30;
		const float *dw = &out.field_0x10;
		for (int i = 0; i < 4; i++) w[i] = vu0_add(w[i], dw[i]);
		dyDeriveOrientationChange(dynA);
		_dyWakeUp(dynA);
	}
	if (!dy_is_multi(p1->field_0x14) && dynB != nullptr && dynB->field_0x144 == 0x65) {
		float *v = &dynB->field_0x10;
		const float *dv = &out.field_0x20;
		for (int i = 0; i < 4; i++) v[i] = vu0_add(v[i], dv[i]);
		_dyWakeUp(dynB);
		float *w = &dynB->field_0x30;
		const float *dw = &out.field_0x30;
		for (int i = 0; i < 4; i++) w[i] = vu0_add(w[i], dw[i]);
		dyDeriveOrientationChange(dynB);
		_dyWakeUp(dynB);
	}
	if (restA == 1)
		dynA->field_0x144 = 0x96;
	if (restB == 1)
		dynB->field_0x144 = 0x96;
	objA = p1->field_0x4;
	objB = p1->field_0x14;
	typedef void (*PostCb)(PHbaseObj *, PHbaseObj *, struct sPHcollisionFrameInfo *, struct MAv3 *);
	PostCb post = (PostCb)phEnginePostCollisionCallBack(g_ThePhysicsEngine);
	if (post != nullptr && (objA->field_0x78 != nullptr || objB->field_0x78 != nullptr))
		post((PHbaseObj *)objA, (PHbaseObj *)objB, &frame, (struct MAv3 *)&out.field_0x40);
	dyPushOut(p2, p3, (PHbaseObj *)p1->field_0x4, (PHbaseObj *)p1->field_0x14);
	return 5;
}

// 0x35a5a8 dyPushOut
void dyPushOut(struct MAv3 *p1, float p2, PHbaseObj *p3, PHbaseObj *p4) {
	float maxPush = 0.01f;
	int bodyA = 0, bodyB = 0;   // $10 / $7: static ground-type objects (0x1c4 == 0x65) with a mass
	int multiA = 0, multiB = 0; // $9 / $8
	if (p3->field_0x0 == 0) bodyA = p3->m_dynamics.field_0x144 == 0x65;
	if (p4->field_0x0 == 0) bodyB = p4->m_dynamics.field_0x144 == 0x65;
	void *world = &g_ThePhysicsEngine->field_0x10;
	if (p3->field_0x70 == 1) {
		multiA = 1;
		if (p4->field_0x0 == 1 && (void *)p4 != world) maxPush = 0.03f;
	}
	if (p4->field_0x70 == 1) {
		multiB = 1;
		if (p3->field_0x0 == 1 && (void *)p3 != world) maxPush = 0.03f;
	}
	if (bodyA != 0 && bodyB != 0) {
		if (multiA == 0) {
			if (multiB != 0) bodyB = 0;
		}
		else {
			bodyA = 0;
		}
	}
	float v[3];
	for (int i = 0; i < 3; i++) v[i] = vu0_mul(AP_F4(p1->m_Vector)[i], p2);
	float len = __builtin_sqrtf(vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(v[2], v[2])));
	if (maxPush < len) {
		float sc = maxPush / len;
		for (int i = 0; i < 3; i++) v[i] = vu0_mul(v[i], sc);
	}
	float massA = 1.0e16f, massB = 1.0e16f;
	if (bodyA != 0) massA = p3->m_dynamics.field_0x140;
	if (bodyB != 0) massB = p4->m_dynamics.field_0x140;
	float total = massA + massB;
	float shareB, shareA;
	if (total < 2.0e16f) {
		shareB = massA / total;
		shareA = massB / total;
	}
	else {
		shareB = 0.0f;
		shareA = 0.0f;
	}
	if (1.0e-5f < shareA) {
		MAv3 push;
		for (int i = 0; i < 3; i++) AP_F4(push.m_Vector)[i] = vu0_mul(v[i], shareA);
		AP_F4(push.m_Vector)[3] = 0.0f; // w: upper GPR lane on the PS2
		if (p3->field_0x0 != 1 && p3->field_0x1d8 != nullptr) {
			obPushOutMulti((OBobject *)p3, &push, 0);
		}
		else {
			dyPushOutObject(&p3->m_dynamics, &push);
		}
	}
	if (1.0e-5f < shareB) {
		MAv3 push;
		float neg = -shareB;
		for (int i = 0; i < 3; i++) AP_F4(push.m_Vector)[i] = vu0_mul(v[i], neg);
		AP_F4(push.m_Vector)[3] = 0.0f;
		if (p4->field_0x0 != 1 && p4->field_0x1d8 != nullptr) {
			obPushOutMulti((OBobject *)p4, &push, 0);
		}
		else {
			dyPushOutObject(&p4->m_dynamics, &push);
		}
	}
}

// 0x35a830 dyPushOutObject
void dyPushOutObject(DYdynamics *p1, struct MAv3 *p2) {
	float *pos = &p1->field_0x0;
	for (int i = 0; i < 4; i++) pos[i] = vu0_add(pos[i], AP_F4(p2->m_Vector)[i]);
	float up = AP_F4(p2->m_Vector)[1];
	if (!(0.0f < up)) return;
	float vy = p1->field_0x14;
	float rem = vy * vy - up * 20.0f;
	if (0.0f < rem) {
		if (0.0f < vy) {
			p1->field_0x14 = __builtin_sqrtf(rem);
		}
		else {
			p1->field_0x14 = -__builtin_sqrtf(rem);
		}
		return;
	}
	// pushed further than the vertical speed can cover: stop and damp the spin
	float *angMom = &p1->field_0x30;
	float damped[4];
	for (int i = 0; i < 3; i++) damped[i] = vu0_mul(angMom[i], 0.99f);
	damped[3] = 0.0f; // w: upper GPR lane on the PS2
	p1->field_0x14 = 0.0f;
	for (int i = 0; i < 4; i++) angMom[i] = damped[i];
	dyDeriveOrientationChange(p1);
}

