// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/CTrackingCharacterCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CTrackingCharacterCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x29e710 CTrackingCharacterCamera::Step
void CTrackingCharacterCamera::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 interest;
	// struct MAv4 rad;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
  ulong uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  int iVar18;
  MAv4 to;
  MAv4ref normal;
  float fVar19;
  MAv4ref from;
  MAm4 MStack_60;
  MAv4 rad;
  
  iVar18 = this->m_current_step + 1;
  this->m_current_step = iVar18;
  if (iVar18 == this->m_steps_per_update) {
    fVar2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[0];
    fVar3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[1];
    fVar4 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[2];
    fVar5 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[3];
    fVar19 = this->m_fCurrentFOV;
    fVar6 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[0];
    fVar7 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[1];
    fVar8 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[2];
    fVar9 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[3];
    fVar10 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[0];
    fVar11 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[1];
    fVar12 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[2];
    fVar13 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[3];
    fVar14 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[0];
    fVar15 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[1];
    fVar16 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[2];
    fVar17 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[3];
    this->m_current_step = 0;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[0] = fVar2;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[1] = fVar3;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[2] = fVar4;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[3] = fVar5;
    this->m_fPreviousFOV = fVar19;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[0] = fVar6;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[1] = fVar7;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[2] = fVar8;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[3] = fVar9;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[0] = fVar10;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[1] = fVar11;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[2] = fVar12;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[3] = fVar13;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[0] = fVar14;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[1] = fVar15;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[2] = fVar16;
    AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[3] = fVar17;
    to = this->GetInterestPosition();
    from.m_Vector = (this->m_matCurrentMatrix).m_Matrix.col[3];
    AP_F4(rad.m_Vector)[0] = AP_F4(from.m_Vector)[0] - AP_F4(to.m_Vector)[0];
    AP_F4(rad.m_Vector)[2] = AP_F4(from.m_Vector)[2] - AP_F4(to.m_Vector)[2];
    AP_F4(rad.m_Vector)[3] = AP_F4(from.m_Vector)[3] - AP_F4(to.m_Vector)[3];
    AP_F4(rad.m_Vector)[1] = 0.0f;
    if (1.0f <= SQRT(AP_F4(rad.m_Vector)[0] * AP_F4(rad.m_Vector)[0] + 0.0f + AP_F4(rad.m_Vector)[2] * AP_F4(rad.m_Vector)[2] + AP_F4(rad.m_Vector)[3] * AP_F4(rad.m_Vector)[3])) {
      uVar1 = SUB168(ZEXT416(0x3f800000),0) << 0x20;
      AP_F4(normal.m_Vector)[2] = 0.0f;
      AP_F4(normal.m_Vector)[3] = 0.0f;
      AP_F4(normal.m_Vector)[0] = BITCAST(float,(int)uVar1);
      AP_F4(normal.m_Vector)[1] = BITCAST(float,(int)(uVar1 >> 0x20));
      MStack_60 = CreateLookAtMatrix(from, AP_VEC<MAv4ref>(to.m_Vector), normal);
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[0] = AP_F4(MStack_60.m_Matrix.col[0])[0];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[1] = AP_F4(MStack_60.m_Matrix.col[0])[1];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[2] = AP_F4(MStack_60.m_Matrix.col[0])[2];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[3] = AP_F4(MStack_60.m_Matrix.col[0])[3];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[0] = AP_F4(MStack_60.m_Matrix.col[1])[0];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[1] = AP_F4(MStack_60.m_Matrix.col[1])[1];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[2] = AP_F4(MStack_60.m_Matrix.col[1])[2];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[3] = AP_F4(MStack_60.m_Matrix.col[1])[3];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[0] = AP_F4(MStack_60.m_Matrix.col[2])[0];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[1] = AP_F4(MStack_60.m_Matrix.col[2])[1];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[2] = AP_F4(MStack_60.m_Matrix.col[2])[2];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[3] = AP_F4(MStack_60.m_Matrix.col[2])[3];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[0] = AP_F4(MStack_60.m_Matrix.col[3])[0];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[1] = AP_F4(MStack_60.m_Matrix.col[3])[1];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[2] = AP_F4(MStack_60.m_Matrix.col[3])[2];
      AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[3] = AP_F4(MStack_60.m_Matrix.col[3])[3];
    }
    this->UpdateFOV();
  }
  return;
}

// 0x29e810 CTrackingCharacterCamera::Draw
void CTrackingCharacterCamera::Draw(struct SCameraDrawData &rDrawData) {
	// locals in the PS2 build (incl. inlined callees):
	// float fStepFraction;
	auto *rDrawData__p = &rDrawData;
  MAreal MVar1;
  float t;
  MAm4 MStack_70;
  
  t = (*(float *)_7hamster_g_aSingletons[0x25] + (float)this->m_current_step) /
      (float)this->m_steps_per_update;
  MVar1 = LinearInterpolate(this->m_fPreviousFOV,this->m_fCurrentFOV,t);
  rDrawData__p->fov = MVar1;
  MStack_70 = LinearInterpolate(this->m_matPreviousMatrix, this->m_matCurrentMatrix, t, 1, 2);
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[0] = AP_F4(MStack_70.m_Matrix.col[0])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[1] = AP_F4(MStack_70.m_Matrix.col[0])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[2] = AP_F4(MStack_70.m_Matrix.col[0])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[3] = AP_F4(MStack_70.m_Matrix.col[0])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[0] = AP_F4(MStack_70.m_Matrix.col[1])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[1] = AP_F4(MStack_70.m_Matrix.col[1])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[2] = AP_F4(MStack_70.m_Matrix.col[1])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[3] = AP_F4(MStack_70.m_Matrix.col[1])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[0] = AP_F4(MStack_70.m_Matrix.col[2])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[1] = AP_F4(MStack_70.m_Matrix.col[2])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[2] = AP_F4(MStack_70.m_Matrix.col[2])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[3] = AP_F4(MStack_70.m_Matrix.col[2])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[0] = AP_F4(MStack_70.m_Matrix.col[3])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[1] = AP_F4(MStack_70.m_Matrix.col[3])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[2] = AP_F4(MStack_70.m_Matrix.col[3])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[3] = AP_F4(MStack_70.m_Matrix.col[3])[3];
  rDrawData__p->blur = this->m_fBlur;
  rDrawData__p->speed_multiplier = this->m_fSpeedMultiplier;
  (rDrawData__p->fixed_lod).ptr = (this->m_piLodHint).m_pPointer;
  (rDrawData__p->fixed_lod).hint = this->m_eLodHint;
  rDrawData__p->blend_to_lod = rDrawData__p->fixed_lod;
  rDrawData__p->blend_from_lod = rDrawData__p->blend_to_lod;
  return;
}

// 0x29e900 CTrackingCharacterCamera::UpdateFOV
void CTrackingCharacterCamera::UpdateFOV() {
	// locals in the PS2 build (incl. inlined callees):
	// float scr_z;
	// MAreal result;
  float matCurrentMatrix_y;
  float matCurrentMatrix_z;
  float matCurrentMatrix_w;
  MAv4 interestPosition;
  MAreal MVar5;
  float fVar6;
  
  interestPosition = this->GetInterestPosition();
  fVar6 = AP_F4(interestPosition.m_Vector)[0] - AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[0];
  matCurrentMatrix_y = AP_F4(interestPosition.m_Vector)[1] - AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[1];
  matCurrentMatrix_z = AP_F4(interestPosition.m_Vector)[2] - AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[2];
  matCurrentMatrix_w = AP_F4(interestPosition.m_Vector)[3] - AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[3];
  fVar6 = SQRT(fVar6 * fVar6 + matCurrentMatrix_y * matCurrentMatrix_y + matCurrentMatrix_z * matCurrentMatrix_z + matCurrentMatrix_w * matCurrentMatrix_w) *
          (this->m_fZoomScale - 1.0f) * 8.5625f + 256.0f;
  if (800.0f < fVar6) {
    fVar6 = 800.0f;
  }
  MVar5 = maATan(120.0f / (fVar6 * (this->m_fZoomScale * 0.7248497f + -0.44969946f)));
  this->m_fCurrentFOV = MVar5;
  return;
}

// 0x29ea18 CTrackingCharacterCamera::Initialise
struct CTrackingCharacterCamera *CTrackingCharacterCamera::Initialise(MAv4ref v4Position, struct CAutoPtr_const_ICharacter_int_ piInterest, float zoom, float blur, float speed_multiplier, float offset, struct CAutoPtr_const_ILodHint_int_ piLOD, ELodHint eLOD, int steps_per_update) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  unsigned __int128 auVar1;
  MAv4 MVar2;
  MAm4 MStack_70;
  
  auVar1 = (unsigned __int128)0x0;
  this->m_fZoomScale = zoom;
  this->m_fBlur = blur;
  this->m_fSpeedMultiplier = speed_multiplier;
  this->m_fOffset = offset;
  this->m_eLodHint = eLOD;
  (this->m_piLodHint).m_pPointer = piLOD.m_pPointer;
  (this->m_piCharacter).m_pPointer = piInterest.m_pPointer;
  MVar2 = this->GetInterestPosition();
  MStack_70 = CreateLookAtMatrix(AP_VEC<MAv4ref>((auVar1 | (unsigned __int128)v4Position.m_Vector)), AP_VEC<MAv4ref>((auVar1 | (unsigned __int128)MVar2.m_Vector)), AP_VEC<MAv4ref>(ZEXT816(0x3f80000000000000)));
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[0] = AP_F4(MStack_70.m_Matrix.col[0])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[1] = AP_F4(MStack_70.m_Matrix.col[0])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[2] = AP_F4(MStack_70.m_Matrix.col[0])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[3] = AP_F4(MStack_70.m_Matrix.col[0])[3];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[0] = AP_F4(MStack_70.m_Matrix.col[1])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[1] = AP_F4(MStack_70.m_Matrix.col[1])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[2] = AP_F4(MStack_70.m_Matrix.col[1])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[3] = AP_F4(MStack_70.m_Matrix.col[1])[3];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[0] = AP_F4(MStack_70.m_Matrix.col[2])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[1] = AP_F4(MStack_70.m_Matrix.col[2])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[2] = AP_F4(MStack_70.m_Matrix.col[2])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[3] = AP_F4(MStack_70.m_Matrix.col[2])[3];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[0] = AP_F4(MStack_70.m_Matrix.col[3])[0];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[1] = AP_F4(MStack_70.m_Matrix.col[3])[1];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[2] = AP_F4(MStack_70.m_Matrix.col[3])[2];
  AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[3] = AP_F4(MStack_70.m_Matrix.col[3])[3];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[0] = AP_F4(MStack_70.m_Matrix.col[0])[0];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[1] = AP_F4(MStack_70.m_Matrix.col[0])[1];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[2] = AP_F4(MStack_70.m_Matrix.col[0])[2];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[0])[3] = AP_F4(MStack_70.m_Matrix.col[0])[3];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[0] = AP_F4(MStack_70.m_Matrix.col[1])[0];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[1] = AP_F4(MStack_70.m_Matrix.col[1])[1];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[2] = AP_F4(MStack_70.m_Matrix.col[1])[2];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[1])[3] = AP_F4(MStack_70.m_Matrix.col[1])[3];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[0] = AP_F4(MStack_70.m_Matrix.col[2])[0];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[1] = AP_F4(MStack_70.m_Matrix.col[2])[1];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[2] = AP_F4(MStack_70.m_Matrix.col[2])[2];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[2])[3] = AP_F4(MStack_70.m_Matrix.col[2])[3];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[0] = AP_F4(MStack_70.m_Matrix.col[3])[0];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[1] = AP_F4(MStack_70.m_Matrix.col[3])[1];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[2] = AP_F4(MStack_70.m_Matrix.col[3])[2];
  AP_F4((this->m_matPreviousMatrix).m_Matrix.col[3])[3] = AP_F4(MStack_70.m_Matrix.col[3])[3];
  this->UpdateFOV();
  this->m_steps_per_update = steps_per_update;
  this->m_fPreviousFOV = this->m_fCurrentFOV;
  this->m_current_step = 0;
  return this;
}

// 0x29eaf0 CTrackingCharacterCamera::GetMatrix
struct MAm4 CTrackingCharacterCamera::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_matCurrentMatrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_matCurrentMatrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_matCurrentMatrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_matCurrentMatrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x29eb18 CTrackingCharacterCamera::GetInterestPosition
struct MAv4 CTrackingCharacterCamera::GetInterestPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 interest;
  ICharacter *pIVar1;
  MAv4 MVar3;
  MAv4 MVar4;
  
  pIVar1 = (this->m_piCharacter).m_pPointer;
  MVar3 = (pIVar1)->GetTargettablePosition();
  AP_F4(MVar4.m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
  AP_F4(MVar4.m_Vector)[1] = AP_F4(MVar3.m_Vector)[1] + this->m_fOffset;
  AP_F4(MVar4.m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
  AP_F4(MVar4.m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
  return AP_VEC<MAv4>(MVar4.m_Vector);
}

