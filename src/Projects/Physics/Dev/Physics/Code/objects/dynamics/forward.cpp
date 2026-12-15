// STATUS: PARTIAL all bodies written; blocked on dyStepRunge5 float tolerance (see todo)
// note (retest 2026-12-11, ticked per policy): dyStepRunge5/dyForwardDynamics differ ~1.7e-5 rel in 2-4% of trials (5 chained RK stages on non-unit q; asm re-checked stage by stage)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/objects/dynamics/forward.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/objects/dynamics/forward.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// sleep-contact vectors of DYdynamics: A at 0x100 (12 bytes + float 0x10c), B at 0x110..0x11c
static void dySleepGetA(DYdynamics *d, float *a) {
	memcpy(a, &d->field64_0x100, 12);
	a[3] = d->field_0x10c;
}
static void dySleepSetA(DYdynamics *d, const float *a) {
	memcpy(&d->field64_0x100, a, 12);
	d->field_0x10c = a[3];
}
static void dySleepGetB(DYdynamics *d, float *b) {
	b[0] = d->field_0x110;
	memcpy(&b[1], &d->field_0x114, 4);
	b[2] = d->field_0x118;
	memcpy(&b[3], &d->field_0x11c, 4);
}
static void dySleepSetB(DYdynamics *d, const float *b) {
	d->field_0x110 = b[0];
	memcpy(&d->field_0x114, &b[1], 4);
	d->field_0x118 = b[2];
	memcpy(&d->field_0x11c, &b[3], 4);
}
// remember up to three supporting bodies of type 0x78 (inlined in the original)
static void dySleepAddSupport(DYdynamics *d, DYdynamics *other) {
	if (d->field_0x128 == nullptr) {
		d->field_0x128 = other;
		return;
	}
	if (d->field_0x128 == other) return;
	if (d->field_0x12c == nullptr) {
		d->field_0x12c = other;
		return;
	}
	if (d->field_0x12c == other) return;
	if (d->field_0x130 == nullptr) {
		d->field_0x130 = other;
	}
}

// 4 consecutive float fields of DYdynamics as a vector
#define DY_V4(field) (&(field))

// q += dq (4 lanes) then normalise with the FPU rsqrt (PS2 rsqrt.s 1.0, |q|^2)
static void dyAddAndNormalise(float *q, const float *dq) {
	float n[4];
	for (int i = 0; i < 4; i++) n[i] = vu0_add(q[i], dq[i]);
	float sum = vu0_add(vu0_add(vu0_add(vu0_mul(n[0], n[0]), vu0_mul(n[1], n[1])), vu0_mul(n[2], n[2])), vu0_mul(n[3], n[3]));
	float inv = 1.0f / __builtin_sqrtf(sum);
	for (int i = 0; i < 4; i++) q[i] = vu0_mul(n[i], inv);
}

// 0x33fa48 dyOrientationChange(MAv3 *, MAq *, MAv3 *) (static in the original): derives the
// orientation change of a scratch DYdynamics built from angular momentum, orientation and inertia
static void dyOrientationChange(const float *angMom, const float *q, const float *inertia, float *out) {
	DYdynamics tmp;
	memset(&tmp, 0, sizeof(tmp)); // PS2: uninitialised stack object (only these fields are read)
	float *tq = DY_V4(tmp.field_0x20);
	for (int i = 0; i < 4; i++) tq[i] = q[i];
	float sum = vu0_add(vu0_add(vu0_add(vu0_mul(q[0], q[0]), vu0_mul(q[1], q[1])), vu0_mul(q[2], q[2])), vu0_mul(q[3], q[3]));
	float inv = 1.0f / __builtin_sqrtf(sum);
	for (int i = 0; i < 4; i++) tq[i] = vu0_mul(q[i], inv);
	float *tl = DY_V4(tmp.field_0x30);
	for (int i = 0; i < 4; i++) tl[i] = angMom[i];
	float *ti = DY_V4(tmp.field_0xf0);
	for (int i = 0; i < 3; i++) ti[i] = inertia[i];
	tmp.field_0xfc = 0;
	memcpy(&tmp.field_0xfc, &inertia[3], 4);
	dyDeriveInvMassMatrix(&tmp);
	dyDeriveOrientationChange(&tmp);
	const float *dq = DY_V4(tmp.field_0xe0);
	for (int i = 0; i < 4; i++) out[i] = dq[i];
}

// 0x33f6b0 dyDeriveInvMassMatrix
void dyDeriveInvMassMatrix(DYdynamics *p1) {
	// rotation matrix rows (0x70/0x80/0x90) from the quaternion at 0x20
	const float *q = DY_V4(p1->field_0x20);
	float xx = vu0_mul(q[0], q[0]), yy = vu0_mul(q[1], q[1]), zz = vu0_mul(q[2], q[2]);
	float xw = vu0_mul(q[0], q[3]), yw = vu0_mul(q[1], q[3]), zw = vu0_mul(q[2], q[3]);
	float xy = vu0_mul(q[0], q[1]), xz = vu0_mul(q[0], q[2]);
	float yx = vu0_mul(q[1], q[0]), yz = vu0_mul(q[1], q[2]);
	float zx = vu0_mul(q[2], q[0]), zy = vu0_mul(q[2], q[1]);
	float R[3][4];
	R[0][0] = vu0_sub(vu0_sub(0.0f, yy), zz);
	R[0][1] = vu0_add(xy, zw);
	R[0][2] = vu0_sub(xz, yw);
	R[0][3] = 0.0f;
	R[1][0] = vu0_sub(yx, zw);
	R[1][1] = vu0_sub(vu0_sub(0.0f, xx), zz);
	R[1][2] = vu0_add(yz, xw);
	R[1][3] = 0.0f;
	R[2][0] = vu0_add(zx, yw);
	R[2][1] = vu0_sub(zy, xw);
	R[2][2] = vu0_sub(vu0_sub(0.0f, xx), yy);
	R[2][3] = 0.0f;
	for (int r = 0; r < 3; r++) {
		for (int i = 0; i < 4; i++) R[r][i] = vu0_add(R[r][i], R[r][i]);
		R[r][r] = vu0_add(R[r][r], 1.0f);
	}
	float *rows[3] = {DY_V4(p1->field_0x70), DY_V4(p1->field_0x80), DY_V4(p1->field_0x90)};
	for (int r = 0; r < 3; r++) {
		for (int i = 0; i < 4; i++) rows[r][i] = R[r][i];
	}
	// inverse world inertia = R^T diag(1/I) R
	const float *inertia = DY_V4(p1->field_0xf0);
	float inv0 = 1.0f / inertia[0], inv1 = 1.0f / inertia[1], inv2 = 1.0f / inertia[2];
	float s0[3], s1[3], s2[3];
	for (int i = 0; i < 3; i++) {
		s0[i] = vu0_mul(R[0][i], inv0);
		s1[i] = vu0_mul(R[1][i], inv1);
		s2[i] = vu0_mul(R[2][i], inv2);
	}
	float *out[3] = {DY_V4(p1->field_0xa0), DY_V4(p1->field_0xb0), DY_V4(p1->field_0xc0)};
	for (int c = 0; c < 3; c++) {
		float res[4];
		for (int i = 0; i < 3; i++) {
			res[i] = vu0_add(vu0_add(vu0_add(0.0f, vu0_mul(s0[i], R[0][c])), vu0_mul(s1[i], R[1][c])), vu0_mul(s2[i], R[2][c]));
		}
		res[3] = (c == 1) ? R[0][3] : R[2][3];
		for (int i = 0; i < 4; i++) out[c][i] = res[i];
	}
}

// 0x33f8f0 dyDeriveOrientationChange
void dyDeriveOrientationChange(DYdynamics *p1) {
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float field_0x202;
  float field_0x242;
  float field_0x282;
  float field_0x2c2;
  
  fVar4 = p1->field_0x30;
  fVar5 = p1->field_0x34;
  fVar6 = p1->field_0x38;
  fVar1 = p1->field_0xa0 * fVar4 + p1->field_0xb0 * fVar5 + p1->field_0xc0 * fVar6;
  fVar2 = p1->field_0xa4 * fVar4 + p1->field_0xb4 * fVar5 + p1->field_0xc4 * fVar6;
  fVar3 = p1->field_0xa8 * fVar4 + p1->field_0xb8 * fVar5 + p1->field_0xc8 * fVar6;
  field_0x202 = p1->field_0x20;
  field_0x242 = p1->field_0x24;
  field_0x282 = p1->field_0x28;
  field_0x2c2 = p1->field_0x2c;
  fVar4 = fVar1 + 0.0f;
  fVar5 = fVar2 + 0.0f;
  fVar6 = fVar3 + 0.0f;
  p1->field_0xd0 = fVar1;
  p1->field_0xd4 = fVar2;
  p1->field_0xd8 = fVar3;
  p1->field_0xdc = p1->field_0xac;
  p1->field_0xe0 = (field_0x202 * 0.0f + fVar4 * field_0x2c2 + (fVar5 * field_0x282 - field_0x242 * fVar6)) * 0.5f;
  p1->field_0xe4 = (field_0x242 * 0.0f + fVar5 * field_0x2c2 + (fVar6 * field_0x202 - field_0x282 * fVar4)) * 0.5f;
  p1->field_0xe8 = (field_0x282 * 0.0f + fVar6 * field_0x2c2 + (fVar4 * field_0x242 - field_0x202 * fVar5)) * 0.5f;
  p1->field_0xec = (field_0x2c2 * 0.0f - (fVar4 * field_0x202 + fVar5 * field_0x242 + fVar6 * field_0x282) * 1.0f) * 0.5f
  ;
  return;
}

// 0x33f980 dyInitialise
void dyInitialise(DYdynamics *p1, struct MAv3 *p2, struct MAq *p3, struct MAv3 *p4) {
  float fVar1;
  float fVar2;
  float fVar3;
  float p3_z;
  float p3_w;
  
  p1->field_0x140 = 1.0f;
  p1->field_0x144 = 0x65;
  fVar1 = AP_F4(p4->m_Vector)[1];
  fVar2 = AP_F4(p4->m_Vector)[2];
  fVar3 = AP_F4(p4->m_Vector)[3];
  p1->field_0x60 = AP_F4(p4->m_Vector)[0];
  p1->field_0x64 = fVar1;
  p1->field_0x68 = fVar2;
  p1->field_0x6c = fVar3;
  fVar1 = AP_F4(p2->m_Vector)[1];
  fVar2 = AP_F4(p2->m_Vector)[2];
  fVar3 = AP_F4(p2->m_Vector)[3];
  p1->field_0x0 = AP_F4(p2->m_Vector)[0];
  p1->field_0x4 = fVar1;
  p1->field_0x8 = fVar2;
  p1->field_0xc = fVar3;
  fVar2 = AP_F4(p3->m_Quaternion)[0];
  fVar3 = AP_F4(p3->m_Quaternion)[1];
  p3_z = AP_F4(p3->m_Quaternion)[2];
  p3_w = AP_F4(p3->m_Quaternion)[3];
  p1->field_0xf0 = 1.0f;
  p1->field_0xf4 = 1.0f;
  p1->field_0xf8 = 1.0f;
  p1->field_0xfc = 0;
  p1->field_0x10 = 0.0f;
  p1->field_0x14 = 0.0f;
  p1->field_0x18 = 0.0f;
  p1->field_0x1c = 0.0f;
  p1->field_0x20 = fVar2;
  p1->field_0x24 = fVar3;
  p1->field_0x28 = p3_z;
  p1->field_0x2c = p3_w;
  p1->field_0x30 = 0.0f;
  p1->field_0x34 = 0.0f;
  p1->field_0x38 = 0.0f;
  p1->field_0x3c = 0.0f;
  p1->field_0x40 = 0.0f;
  p1->field_0x44 = 0.0f;
  p1->field_0x48 = 0.0f;
  p1->field_0x4c = 0;
  p1->field_0x50 = 0.0f;
  p1->field_0x54 = 0.0f;
  p1->field_0x58 = 0.0f;
  p1->field_0x5c = 0.0f;
  fVar1 = vu0_rsqrt(1.0f, fVar2 * fVar2 + fVar3 * fVar3 + p3_z * p3_z + p3_w * p3_w);
  p1->field_0x20 = fVar2 * fVar1;
  p1->field_0x24 = fVar3 * fVar1;
  p1->field_0x28 = p3_z * fVar1;
  p1->field_0x2c = p3_w * fVar1;
  dyDeriveInvMassMatrix(p1);
  dyDeriveOrientationChange(p1);
  _dySleepCounterReset(p1);
  return;
}

// 0x33fac0 dyPutToSleep
void dyPutToSleep(DYdynamics *p1) {
  float fVar1;
  
  fVar1 = p1->field_0x1c * p1->field_0x1c;
  if ((0.5f < SQRT(p1->field_0x10 * p1->field_0x10 + p1->field_0x14 * p1->field_0x14 + p1->field_0x18 * p1->field_0x18)) || (fVar1 = 0.0f, 1.0f < SQRT(p1->field_0xd0 * p1->field_0xd0 + p1->field_0xd4 * p1->field_0xd4 + p1->field_0xd8 * p1->field_0xd8))) {
    p1->field_0x10 = p1->field_0x10 * 0.5f;
    p1->field_0x14 = p1->field_0x14 * 0.5f;
    p1->field_0x18 = p1->field_0x18 * 0.5f;
    p1->field_0x1c = fVar1;
    p1->field_0x30 = p1->field_0x30 * 0.5f;
    p1->field_0x34 = p1->field_0x34 * 0.5f;
    p1->field_0x38 = p1->field_0x38 * 0.5f;
    p1->field_0x3c = fVar1;
    dyDeriveOrientationChange(p1);
    _dySleepCounterReset(p1);
  }
  else {
    p1->field_0x10 = 0.0f;
    p1->field_0x14 = 0.0f;
    p1->field_0x18 = 0.0f;
    p1->field_0x1c = 0.0f;
    _dyWakeUp(p1);
    p1->field_0x30 = 0.0f;
    p1->field_0x34 = 0.0f;
    p1->field_0x38 = 0.0f;
    p1->field_0x3c = 0.0f;
    dyDeriveOrientationChange(p1);
    _dyWakeUp(p1);
    p1->field_0x144 = 0x78;
  }
  return;
}

// 0x33fbc0 _dyNewSleepCounterIncrement
void _dyNewSleepCounterIncrement(DYdynamics *p1, DYdynamics *p2, struct MAv3 *p3) {
	if (p1->field_0x144 == 0x96) return;
	if (p2 != nullptr && p2->field_0x144 != 0x6e && p2->field_0x144 != 0x78 && p2->field_0x144 != 0x8c) return;
	float v[4];
	for (int i = 0; i < 4; i++) v[i] = AP_F4(p3->m_Vector)[i];
	if (v[0] * v[0] + v[2] * v[2] < 0.001f) return;
	int state = p1->field_0x120;
	bool count = false;
	if (state == 0) {
		dySleepSetA(p1, v);
		p1->field_0x120 = 1;
		if (p1->field_0x124 != 0 || p2 == nullptr || p2->field_0x144 != 0x78) return;
		dySleepAddSupport(p1, p2);
		return;
	}
	else if (state == 1) {
		float a[4];
		dySleepGetA(p1, a);
		if (a[0] * v[0] + a[2] * v[2] < 0.01f) {
			// perpendiculars in the ground plane
			float pa[4] = {a[2], 0.0f, -a[0], 0.0f};
			float pv[4] = {v[2], 0.0f, -v[0], 0.0f};
			float dot1 = vu0_add(vu0_add(vu0_mul(pa[0], v[0]), vu0_mul(pa[1], v[1])), vu0_mul(pa[2], v[2]));
			if (dot1 < 0.0f) {
				for (int i = 0; i < 3; i++) pa[i] = vu0_sub(0.0f, pa[i]);
				pa[3] = 0.0f;
			}
			float dot2 = vu0_add(vu0_add(vu0_mul(pv[0], a[0]), vu0_mul(pv[1], a[1])), vu0_mul(pv[2], a[2]));
			if (dot2 < 0.0f) {
				for (int i = 0; i < 3; i++) pv[i] = vu0_sub(0.0f, pv[i]);
				pv[3] = 0.0f;
			}
			dySleepSetA(p1, pa);
			dySleepSetB(p1, pv);
			p1->field_0x120 = 2;
			if (p1->field_0x124 != 0 || p2 == nullptr || p2->field_0x144 != 0x78) return;
			dySleepAddSupport(p1, p2);
			return;
		}
		count = true;
	}
	else if (state == 2) {
		float a[4], bb[4];
		dySleepGetA(p1, a);
		dySleepGetB(p1, bb);
		float ax = vu0_mul(a[0], v[0]), az = vu0_mul(a[2], v[2]);
		if (ax + az < 0.01f) {
			float bx = vu0_mul(bb[0], v[0]), bz = vu0_mul(bb[2], v[2]);
			if (bx + bz < 0.01f) {
				int c = p1->field_0x124;
				if (c < 0) {
					p1->field_0x120 = 0;
					p1->field_0x124 = c + 1;
					return;
				}
				if (c == 0 && p2 != nullptr && p2->field_0x144 == 0x78) {
					dySleepAddSupport(p1, p2);
				}
				dyPutToSleep(p1);
				return;
			}
		}
		count = true;
	}
	else {
		count = true;
	}
	if (count) {
		int c = p1->field_0x134;
		p1->field_0x134 = c + 1;
		if (c < 0x33) return;
		if (p1->field_0x144 == 0x78) return;
		p1->field_0x130 = nullptr;
		p1->field_0x120 = 0;
		p1->field_0x124 = 0;
		p1->field_0x134 = 0;
		p1->field_0x128 = nullptr;
		p1->field_0x12c = nullptr;
	}
}

// 0x33ff30 dyForwardDynamics
void dyForwardDynamics(DYdynamics *p1, float p2) {
	const float *w = DY_V4(p1->field_0xd0);
	float wsq[4];
	for (int i = 0; i < 4; i++) wsq[i] = vu0_mul(w[i], w[i]);
	float wlen = vu0_add(vu0_add(wsq[0], wsq[1]), wsq[2]);
	float invMass = 1.0f / p1->field_0x140;
	float half = p2 * 0.5f;
	float scaled = wlen / 2500.0f;
	float limit = 1.6666667e-05f / scaled;
	// the w lanes pick up w.w^2: the upper GPR lanes left by qmfc2 survive the mfc1/qmtc2 moves
	const float *force = DY_V4(p1->field_0x40);
	const float *accel = DY_V4(p1->field_0x60);
	float *vel = DY_V4(p1->field_0x10);
	float *pos = DY_V4(p1->field_0x0);
	float acc[4];
	for (int i = 0; i < 3; i++) acc[i] = vu0_add(accel[i], vu0_mul(force[i], invMass));
	acc[3] = vu0_add(accel[3], wsq[3]);
	float midVel[4], newVel[4], newPos[4];
	for (int i = 0; i < 3; i++) {
		midVel[i] = vu0_add(vu0_mul(acc[i], half), vel[i]);
		newVel[i] = vu0_add(vu0_mul(acc[i], p2), vel[i]);
	}
	midVel[3] = vu0_add(wsq[3], vel[3]);
	newVel[3] = vu0_add(wsq[3], vel[3]);
	for (int i = 0; i < 3; i++) newPos[i] = vu0_add(vu0_mul(midVel[i], p2), pos[i]);
	newPos[3] = vu0_add(wsq[3], pos[3]);
	for (int i = 0; i < 4; i++) vel[i] = newVel[i];
	for (int i = 0; i < 4; i++) pos[i] = newPos[i];
	float hh = p2 * p2;
	if (hh < limit) {
		dyStepRunge1(p1, p2);
		return;
	}
	float limit2 = limit / __builtin_sqrtf(scaled); // rsqrt.s
	if (hh * p2 < limit2) {
		dyStepRunge2(p1, p2);
		return;
	}
	dyStepRunge5(p1, p2);
}

// 0x340038 dyStepRunge1
void dyStepRunge1(DYdynamics *p1, float p2) {
	float *q = DY_V4(p1->field_0x20);
	float *L = DY_V4(p1->field_0x30);
	const float *torque = DY_V4(p1->field_0x50);
	const float *dq = DY_V4(p1->field_0xe0);
	float step[4];
	for (int i = 0; i < 4; i++) step[i] = vu0_mul(dq[i], p2);
	float Lstep[3];
	for (int i = 0; i < 3; i++) Lstep[i] = vu0_mul(torque[i], p2);
	float newL[4];
	for (int i = 0; i < 3; i++) newL[i] = vu0_add(L[i], Lstep[i]);
	newL[3] = L[3]; // w: + upper GPR bits on the PS2 (0)
	dyAddAndNormalise(q, step);
	for (int i = 0; i < 4; i++) L[i] = newL[i];
	dyDeriveInvMassMatrix(p1);
	dyDeriveOrientationChange(p1);
}

// 0x3400d0 dyStepRunge2
void dyStepRunge2(DYdynamics *p1, float p2) {
	float half = p2 * 0.5f;
	float *q = DY_V4(p1->field_0x20);
	float *L = DY_V4(p1->field_0x30);
	const float *torque = DY_V4(p1->field_0x50);
	const float *dq = DY_V4(p1->field_0xe0);
	// midpoint state
	float midL[4], midQ[4];
	for (int i = 0; i < 3; i++) midL[i] = vu0_add(L[i], vu0_mul(torque[i], half));
	midL[3] = L[3];
	for (int i = 0; i < 4; i++) midQ[i] = vu0_add(q[i], vu0_mul(dq[i], half));
	float midDq[4];
	dyOrientationChange(midL, midQ, DY_V4(p1->field_0xf0), midDq);
	float step[4];
	for (int i = 0; i < 4; i++) step[i] = vu0_mul(midDq[i], p2);
	float newL[4];
	for (int i = 0; i < 3; i++) newL[i] = vu0_add(L[i], vu0_mul(torque[i], p2));
	newL[3] = vu0_add(L[3], midDq[3]); // w: stale upper lane of $2 (the returned dq) survives mfc1
	dyAddAndNormalise(q, step);
	for (int i = 0; i < 4; i++) L[i] = newL[i];
	dyDeriveInvMassMatrix(p1);
	dyDeriveOrientationChange(p1);
}

// 0x3401d0 dyStepRunge5
void dyStepRunge5(DYdynamics *p1, float p2) {
	// Cash-Karp Runge-Kutta step of the orientation (k1, k4 drop out of the 5th-order result)
	float *q = DY_V4(p1->field_0x20);
	float *L = DY_V4(p1->field_0x30);
	const float *torque = DY_V4(p1->field_0x50);
	const float *dq = DY_V4(p1->field_0xe0);
	const float *inertia = DY_V4(p1->field_0xf0);
	float k[5][4];
	float sq[4], sl[4];
	// stage 1
	{
		float c1 = p2 * 0.2f;
		for (int i = 0; i < 4; i++) sq[i] = vu0_add(q[i], vu0_mul(dq[i], c1));
		for (int i = 0; i < 3; i++) sl[i] = vu0_add(L[i], vu0_mul(torque[i], c1));
		sl[3] = L[3];
		dyOrientationChange(sl, sq, inertia, k[0]);
	}
	// stage 2
	{
		float a0 = p2 * 0.075f, a1 = p2 * 0.225f;
		for (int i = 0; i < 4; i++) sq[i] = vu0_add(vu0_add(q[i], vu0_mul(dq[i], a0)), vu0_mul(k[0][i], a1));
		float sum = a0 + a1;
		for (int i = 0; i < 3; i++) sl[i] = vu0_add(L[i], vu0_mul(torque[i], sum));
		dyOrientationChange(sl, sq, inertia, k[1]);
	}
	// stage 3
	{
		float a0 = p2 * 0.3f, a1 = p2 * -0.9f, a2 = p2 * 1.2f;
		for (int i = 0; i < 4; i++) {
			sq[i] = vu0_add(vu0_add(vu0_add(q[i], vu0_mul(dq[i], a0)), vu0_mul(k[0][i], a1)), vu0_mul(k[1][i], a2));
		}
		float sum = (a0 + a1) + a2;
		for (int i = 0; i < 3; i++) sl[i] = vu0_add(L[i], vu0_mul(torque[i], sum));
		dyOrientationChange(sl, sq, inertia, k[2]);
	}
	// stage 4
	{
		float a0 = p2 * BITCAST(float, 0xbe5097b4u), a1 = p2 * 2.5f, a2 = p2 * BITCAST(float, 0xc025ed09u),
		      a3 = p2 * BITCAST(float, 0x3fa5ed09u);
		for (int i = 0; i < 4; i++) {
			sq[i] = vu0_add(vu0_add(vu0_add(vu0_add(q[i], vu0_mul(dq[i], a0)), vu0_mul(k[0][i], a1)), vu0_mul(k[1][i], a2)),
			                vu0_mul(k[2][i], a3));
		}
		float sum = ((a0 + a1) + a2) + a3;
		for (int i = 0; i < 3; i++) sl[i] = vu0_add(L[i], vu0_mul(torque[i], sum));
		dyOrientationChange(sl, sq, inertia, k[3]);
	}
	// stage 5
	{
		float a0 = p2 * BITCAST(float, 0x3cf1a12fu), a1 = p2 * BITCAST(float, 0x3eaf0000u), a2 = p2 * BITCAST(float, 0x3d2a5ed1u),
		      a3 = p2 * BITCAST(float, 0x3eccfa13u), a4 = p2 * BITCAST(float, 0x3d7d0000u);
		for (int i = 0; i < 4; i++) {
			float t = vu0_add(vu0_add(q[i], vu0_mul(dq[i], a0)), vu0_mul(k[0][i], a1));
			t = vu0_add(vu0_add(t, vu0_mul(k[1][i], a2)), vu0_mul(k[2][i], a3));
			sq[i] = vu0_add(t, vu0_mul(k[3][i], a4));
		}
		float sum = (((a0 + a1) + a2) + a3) + a4;
		for (int i = 0; i < 3; i++) sl[i] = vu0_add(L[i], vu0_mul(torque[i], sum));
		dyOrientationChange(sl, sq, inertia, k[4]);
	}
	// 5th-order result
	float b0 = p2 * BITCAST(float, 0x3dc87732u), b2 = p2 * BITCAST(float, 0x3ece1e81u), b3 = p2 * BITCAST(float, 0x3e577cfcu),
	      b5 = p2 * BITCAST(float, 0x3e940534u);
	float nq[4];
	for (int i = 0; i < 4; i++) {
		float t = vu0_add(vu0_add(q[i], vu0_mul(dq[i], b0)), vu0_mul(k[1][i], b2));
		nq[i] = vu0_add(vu0_add(t, vu0_mul(k[2][i], b3)), vu0_mul(k[4][i], b5));
	}
	float lenSq = vu0_add(vu0_add(vu0_add(vu0_mul(nq[0], nq[0]), vu0_mul(nq[1], nq[1])), vu0_mul(nq[2], nq[2])), vu0_mul(nq[3], nq[3]));
	float inv = 1.0f / __builtin_sqrtf(lenSq);
	float sum = ((b0 + b2) + b3) + b5;
	float nl[4];
	for (int i = 0; i < 3; i++) nl[i] = vu0_add(L[i], vu0_mul(torque[i], sum));
	nl[3] = vu0_add(L[3], vu0_mul(nq[3], nq[3])); // w: stale upper lane (nq.w^2 from the length sum) survives mfc1
	for (int i = 0; i < 4; i++) q[i] = vu0_mul(nq[i], inv);
	for (int i = 0; i < 4; i++) L[i] = nl[i];
	dyDeriveInvMassMatrix(p1);
	dyDeriveOrientationChange(p1);
}

// 0x3406a0 dyUpdateState
int dyUpdateState(DYdynamics *p1) {
	// q /= |q| (VU0 vmul + vadd y/z/w into x, FPU rsqrt.s 1.0, |q|^2), then the derived quantities
	float *q = DY_V4(p1->field_0x20);
	float lenSq = vu0_add(vu0_add(vu0_add(vu0_mul(q[0], q[0]), vu0_mul(q[1], q[1])), vu0_mul(q[2], q[2])), vu0_mul(q[3], q[3]));
	float inv = 1.0f / __builtin_sqrtf(lenSq);
	float n[4];
	for (int i = 0; i < 4; i++) n[i] = vu0_mul(q[i], inv);
	for (int i = 0; i < 4; i++) q[i] = n[i];
	dyDeriveInvMassMatrix(p1);
	dyDeriveOrientationChange(p1);
	return 0;
}

// 0x340708 _dyWakeUp
void _dyWakeUp(DYdynamics *p1) {
  if (p1->field_0x144 == 0x78) {
    p1->field_0x144 = 0x65;
    _dySleepCounterReset(p1);
  }
  return;
}

// 0x340740 _dySleepCounterReset
void _dySleepCounterReset(DYdynamics *p1) {
  if (p1->field_0x144 != 0x78) {
    p1->field_0x130 = nullptr;
    p1->field_0x120 = 0;
    p1->field_0x124 = 0;
    p1->field_0x134 = 0;
    p1->field_0x128 = nullptr;
    p1->field_0x12c = nullptr;
  }
  return;
}

// 0x340770 _dyCheckSuport
void _dyCheckSuport(DYdynamics *p1) {
  DYdynamics *pDVar1;
  
  if (p1->field_0x128 == nullptr) {
LAB_003407b0:
    pDVar1 = p1->field_0x12c;
  }
  else if (p1->field_0x128->field_0x144 == 0x78) {
    pDVar1 = p1->field_0x12c;
  }
  else {
    if (p1->field_0x144 == 0x78) {
      p1->field_0x144 = 0x65;
      _dySleepCounterReset(p1);
      goto LAB_003407b0;
    }
    pDVar1 = p1->field_0x12c;
  }
  if (pDVar1 != nullptr) {
    if (pDVar1->field_0x144 == 0x78) {
      pDVar1 = p1->field_0x130;
      goto LAB_003407e8;
    }
    if (p1->field_0x144 != 0x78) {
      pDVar1 = p1->field_0x130;
      goto LAB_003407e8;
    }
    p1->field_0x144 = 0x65;
    _dySleepCounterReset(p1);
  }
  pDVar1 = p1->field_0x130;
LAB_003407e8:
  if (((pDVar1 != nullptr) && (pDVar1->field_0x144 != 0x78)) && (p1->field_0x144 == 0x78)) {
    p1->field_0x144 = 0x65;
    _dySleepCounterReset(p1);
  }
  return;
}

