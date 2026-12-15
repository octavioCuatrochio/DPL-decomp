// STATUS: PARTIAL dpl.h: Initialise has an extra unused0 param (PS2 is Initialise(CAutoPtr<const ICharacter>, bool): character in $5, bReset in $6); Initialise port crashes inside the real CCameraCollision ctor (same as CDeadPlayerCamera); 0x297c00 reviewed line by line vs asm 2026-12-12 (fixed farPoint.w); its only test diff is 1 ULP in m_cCollision (opaque byte buffer holding floats, compared exactly)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: Initialise FAIL m_cCollision.m_buffer.x[1,2,5,6].a PS2 61/16 port 62/18 (trial 0): float matrix bytes compared exactly, differences are PS2 truncating FPU rounding inside the natively-run ported CCameraCollision ctor; Initialise asm matches; Step UNTESTED (PS2 null crashes)
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/C3rdPersonCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/C3rdPersonCamera.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>

// VU0 vrsqrt Q = vf0.w / sqrt(|x|), truncated, clamped to FLT_MAX
static inline float vu0RsqrtQ(float x) {
	return vu0_rsqrt(1.0f, x);   // the root rounded to a float first, then 1 / root (both toward zero), as PCSX2
}

// PS2 sqrt.s: sqrt(|x|)
static inline float ps2Sqrt(float x) { return __builtin_sqrtf(__builtin_fabsf(x)); }

// 0x297aa8 C3rdPersonCamera::Initialise
struct ICharacterCamera *C3rdPersonCamera::Initialise(struct CAutoPtr_const_ICharacter_int_ piCharacter, float unused1, bool bReset) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4;
	// Hand-written from the asm (0x297aa8). The PS2 method is Initialise(CAutoPtr<const ICharacter>, bool):
	// the character arrives in the first argument register and bReset in the second.
	(void)unused1;
	this->m_piCharacter = (ICharacter *)piCharacter.m_pPointer;
	this->m_m4PreviousMatrix = piCharacter.m_pPointer->GetMatrix();
	MAv4 shootPosition = this->m_piCharacter->GetShootPosition(1.0f);
	this->m_camMatrix.m_Matrix.col[0] = this->m_m4PreviousMatrix.m_Matrix.col[0];
	this->m_camMatrix.m_Matrix.col[1] = this->m_m4PreviousMatrix.m_Matrix.col[1];
	this->m_camMatrix.m_Matrix.col[2] = this->m_m4PreviousMatrix.m_Matrix.col[2];
	this->m_camMatrix.m_Matrix.col[3] = shootPosition.m_Vector;
	this->m_m4PreviousMatrix.m_Matrix.col[3] = shootPosition.m_Vector;
	this->m_prevPlayerPos = shootPosition;
	if (bReset) {
		this->m_worldAngleY = piCharacter.m_pPointer->GetHeading();
	} else {
		MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
		const float *c2 = AP_F4(cameraMatrix.m_Matrix.col[2]);
		this->m_worldAngleY = maATan2(0.0f - c2[0], 0.0f - c2[2]);
	}
	new ((void *)&this->m_cCollision) CCameraCollision(this->m_m4PreviousMatrix, g_fCamColLength);
	this->m_fCurrentDistance = g_fCamColLength;
	this->m_fFOVModulate = 1.0f;
	this->m_fUpwardShift = 0.0f;
	this->m_fDistance = g_fCamColLength;
	this->m_fDistanceFactor = 1.0f;
	this->m_prevFreeAim = false;
	this->m_prevStrafe = false;
	this->m_fMoveUpSmooth = 0.0f;
	return this;
}

// 0x297c00 C3rdPersonCamera::Step
void C3rdPersonCamera::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float rawRightX;
	// float rawRightY;
	// bool strafing;
	// bool centreCamera;
	// bool freeAim;
	// bool validTarget;
	// bool originalFreeAim;
	// struct IPlayer *piPlayer;
	// struct MAv4 newPlayerPos;
	// struct MAv4 vecLOS;
	// struct MAv4 vecLOSlocal;
	// struct MAv4 offsetFromPlayer;
	// struct MAm4 someMat;
	// struct MAv4 vecTarget;
	// float playerWorldAngleY;
	// float diff;
	// float absDiff;
	// float vel;
	// float amount;
	// struct MAm4 matOld;
	// float fDist;
	// float fOriginalDist;
	// PHobject *phIgnore;
	// struct CAutoPtr_const_IVehicle_int_ piVehicle;
	// float fFactor;
	// struct MAv3 shifttest;
	// float shiftdist;
	// float testdist;
	// float range;
	// float heightshift;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// MAreal result;
	// float result;
	// int128_t vec1;
	// struct MAv3 dummy;
	// struct MAv4 lookatvec;
	// struct MAv4 lookattarget;
	// float from;
	// float to;
	// Hand-written from the asm (0x297c00)
	const float PI = 3.1415927f, TWO_PI = 6.2831855f;
	bool strafing = false, centreCamera = false, freeAim = false, validTarget = false, originalFreeAim = false;
	float rawRightX = 0.0f, rawRightY = 0.0f;
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	player->GetDriverBehaviour().m_pPointer->GetCameraData(rawRightX, rawRightY, strafing, centreCamera, freeAim, validTarget, originalFreeAim);
	this->m_m4PreviousMatrix = this->m_camMatrix;
	MAv4 shoot = this->m_piCharacter->GetShootPositionInterp();
	const float *sp = AP_F4(shoot.m_Vector);
	bool snap = (!this->m_prevFreeAim && freeAim) || (!this->m_prevStrafe && strafing);
	MAv4 los = snap ? this->m_piCharacter->GetLineOfSight() : this->m_piCharacter->GetLineOfSightInterp();
	const float *lp = AP_F4(los.m_Vector);
	float local[4];
	local[0] = 0.0f;
	local[1] = lp[1];
	local[2] = ps2Sqrt(lp[0] * lp[0] + lp[2] * lp[2]);
	local[3] = 1.0f;
	float smooth = this->m_fMoveUpSmooth;
	float delta = (strafing && validTarget) ? 1.0f - smooth : -smooth;
	this->m_fMoveUpSmooth = smooth + delta * 0.1f;
	local[1] = local[1] + g_fMoveUpLock * this->m_fMoveUpSmooth;
	float n[4];
	{
		float d = (local[0] * local[0] + local[1] * local[1]) + local[2] * local[2];
		float q = vu0RsqrtQ(d);
		for (int l = 0; l < 4; l++) n[l] = local[l] * q;
	}
	float v[4] = {0.0f - n[0], 0.0f - n[1], 0.0f - n[2], (1.0f - n[3]) - 1.0f};
	float offset[4];
	for (int l = 0; l < 4; l++) offset[l] = v[l] * g_fCamColLength;
	if (originalFreeAim) {
		for (int l = 0; l < 4; l++) offset[l] = offset[l] * 0.3f;
	}
	offset[3] = 1.0f;
	MAm4 someMat;
	someMat.setYRotation(this->m_worldAngleY);
	float *c3 = AP_F4(this->m_camMatrix.m_Matrix.col[3]);
	{
		const float *m0 = AP_F4(someMat.m_Matrix.col[0]);
		const float *m1 = AP_F4(someMat.m_Matrix.col[1]);
		const float *m2 = AP_F4(someMat.m_Matrix.col[2]);
		const float *m3 = AP_F4(someMat.m_Matrix.col[3]);
		for (int l = 0; l < 4; l++) {
			float t = ((m0[l] * offset[0] + m1[l] * offset[1]) + m2[l] * offset[2]) + m3[l] * offset[3];
			c3[l] = sp[l] + t;
		}
		c3[3] = 1.0f;
	}
	float target[4];
	for (int l = 0; l < 4; l++) target[l] = sp[l] + 0.0f;
	MAv4 from, to, up;
	memcpy(AP_F4(from.m_Vector), c3, 16);
	memcpy(AP_F4(to.m_Vector), target, 16);
	AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	MAm4 matOld = CreateLookAtMatrix(from, to, up);
	this->m_camMatrix = matOld;
	float heading = snap ? this->m_piCharacter->GetHeading() : this->m_piCharacter->GetHeadingInterp();
	this->m_prevFreeAim = freeAim;
	this->m_prevStrafe = strafing;
	if (PI < __builtin_fabsf(heading - this->m_worldAngleY)) {
		if (0.0f < this->m_worldAngleY) heading = heading + TWO_PI;
		else heading = heading - TWO_PI;
	}
	float moved;
	{
		const float *pp = AP_F4(this->m_prevPlayerPos.m_Vector);
		float d[4];
		for (int l = 0; l < 4; l++) d[l] = pp[l] - sp[l];
		moved = ps2Sqrt(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]);
	}
	if (this->m_piCharacter->IsStandingOnMissionTruck()) moved = 0.0f;
	float absDiff = __builtin_fabsf(heading - this->m_worldAngleY);
	this->m_prevPlayerPos = shoot;
	float step = moved * 0.29999998f;
	float sinDiff = vu0_sin(absDiff);
	step = step * (sinDiff * sinDiff);
	if (freeAim || strafing) step = absDiff;
	else if (centreCamera) step = absDiff * 0.05f;
	float angle = this->m_worldAngleY;
	if (angle < heading) {
		angle = angle + step;
		this->m_worldAngleY = angle;
		if (heading < angle) this->m_worldAngleY = heading;
	} else if (heading < angle) {
		angle = angle - step;
		this->m_worldAngleY = angle;
		if (angle < heading) this->m_worldAngleY = heading;
	}
	angle = this->m_worldAngleY;
	if (PI < angle) this->m_worldAngleY = angle - TWO_PI;
	else if (angle < -PI) this->m_worldAngleY = angle + TWO_PI;
	if (!validTarget && !strafing) this->m_worldAngleY = this->m_worldAngleY + (-rawRightX) * 0.03f;
	matOld = this->m_camMatrix;
	float interest;
	{
		float d[4];
		for (int l = 0; l < 4; l++) d[l] = c3[l] - target[l];
		interest = ps2Sqrt(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]);
	}
	IVehicle *vehicle = nullptr;
	if (this->m_piCharacter->GetVehicle().m_pPointer != nullptr) {
		vehicle = (IVehicle *)this->m_piCharacter->GetVehicle().m_pPointer;
	} else if (this->m_piCharacter->GetEnteringVehicle().m_pPointer != nullptr) {
		vehicle = (IVehicle *)this->m_piCharacter->GetEnteringVehicle().m_pPointer;
	}
	PHobject *phobjIgnore = nullptr;
	if (vehicle != nullptr)
		phobjIgnore = static_cast<IHandlingInternal *>(vehicle->GetHandling().m_pPointer)->GetPhysicsObject();
	CCameraCollision *collision = (CCameraCollision *)&this->m_cCollision;
	float fDist = 0.0f;
	bool hit = collision->Step(this->m_camMatrix, interest, phobjIgnore, 0.2f, &fDist, nullptr, false);
	float ratio = fDist / interest;   // PS2 FPU: x/0 gives +-max
	if (hit) {
		if (fDist < g_fCamColAbsoluteClosest) {
			float closest = g_fCamColAbsoluteClosest;
			this->m_fCurrentDistance = closest;
			fDist = closest;
			this->m_fDistanceFactor = closest / interest;
		} else {
			this->m_fDistanceFactor = ratio;
			this->m_fCurrentDistance = fDist;
		}
	} else {
		float factor = this->m_fDistanceFactor + (ratio - this->m_fDistanceFactor) * 0.03f;
		this->m_fDistanceFactor = factor;
		this->m_fCurrentDistance = interest * factor;
	}
	float cur = this->m_fCurrentDistance;
	if (0.3f < cur && !originalFreeAim) {
		this->m_fCurrentDistance = cur - 0.3f;
		cur = this->m_fCurrentDistance;
	}
	float base[3] = {0.0f + sp[0], 0.0f + sp[1], 0.0f + sp[2]};
	{
		const float *c2 = AP_F4(matOld.m_Matrix.col[2]);
		for (int l = 0; l < 4; l++) c3[l] = target[l] + c2[l] * cur;
	}
	float horiz;
	{
		float dx = c3[0] - base[0], dz = c3[2] - base[2];
		horiz = ps2Sqrt((dx * dx + 0.0f * 0.0f) + dz * dz);
	}
	float threshold, divisor, height;
	if (originalFreeAim) {
		threshold = 0.7f;
		divisor = 0.05f;
		height = 2.065f;
		if (this->m_piCharacter->IsCrouching()) height = 1.065f;
	} else {
		height = 2.065f;
		threshold = 1.5f;
		divisor = 0.7f;
	}
	MAv4 forceTarget;
	memcpy(AP_F4(forceTarget.m_Vector), target, 16);
	if (horiz < threshold) {
		float t = (horiz - threshold) / divisor;
		float farPoint[4];
		for (int l = 0; l < 4; l++) farPoint[l] = (target[l] - c3[l]) * 1000.0f + c3[l];
		farPoint[3] = 1.0f;   // asm 0x2984c8 (delay slot, always runs): swc1 1.0f, 0x11c($sp) = farPoint.w
		t = -t;
		if (1.0f < t) t = 1.0f;
		float camY = c3[1];
		MAv4 position = this->m_piCharacter->GetPosition();
		float e[4];
		for (int l = 0; l < 4; l++) e[l] = farPoint[l] - c3[l];
		float dd = ((e[0] * e[0] + e[1] * e[1]) + e[2] * e[2]) + e[3] * e[3];
		float y = ((AP_F4(position.m_Vector)[1] + height) - camY) * t + c3[1];
		if (!(dd < BITCAST(float, 0x2edbe6feu))) {
			float q = vu0RsqrtQ(dd);
			float dirY = e[1] * q + 0.3f;
			if (0.0f < dirY) y = y - dirY * 0.4f;
			if (c3[1] < y) {
				c3[1] = y;
				memcpy(AP_F4(forceTarget.m_Vector), farPoint, 16);
			}
		}
	}
	collision->ForceCameraMatrix(this->m_camMatrix, forceTarget);
	collision->AdjustMatrix(this->m_camMatrix);
	float fovTarget = originalFreeAim ? 0.66f : 1.0f;
	this->m_fFOVModulate = this->m_fFOVModulate + (fovTarget - this->m_fFOVModulate) * 0.05f;
}

// 0x2987b8 C3rdPersonCamera::GetMatrix
struct MAm4 C3rdPersonCamera::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
                    /* end of inlined section */
  fVar1 = AP_F4((this->m_camMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_camMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_camMatrix).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_camMatrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_camMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_camMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_camMatrix).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_camMatrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_camMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_camMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_camMatrix).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_camMatrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_camMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_camMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_camMatrix).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_camMatrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x2987e0 C3rdPersonCamera::Draw
void C3rdPersonCamera::Draw(struct SCameraDrawData &rDrawData) {
	auto *rDrawData__p = &rDrawData;
  ICharacter *pIVar1;
  ILodHint *ppIVar2;
  MAm4 MStack_50;
  
  pIVar1 = this->m_piCharacter;
  (rDrawData__p->fixed_lod).hint = ELodHint_AlwaysHigh;
  ppIVar2 = pIVar1;
  if (pIVar1 == (ICharacter *)0x0) {
    ppIVar2 = (ILodHint *)0x0;
  }
  (rDrawData__p->fixed_lod).ptr = (ILodHint *)ppIVar2;
  rDrawData__p->blend_to_lod = rDrawData__p->fixed_lod;
  rDrawData__p->fov = this->m_fFOVModulate * 1.308f;
  MStack_50 = LinearInterpolate(this->m_m4PreviousMatrix, this->m_camMatrix, *(MAreal *)_7hamster_g_aSingletons[0x25], 1, 2);
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[0] = AP_F4(MStack_50.m_Matrix.col[0])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[1] = AP_F4(MStack_50.m_Matrix.col[0])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[2] = AP_F4(MStack_50.m_Matrix.col[0])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[3] = AP_F4(MStack_50.m_Matrix.col[0])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[0] = AP_F4(MStack_50.m_Matrix.col[3])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[1] = AP_F4(MStack_50.m_Matrix.col[3])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[2] = AP_F4(MStack_50.m_Matrix.col[3])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[3] = AP_F4(MStack_50.m_Matrix.col[3])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[0] = AP_F4(MStack_50.m_Matrix.col[1])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[1] = AP_F4(MStack_50.m_Matrix.col[1])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[2] = AP_F4(MStack_50.m_Matrix.col[1])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[3] = AP_F4(MStack_50.m_Matrix.col[1])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[0] = AP_F4(MStack_50.m_Matrix.col[2])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[1] = AP_F4(MStack_50.m_Matrix.col[2])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[2] = AP_F4(MStack_50.m_Matrix.col[2])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[3] = AP_F4(MStack_50.m_Matrix.col[2])[3];
  return;
}

// 0x3c2ba0 C3rdPersonCamera::~C3rdPersonCamera
C3rdPersonCamera::~C3rdPersonCamera() {

  return;
}

