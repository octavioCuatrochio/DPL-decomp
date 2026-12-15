// STATUS: PORTED fails: 0x234cb8 GetLineOfSightInterp (the PS2 reads the MAm3 stack local that the mocked MAm3::operator=(MAq) fills; mocks cannot write native locals: return PS2 (-1,0.966,0) port (0.5,1,1); passes once MAm3/MAq are ported, tester?) untested: 0x234ab0 Step, 0x234bd8 Update (every trial hits PS2 FPU special values; reviewed vs asm twice)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/CCharacterLineOfSight.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacterLineOfSight.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// VU0 vrsqrt: Q = 1 / sqrt(x); sqrt of a negative takes |x|, division by zero gives the largest float.
static inline float los_vu_rsqrt(float x) {
  float ax = __builtin_fabsf(x);
  if (ax == 0.0f) return vu0_from_bits(0x7f7fffffu);
  return vu0_rsqrt(1.0f, ax);
}
// vopmula / vopmsub: xyz of a x b (w lane kept by the caller)
static inline void los_cross(const float a[4], const float b[4], float r[4]) {
  r[0] = vu0_sub(vu0_mul(a[1], b[2]), vu0_mul(b[1], a[2]));
  r[1] = vu0_sub(vu0_mul(a[2], b[0]), vu0_mul(b[2], a[0]));
  r[2] = vu0_sub(vu0_mul(a[0], b[1]), vu0_mul(b[0], a[1]));
}
// vmul + vaddy.x + vaddz.x + vrsqrt: Q for the xyz length of v
static inline float los_inv_len3(const float v[4]) {
  float sum = vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(v[2], v[2]));
  return los_vu_rsqrt(sum);
}
// vmulq.xyzw
static inline void los_scale(float v[4], float q) {
  for (int i = 0; i < 4; i++) v[i] = vu0_mul(v[i], q);
}

// 0x234ab0 CCharacterLineOfSight::Step
void CCharacterLineOfSight::Step(MAreal fHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  MAreal theta;
  float fVar9;
  MAm4 m4Matrix;
  
  fVar9 = 1.0f;
  fVar4 = 1.0f;
  theta = this->m_desiredPitch;
  fVar5 = AP_F4((this->m_v4LineOfSight).m_Vector)[0];
  fVar6 = AP_F4((this->m_v4LineOfSight).m_Vector)[1];
  fVar7 = AP_F4((this->m_v4LineOfSight).m_Vector)[2];
  fVar8 = AP_F4((this->m_v4LineOfSight).m_Vector)[3];
  this->m_fLastStepTime = (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f;
  AP_SET4((this->m_v4LineOfSightLast).m_Vector, fVar5, fVar6, fVar7, fVar8);
  this->m_fCurrentLOSPitch = theta;
  ((MAm4 *)(&m4Matrix))->setXRotation(theta);
  fVar5 = AP_F4(m4Matrix.m_Matrix.col[0])[0] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[0] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[0] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[0] * 0.0f;
  fVar7 = AP_F4(m4Matrix.m_Matrix.col[0])[1] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[1] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[1] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[1] * 0.0f;
  fVar1 = AP_F4(m4Matrix.m_Matrix.col[0])[2] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[2] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[2] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[2] * 0.0f;
  fVar3 = AP_F4(m4Matrix.m_Matrix.col[0])[3] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[3] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[3] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[3] * 0.0f;
  ((MAm4 *)(&m4Matrix))->setYRotation(fHeading);
  fVar6 = AP_F4(m4Matrix.m_Matrix.col[0])[0] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[1])[0] * fVar7 +
          AP_F4(m4Matrix.m_Matrix.col[2])[0] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[3])[0] * fVar3;
  fVar8 = AP_F4(m4Matrix.m_Matrix.col[0])[1] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[1])[1] * fVar7 +
          AP_F4(m4Matrix.m_Matrix.col[2])[1] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[3])[1] * fVar3;
  fVar2 = AP_F4(m4Matrix.m_Matrix.col[0])[2] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[1])[2] * fVar7 +
          AP_F4(m4Matrix.m_Matrix.col[2])[2] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[3])[2] * fVar3;
  fVar5 = AP_F4(m4Matrix.m_Matrix.col[0])[3] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[1])[3] * fVar7 +
          AP_F4(m4Matrix.m_Matrix.col[2])[3] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[3])[3] * fVar3;
  fVar7 = AP_F4((this->m_v4LineOfSightLast).m_Vector)[2];
  fVar9 = fVar9 / SQRT(fVar6 * fVar6 + fVar8 * fVar8 + fVar2 * fVar2 + fVar5 * fVar5);
  AP_SET4((this->m_v4LineOfSight).m_Vector, fVar6 * fVar9, fVar8 * fVar9, fVar2 * fVar9, fVar5 * fVar9);
  if (fVar7 == fVar4) {
    AP_SET4((this->m_v4LineOfSightLast).m_Vector, fVar6 * fVar9, fVar8 * fVar9, fVar2 * fVar9, fVar5 * fVar9);
  }
  return;
}

// 0x234bd8 CCharacterLineOfSight::Update
void CCharacterLineOfSight::Update(MAreal fHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  MAm4 m4Matrix;
  
  fVar8 = 1.0f;
  this->m_fCurrentLOSPitch = this->m_desiredPitch;
  ((MAm4 *)(&m4Matrix))->setXRotation(this->m_desiredPitch);
  fVar1 = AP_F4(m4Matrix.m_Matrix.col[0])[0] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[0] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[0] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[0] * 0.0f;
  fVar3 = AP_F4(m4Matrix.m_Matrix.col[0])[1] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[1] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[1] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[1] * 0.0f;
  fVar5 = AP_F4(m4Matrix.m_Matrix.col[0])[2] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[2] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[2] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[2] * 0.0f;
  fVar7 = AP_F4(m4Matrix.m_Matrix.col[0])[3] * 0.0f + AP_F4(m4Matrix.m_Matrix.col[1])[3] * 0.0f +
          AP_F4(m4Matrix.m_Matrix.col[2])[3] * 1.0f + AP_F4(m4Matrix.m_Matrix.col[3])[3] * 0.0f;
  ((MAm4 *)(&m4Matrix))->setYRotation(fHeading);
  fVar2 = AP_F4(m4Matrix.m_Matrix.col[0])[0] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[1])[0] * fVar3 +
          AP_F4(m4Matrix.m_Matrix.col[2])[0] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[3])[0] * fVar7;
  fVar4 = AP_F4(m4Matrix.m_Matrix.col[0])[1] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[1])[1] * fVar3 +
          AP_F4(m4Matrix.m_Matrix.col[2])[1] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[3])[1] * fVar7;
  fVar6 = AP_F4(m4Matrix.m_Matrix.col[0])[2] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[1])[2] * fVar3 +
          AP_F4(m4Matrix.m_Matrix.col[2])[2] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[3])[2] * fVar7;
  fVar1 = AP_F4(m4Matrix.m_Matrix.col[0])[3] * fVar1 + AP_F4(m4Matrix.m_Matrix.col[1])[3] * fVar3 +
          AP_F4(m4Matrix.m_Matrix.col[2])[3] * fVar5 + AP_F4(m4Matrix.m_Matrix.col[3])[3] * fVar7;
  fVar8 = fVar8 / SQRT(fVar2 * fVar2 + fVar4 * fVar4 + fVar6 * fVar6 + fVar1 * fVar1);
  AP_SET4((this->m_v4LineOfSight).m_Vector, fVar2 * fVar8, fVar4 * fVar8, fVar6 * fVar8, fVar1 * fVar8);
  return;
}

// 0x234cb8 CCharacterLineOfSight::GetLineOfSightInterp
struct MAv4 CCharacterLineOfSight::GetLineOfSightInterp() {
	// locals in the PS2 build (incl. inlined callees):
	// float fStepFraction;
	// struct MAm3 previous;
	// struct MAm3 next;
	// struct MAv4 &rhs;
	// struct MAq result;
	// struct MAm3 result;
  // Orientation (right, up, forward) of the last line of sight and of the current one as MAm3, as quaternions,
  // slerped by the time since the last step; the result is the forward column of the slerped orientation.
  // (The w lanes of the two "up" columns are leftover VU0 register contents on the PS2: 0 here.)
  const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
  float frameTime = (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame;
  float lastDir[4], curDir[4];
  memcpy(lastDir, &m_v4LineOfSightLast, 16);
  memcpy(curDir, &m_v4LineOfSight, 16);
  float fwdLast[4] = {vu0_add(0.0f, lastDir[0]), vu0_add(0.0f, lastDir[1]), vu0_add(0.0f, lastDir[2]), 0.0f};
  float fwdCur[4] = {vu0_add(0.0f, curDir[0]), vu0_add(0.0f, curDir[1]), vu0_add(0.0f, curDir[2]), 0.0f};
  float rightLast[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  los_cross(up, fwdLast, rightLast);
  los_scale(rightLast, los_inv_len3(rightLast));
  float upLast[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  los_cross(fwdLast, rightLast, upLast);
  los_scale(upLast, los_inv_len3(upLast));
  float rightCur[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  los_cross(up, fwdCur, rightCur);
  los_scale(rightCur, los_inv_len3(rightCur));
  float upCur[4] = {0.0f, 0.0f, 0.0f, 0.0f};
  los_cross(fwdCur, rightCur, upCur);
  los_scale(upCur, los_inv_len3(upCur));
  float t = (frameTime * 0.008333334f - m_fLastStepTime) * 29.999998f;
  MAm3 previous;
  memcpy(&previous.m_Matrix.col[0], rightLast, 16);
  memcpy(&previous.m_Matrix.col[1], upLast, 16);
  memcpy(&previous.m_Matrix.col[2], fwdLast, 16);
  MAm3 next;
  memcpy(&next.m_Matrix.col[0], rightCur, 16);
  memcpy(&next.m_Matrix.col[1], upCur, 16);
  memcpy(&next.m_Matrix.col[2], fwdCur, 16);
  MAq qPrevious;
  qPrevious = previous;
  MAq qNext;
  qNext = next;
  MAq qResult = qPrevious.slerp(qNext, t);
  MAm3 result;
  MAm3 &resultRef = result.operator=(qResult);
  float out[4];
  memcpy(out, &resultRef.m_Matrix.col[2], 16);
  out[3] = 0.0f;
  MAv4 r;
  memcpy(&r, out, 16);
  return r;
}

// 0x234ed8 CCharacterLineOfSight::CCharacterLineOfSight
CCharacterLineOfSight::CCharacterLineOfSight() {
                    /* end of inlined section */
  this->Initialise(1.15f);
}

// 0x234f10 CCharacterLineOfSight::Initialise
void CCharacterLineOfSight::Initialise(MAreal fMaxPitch) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  this->m_fLastStepTime = 0.0f;
  this->m_fMaxLOSPitch = ABS(fMaxPitch);
  AP_SET4((this->m_v4LineOfSightLast).m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
  this->m_fCurrentLOSPitch = 0.0f;
  this->m_desiredPitch = 0.0f;
  AP_SET4((this->m_v4LineOfSight).m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
  return;
}

// 0x234f58 CCharacterLineOfSight::SetDesiredPitch
void CCharacterLineOfSight::SetDesiredPitch(MAreal fPitch) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar2 = this->m_fMaxLOSPitch;
  fVar3 = fPitch * fVar2;
  fVar1 = -fVar2;
  fVar2 = BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar3 < fVar2) | BITCAST(int,fVar2) * (uint)(fVar3 >= fVar2));
  this->m_desiredPitch =
       BITCAST(MAreal,BITCAST(int,fVar2) * (uint)(fVar1 < fVar2) | BITCAST(int,fVar1) * (uint)(fVar1 >= fVar2));
  return;
}

// 0x234f78 CCharacterLineOfSight::GetLineOfSight
struct MAv4 &CCharacterLineOfSight::GetLineOfSight() {
  return this->m_v4LineOfSight;
}

// 0x234f80 CCharacterLineOfSight::GetLineOfSight
struct MAv4 CCharacterLineOfSight::GetLineOfSight(float fStepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal s;
	// MAreal dummy;
  MAv4 MVar1;
  float fVar2;
  
  fVar2 = 1.0f - fStepFraction;
  AP_F4(MVar1.m_Vector)[0] =
       AP_F4((this->m_v4LineOfSight).m_Vector)[0] * fStepFraction +
       AP_F4((this->m_v4LineOfSightLast).m_Vector)[0] * fVar2;
  AP_F4(MVar1.m_Vector)[1] =
       AP_F4((this->m_v4LineOfSight).m_Vector)[1] * fStepFraction +
       AP_F4((this->m_v4LineOfSightLast).m_Vector)[1] * fVar2;
  AP_F4(MVar1.m_Vector)[2] =
       AP_F4((this->m_v4LineOfSight).m_Vector)[2] * fStepFraction +
       AP_F4((this->m_v4LineOfSightLast).m_Vector)[2] * fVar2;
  AP_F4(MVar1.m_Vector)[3] =
       AP_F4((this->m_v4LineOfSight).m_Vector)[3] * fStepFraction +
       AP_F4((this->m_v4LineOfSightLast).m_Vector)[3] * fVar2;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

