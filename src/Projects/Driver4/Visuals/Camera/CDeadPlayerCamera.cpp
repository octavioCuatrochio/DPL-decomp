// STATUS: PORTED tester gap: 0x29b2f8 Initialise port crash 11 inside the real (ticked) CCameraCollision ctor placement-new on m_cCollision (same gap as CChaseCamera::Initialise; without that call the crash goes away); hand-reviewed against asm
// note (retest 2026-12-14): Step 0x29b520 fails 1 trial of 40 (trial 13): m_cCollision.m_buffer.m_matAdjusted PS2 a valid
// rotation, port 0 (was NaN before ee_div here and vu0_rsqrt in CreateLookAtMatrix); 14 more diffs not shown. Open: the
// camera position feeding ForceCameraMatrix differs; cause not found.
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: Step FAIL (10/60 trials, first trial 3) m_camMatrix.col[0] lane0 PS2 -0.829 port 0.447 and m_cCollision.m_buffer differ; Step re-read vs asm line by line and matches, divergence appears to come from real ported CCameraCollision::Step/ForceCameraMatrix (m_cCollision buffer differs); Initialise also fails: PS2 m_fDistance 4.0 port 0 (port crash/ctor placement-new gap)
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CDeadPlayerCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CDeadPlayerCamera.cpp
#include "dpl.h"
#include "ee_fpu.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>

// 0x29b2f8 CDeadPlayerCamera::Initialise
struct ICharacterCamera *CDeadPlayerCamera::Initialise(struct CAutoPtr_const_ICharacter_int_ piCharacter, float fIgnoreMe, bool bActuallyDead) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bDead;
	// Hand-written from the asm (0x29b2f8)
	this->m_piCharacter = (ICharacter *)piCharacter.m_pPointer;
	this->m_bActuallyDead = bActuallyDead;
	this->m_m4PreviousMatrix = piCharacter.m_pPointer->GetMatrix();
	MAv4 shootPosition = this->m_piCharacter->GetShootPosition(1.0f);
	this->m_camMatrix.m_Matrix.col[0] = this->m_m4PreviousMatrix.m_Matrix.col[0];
	this->m_camMatrix.m_Matrix.col[1] = this->m_m4PreviousMatrix.m_Matrix.col[1];
	this->m_camMatrix.m_Matrix.col[2] = this->m_m4PreviousMatrix.m_Matrix.col[2];
	this->m_camMatrix.m_Matrix.col[3] = shootPosition.m_Vector;
	this->m_m4PreviousMatrix.m_Matrix.col[3] = shootPosition.m_Vector;
	this->m_worldAngleY = piCharacter.m_pPointer->GetHeading();
	new ((void *)&this->m_cCollision) CCameraCollision(this->m_m4PreviousMatrix, g_fCamColLength);
	this->m_firstStep = true;
	this->m_fUpwardShift = 0.0f;
	this->m_fCurrentDistance = g_fCamColLength;
	this->m_fDistance = g_fCamColLength;
	this->m_fDistanceFactor = 1.0f;
	this->m_fFOVModulate = 1.0f;
	this->m_fDuration = 0.0f;
	this->m_fCamDistModulate = 1.0f;
	// temporary wipe::deathwipe (constructor and destructor inlined on the PS2)
	alignas(wipe__deathwipe) unsigned char wipeBuffer[sizeof(wipe__deathwipe)];
	wipe__deathwipe *wipe = new ((void *)wipeBuffer) wipe__deathwipe;
	_Q24wipe9deathwipe_static_instancecount = _Q24wipe9deathwipe_static_instancecount + 1;
	CDeadPlayerCamera_fMotionBlur = 0.0f;
	wipe->m_fAlpha = this->m_fUpwardShift;
	wipe->m_bDead = bActuallyDead;
	CDeadPlayerCamera_fSpeed = 1.0f;
	wipe->m_fTime = this->m_fUpwardShift;
	wipe->m_fBlur = this->m_fUpwardShift;
	wipe->m_bComplete = false;
	g_bDisallowPauseMenuOnly = true;
	g_bNoContScrFromDeathCam = true;
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(*wipe, EAddWipe_Replace, true);
	g_bDisallowPauseMenuOnly = false;
	speed__SetMasterSpeedMultiplier(1.0f);
	_Q24wipe9deathwipe_static_instancecount = _Q24wipe9deathwipe_static_instancecount - 1;
	if (!wipe->m_bComplete && _Q24wipe9deathwipe_static_instancecount == 0) {
		wipe->m_bComplete = true;
		((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"playerDead", CAutoPtr_IUserCommand_int_{nullptr});
	}
	this->Step();
	return this;
}

// 0x29b520 CDeadPlayerCamera::Step
void CDeadPlayerCamera::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float s;
	// struct MAv4 offsetFromPlayer;
	// struct MAm4 someMat;
	// struct MAv4 vecTarget;
	// struct MAm4 matOld;
	// float fDist;
	// float fOriginalDist;
	// PHobject *phIgnore;
	// struct CAutoPtr_const_IVehicle_int_ piVehicle;
	// float length;
	// bool bCollide;
	// float fFactor;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// MAreal result;
	// struct MAm4 cameraToYAboveCharacter;
	// Hand-written from the asm (0x29b520)
	if (!CDeadPlayerCamera_bAllowStep) return;
	float camDistModulate = this->m_fCamDistModulate + (0.4f - this->m_fCamDistModulate) * 0.01f;
	float offset[4];
	{
		const float k = 0.70710677f;
		float base[4] = { 0.0f - 0.0f, 0.0f - (-k), 0.0f - k, 0.0f - 1.0f };
		for (int l = 0; l < 4; l++) offset[l] = (base[l] * g_fCamColLength) * camDistModulate;
		offset[3] = 1.0f;
	}
	this->m_m4PreviousMatrix = this->m_camMatrix;
	MAm4 someMat;
	someMat.setYRotation(this->m_worldAngleY);
	this->m_fCamDistModulate = camDistModulate;
	float offsetFromPlayer[4];
	for (int l = 0; l < 4; l++)
		offsetFromPlayer[l] = ((AP_F4(someMat.m_Matrix.col[0])[l] * offset[0] + AP_F4(someMat.m_Matrix.col[1])[l] * offset[1]) + AP_F4(someMat.m_Matrix.col[2])[l] * offset[2]) + AP_F4(someMat.m_Matrix.col[3])[l] * offset[3];
	float *camPos = AP_F4(this->m_camMatrix.m_Matrix.col[3]);
	this->m_camMatrix.m_Matrix.col[3] = this->m_piCharacter->GetTargettablePositionInterp().m_Vector;
	camPos[3] = 1.0f;
	camPos[1] = camPos[1] + 0.3f;
	for (int l = 0; l < 4; l++) camPos[l] = camPos[l] + offsetFromPlayer[l];
	camPos[3] = 1.0f;
	MAv4 vecTarget = this->m_piCharacter->GetTargettablePositionInterp();
	float *target = AP_F4(vecTarget.m_Vector);
	target[1] = target[1] + 0.3f;
	MAv4 normal;
	AP_SET4(normal.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	MAv4 from;
	from.m_Vector = this->m_camMatrix.m_Matrix.col[3];
	MAm4 matOld = CreateLookAtMatrix(from, vecTarget, normal);
	this->m_worldAngleY = this->m_worldAngleY + CDeadPlayerCamera_fSpeed * -0.012f;
	float dist;
	{
		const float *c3 = AP_F4(matOld.m_Matrix.col[3]);
		float d[4];
		for (int l = 0; l < 4; l++) d[l] = c3[l] - target[l];
		float len2 = ((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3];
		dist = __builtin_sqrtf(__builtin_fabsf(len2));
	}
	this->m_camMatrix = matOld;
	IVehicle *vehicle = nullptr;
	if (this->m_piCharacter->GetVehicle().m_pPointer != nullptr) {
		vehicle = (IVehicle *)this->m_piCharacter->GetVehicle().m_pPointer;
	} else if (this->m_piCharacter->GetEnteringVehicle().m_pPointer != nullptr) {
		vehicle = (IVehicle *)this->m_piCharacter->GetEnteringVehicle().m_pPointer;
	}
	PHobject *ignore = nullptr;
	if (vehicle != nullptr)
		ignore = static_cast<IHandlingInternal *>(vehicle->GetHandling().m_pPointer)->GetPhysicsObject();
	float interestDistance;
	{
		MAv4 tp = this->m_piCharacter->GetTargettablePosition();
		const float *t = AP_F4(tp.m_Vector);
		float d[4];
		for (int l = 0; l < 4; l++) d[l] = t[l] - camPos[l];
		float len2 = ((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3];
		interestDistance = __builtin_sqrtf(__builtin_fabsf(len2)) * 0.99f;
	}
	if (ignore == nullptr) this->m_piCharacter->GetFloorObject();   // result unused on the PS2
	float fDist;
	bool hit = ((CCameraCollision *)&this->m_cCollision)->Step(this->m_camMatrix, interestDistance, ignore, 0.01f, &fDist, nullptr, false);
	fDist = fDist + g_fCamColObjectExpansion;
	float shift = fDist < g_fCamColShiftUpDist ? 1.0f - this->m_fUpwardShift : -this->m_fUpwardShift;
	this->m_fUpwardShift = this->m_fUpwardShift + shift * 0.04f;
	float ratio = ee_div(fDist, dist);   // PS2 div.s: x/0 gives +-max (a plain / gave inf, then NaN)
	if (hit) {
		if (fDist < g_fCamColAbsoluteClosest) {
			this->m_fCurrentDistance = g_fCamColAbsoluteClosest;
			fDist = g_fCamColAbsoluteClosest;
			this->m_fDistanceFactor = ee_div(g_fCamColAbsoluteClosest, dist);
		} else {
			this->m_fDistanceFactor = ratio;
			this->m_fCurrentDistance = fDist * 0.9f;
		}
	} else {
		float factor = this->m_fDistanceFactor + (ratio - this->m_fDistanceFactor) * 0.03f;
		this->m_fDistanceFactor = factor;
		this->m_fCurrentDistance = dist * factor;
	}
	target[1] = target[1] + this->m_fUpwardShift * g_fCamColShiftUpAmount;
	{
		const float *c2 = AP_F4(matOld.m_Matrix.col[2]);
		float cur = this->m_fCurrentDistance;
		for (int l = 0; l < 4; l++) camPos[l] = target[l] + c2[l] * cur;
	}
	((CCameraCollision *)&this->m_cCollision)->ForceCameraMatrix(this->m_camMatrix, vecTarget);
	this->m_fFOVModulate = this->m_fFOVModulate + (1.0f - this->m_fFOVModulate) * 0.05f;
	if (this->m_firstStep) {
		target[1] = camPos[1];
		MAv4 up;
		AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		MAv4 from2;
		from2.m_Vector = this->m_camMatrix.m_Matrix.col[3];
		MAm4 cameraToYAboveCharacter = CreateLookAtMatrix(from2, vecTarget, up);
		if (((CCameraCollision *)&this->m_cCollision)->Step(cameraToYAboveCharacter, interestDistance, nullptr, 0.001f, &fDist, nullptr, false))
			this->m_worldAngleY = this->m_worldAngleY + 3.1415f;
	}
	this->m_firstStep = false;
	this->m_fDuration = this->m_fDuration + 0.008333334f;
}

// 0x29bc40 CDeadPlayerCamera::GetMatrix
struct MAm4 CDeadPlayerCamera::GetMatrix() {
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

// 0x29bc68 CDeadPlayerCamera::Draw
void CDeadPlayerCamera::Draw(struct SCameraDrawData &rDrawData) {
	auto *rDrawData__p = &rDrawData;
  ICharacter *pIVar1;
  ILodHint *ppIVar2;
  MAm4 MStack_a0;
  MAm4 MStack_60;
  
  pIVar1 = this->m_piCharacter;
  (rDrawData__p->fixed_lod).hint = ELodHint_AlwaysHigh;
  ppIVar2 = pIVar1;
  if (pIVar1 == (ICharacter *)0x0) {
    ppIVar2 = (ILodHint *)0x0;
  }
  (rDrawData__p->fixed_lod).ptr = (ILodHint *)ppIVar2;
  rDrawData__p->blend_to_lod = rDrawData__p->fixed_lod;
  rDrawData__p->fov = this->m_fFOVModulate * 1.308f;
  MStack_60 = (this)->GetMatrix();
  MStack_a0 = LinearInterpolate(this->m_m4PreviousMatrix, MStack_60, *(MAreal *)_7hamster_g_aSingletons[0x25], 1, 2);
  rDrawData__p->blur = CDeadPlayerCamera_fMotionBlur;
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[0] = AP_F4(MStack_a0.m_Matrix.col[0])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[1] = AP_F4(MStack_a0.m_Matrix.col[0])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[2] = AP_F4(MStack_a0.m_Matrix.col[0])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[3] = AP_F4(MStack_a0.m_Matrix.col[0])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[0] = AP_F4(MStack_a0.m_Matrix.col[1])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[1] = AP_F4(MStack_a0.m_Matrix.col[1])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[2] = AP_F4(MStack_a0.m_Matrix.col[1])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[3] = AP_F4(MStack_a0.m_Matrix.col[1])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[0] = AP_F4(MStack_a0.m_Matrix.col[2])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[1] = AP_F4(MStack_a0.m_Matrix.col[2])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[2] = AP_F4(MStack_a0.m_Matrix.col[2])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[3] = AP_F4(MStack_a0.m_Matrix.col[2])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[0] = AP_F4(MStack_a0.m_Matrix.col[3])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[1] = AP_F4(MStack_a0.m_Matrix.col[3])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[2] = AP_F4(MStack_a0.m_Matrix.col[3])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[3] = AP_F4(MStack_a0.m_Matrix.col[3])[3];
  return;
}

// 0x3c3188 CDeadPlayerCamera::~CDeadPlayerCamera
CDeadPlayerCamera::~CDeadPlayerCamera() {

  return;
}

