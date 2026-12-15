// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Shooting/Bullseye.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Shooting/Bullseye.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>
#include <stdint.h>


static inline float bullseye_rsqrt(float x) {
	// VU0 vrsqrt / FPU rsqrt.s; PS2 FPU uses |x|
	return vu0_rsqrt(1.0f, fabsf(x));
}
static inline float bullseye_dot4(const float *a, const float *b) {
	return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
}
// 0x270e78 CBullseye::GetPriority
float CBullseye::GetPriority(struct MAv4 position, struct MAv4 direction, struct MAv4 up, struct CTarget &targetRef, MAv4ref cameraPosition, MAv4ref cameraDirection, bool bUseCamera, struct STargetAngleBounds &angleBounds, struct STargetPriority &anglePriority) {
	// locals in the PS2 build (incl. inlined callees):
	// struct STargetAngleBounds &angleBounds;
	// struct STargetPriority &anglePriority;
	// MAreal priority;
	// struct MAv4 vTargetPos;
	// MAreal fTargetLenSq;
	// struct MAv4 right;
	// struct MAq qRot;
	// struct MAm4 mLower;
	// struct MAm4 mUpper;
	// MAreal result;
	// MAreal dummy;
	// struct MAv4 &rhs;
	// struct MAm4 mCenter;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal halfTheta;
	// float result;
	// int128_t vec1;
	// struct MAm4 result;
	// struct MAv4 upper;
	// MAreal dist;
	// struct MAv4 vPlaneEq;
	// struct MAm4 mCentre;
	auto *targetRef__p = &targetRef;
	auto *angleBounds__p = &angleBounds;
	auto *anglePriority__p = &anglePriority;
  eTargetBias eVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAreal MVar7;
  MAv4 MVar8;
  float fVar10;
  unsigned __int128 auVar9;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  unsigned __int128 auVar24;
  float fVar25;
  MAm4 mLower;
  MAm4 mUpper;
  MAm4 mCenter;
  MAm4 result;
  MAq qRot;
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  float fStack_c4;
  MAv4 right;
  
  MVar7 = ApRo<4, 0xff, 0xff, 0x7f, 0x7f>();
  fVar11 = AP_F4(up.m_Vector)[0];
  fVar12 = AP_F4(up.m_Vector)[1];
  fVar13 = AP_F4(up.m_Vector)[2];
  fVar14 = AP_F4(up.m_Vector)[3];
  fVar16 = 1.0f;
  fStack_d0 = AP_F4(direction.m_Vector)[0];
  fStack_cc = AP_F4(direction.m_Vector)[1];
  fStack_c8 = AP_F4(direction.m_Vector)[2];
  fStack_c4 = AP_F4(direction.m_Vector)[3];
  anglePriority__p->m_fDistance = ApRo<4, 0xff, 0xff, 0x7f, 0x7f>();
  fVar19 = -3.40282347e+38f;
  anglePriority__p->m_fAngle = MVar7;
  MVar8 = ((CTarget *)(targetRef__p))->CTarget::GetPosition();
  fVar17 = AP_F4(MVar8.m_Vector)[0];
  fVar18 = AP_F4(MVar8.m_Vector)[1];
  fVar20 = AP_F4(MVar8.m_Vector)[2];
  fVar10 = AP_F4(MVar8.m_Vector)[3];
  if (bUseCamera) {
    MVar8 = ((CTarget *)(targetRef__p))->CTarget::GetPosition();
    fVar3 = AP_F4(MVar8.m_Vector)[0] - AP_F4(cameraPosition.m_Vector)[0];
    fVar4 = AP_F4(MVar8.m_Vector)[1] - AP_F4(cameraPosition.m_Vector)[1];
    fVar5 = AP_F4(MVar8.m_Vector)[2] - AP_F4(cameraPosition.m_Vector)[2];
    fVar6 = AP_F4(MVar8.m_Vector)[3] - AP_F4(cameraPosition.m_Vector)[3];
    fVar15 = vu0_rsqrt(1.0f, fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);
    if (fVar3 * fVar15 * fStack_d0 + fVar4 * fVar15 * fStack_cc + fVar5 * fVar15 * fStack_c8 + fVar6 * fVar15 * fStack_c4 < angleBounds__p->m_fCamera) {
      return fVar19;
    }
  }
  fVar3 = fVar17 - AP_F4(position.m_Vector)[0];
  fVar4 = fVar18 - AP_F4(position.m_Vector)[1];
  fVar5 = fVar20 - AP_F4(position.m_Vector)[2];
  fVar6 = fVar10 - AP_F4(position.m_Vector)[3];
  fVar19 = fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6;
  if (fVar19 <= 1e-05f) {
    return ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
  }
  if ((angleBounds__p->m_bRangeBound == true) && (angleBounds__p->m_fRangeMax * angleBounds__p->m_fRangeMax < fVar19)) {
    return ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
  }
  fVar19 = fVar3 * fVar11 + fVar4 * fVar12 + fVar5 * fVar13 + fVar6 * fVar14;
  fVar15 = fVar17 * fVar11 + fVar18 * fVar12 + fVar20 * fVar13 + fVar10 * fVar14;
  fVar3 = fVar3 - fVar11 * fVar19;
  fVar4 = fVar4 - fVar12 * fVar19;
  fVar5 = fVar5 - fVar13 * fVar19;
  fVar6 = fVar6 - fVar14 * fVar19;
  fVar19 = 1e-05f;
  AP_F4(right.m_Vector)[0] = fVar12 * fStack_c8 - fStack_cc * fVar13;
  AP_F4(right.m_Vector)[1] = fVar13 * fStack_d0 - fStack_c8 * fVar11;
  AP_F4(right.m_Vector)[2] = fVar11 * fStack_cc - fStack_d0 * fVar12;
  AP_F4(right.m_Vector)[3] = fVar16 - fVar16;
  if (1e-05f < angleBounds__p->m_fCentre) {
    auVar9 = ZEXT416((uint)(BITCAST(int,fVar12) >> 0x1f)) << 0x60 |
             ZEXT416((uint)(BITCAST(int,fVar11) >> 0x1f)) << 0x40 |
             ZEXT416(BITCAST(uint,fVar12)) << 0x20 | ZEXT416(BITCAST(uint,fVar11));
    fVar22 = AP_LN<0,4>(auVar9);
    fVar23 = AP_LN<4,4>(auVar9);
    AP_LNSET<0,8>(auVar9, (long)BITCAST(int,angleBounds__p->m_fCentre * 0.5f));
    fVar25 = fVar16 / SQRT(fVar22 * fVar22 + fVar23 * fVar23 + fVar13 * fVar13);
    auVar24 = AP_VU0_SIN(auVar9);
    auVar9 = AP_VU0_COS(auVar9);
    fVar21 = AP_LN<0,4>(auVar24);
    AP_F4(qRot.m_Quaternion)[0] = fVar22 * fVar25 * fVar21;
    AP_F4(qRot.m_Quaternion)[1] = fVar23 * fVar25 * fVar21;
    AP_F4(qRot.m_Quaternion)[2] = fVar13 * fVar25 * fVar21;
    AP_F4(qRot.m_Quaternion)[3] = fVar16 * AP_LN<0,4>(auVar9);
    ((MAm4 *)(&result))->MAm4::initFromQandV3(qRot, AP_VEC<MAv3>(ZEXT816(0)));
    fVar23 = AP_F4(result.m_Matrix.col[0])[1] * fStack_d0;
    fVar25 = AP_F4(result.m_Matrix.col[0])[2] * fStack_d0;
    fVar2 = AP_F4(result.m_Matrix.col[0])[3] * fStack_d0;
    fVar16 = AP_F4(result.m_Matrix.col[1])[2] * fStack_cc;
    fVar21 = AP_F4(result.m_Matrix.col[1])[3] * fStack_cc;
    fVar22 = AP_F4(result.m_Matrix.col[2])[3] * fStack_c8;
    fStack_d0 = AP_F4(result.m_Matrix.col[0])[0] * fStack_d0 + AP_F4(result.m_Matrix.col[1])[0] * fStack_cc +
                AP_F4(result.m_Matrix.col[2])[0] * fStack_c8 + AP_F4(result.m_Matrix.col[3])[0] * fStack_c4;
    fStack_cc = fVar23 + AP_F4(result.m_Matrix.col[1])[1] * fStack_cc +
                AP_F4(result.m_Matrix.col[2])[1] * fStack_c8 + AP_F4(result.m_Matrix.col[3])[1] * fStack_c4;
    fStack_c8 = fVar25 + fVar16 + AP_F4(result.m_Matrix.col[2])[2] * fStack_c8 +
                AP_F4(result.m_Matrix.col[3])[2] * fStack_c4;
    fStack_c4 = fVar2 + fVar21 + fVar22 + AP_F4(result.m_Matrix.col[3])[3] * fStack_c4;
    fVar23 = AP_F4(result.m_Matrix.col[0])[1] * AP_F4(right.m_Vector)[0];
    fVar25 = AP_F4(result.m_Matrix.col[0])[2] * AP_F4(right.m_Vector)[0];
    fVar2 = AP_F4(result.m_Matrix.col[0])[3] * AP_F4(right.m_Vector)[0];
    fVar16 = AP_F4(result.m_Matrix.col[1])[2] * AP_F4(right.m_Vector)[1];
    fVar21 = AP_F4(result.m_Matrix.col[1])[3] * AP_F4(right.m_Vector)[1];
    fVar22 = AP_F4(result.m_Matrix.col[2])[3] * AP_F4(right.m_Vector)[2];
    AP_F4(right.m_Vector)[0] =
         AP_F4(result.m_Matrix.col[0])[0] * AP_F4(right.m_Vector)[0] +
         AP_F4(result.m_Matrix.col[1])[0] * AP_F4(right.m_Vector)[1] +
         AP_F4(result.m_Matrix.col[2])[0] * AP_F4(right.m_Vector)[2] +
         AP_F4(result.m_Matrix.col[3])[0] * AP_F4(right.m_Vector)[3];
    AP_F4(right.m_Vector)[1] =
         fVar23 + AP_F4(result.m_Matrix.col[1])[1] * AP_F4(right.m_Vector)[1] +
         AP_F4(result.m_Matrix.col[2])[1] * AP_F4(right.m_Vector)[2] +
         AP_F4(result.m_Matrix.col[3])[1] * AP_F4(right.m_Vector)[3];
    AP_F4(right.m_Vector)[2] =
         fVar25 + fVar16 + AP_F4(result.m_Matrix.col[2])[2] * AP_F4(right.m_Vector)[2] +
         AP_F4(result.m_Matrix.col[3])[2] * AP_F4(right.m_Vector)[3];
    AP_F4(right.m_Vector)[3] = fVar2 + fVar21 + fVar22 + AP_F4(result.m_Matrix.col[3])[3] * AP_F4(right.m_Vector)[3];
    AP_F4(mCenter.m_Matrix.col[0])[0] = AP_F4(result.m_Matrix.col[0])[0];
    AP_F4(mCenter.m_Matrix.col[0])[1] = AP_F4(result.m_Matrix.col[0])[1];
    AP_F4(mCenter.m_Matrix.col[0])[2] = AP_F4(result.m_Matrix.col[0])[2];
    AP_F4(mCenter.m_Matrix.col[0])[3] = AP_F4(result.m_Matrix.col[0])[3];
    AP_F4(mCenter.m_Matrix.col[1])[0] = AP_F4(result.m_Matrix.col[1])[0];
    AP_F4(mCenter.m_Matrix.col[1])[1] = AP_F4(result.m_Matrix.col[1])[1];
    AP_F4(mCenter.m_Matrix.col[1])[2] = AP_F4(result.m_Matrix.col[1])[2];
    AP_F4(mCenter.m_Matrix.col[1])[3] = AP_F4(result.m_Matrix.col[1])[3];
    AP_F4(mCenter.m_Matrix.col[2])[0] = AP_F4(result.m_Matrix.col[2])[0];
    AP_F4(mCenter.m_Matrix.col[2])[1] = AP_F4(result.m_Matrix.col[2])[1];
    AP_F4(mCenter.m_Matrix.col[2])[2] = AP_F4(result.m_Matrix.col[2])[2];
    AP_F4(mCenter.m_Matrix.col[2])[3] = AP_F4(result.m_Matrix.col[2])[3];
    AP_F4(mCenter.m_Matrix.col[3])[0] = AP_F4(result.m_Matrix.col[3])[0];
    AP_F4(mCenter.m_Matrix.col[3])[1] = AP_F4(result.m_Matrix.col[3])[1];
    AP_F4(mCenter.m_Matrix.col[3])[2] = AP_F4(result.m_Matrix.col[3])[2];
    AP_F4(mCenter.m_Matrix.col[3])[3] = AP_F4(result.m_Matrix.col[3])[3];
  }
  fVar16 = vu0_rsqrt(1.0f, fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);
  anglePriority__p->m_fDistance = 1.0f / fVar16;
  anglePriority__p->m_fAngle =
       (fVar3 * fStack_d0 + fVar4 * fStack_cc + fVar5 * fStack_c8 + fVar6 * fStack_c4) * fVar16;
  ((MAm4 *)(&mLower))->MAm4::setYRotation(angleBounds__p->m_fMin - angleBounds__p->m_fCentre);
  ((MAm4 *)(&mUpper))->MAm4::setYRotation(angleBounds__p->m_fMax - angleBounds__p->m_fCentre);
  fVar17 = AP_F4(right.m_Vector)[0] * (fVar17 - fVar11 * fVar15) +
           AP_F4(right.m_Vector)[1] * (fVar18 - fVar12 * fVar15) +
           AP_F4(right.m_Vector)[2] * (fVar20 - fVar13 * fVar15) +
           -(AP_F4(right.m_Vector)[0] * AP_F4(position.m_Vector)[0] + AP_F4(right.m_Vector)[1] * AP_F4(position.m_Vector)[1] + AP_F4(right.m_Vector)[2] * AP_F4(position.m_Vector)[2] + AP_F4(right.m_Vector)[3] * AP_F4(position.m_Vector)[3]) *
           (fVar10 - fVar14 * fVar15);
  if (fVar19 < fVar17) {
    AP_F4(mUpper.m_Matrix.col[3])[0] = AP_F4(mLower.m_Matrix.col[3])[0];
    AP_F4(mUpper.m_Matrix.col[3])[1] = AP_F4(mLower.m_Matrix.col[3])[1];
    AP_F4(mUpper.m_Matrix.col[3])[2] = AP_F4(mLower.m_Matrix.col[3])[2];
    AP_F4(mUpper.m_Matrix.col[3])[3] = AP_F4(mLower.m_Matrix.col[3])[3];
    AP_F4(mUpper.m_Matrix.col[2])[0] = AP_F4(mLower.m_Matrix.col[2])[0];
    AP_F4(mUpper.m_Matrix.col[2])[1] = AP_F4(mLower.m_Matrix.col[2])[1];
    AP_F4(mUpper.m_Matrix.col[2])[2] = AP_F4(mLower.m_Matrix.col[2])[2];
    AP_F4(mUpper.m_Matrix.col[2])[3] = AP_F4(mLower.m_Matrix.col[2])[3];
    AP_F4(mUpper.m_Matrix.col[1])[0] = AP_F4(mLower.m_Matrix.col[1])[0];
    AP_F4(mUpper.m_Matrix.col[1])[1] = AP_F4(mLower.m_Matrix.col[1])[1];
    AP_F4(mUpper.m_Matrix.col[1])[2] = AP_F4(mLower.m_Matrix.col[1])[2];
    AP_F4(mUpper.m_Matrix.col[1])[3] = AP_F4(mLower.m_Matrix.col[1])[3];
    AP_F4(mUpper.m_Matrix.col[0])[0] = AP_F4(mLower.m_Matrix.col[0])[0];
    AP_F4(mUpper.m_Matrix.col[0])[1] = AP_F4(mLower.m_Matrix.col[0])[1];
    AP_F4(mUpper.m_Matrix.col[0])[2] = AP_F4(mLower.m_Matrix.col[0])[2];
    AP_F4(mUpper.m_Matrix.col[0])[3] = AP_F4(mLower.m_Matrix.col[0])[3];
LAB_00271298:
    if (anglePriority__p->m_fAngle < (AP_F4(mUpper.m_Matrix.col[0])[0] * fStack_d0 + AP_F4(mUpper.m_Matrix.col[1])[0] * fStack_cc + AP_F4(mUpper.m_Matrix.col[2])[0] * fStack_c8 + AP_F4(mUpper.m_Matrix.col[3])[0] * fStack_c4) * fStack_d0 + (AP_F4(mUpper.m_Matrix.col[0])[1] * fStack_d0 + AP_F4(mUpper.m_Matrix.col[1])[1] * fStack_cc + AP_F4(mUpper.m_Matrix.col[2])[1] * fStack_c8 + AP_F4(mUpper.m_Matrix.col[3])[1] * fStack_c4) * fStack_cc + (AP_F4(mUpper.m_Matrix.col[0])[2] * fStack_d0 + AP_F4(mUpper.m_Matrix.col[1])[2] * fStack_cc + AP_F4(mUpper.m_Matrix.col[2])[2] * fStack_c8 + AP_F4(mUpper.m_Matrix.col[3])[2] * fStack_c4) * fStack_c8 + (AP_F4(mUpper.m_Matrix.col[0])[3] * fStack_d0 + AP_F4(mUpper.m_Matrix.col[1])[3] * fStack_cc + AP_F4(mUpper.m_Matrix.col[2])[3] * fStack_c8 + AP_F4(mUpper.m_Matrix.col[3])[3] * fStack_c4) * fStack_c4) {
      return ApRo<4, 0xff, 0xff, 0x7f, 0xff>();
    }
  }
  else if (fVar17 < fVar19) goto LAB_00271298;
  eVar1 = angleBounds__p->m_eBias;
  if (eVar1 == eTargetBias_ToMin) {
    if (fVar17 < 1e-05f) {
      fVar19 = anglePriority__p->m_fAngle;
      goto LAB_0027139c;
    }
    if (fVar17 <= 1e-05f) {
      fVar19 = 0.0f;
      goto LAB_0027139c;
    }
    fVar19 = anglePriority__p->m_fAngle;
LAB_00271364:
    fVar19 = -fVar19;
  }
  else {
    if ((eVar1 < eTargetBias_ToMax) || (eVar1 != eTargetBias_ToMax)) {
      if (fVar17 < 1e-05f) {
        fVar19 = anglePriority__p->m_fAngle;
        goto LAB_0027139c;
      }
    }
    else if (fVar17 < 1e-05f) {
      fVar19 = anglePriority__p->m_fAngle;
      goto LAB_00271364;
    }
    fVar19 = 0.0f;
    if (1e-05f < fVar17) {
      fVar19 = anglePriority__p->m_fAngle;
    }
  }
LAB_0027139c:
  fVar20 = 0.0f;
  fVar17 = angleBounds__p->m_fRange;
  ((MAm4 *)(&mCenter))->MAm4::setYRotation(angleBounds__p->m_fRangeHeading);
  fVar3 = fVar3 - (AP_F4(mCenter.m_Matrix.col[0])[0] * 0.0f + AP_F4(mCenter.m_Matrix.col[1])[0] * 0.0f + AP_F4(mCenter.m_Matrix.col[2])[0] * fVar17 + AP_F4(mCenter.m_Matrix.col[3])[0] * 1.0f);
  fVar4 = fVar4 - (AP_F4(mCenter.m_Matrix.col[0])[1] * 0.0f + AP_F4(mCenter.m_Matrix.col[1])[1] * 0.0f + AP_F4(mCenter.m_Matrix.col[2])[1] * fVar17 + AP_F4(mCenter.m_Matrix.col[3])[1] * 1.0f);
  fVar5 = fVar5 - (AP_F4(mCenter.m_Matrix.col[0])[2] * 0.0f + AP_F4(mCenter.m_Matrix.col[1])[2] * 0.0f + AP_F4(mCenter.m_Matrix.col[2])[2] * fVar17 + AP_F4(mCenter.m_Matrix.col[3])[2] * 1.0f);
  fVar6 = fVar6 - (AP_F4(mCenter.m_Matrix.col[0])[3] * 0.0f + AP_F4(mCenter.m_Matrix.col[1])[3] * 0.0f + AP_F4(mCenter.m_Matrix.col[2])[3] * fVar17 + AP_F4(mCenter.m_Matrix.col[3])[3] * 1.0f);
  fVar17 = SQRT(fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);
  anglePriority__p->m_fDistance = fVar17;
  fVar18 = angleBounds__p->m_fRangeMin;
  if (fVar18 < fVar17) {
    fVar20 = fVar17 - fVar18;
  }
  return angleBounds__p->m_fWeight * (1.0f - fVar20 / (angleBounds__p->m_fRangeMax - fVar18)) +
         (1.0f - angleBounds__p->m_fWeight) * fVar19;
}

// 0x271498 CBullseye::LineOfSight
bool CBullseye::LineOfSight(struct MAv4 myposition, struct MAv4 targetposition, PHobject *pExclude, struct static_inst__Instance *pExcludeStatic, bool bStaticsOnly) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters lineParams;
	// struct PHLineCollisionResult checkResult;
	// MAreal result;
	// MAreal dummy;
	// MAint callbackdata;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// Hand-written from the asm (0x271498).
	float my[4], tg[4], d[4];
	memcpy(my, &myposition, 16);
	memcpy(tg, &targetposition, 16);
	for (int k = 0; k < 4; k++) d[k] = my[k] - tg[k];
	// PS2 FPU: sqrt.s of a negative gives sqrt(|x|)
	MAreal len = sqrtf(fabsf(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]));
	struct PHLineCollisionParameters lineParams;
	memset(&lineParams, 0, sizeof(lineParams));
	lineParams.exclude = pExclude;
	{
		float p[4] = {0.0f + my[0], 0.0f + my[1], 0.0f + my[2], 0.0f};
		memcpy(&lineParams.point, p, 16);
		float inv = 1.0f / len;
		float dir[4];
		for (int k = 0; k < 3; k++) dir[k] = 0.0f + (tg[k] - my[k]) * inv;
		dir[3] = 0.0f;
		memcpy(&lineParams.direction, dir, 16);
	}
	lineParams.length = len;
	lineParams.lineCheck = 0x80;
	struct PHLineCollisionResult checkResult;
	memset(&checkResult, 0, sizeof(checkResult));
	phLineCollision(g_physics_engine, &lineParams, &checkResult, (int)(len * 0.1f) + 1, 0.0f, nullptr, nullptr, 4);
	if (checkResult.result != 2) return true;
	if (bStaticsOnly && checkResult.hitObj != nullptr) return true;
	if (checkResult.hitStatic != nullptr && checkResult.hitStatic == pExcludeStatic) return true;
	if (checkResult.hitObj == nullptr) return false;
	if (checkResult.hitObj == pExclude) return false;
	IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData((PHbaseObj *)checkResult.hitObj);
	if (handle == nullptr) return false;
	return handle->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer != nullptr;
}

// 0x271628 CBullseye::GetBestTarget_OnFoot
bool CBullseye::GetBestTarget_OnFoot(struct MAv4 CharacterPos, struct MAv4 CameraPos, struct MAv4 CameraDir, struct CAutoPtr_CTarget_int_ &p_targetRef) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumTargets;
	// uint32 uiBestTarget;
	// float fBestScore;
	// MAreal dummy;
	// uint32 i;
	// struct CTarget &targetRef;
	// struct MAv4 TargetPos;
	// float fDot;
	// MAreal result;
	// float fScore;
	// bool bStaticsOnly;
	// Hand-written from the asm (0x271628).
	float cp[4], cd[4];
	memcpy(cp, &CharacterPos, 16);
	memcpy(cd, &CameraDir, 16);
	alignas(16) struct MAv4 vCentre;
	{
		float c[4];
		for (int k = 0; k < 4; k++) c[k] = cp[k] + cd[k] * 30.0f;
		memcpy(&vCentre, c, 16);
	}
	CCharacterTargetManager *mgr = (CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager];
	uint32 uiNumTargets = mgr->AcquireTargets(vCentre, 30.0f);
	uint32 uiBest = 0xffffffffu;
	float fBest = 0.0f;
	for (uint32 uiTarget = 0; uiTarget < uiNumTargets; uiTarget++) {
		CTarget &target = ((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiTarget);
		if (!(0.0f < target.GetHealth())) continue;
		alignas(16) struct MAv4 TargetPos = target.GetPosition();
		float tp[4], d[4], n[4];
		memcpy(tp, &TargetPos, 16);
		for (int k = 0; k < 4; k++) d[k] = tp[k] - cp[k];
		float lsq = bullseye_dot4(d, d);
		float q = bullseye_rsqrt(lsq);
		for (int k = 0; k < 4; k++) n[k] = d[k] * q;
		float dot = bullseye_dot4(cd, n);
		if (!(0.75f < dot)) continue;
		float e = dot - 0.75f;
		float p6 = e * e;
		p6 = p6 * e; p6 = p6 * e; p6 = p6 * e; p6 = p6 * e;
		float fScore = p6 / sqrtf(fabsf(lsq));
		if (target.IsAggressiveToPlayer()) fScore = fScore + 1.0f;
		if (!(fBest < fScore)) continue;
		bool bStaticsOnly = target.m_eType == ETarget_LifeSystemHelicopter || target.m_eType == ETarget_FelonyHelicopter;
		PHobject *pExclude = target.GetPhysicsObject();
		struct static_inst__Instance *pExcludeStatic = target.GetInstance();
		if (this->LineOfSight(CharacterPos, TargetPos, pExclude, pExcludeStatic, bStaticsOnly) == true) {
			fBest = fScore;
			uiBest = uiTarget;
		}
	}
	if (uiBest == 0xffffffffu) return false;
	CTarget *pTarget = p_targetRef.m_pPointer;
	pTarget->AssignTarget(((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiBest));
	return true;
}

// 0x2718b8 CBullseye::GetOptionalTargets_OnFoot
void CBullseye::GetOptionalTargets_OnFoot(struct MAv4 CharacterPos, struct CAutoPtr_CTarget_int_ p_targetIgnore, struct MAv4 CameraPos, struct MAv4 CameraDir, struct CAutoPtr_CTarget_int_ &p_targetLeftRef, struct CAutoPtr_CTarget_int_ &p_targetRightRef) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumTargets;
	// uint32 uiBestTargetLeft;
	// uint32 uiBestTargetRight;
	// float bestLeftScore;
	// float bestRightScore;
	// struct MAv4 vecPlaneEqn;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// uint32 i;
	// struct CAutoPtr_CTarget_int_ p_target;
	// struct MAv4 TargetPos;
	// float fDot;
	// float fScore;
	// Hand-written from the asm (0x2718b8).
	float cp[4], cd[4], cam[4];
	memcpy(cp, &CharacterPos, 16);
	memcpy(cd, &CameraDir, 16);
	memcpy(cam, &CameraPos, 16);
	alignas(16) struct MAv4 vCentre;
	{
		float c[4];
		for (int k = 0; k < 4; k++) c[k] = cp[k] + cd[k] * 30.0f;
		memcpy(&vCentre, c, 16);
	}
	uint32 uiNumTargets = ((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->AcquireTargets(vCentre, 30.0f);
	// vecPlaneEqn: (CameraDir x up(0,1,0)), w = -(n . CameraPos)
	float plane[4];
	plane[0] = cd[1] * 0.0f - 1.0f * cd[2];
	plane[1] = cd[2] * 0.0f - 0.0f * cd[0];
	plane[2] = cd[0] * 1.0f - 0.0f * cd[1];
	plane[3] = 0.0f;
	plane[3] = -bullseye_dot4(plane, cam);
	uint32 uiLeft = 0xffffffffu, uiRight = 0xffffffffu;
	float fLeft = -1.0f, fRight = -1.0f;
	for (uint32 uiTarget = 0; uiTarget < uiNumTargets; uiTarget++) {
		CTarget *pTarget = ((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTargetPtr(uiTarget).m_pPointer;
		if (!(0.0f < pTarget->GetHealth())) continue;
		if (pTarget->Matches(p_targetIgnore)) continue;
		alignas(16) struct MAv4 TargetPos = pTarget->GetPosition();
		float tp[4], d[4], n[4];
		memcpy(tp, &TargetPos, 16);
		for (int k = 0; k < 4; k++) d[k] = tp[k] - cp[k];
		float lsq = bullseye_dot4(d, d);
		float q = bullseye_rsqrt(lsq);
		for (int k = 0; k < 4; k++) n[k] = d[k] * q;
		float dot = bullseye_dot4(cd, n);
		if (!(0.75f < dot)) continue;
		float e = dot - 0.75f;
		float p6 = e * e;
		p6 = p6 * e; p6 = p6 * e; p6 = p6 * e; p6 = p6 * e;
		float fScore = p6 / sqrtf(fabsf(lsq));
		if (pTarget->IsAggressiveToPlayer()) fScore = fScore + 1.0f;
		alignas(16) struct MAv4 pos2 = pTarget->GetPosition();
		float p2[4];
		memcpy(p2, &pos2, 16);
		if (0.0f < bullseye_dot4(plane, p2)) {
			if (!(fLeft < fScore)) continue;
			if (this->LineOfSight(CharacterPos, TargetPos, nullptr, pTarget->GetInstance(), false) != true) continue;
			fLeft = fScore;
			uiLeft = uiTarget;
		} else {
			if (!(fRight < fScore)) continue;
			if (this->LineOfSight(CharacterPos, TargetPos, nullptr, pTarget->GetInstance(), false) != true) continue;
			fRight = fScore;
			uiRight = uiTarget;
		}
	}
	if (uiLeft != 0xffffffffu) {
		CTarget *pLeft = p_targetLeftRef.m_pPointer;
		pLeft->AssignTarget(((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiLeft));
	} else {
		p_targetLeftRef.m_pPointer->Invalidate();
	}
	if (uiRight != 0xffffffffu) {
		CTarget *pRight = p_targetRightRef.m_pPointer;
		pRight->AssignTarget(((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiRight));
	} else {
		p_targetRightRef.m_pPointer->Invalidate();
	}
}

// 0x271c98 CBullseye::GetBestTarget_InCar
bool CBullseye::GetBestTarget_InCar(struct MAv4 position, struct MAv4 direction, struct MAv4 up, struct MAv4 CameraPos, struct MAv4 CameraDir, struct STargetAngleBounds &angleBounds, struct CAutoPtr_CTarget_int_ &p_targetRef, struct CAutoPtr_IVehicle_int_ piVehicleIgnore) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumTargets;
	// uint32 uiBestTarget;
	// MAreal fBestPriority;
	// PHobject *phObjIgnore;
	// MAreal dummy;
	// uint32 i;
	// struct CTarget &targetRef;
	// struct STargetPriority anglePriority;
	// float fDot;
	// MAreal result;
	// float fPriority;
	// bool bStaticsOnly;
	// Hand-written from the asm (0x271c98).
	float pp[4], cd[4], cam[4];
	memcpy(pp, &position, 16);
	memcpy(cd, &CameraDir, 16);
	memcpy(cam, &CameraPos, 16);
	alignas(16) struct MAv4 vCentre;
	{
		float c[4];
		for (int k = 0; k < 4; k++) c[k] = cam[k] + cd[k] * 50.0f;
		memcpy(&vCentre, c, 16);
	}
	uint32 uiNumTargets = ((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->AcquireTargets(vCentre, 50.0f);
	PHobject *phObjIgnore = nullptr;
	const float fMinPriority = -3.40282347e+38f; // 0x441f74 = 0xff7fffff
	if (piVehicleIgnore.m_pPointer != nullptr)
		phObjIgnore = static_cast<IHandlingInternal *>(piVehicleIgnore.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	float fBest = fMinPriority;
	uint32 uiBest = 0xffffffffu;
	struct STargetPriority anglePriority;
	for (uint32 uiTarget = 0; uiTarget < uiNumTargets; uiTarget++) {
		CTarget &target = ((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiTarget);
		if (!(0.0f < target.GetHealth())) continue;
		float fPriority = this->GetPriority(position, direction, up, target, CameraPos, CameraDir, false, angleBounds, anglePriority);
		if (!(fMinPriority < fPriority)) continue;
		alignas(16) struct MAv4 TargetPos = target.GetPosition();
		float tp[4], d[4], n[4];
		memcpy(tp, &TargetPos, 16);
		for (int k = 0; k < 4; k++) d[k] = tp[k] - pp[k];
		float lsq = bullseye_dot4(d, d);
		float q = bullseye_rsqrt(lsq);
		for (int k = 0; k < 4; k++) n[k] = d[k] * q;
		float dot = bullseye_dot4(cd, n);
		if (!(0.75f < dot)) continue;
		float e = dot - 0.75f;
		float p6 = e * e;
		p6 = p6 * e; p6 = p6 * e; p6 = p6 * e; p6 = p6 * e;
		float fScore = p6 / sqrtf(fabsf(lsq));
		if (target.IsAggressiveToPlayer()) fScore = fScore + 1.0f;
		if (!(fBest <= fScore)) continue;
		bool bStaticsOnly = target.m_eType == ETarget_LifeSystemHelicopter || target.m_eType == ETarget_FelonyHelicopter;
		alignas(16) struct MAv4 TargetPos2 = target.GetPosition();
		struct static_inst__Instance *pExcludeStatic = target.GetInstance();
		if (this->LineOfSight(position, TargetPos2, phObjIgnore, pExcludeStatic, bStaticsOnly) == true) {
			fBest = fScore;
			uiBest = uiTarget;
		}
	}
	if (uiBest == 0xffffffffu) return false;
	CTarget *pTarget = p_targetRef.m_pPointer;
	pTarget->AssignTarget(((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiBest));
	return true;
}

// 0x271fc8 CBullseye::GetOptionalTargets_InCar
void CBullseye::GetOptionalTargets_InCar(struct MAv4 position, struct CAutoPtr_CTarget_int_ p_targetIgnore, struct MAv4 direction, struct MAv4 up, struct MAv4 CameraPos, struct MAv4 CameraDir, struct STargetAngleBounds &angleBounds, struct CAutoPtr_CTarget_int_ &p_targetLeftRef, struct CAutoPtr_CTarget_int_ &p_targetRightRef, struct CAutoPtr_IVehicle_int_ piVehicleIgnore) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiNumTargets;
	// uint32 uiBestLeftTarget;
	// uint32 uiBestRightTarget;
	// MAreal fBestLeftPriority;
	// MAreal fBestRightPriority;
	// struct MAv4 vecPlaneEqn;
	// PHobject *phObjIgnore;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// uint32 i;
	// struct CTarget &targetRef;
	// struct STargetPriority anglePriority;
	// float fDot;
	// float fPriority;
	// Hand-written from the asm (0x271fc8).
	float pp[4], cd[4], cam[4];
	memcpy(pp, &position, 16);
	memcpy(cd, &CameraDir, 16);
	memcpy(cam, &CameraPos, 16);
	alignas(16) struct MAv4 vCentre;
	{
		float c[4];
		for (int k = 0; k < 4; k++) c[k] = cam[k] + cd[k] * 50.0f;
		memcpy(&vCentre, c, 16);
	}
	uint32 uiNumTargets = ((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->AcquireTargets(vCentre, 50.0f);
	const float fMinPriority = -3.40282347e+38f; // 0x441f78 = 0xff7fffff
	// vecPlaneEqn: normalised (ignored target - position) x up(0,1,0); w = -(n . ignored target position)
	float plane[4];
	struct STargetPriority anglePriority;
	{
		alignas(16) struct MAv4 ignorePos = p_targetIgnore.m_pPointer->GetPosition();
		float ip[4], d[4], n[4];
		memcpy(ip, &ignorePos, 16);
		for (int k = 0; k < 4; k++) d[k] = ip[k] - pp[k];
		float q = bullseye_rsqrt(bullseye_dot4(d, d));
		for (int k = 0; k < 4; k++) n[k] = d[k] * q;
		const float up[3] = {0.0f, 1.0f, 0.0f};
		plane[0] = n[1] * up[2] - up[1] * n[2];
		plane[1] = n[2] * up[0] - up[2] * n[0];
		plane[2] = n[0] * up[1] - up[0] * n[1];
		plane[3] = 0.0f;
		// the PS2 stores the cross product over the anglePriority stack slot
		anglePriority.m_fDistance = plane[0];
		anglePriority.m_fAngle = plane[1];
		alignas(16) struct MAv4 ignorePos2 = p_targetIgnore.m_pPointer->GetPosition();
		float ip2[4];
		memcpy(ip2, &ignorePos2, 16);
		plane[3] = -bullseye_dot4(plane, ip2);
	}
	PHobject *phObjIgnore = nullptr;
	if (piVehicleIgnore.m_pPointer != nullptr)
		phObjIgnore = static_cast<IHandlingInternal *>(piVehicleIgnore.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	uint32 uiLeft = 0xffffffffu, uiRight = 0xffffffffu;
	float fLeft = fMinPriority, fRight = fMinPriority;
	for (uint32 uiTarget = 0; uiTarget < uiNumTargets; uiTarget++) {
		CTarget &target = ((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiTarget);
		if (!(0.0f < target.GetHealth())) continue;
		if (target.Matches(p_targetIgnore)) continue;
		float fPriority = this->GetPriority(position, direction, up, target, CameraPos, CameraDir, false, angleBounds, anglePriority);
		if (!(fMinPriority < fPriority)) continue;
		alignas(16) struct MAv4 TargetPos = target.GetPosition();
		float tp[4], d[4], n[4];
		memcpy(tp, &TargetPos, 16);
		for (int k = 0; k < 4; k++) d[k] = tp[k] - pp[k];
		float lsq = bullseye_dot4(d, d);
		float q = bullseye_rsqrt(lsq);
		for (int k = 0; k < 4; k++) n[k] = d[k] * q;
		float dot = bullseye_dot4(cd, n);
		if (!(0.75f < dot)) continue;
		float e = dot - 0.75f;
		float p6 = e * e;
		p6 = p6 * e; p6 = p6 * e; p6 = p6 * e; p6 = p6 * e;
		float fScore = p6 / sqrtf(fabsf(lsq));
		if (target.IsAggressiveToPlayer()) fScore = fScore + 1.0f;
		alignas(16) struct MAv4 pos2 = target.GetPosition();
		float p2[4];
		memcpy(p2, &pos2, 16);
		if (0.0f < bullseye_dot4(plane, p2)) {
			if (!(fLeft <= fScore)) continue;
			alignas(16) struct MAv4 pos3 = target.GetPosition();
			if (this->LineOfSight(position, pos3, phObjIgnore, target.GetInstance(), false) != true) continue;
			fLeft = fScore;
			uiLeft = uiTarget;
		} else {
			if (!(fRight <= fScore)) continue;
			alignas(16) struct MAv4 pos3 = target.GetPosition();
			if (this->LineOfSight(position, pos3, phObjIgnore, target.GetInstance(), false) != true) continue;
			fRight = fScore;
			uiRight = uiTarget;
		}
	}
	if (uiLeft != 0xffffffffu) {
		CTarget *pLeft = p_targetLeftRef.m_pPointer;
		pLeft->AssignTarget(((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiLeft));
	} else {
		p_targetLeftRef.m_pPointer->Invalidate();
	}
	if (uiRight != 0xffffffffu) {
		CTarget *pRight = p_targetRightRef.m_pPointer;
		pRight->AssignTarget(((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->GetAcquiredTarget(uiRight));
	} else {
		p_targetRightRef.m_pPointer->Invalidate();
	}
}

// 0x2725a0 CBullseye::CBullseye
CBullseye::CBullseye() {
                    /* end of inlined section */
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x2725a8 CBullseye::~CBullseye
CBullseye::~CBullseye() {
  return;
}

// 0x2725d0 CBullseye::Initialise
void CBullseye::Initialise(ECharacterRoles role) {
  this->m_myRole = role;
  return;
}

