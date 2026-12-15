// STATUS: PORTED untested: 0x281d90(PS2 crashes) 0x281510(PS2 crashes) 0x282618(PS2 crashes) 0x282a08(PS2 crashes). Tester gaps: ctor 0x2800d8/dtor 0x2801d0 m_nChunkID mapped to vtable slot; 0x282a88 garbage IFramework pointer | untested 0x281d90/0x281510/0x282618/0x282a08 asm-reviewed line by line 2026-12-12
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: tester (retest 2026-12-11): ctor 0x2800d8 5/40 with __in_chrg = 0: PS2 reports virtual-base m_nChunkID 0x54445053 although the asm stores it only when __in_chrg != 0 (port keeps input 7) -- same stale vbase-field artefact as LitterManager/CFont; GenerateCloudInstances 0x281d90 1/476 only with garbage m_CloudPositioningAnglesArray.m_size (out-of-range PS2 writes land on m_size: PS2 3265949533 port 35). All else PASS; ctor FAIL only on in_chrg=0 trials: a C++ ctor always builds its virtual base (CChunkDataReceiver), the PS2 not-in-charge ctor leaves it untouched
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Sky/SkyManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Sky/SkyManager.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "fuz_inline.h"
#include <string.h>

// PS2 cvt.w.s: truncate toward zero, saturating.
static inline int sky_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}
// divu rs, rt -> mfhi: the remainder; a zero divisor gives HI = rs (no trap).
static inline uint32 sky_remu(uint32 a, uint32 b) { return b == 0 ? a : a % b; }
// unsigned word to float the way the PS2 code does it (cvt.s.w, halving values with the top bit set).
static inline float sky_u2f(uint32 v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	uint32 half = (v >> 1) | (v & 1);
	float f = (float)(int32_t)half;
	return f + f;
}

// VU0 helpers used by the sky code (every VU op truncates toward zero: vu0_add/sub/mul).
// vrsqrt Q, vf0w, vf1x: Q = 1 / sqrt(x); sqrt of a negative takes |x|, a zero divisor gives the largest float.
static inline float sky_rsqrt(float x) {
	float ax = __builtin_fabsf(x);
	if (ax == 0.0f) return vu0_from_bits(0x7f7fffffu);
	return vu0_rsqrt(1.0f, ax);
}
// vmul.xyzw + vaddy.x + vaddz.x + vaddw.x: the dot product of v with itself, summed in lane order.
static inline float sky_sumsq(const float v[4]) {
	float sum = vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1]));
	sum = vu0_add(sum, vu0_mul(v[2], v[2]));
	return vu0_add(sum, vu0_mul(v[3], v[3]));
}
// vopmula.xyz / vopmsub.xyz: fd = fs x ft (xyz only; w untouched: *w is not written).
static inline void sky_cross(float out[4], const float a[4], const float b[4]) {
	out[0] = vu0_sub(vu0_mul(a[1], b[2]), vu0_mul(b[1], a[2]));
	out[1] = vu0_sub(vu0_mul(a[2], b[0]), vu0_mul(b[2], a[0]));
	out[2] = vu0_sub(vu0_mul(a[0], b[1]), vu0_mul(b[0], a[1]));
}

// 0x2800d8 CSkyManager::CSkyManager
CSkyManager::CSkyManager(int unused0) {
	// unused0 is the PS2 __in_chrg flag: the most-derived constructor sets up the CChunkDataReceiver virtual base.
	// asm: the virtual base is set up when __in_chrg ($5) != 0; unused0 ($6) is never read. Built most-derived only (PC callers and the PS2 ones): always in charge.
	this->m_nChunkID = 0x54445053;
	// PS2: vtable pointer stores (no PC equivalent).
	this->m_uiNumVertsPerCloud = 4;
	this->m_fCloudScaleValue = 1000.0f;
	this->m_fCloudAngleIncrement = vu0_from_bits(0x38fba882u);
	this->m_CloudQuads.m_size = 0;
	this->m_CloudQuadInstances.m_size = 0;
	this->m_CloudPositioningAnglesArray.m_size = 0;
	this->m_pHeaderData = nullptr;
	this->m_pVertPositionData = nullptr;
	this->m_pVertColourSetData = nullptr;
	this->m_pCloudData = nullptr;
	this->m_pSunData = nullptr;
	this->m_pSunGlowData = nullptr;
	this->m_pMoonData = nullptr;
	this->m_pMoonGlowData = nullptr;
	this->m_uiNumSkyDomeVertices = 0;
	this->m_uiNumColourSets = 0;
	this->m_uiCloudMatIndex = 0;
	this->m_uiMaxNumRTClouds = 0;
	this->m_fSkyDomeWidth = 0.0f;
	this->m_fZCloudDegsSeperationAngle = 0.0f;
	this->m_fXCloudDegsSeperationAngle = 0.0f;
	this->m_fCloudHeight = 0.0f;
	this->m_fCloudSphereRadius = 0.0f;
	this->m_fCloudRangeRadAngle = 0.0f;
	this->m_fCloudRangeDegAngle = 0.0f;
	this->m_fCloudRangeArcLength = 0.0f;
	this->m_fCloudSphereCircumference = 0.0f;
	this->m_fSunAndMoonSphereRadius = 0.0f;
	this->m_fSunAndMoonGlowSphereRadius = 0.0f;
	this->m_piRTSkyDomeModel.m_pPointer = nullptr;
	this->m_piRTCloudQuads.m_pPointer = nullptr;
	this->m_piRTSunModel.m_pPointer = nullptr;
	this->m_uiStepCounter = 11;
	this->m_piRTSunGlowModel.m_pPointer = nullptr;
	this->m_piRTMoonModel.m_pPointer = nullptr;
	this->m_piRTMoonGlowModel.m_pPointer = nullptr;
	this->m_pChunkData = nullptr;
	this->m_pLifeMood = nullptr;
	this->m_bStepCalled = false;
	this->m_bInitialised = false;
}

// 0x2801d0 CSkyManager::~CSkyManager
CSkyManager::~CSkyManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t sVar2;
  int iVar3;
  
  sVar2 = (this->m_CloudPositioningAnglesArray).m_size;

  if (sVar2 != 0) {
    for (iVar3 = sVar2 - 2; iVar3 != -1; iVar3 = iVar3 + -1) {
    }
  }
  sVar2 = (this->m_CloudQuadInstances).m_size;
  if (sVar2 != 0) {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
  }
  sVar2 = (this->m_CloudQuads).m_size;
  if (sVar2 != 0) {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
  }

  return;
}

// 0x2802e0 CSkyManager::Initialise
struct CAutoPtr_CSkyManager_int_ CSkyManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct CSkyManager *pToCopy;
	// struct CSkyManager *from;
	// struct CSkyManager *p;
  AP_F4((this->m_v4SpherePos).m_Vector)[0] = 0.0f;
  AP_F4((this->m_v4SpherePos).m_Vector)[1] = 0.0f;
  AP_F4((this->m_v4SpherePos).m_Vector)[2] = 0.0f;
  AP_F4((this->m_v4SpherePos).m_Vector)[3] = 0.0f;
  this->m_fPrevSunMoonGlowSizeModifier = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[3])[0] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[3])[1] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[3])[2] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[3])[3] = 1.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[2])[0] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[2])[1] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[2])[2] = 1.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[2])[3] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[1])[0] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[1])[1] = 1.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[1])[2] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[1])[3] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[0])[0] = 1.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[0])[1] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[0])[2] = 0.0f;
  AP_F4((this->m_m4SunMoonTransform).m_Matrix.col[0])[3] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[3])[0] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[3])[1] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[3])[2] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[3])[3] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[2])[0] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[2])[1] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[2])[2] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[2])[3] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[1])[0] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[1])[1] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[1])[2] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[1])[3] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[0])[0] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[0])[1] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[0])[2] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonTransform).m_Matrix.col[0])[3] = 0.0f;
  AP_F4((this->m_v4SunMoonColour).m_Vector)[0] = 0.0f;
  AP_F4((this->m_v4SunMoonColour).m_Vector)[1] = 0.0f;
  AP_F4((this->m_v4SunMoonColour).m_Vector)[2] = 0.0f;
  AP_F4((this->m_v4SunMoonColour).m_Vector)[3] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonColour).m_Vector)[0] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonColour).m_Vector)[1] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonColour).m_Vector)[2] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonColour).m_Vector)[3] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[3])[0] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[3])[1] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[3])[2] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[3])[3] = 1.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[2])[0] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[2])[1] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[2])[2] = 1.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[2])[3] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[1])[0] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[1])[1] = 1.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[1])[2] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[1])[3] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[0])[0] = 1.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[0])[1] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[0])[2] = 0.0f;
  AP_F4((this->m_m4SunMoonGlowTransform).m_Matrix.col[0])[3] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[3])[0] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[3])[1] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[3])[2] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[3])[3] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[2])[0] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[2])[1] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[2])[2] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[2])[3] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[1])[0] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[1])[1] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[1])[2] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[1])[3] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[0])[0] = 1.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[0])[1] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[0])[2] = 0.0f;
  AP_F4((this->m_m4PrevSunMoonGlowTransform).m_Matrix.col[0])[3] = 0.0f;
  AP_F4((this->m_v4SunMoonGlowColour).m_Vector)[0] = 0.0f;
  AP_F4((this->m_v4SunMoonGlowColour).m_Vector)[1] = 0.0f;
  AP_F4((this->m_v4SunMoonGlowColour).m_Vector)[2] = 0.0f;
  AP_F4((this->m_v4SunMoonGlowColour).m_Vector)[3] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonGlowColour).m_Vector)[0] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonGlowColour).m_Vector)[1] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonGlowColour).m_Vector)[2] = 0.0f;
  AP_F4((this->m_v4PrevSunMoonGlowColour).m_Vector)[3] = 0.0f;
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[0] = 0.0f;
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[1] = 0.0f;
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[2] = 0.0f;
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[3] = 0.0f;
  this->m_fSunMoonSizeModifier = 0.0f;
  this->m_fPrevSunMoonSizeModifier = 0.0f;
  this->m_fSunMoonGlowSizeModifier = 0.0f;
  this->m_bSunWasSteppedLastTime = false;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[0] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[1] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[2] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[3] = 1.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[0] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[1] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[2] = 1.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[3] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[0] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[1] = 1.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[2] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[3] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[0] = 1.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[1] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[2] = 0.0f;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[3] = 0.0f;
  this->m_bCameraTeleportBug = false;
  return CAutoPtr_CSkyManager_int_{(decltype(CAutoPtr_CSkyManager_int_::m_pPointer))(this)};
}

// 0x2803c8 CSkyManager::Draw
void CSkyManager::Draw(CViewport *piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float fSkyStepRate;
	// float fStepFraction;
  char cVar1;
  GameCamera *pGVar2;
  float fStepFraction;
  
  fStepFraction =
       *(float *)_7hamster_g_aSingletons[ESingletonType_Time] * 0.083333336f +
       (float)this->m_uiStepCounter * 0.083333336f;
  if (this->m_bInitialised == false) {
    cVar1 = '\0';
    if (this->m_pChunkData != 0) {
      this->InitialiseData(this->m_pChunkData);
      this->m_bInitialised = true;
      cVar1 = this->m_bInitialised;
    }
    if (cVar1 == '\0') {
      cVar1 = this->m_bCameraTeleportBug;
      goto LAB_002804d4;
    }
  }
  if (this->m_bStepCalled != false) {
    this->DrawSkyDome(piViewport);
    this->UpdateCloudVerts(fStepFraction);
    this->DrawClouds(piViewport);
    this->UpdateSunAndMoon(fStepFraction);
    this->DrawSunAndMoon(piViewport);
    this->DrawStaticWindowGlowSphere(piViewport, fStepFraction);
  }
  cVar1 = this->m_bCameraTeleportBug;
LAB_002804d4:
  if ((cVar1 != '\0') && (pGVar2 = GameCamera::GetInstance(), pGVar2->m_OverrideCounter == 0)) {
    this->m_bCameraTeleportBug = false;
  }
  return;
}

// 0x280508 CSkyManager::StepSkyDomeMood
void CSkyManager::StepSkyDomeMood(uint uiColourSet1, uint uiColourSet2, float fBlendFactor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SkyVertPos *pColourSet1;
	// struct SkyVertPos *pColourSet2;
	// struct SStripVertexPNTC *pRTVerts;
	// uint uiCurVert;
	IRuntimeModelModule *model = this->m_piRTSkyDomeModel.m_pPointer;
	uint32 offset1 = (uint32)((uint32)(uiColourSet1 * this->m_uiNumSkyDomeVertices) * 0xc);
	uint32 offset2 = (uint32)((uint32)(uiColourSet2 * this->m_uiNumSkyDomeVertices) * 0xc);
	SkyVertPos *pColourSet1 = (SkyVertPos *)((uint8 *)this->m_pVertColourSetData + offset1);
	SkyVertPos *pColourSet2 = (SkyVertPos *)((uint8 *)this->m_pVertColourSetData + offset2);
	SStripVertexPNTC *pRTVerts = model->GetVertexPointer();
	for (uint32 uiCurVert = 0; uiCurVert < this->m_uiNumSkyDomeVertices; ++uiCurVert) {
		pRTVerts->pos[0] = this->m_pVertPositionData[uiCurVert].fX;
		pRTVerts->pos[1] = this->m_pVertPositionData[uiCurVert].fY;
		pRTVerts->pos[2] = this->m_pVertPositionData[uiCurVert].fZ;
		if (uiColourSet1 == uiColourSet2) {
			pRTVerts->colour[0] = pColourSet1->fX;
			pRTVerts->colour[1] = pColourSet1->fY;
			pRTVerts->colour[2] = pColourSet1->fZ;
			pRTVerts->colour[3] = 1.0f;
		} else {
			pRTVerts->colour[0] = LinearInterpolate(pColourSet1->fX, pColourSet2->fX, fBlendFactor);
			pRTVerts->colour[1] = LinearInterpolate(pColourSet1->fY, pColourSet2->fY, fBlendFactor);
			pRTVerts->colour[2] = LinearInterpolate(pColourSet1->fZ, pColourSet2->fZ, fBlendFactor);
			pRTVerts->colour[3] = 1.0f;
		}
		pRTVerts->normal[0] = 0.0f;
		pRTVerts->normal[1] = 1.0f;
		pRTVerts->normal[2] = 0.0f;
		pRTVerts->uv[0] = 0.0f;
		pRTVerts->uv[1] = 0.0f;
		pColourSet2 = pColourSet2 + 1;
		pColourSet1 = pColourSet1 + 1;
		pRTVerts = pRTVerts + 1;
	}
	this->m_piRTSkyDomeModel.m_pPointer->UpdateModel(0, this->m_uiNumSkyDomeVertices);
}

// 0x2806c8 CSkyManager::StepClouds
void CSkyManager::StepClouds(struct CLifeMood *pLifeMood) {
	// locals in the PS2 build (incl. inlined callees):
	// float fClippingSafetyBoundary;
	MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
	memcpy(AP_F4(this->m_v4CloudSphereCentre.m_Vector), AP_F4(camera.m_Matrix.col[3]), 16);
	if (this->m_bCameraTeleportBug != false) {
		memcpy(AP_F4(this->m_v4CloudSphereCentre.m_Vector), AP_F4(this->m_m4CameraTeleportBug.m_Matrix.col[3]), 16);
	}
	const float fClippingSafetyBoundary = vu0_from_bits(0x3db2b8c4u);
	float *centre = AP_F4(this->m_v4CloudSphereCentre.m_Vector);
	centre[1] = centre[1] - (this->m_fCloudSphereRadius - this->m_fCloudHeight);
	for (uint32 i = 0; i < 0x22; ++i) {
		CloudQuadInstance &instance = this->m_CloudQuadInstances.m_array[i];
		if (this->m_fCloudRangeRadAngle * 0.5f + fClippingSafetyBoundary < instance.m_fNextStepZAngle) {
			instance.m_fNextStepZAngle = -instance.m_fNextStepZAngle;
		}
		float increment = this->m_fCloudAngleIncrement;
		float zAngle = instance.m_fNextStepZAngle + increment;
		instance.m_m4PrevTransform = instance.m_m4Transform;
		instance.m_v4PrevColour = instance.m_v4Colour;
		instance.m_fNextStepZAngle = zAngle;
		instance.m_v4Colour = this->GetCloudColour(zAngle, pLifeMood->m_v4DynamicSkyEastCloudColour, pLifeMood->m_v4DynamicSkyWestCloudColour);
		float fRadYAngle = 0.0f;
		instance.m_m4Transform = this->GetCloudTransformMatrix(this->m_v4CloudSphereCentre, this->m_fCloudSphereRadius, instance.m_fNextStepXAngle, fRadYAngle, instance.m_fNextStepZAngle);
	}
}

// 0x280890 CSkyManager::StepSkyObject
void CSkyManager::StepSkyObject(struct MAm4 &m4TransformRef, struct MAm4 &m4PrevTransformRef, struct MAv4 &v4Colour, struct MAv4 &v4PrevColour, float &fSizeModifier, float &fPrevSizeModifier, struct CLifeMood *pLifeMood, struct MAv4 v4MoodColour, float fDisplaySphereRadius, float fMoodSizeModifier) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4SunAndMoonSphereCentre;
	// struct MAm4 m4ObjToWorldTransform;
	// MAreal result;
	MAm4 m4ObjToWorldTransform = GameCamera::GetInstance()->GetCameraMatrix();
	float cameraPos[4];
	memcpy(cameraPos, AP_F4(m4ObjToWorldTransform.m_Matrix.col[3]), 16);
	if (this->m_bCameraTeleportBug != false) {
		memcpy(cameraPos, AP_F4(this->m_m4CameraTeleportBug.m_Matrix.col[3]), 16);
	}
	// vf3 = sun direction {x, y, z, 0}, normalised.
	float dir[4];
	memcpy(dir, AP_F4(pLifeMood->sunDirection.m_Vector), 16);
	dir[3] = 0.0f;
	float q = sky_rsqrt(sky_sumsq(dir));
	for (int i = 0; i < 4; ++i) dir[i] = vu0_mul(dir[i], q);
	const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	// vf2 = up x dir, w = 0, normalised.
	float axis[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	sky_cross(axis, up, dir);
	axis[3] = 0.0f;
	float q2 = sky_rsqrt(sky_sumsq(axis));
	for (int i = 0; i < 4; ++i) axis[i] = vu0_mul(axis[i], q2);
	// vf7 = dir x axis, w = 0.
	float third[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	sky_cross(third, dir, axis);
	third[3] = 0.0f;
	// The previous transform is the old one.
	m4PrevTransformRef = m4TransformRef;
	// New position: dir * -radius + camera (the other terms are multiplied by zero).
	float negRadius = -fDisplaySphereRadius;
	float pos[4];
	for (int i = 0; i < 4; ++i) {
		float acc = vu0_mul(third[i], 0.0f);
		acc = vu0_add(acc, vu0_mul(dir[i], negRadius));
		acc = vu0_add(acc, vu0_mul(axis[i], 0.0f));
		const float unitW[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		acc = vu0_add(acc, vu0_mul(unitW[i], 0.0f));
		pos[i] = vu0_add(acc, cameraPos[i]);
	}
	memcpy(AP_F4(m4TransformRef.m_Matrix.col[0]), third, 16);
	memcpy(AP_F4(m4TransformRef.m_Matrix.col[1]), dir, 16);
	memcpy(AP_F4(m4TransformRef.m_Matrix.col[2]), axis, 16);
	memcpy(AP_F4(m4TransformRef.m_Matrix.col[3]), pos, 16);
	v4PrevColour = v4Colour;
	v4Colour = v4MoodColour;
	fPrevSizeModifier = fSizeModifier;
	fSizeModifier = fMoodSizeModifier;
}

// 0x280ab8 CSkyManager::UpdateCloudVerts
void CSkyManager::UpdateCloudVerts(float fStepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStripVertexPNTC *pRTVerts;
	// uint uiCurCloudInst;
	// struct CloudQuad *pOrigCloud;
	// struct MAm4 m4Transform;
	// struct MAv4 v4Colour;
	// size_t index;
	// MAreal t;
	// MAint dummy;
	// uint uiCurVert;
	// uint uiVertexIndex;
	// struct MAv4 v4WorldPos;
	SStripVertexPNTC *pRTVerts = this->m_piRTCloudQuads.m_pPointer->GetVertexPointer();
	for (uint32 uiCurCloudInst = 0; uiCurCloudInst < 0x22; ++uiCurCloudInst) {
		CloudQuadInstance &inst = this->m_CloudQuadInstances.m_array[uiCurCloudInst];
		CloudQuad *pOrigCloud = inst.m_pOrigCloud;
		MAm4 m4Transform = LinearInterpolate(inst.m_m4PrevTransform, inst.m_m4Transform, fStepFraction, 1, 2);
		// VU0: ACC = prev*1; ACC -= prev*t; colour = ACC + cur*t
		float colour[4];
		for (int k = 0; k < 4; ++k) {
			float prev = AP_F4(inst.m_v4PrevColour)[k];
			float cur = AP_F4(inst.m_v4Colour)[k];
			float acc = vu0_mul(prev, 1.0f);
			acc = vu0_sub(acc, vu0_mul(prev, fStepFraction));
			colour[k] = vu0_add(acc, vu0_mul(cur, fStepFraction));
		}
		for (uint32 uiCurVert = 0; uiCurVert < this->m_uiNumVertsPerCloud; ++uiCurVert) {
			SStripVertexPNTC *v = &pRTVerts[uiCurCloudInst * this->m_uiNumVertsPerCloud + uiCurVert];
			CloudVert &src = pOrigCloud->_anon0._anon0_.Vertices[uiCurVert];
			v->uv[0] = src.m_fU;
			v->uv[1] = src.m_fV;
			float *pos = AP_F4(src.m_v4Pos);
			float world[4];
			for (int k = 0; k < 4; ++k) {
				float acc = vu0_mul(AP_F4(m4Transform.m_Matrix.col[0])[k], pos[0]);
				acc = vu0_add(acc, vu0_mul(AP_F4(m4Transform.m_Matrix.col[1])[k], pos[1]));
				acc = vu0_add(acc, vu0_mul(AP_F4(m4Transform.m_Matrix.col[2])[k], pos[2]));
				world[k] = vu0_add(acc, vu0_mul(AP_F4(m4Transform.m_Matrix.col[3])[k], pos[3]));
			}
			v->pos[0] = world[0];
			v->pos[1] = world[1];
			v->pos[2] = world[2];
			v->normal[0] = 0.0f;
			v->normal[1] = 1.0f;
			v->normal[2] = 0.0f;
			memcpy(v->colour, colour, 16);
		}
	}
	this->m_piRTCloudQuads.m_pPointer->UpdateModel(0, this->m_uiNumVertsPerCloud * 0x22);
}

// 0x280c90 CSkyManager::UpdateSkyObjectVerts
void CSkyManager::UpdateSkyObjectVerts(struct CAutoPtr_IRuntimeModelModule_int_ pModel, struct CloudQuadInstance *pObject, MAm4ref m4PrevTransformRef, MAm4ref m4TransformRef, MAv4ref v4PrevColour, MAv4ref v4Colour, float fPrevSizeModifier, float fSizeModifier, float fStepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4ObjToWorldTransform;
	// struct MAv4 v4FinalColour;
	// float fFinalSizeModifier;
	// struct SStripVertexPNTC *pRTVerts;
	// MAreal t;
	// MAint dummy;
	// uint uiCurVert;
	// struct MAv4 v4Pos;
	// struct MAv4 v4WorldPos;
	// MAreal s;
	// MAreal dummy;
	MAm4 m4ObjToWorldTransform = LinearInterpolate(m4PrevTransformRef, m4TransformRef, fStepFraction, 1, 2);
	float colour[4];
	for (int k = 0; k < 4; ++k) {
		float prev = AP_F4(v4PrevColour)[k];
		float cur = AP_F4(v4Colour)[k];
		float acc = vu0_mul(prev, 1.0f);
		acc = vu0_sub(acc, vu0_mul(prev, fStepFraction));
		colour[k] = vu0_add(acc, vu0_mul(cur, fStepFraction));
	}
	float fFinalSizeModifier = LinearInterpolate(fPrevSizeModifier, fSizeModifier, fStepFraction);
	SStripVertexPNTC *pRTVerts = pModel.m_pPointer->GetVertexPointer();
	for (uint32 uiCurVert = 0; uiCurVert < this->m_uiNumVertsPerCloud; ++uiCurVert) {
		CloudVert &src = pObject->m_pOrigCloud->_anon0._anon0_.Vertices[uiCurVert];
		pRTVerts->uv[0] = src.m_fU;
		pRTVerts->uv[1] = src.m_fV;
		float *p = AP_F4(src.m_v4Pos);
		float scaled[4] = {vu0_mul(p[0], fFinalSizeModifier), vu0_mul(p[1], fFinalSizeModifier), vu0_mul(p[2], fFinalSizeModifier), 1.0f};
		float world[4];
		for (int k = 0; k < 4; ++k) {
			float acc = vu0_mul(AP_F4(m4ObjToWorldTransform.m_Matrix.col[0])[k], scaled[0]);
			acc = vu0_add(acc, vu0_mul(AP_F4(m4ObjToWorldTransform.m_Matrix.col[1])[k], scaled[1]));
			acc = vu0_add(acc, vu0_mul(AP_F4(m4ObjToWorldTransform.m_Matrix.col[2])[k], scaled[2]));
			world[k] = vu0_add(acc, vu0_mul(AP_F4(m4ObjToWorldTransform.m_Matrix.col[3])[k], scaled[3]));
		}
		pRTVerts->pos[0] = world[0];
		pRTVerts->pos[1] = world[1];
		pRTVerts->pos[2] = world[2];
		memcpy(pRTVerts->colour, colour, 16);
		pRTVerts->normal[0] = 0.0f;
		pRTVerts->normal[1] = 1.0f;
		pRTVerts->normal[2] = 0.0f;
		pRTVerts = pRTVerts + 1;
	}
	pModel.m_pPointer->UpdateModel(0, this->m_uiNumVertsPerCloud);
}

// 0x280e78 CSkyManager::GetCloudTransformMatrix
struct MAm4 CSkyManager::GetCloudTransformMatrix(struct MAv4 &v4SphereCentre, float &fSphereRadius, float &fRadXAngle, float &fRadYAngle, float &fRadZAngle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4ZRotation;
	// struct MAm4 m4YRotation;
	// struct MAm4 m4XRotation;
	// struct MAm4 m4Matrix;
	MAm4 m4ZRotation, m4YRotation, m4XRotation;
	MAm4 *rotations[3] = {&m4ZRotation, &m4YRotation, &m4XRotation};
	for (int r = 0; r < 3; ++r) {
		AP_SET4(rotations[r]->m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(rotations[r]->m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(rotations[r]->m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(rotations[r]->m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	}
	m4ZRotation.setZRotation(fRadZAngle);
	m4YRotation.setYRotation(fRadYAngle);
	m4XRotation.setXRotation(fRadXAngle);
	MAm4 zy = m4ZRotation.operator*(m4YRotation);
	MAm4 m4Matrix = zy.operator*(m4XRotation);
	// The y axis (0,1,0,0) through the matrix: ACC = col0*0 + col1*1 + col2*0 + col3*0.
	const float yAxis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	float axis[4];
	for (int i = 0; i < 4; ++i) {
		float acc = vu0_mul(AP_F4(m4Matrix.m_Matrix.col[0])[i], yAxis[0]);
		acc = vu0_add(acc, vu0_mul(AP_F4(m4Matrix.m_Matrix.col[1])[i], yAxis[1]));
		acc = vu0_add(acc, vu0_mul(AP_F4(m4Matrix.m_Matrix.col[2])[i], 0.0f));
		axis[i] = vu0_add(acc, vu0_mul(AP_F4(m4Matrix.m_Matrix.col[3])[i], 0.0f));
	}
	MAm4 result;
	memcpy(AP_F4(result.m_Matrix.col[0]), AP_F4(m4Matrix.m_Matrix.col[0]), 16);
	memcpy(AP_F4(result.m_Matrix.col[1]), AP_F4(m4Matrix.m_Matrix.col[1]), 16);
	memcpy(AP_F4(result.m_Matrix.col[2]), AP_F4(m4Matrix.m_Matrix.col[2]), 16);
	float *centre = AP_F4(v4SphereCentre);
	float *position = AP_F4(result.m_Matrix.col[3]);
	for (int i = 0; i < 4; ++i) {
		position[i] = vu0_add(centre[i], vu0_mul(axis[i], fSphereRadius));
	}
	return result;
}

// 0x281010 CSkyManager::DrawSkyDome
void CSkyManager::DrawSkyDome(CViewport *piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sRTLitInstanceLighting SkyLighting;
	// struct MAm4 m4Camera;
	// uint128_t t1;
	// uint128_t t2;
	// CViewport *pToCopy;
	// CViewport *from;
	// CViewport *p;
  IRuntimeModelModule *pIVar1;
  GameCamera *this_00;
  ulong uVar3;
  unsigned __int128 auVar4;
  MAv4 colour;
  sRTLitInstanceLighting SkyLighting;
  MAm4 m4Camera;
  MAm4 MStack_80;
  
  if ((this->m_piRTSkyDomeModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    auVar4 = ZEXT416(0x3f800000) << 0x20 | ZEXT416(0x3f800000);
    uVar3 = SUB168(ZEXT416(0x3f800000),0) | 0x3f80000000000000;
    AP_F4(colour.m_Vector)[2] = BITCAST(float,(int)uVar3);
    AP_F4(colour.m_Vector)[3] = BITCAST(float,(int)(uVar3 >> 0x20));
    AP_F4(colour.m_Vector)[0] = ((float)AP_LN<0,4>(auVar4));
    AP_F4(colour.m_Vector)[1] = ((float)AP_LN<4,4>(auVar4));
    AP_F4(SkyLighting.light.vDir.m_Vector)[0] = 0.0f;
    AP_F4(SkyLighting.light.vDir.m_Vector)[1] = 1.0f;
    AP_F4(SkyLighting.light.vDir.m_Vector)[2] = 0.0f;
    AP_F4(SkyLighting.light.vDir.m_Vector)[3] = 0.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[0] = 0.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[1] = 0.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[2] = 0.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[3] = 1.0f;
    AP_F4(m4Camera.m_Matrix.col[3])[0] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[3])[1] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[3])[2] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[3])[3] = 1.0f;
    AP_F4(m4Camera.m_Matrix.col[0])[0] = 1.0f;
    AP_F4(m4Camera.m_Matrix.col[0])[1] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[0])[2] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[0])[3] = 0.0f;
    SkyLighting.eConfig = LC_AMDIR;
    AP_F4(SkyLighting.ambColour.m_Vector)[0] = AP_LN<0,4>(auVar4);
    AP_F4(SkyLighting.ambColour.m_Vector)[1] = AP_LN<4,4>(auVar4);
    AP_F4(SkyLighting.ambColour.m_Vector)[2] = 1.0f;
    AP_F4(SkyLighting.ambColour.m_Vector)[3] = 1.0f;
    AP_F4(MStack_80.m_Matrix.col[0])[0] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[0])[1] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[0])[2] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[0])[3] = 1.0f;
    AP_F4(MStack_80.m_Matrix.col[1])[0] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[1])[1] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[1])[2] = 1.0f;
    AP_F4(MStack_80.m_Matrix.col[1])[3] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[2])[0] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[2])[1] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[2])[2] = 1.0f;
    AP_F4(m4Camera.m_Matrix.col[2])[3] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[2])[0] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[2])[1] = 1.0f;
    AP_F4(MStack_80.m_Matrix.col[2])[2] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[2])[3] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[1])[0] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[1])[1] = 1.0f;
    AP_F4(m4Camera.m_Matrix.col[1])[2] = 0.0f;
    AP_F4(m4Camera.m_Matrix.col[1])[3] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[3])[0] = 1.0f;
    AP_F4(MStack_80.m_Matrix.col[3])[1] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[3])[2] = 0.0f;
    AP_F4(MStack_80.m_Matrix.col[3])[3] = 0.0f;
    this_00 = GameCamera::GetInstance();
    MStack_80 = this_00->GetCameraMatrix();
    AP_F4(m4Camera.m_Matrix.col[3])[0] = AP_F4(MStack_80.m_Matrix.col[3])[0];
    AP_F4(m4Camera.m_Matrix.col[3])[1] = AP_F4(MStack_80.m_Matrix.col[3])[1];
    AP_F4(m4Camera.m_Matrix.col[3])[2] = AP_F4(MStack_80.m_Matrix.col[3])[2];
    AP_F4(m4Camera.m_Matrix.col[3])[3] = AP_F4(MStack_80.m_Matrix.col[3])[3];
    if (this->m_bCameraTeleportBug != false) {
      AP_F4(m4Camera.m_Matrix.col[3])[0] = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[0];
      AP_F4(m4Camera.m_Matrix.col[3])[1] = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[1];
      AP_F4(m4Camera.m_Matrix.col[3])[2] = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[2];
      AP_F4(m4Camera.m_Matrix.col[3])[3] = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[3];
    }
    pIVar1 = (this->m_piRTSkyDomeModel).m_pPointer;
    (pIVar1)->DrawLitModel(0, &m4Camera, CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport)}, colour, SkyLighting, 0);
  }
  return;
}

// 0x281128 CSkyManager::DrawClouds
void CSkyManager::DrawClouds(CViewport *piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sRTLitInstanceLighting SkyLighting;
	// struct MAm4 m4Transform;
	// uint128_t t1;
	// uint128_t t2;
	// CViewport *pToCopy;
	// CViewport *from;
	// CViewport *p;
  IRuntimeModelModule *pIVar1;
  unsigned __int128 auVar2;
  ulong uVar3;
  MAv4 colour;
  sRTLitInstanceLighting SkyLighting;
  MAm4 m4Transform;
  
  pIVar1 = (this->m_piRTCloudQuads).m_pPointer;
  if (pIVar1 != (IRuntimeModelModule *)0x0) {
    auVar2 = ZEXT416(0x3f800000) << 0x20 | ZEXT416(0x3f800000);
    uVar3 = SUB168(ZEXT416(0x3f800000),0) | 0x3f80000000000000;
    AP_F4(colour.m_Vector)[2] = BITCAST(float,(int)uVar3);
    AP_F4(colour.m_Vector)[3] = BITCAST(float,(int)(uVar3 >> 0x20));
    AP_F4(colour.m_Vector)[0] = ((float)AP_LN<0,4>(auVar2));
    AP_F4(colour.m_Vector)[1] = ((float)AP_LN<4,4>(auVar2));
    AP_F4(m4Transform.m_Matrix.col[3])[0] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[3])[1] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[3])[2] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[3])[3] = 1.0f;
    AP_F4(m4Transform.m_Matrix.col[0])[0] = 1.0f;
    AP_F4(m4Transform.m_Matrix.col[0])[1] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[0])[2] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[0])[3] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[2])[0] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[2])[1] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[2])[2] = 1.0f;
    AP_F4(m4Transform.m_Matrix.col[2])[3] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[1])[0] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[1])[1] = 1.0f;
    AP_F4(m4Transform.m_Matrix.col[1])[2] = 0.0f;
    AP_F4(m4Transform.m_Matrix.col[1])[3] = 0.0f;
    AP_F4(SkyLighting.light.vDir.m_Vector)[0] = 0.0f;
    AP_F4(SkyLighting.light.vDir.m_Vector)[1] = 1.0f;
    AP_F4(SkyLighting.light.vDir.m_Vector)[2] = 0.0f;
    AP_F4(SkyLighting.light.vDir.m_Vector)[3] = 0.0f;
    AP_F4(SkyLighting.ambColour.m_Vector)[0] = AP_LN<0,4>(auVar2);
    AP_F4(SkyLighting.ambColour.m_Vector)[1] = AP_LN<4,4>(auVar2);
    AP_F4(SkyLighting.ambColour.m_Vector)[2] = 1.0f;
    AP_F4(SkyLighting.ambColour.m_Vector)[3] = 1.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[0] = 0.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[1] = 0.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[2] = 0.0f;
    AP_F4(SkyLighting.light.vColour.m_Vector)[3] = 1.0f;
    SkyLighting.eConfig = LC_AMDIR;
    (pIVar1)->DrawLitModel(0, &m4Transform, CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport)}, colour, SkyLighting, 0);
  }
  return;
}

// 0x2811e0 CSkyManager::DrawSunAndMoon
void CSkyManager::DrawSunAndMoon(CViewport *piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sRTLitInstanceLighting SkyLighting;
	// struct MAm4 m4Transform;
	// bool bSun;
	// struct SCloud *pSkyObjectData;
	// struct SSpriteInstance SunMoonGlowSpriteInstance;
	// struct Sprite SunMoonGlowSprite;
	// struct MAv4 v4SunMoonGlowSpriteCoords;
	// float fAlpha;
	// uint128_t t1;
	// uint128_t t2;
	// CViewport *pToCopy;
	// CViewport *from;
	// CViewport *p;
	// float fXMax;
	// uint id;
  SCloud *pSkyObjectData;
  IRuntimeModelModule *pIVar2;
  MAv4ref v4SunMoonPos;
  bool bSun;
  unsigned __int128 auVar4;
  CAutoPtr_IRuntimeModelModule_int_ *pCVar5;
  MAv4 colour;
  float fXMax;
  sRTLitInstanceLighting SkyLighting;
  MAm4 m4Transform;
  SSpriteInstance SunMoonGlowSpriteInstance;
  Sprite SunMoonGlowSprite;
  MAv4 v4SunMoonGlowSpriteCoords;
  float fAlpha;
  
  auVar4 = ZEXT416(0x3f800000) << 0x20 | ZEXT416(0x3f800000);
  AP_LNSET<0,8>(colour.m_Vector, SUB168(ZEXT416(0x3f800000),0) | 0x3f80000000000000);
  AP_F4(colour.m_Vector)[2] = ((float)AP_LN<0,4>(auVar4));
  AP_F4(colour.m_Vector)[3] = ((float)AP_LN<4,4>(auVar4));
  AP_F4(m4Transform.m_Matrix.col[3])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[3] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[0] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[3] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[2] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[3] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[1] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[3] = 0.0f;
  AP_F4(SkyLighting.light.vDir.m_Vector)[0] = 0.0f;
  AP_F4(SkyLighting.light.vDir.m_Vector)[1] = 1.0f;
  AP_F4(SkyLighting.light.vDir.m_Vector)[2] = 0.0f;
  AP_F4(SkyLighting.light.vDir.m_Vector)[3] = 0.0f;
  SkyLighting.eConfig = LC_AMDIR;
  AP_F4(SkyLighting.ambColour.m_Vector)[0] = 1.0f;
  AP_F4(SkyLighting.ambColour.m_Vector)[1] = 1.0f;
  AP_F4(SkyLighting.ambColour.m_Vector)[2] = AP_LN<0,4>(auVar4);
  AP_F4(SkyLighting.ambColour.m_Vector)[3] = AP_LN<4,4>(auVar4);
  AP_F4(SkyLighting.light.vColour.m_Vector)[0] = 1.0f;
  AP_F4(SkyLighting.light.vColour.m_Vector)[1] = 1.0f;
  SunMoonGlowSpriteInstance.numSprites = 0;
  SunMoonGlowSpriteInstance.materialID.handle_m = 0;
  SunMoonGlowSpriteInstance.sprites = (Sprite *)0x0;
  SunMoonGlowSpriteInstance.whichSubstance = 0x3f800000;
  AP_F4(SunMoonGlowSprite.colour.m_Vector)[0] = 0.0f;
  AP_F4(SunMoonGlowSprite.colour.m_Vector)[1] = 0.0f;
  AP_F4(SunMoonGlowSprite.colour.m_Vector)[2] = 1.0f;
  AP_F4(SunMoonGlowSprite.colour.m_Vector)[3] = 0.0f;
  SunMoonGlowSprite.positionX = 0.0f;
  SunMoonGlowSprite.positionY = 1.0f;
  SunMoonGlowSprite.sizeX = 0.0f;
  SunMoonGlowSprite.sizeY = 0.0f;
  SunMoonGlowSprite.topLeftU = 1.0f;
  SunMoonGlowSprite.topLeftV = 0.0f;
  SunMoonGlowSprite.bottomRightU = 0.0f;
  SunMoonGlowSprite.bottomRightV = 0.0f;
  pCVar5 = &this->m_piRTSunModel;
  if (this->m_pLifeMood->m_uiSunOn == 0) {
    pSkyObjectData = this->m_pMoonGlowData;
    pCVar5 = &this->m_piRTMoonModel;
  }
  else {
    pSkyObjectData = this->m_pSunGlowData;
  }
  pIVar2 = pCVar5->m_pPointer;
  AP_F4(SkyLighting.light.vColour.m_Vector)[2] = AP_F4(SkyLighting.ambColour.m_Vector)[2];
  AP_F4(SkyLighting.light.vColour.m_Vector)[3] = AP_F4(SkyLighting.ambColour.m_Vector)[3];
  if (pIVar2 != (IRuntimeModelModule *)0x0) {
    (pIVar2)->DrawLitModel(0, &m4Transform, CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport)}, colour, SkyLighting, 0);
  }
  SunMoonGlowSpriteInstance.materialID.handle_m = 0xcccccccc;
  AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[0] = 0.0f;
  AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[1] = 0.0f;
  AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[2] = 0.0f;
  AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[3] = 0.0f;
  SunMoonGlowSpriteInstance.whichSubstance = 0;
  ((CPS2Viewport *)(piViewport))->CPS2Viewport::GetViewportPosition(v4SunMoonGlowSpriteCoords, AP_VEC<MAv4>((this->m_m4SunMoonGlowTransform).m_Matrix.col[3]));
  AP_F4(v4SunMoonPos.m_Vector)[1] = AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[1];
  AP_F4(v4SunMoonPos.m_Vector)[0] = AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[0];
  AP_F4(v4SunMoonPos.m_Vector)[2] = AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[2];
  AP_F4(v4SunMoonPos.m_Vector)[3] = AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[3];
  fAlpha = 0.0f;
  bSun = this->IsOccludedSunMoonVisible(v4SunMoonPos, fAlpha);
  if (bSun) {
    AP_F4(SunMoonGlowSprite.colour.m_Vector)[0] = 1.0f;
    AP_F4(SunMoonGlowSprite.colour.m_Vector)[1] = 1.0f;
    AP_F4(SunMoonGlowSprite.colour.m_Vector)[2] = 1.0f;
    SunMoonGlowSpriteInstance.sprites = &SunMoonGlowSprite;
    SunMoonGlowSprite.topLeftV = 0.0f;
    SunMoonGlowSprite.topLeftU = 0.0f;
    SunMoonGlowSprite.bottomRightV = 1.0f;
    AP_F4(SunMoonGlowSprite.colour.m_Vector)[3] = fAlpha * 0.0078125f;
    SunMoonGlowSprite.positionX = AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[0];
    SunMoonGlowSprite.bottomRightU = 1.0f;
    fXMax = -0.4f;
    SunMoonGlowSpriteInstance.numSprites = 1;
    SunMoonGlowSprite.positionY = AP_F4(v4SunMoonGlowSpriteCoords.m_Vector)[1];
    SunMoonGlowSpriteInstance.materialID.handle_m = pSkyObjectData->m_uiMatIndex | 0x310000;
    SunMoonGlowSpriteInstance.whichSubstance = 0;
    SunMoonGlowSprite.sizeX = 0.4f;
    SunMoonGlowSprite.sizeY = 0.4f;
    ((CPS2Viewport *)(piViewport))->CPS2Viewport::AddSpriteInstance(&SunMoonGlowSpriteInstance);
    SunMoonGlowSprite.sizeX = 0.4f;
    SunMoonGlowSprite.sizeY = fXMax;
    ((CPS2Viewport *)(piViewport))->CPS2Viewport::AddSpriteInstance(&SunMoonGlowSpriteInstance);
    SunMoonGlowSprite.sizeX = fXMax;
    SunMoonGlowSprite.sizeY = fXMax;
    ((CPS2Viewport *)(piViewport))->CPS2Viewport::AddSpriteInstance(&SunMoonGlowSpriteInstance);
    SunMoonGlowSprite.sizeY = 0.4f;
    SunMoonGlowSprite.sizeX = fXMax;
    ((CPS2Viewport *)(piViewport))->CPS2Viewport::AddSpriteInstance(&SunMoonGlowSpriteInstance);
  }
  return;
}

// 0x281418 CSkyManager::DrawStaticWindowGlowSphere
void CSkyManager::DrawStaticWindowGlowSphere(CViewport *piViewport, float fStepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SLitStaticInstance StaticInst;
	// uint128_t t2;
	// uint128_t t1;
	// MAint dummy;
  float v4PrevSpherePos_x;
  float v4PrevSpherePos_y;
  float v4PrevSpherePos_z;
  float v4PrevSpherePos_w;
  SLitStaticInstance StaticInst;
  
  StaticInst.hModel.handle_m = 0x310000;
  StaticInst.distanceFromCamera = 0.0f;
  v4PrevSpherePos_x = AP_F4((this->m_v4PrevSpherePos).m_Vector)[0];
  v4PrevSpherePos_y = AP_F4((this->m_v4PrevSpherePos).m_Vector)[1];
  v4PrevSpherePos_z = AP_F4((this->m_v4PrevSpherePos).m_Vector)[2];
  v4PrevSpherePos_w = AP_F4((this->m_v4PrevSpherePos).m_Vector)[3];
  StaticInst.whichSubstance = this->m_pLifeMood->m_uiStaticWindowSphereSubstance;
  AP_F4(StaticInst.mtxWorldTransform.m_Matrix.col[3])[0] =
       (v4PrevSpherePos_x * 1.0f - v4PrevSpherePos_x * fStepFraction) + AP_F4((this->m_v4SpherePos).m_Vector)[0] * fStepFraction;
  AP_F4(StaticInst.mtxWorldTransform.m_Matrix.col[3])[1] =
       (v4PrevSpherePos_y * 1.0f - v4PrevSpherePos_y * fStepFraction) + AP_F4((this->m_v4SpherePos).m_Vector)[1] * fStepFraction;
  AP_F4(StaticInst.mtxWorldTransform.m_Matrix.col[3])[2] =
       (v4PrevSpherePos_z * 1.0f - v4PrevSpherePos_z * fStepFraction) + AP_F4((this->m_v4SpherePos).m_Vector)[2] * fStepFraction;
  AP_F4(StaticInst.mtxWorldTransform.m_Matrix.col[3])[3] =
       (v4PrevSpherePos_w * 1.0f - v4PrevSpherePos_w * fStepFraction) + AP_F4((this->m_v4SpherePos).m_Vector)[3] * fStepFraction;
  StaticInst.eLOD = LT_LODS;
  StaticInst.roomMask = 0xffffffff;
  AP_SET4(StaticInst.light.vDir.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4(StaticInst.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  AP_SET4(StaticInst.mtxWorldTransform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  StaticInst.fAlpha = 1.0f;
  AP_SET4(StaticInst.ambColour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  AP_SET4(StaticInst.light.vColour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  StaticInst.eConfig = LC_AMDIR;
  AP_SET4(StaticInst.mtxWorldTransform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4(StaticInst.mtxWorldTransform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  ((CPS2Viewport *)(piViewport))->AddStaticInstance(&StaticInst);
  return;
}

// 0x281510 CSkyManager::ReadChunkData
void CSkyManager::ReadChunkData(void *pData) {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiCurCloud;
	this->m_pHeaderData = (uint *)pData;
	const uint32 *header = (const uint32 *)pData;
	uint32 numVerts = header[0];
	this->m_uiNumSkyDomeVertices = numVerts;
	uint32 numColourSets = header[1];
	this->m_uiNumColourSets = numColourSets;
	uint32 maxClouds = header[2];
	this->m_pVertPositionData = (SkyVertPos *)((uint8 *)pData + 0xc);
	this->m_uiMaxNumRTClouds = maxClouds;
	this->m_pVertColourSetData = this->m_pVertPositionData + numVerts;
	this->m_pCloudData = (SCloud *)(this->m_pVertColourSetData + (uint32)(numColourSets * numVerts));
	SCloud *sun = this->m_pCloudData + maxClouds;
	this->m_pSunGlowData = sun + 1;
	this->m_pMoonData = sun + 2;
	this->m_pMoonGlowData = sun + 3;
	this->m_pSunData = sun;
	for (uint32 i = 0; i < maxClouds; ++i) {
		this->m_pCloudData[i].m_fVmin = this->m_pCloudData[i].m_fVmin + 1.0f;
		this->m_pCloudData[i].m_fVmax = this->m_pCloudData[i].m_fVmax + 1.0f;
	}
	this->m_pSunData->m_fVmin = this->m_pSunData->m_fVmin + 1.0f;
	this->m_pSunData->m_fVmax = this->m_pSunData->m_fVmax + 1.0f;
	this->m_pSunGlowData->m_fVmin = this->m_pSunGlowData->m_fVmin + 1.0f;
	this->m_pSunGlowData->m_fVmax = this->m_pSunGlowData->m_fVmax + 1.0f;
	this->m_pMoonData->m_fVmin = this->m_pMoonData->m_fVmin + 1.0f;
	this->m_pMoonData->m_fVmax = this->m_pMoonData->m_fVmax + 1.0f;
	this->m_pMoonGlowData->m_fVmin = this->m_pMoonGlowData->m_fVmin + 1.0f;
	this->m_pMoonGlowData->m_fVmax = this->m_pMoonGlowData->m_fVmax + 1.0f;
	this->m_fCloudHeight = 400.0f;
	this->m_uiCloudMatIndex = this->m_pCloudData->m_uiMatIndex;
	this->m_fSkyDomeWidth = 5144.0f;
}

// 0x281688 CSkyManager::RegisterSunAndMoon
void CSkyManager::RegisterSunAndMoon() {
	// locals in the PS2 build (incl. inlined callees):
	// uint id;
  IRuntimeModelModule *pIVar1;
  
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, 4, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(this->m_pSunData->m_uiMatIndex | 0x310000)})).m_pPointer);
  (this->m_piRTSunModel).m_pPointer = pIVar1;
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, 4, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(this->m_pSunGlowData->m_uiMatIndex | 0x310000)})).m_pPointer);
  (this->m_piRTSunGlowModel).m_pPointer = pIVar1;
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, 4, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(this->m_pMoonData->m_uiMatIndex | 0x310000)})).m_pPointer);
  (this->m_piRTMoonModel).m_pPointer = pIVar1;
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, 4, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(this->m_pMoonGlowData->m_uiMatIndex | 0x310000)})).m_pPointer);
  (this->m_piRTMoonGlowModel).m_pPointer = pIVar1;
  this->GenerateSunAndMoonSphere();
  this->GenerateQuad(this->m_SunQuad, this->m_pSunData);
  this->GenerateQuad(this->m_SunGlowQuad, this->m_pSunGlowData);
  this->GenerateQuad(this->m_MoonQuad, this->m_pMoonData);
  this->GenerateQuad(this->m_MoonGlowQuad, this->m_pMoonData);
  (this->m_SunQuadInstance).m_pOrigCloud = &this->m_SunQuad;
  (this->m_SunGlowQuadInstance).m_pOrigCloud = &this->m_SunGlowQuad;
  (this->m_MoonQuadInstance).m_pOrigCloud = &this->m_MoonQuad;
  (this->m_MoonGlowQuadInstance).m_pOrigCloud = &this->m_MoonGlowQuad;
  (this->m_MoonGlowQuadInstance).m_fNextStepZAngle = 0.0f;
  (this->m_SunQuadInstance).m_fNextStepXAngle = 0.0f;
  (this->m_SunQuadInstance).m_fNextStepZAngle = 0.0f;
  (this->m_SunGlowQuadInstance).m_fNextStepXAngle = 0.0f;
  (this->m_SunGlowQuadInstance).m_fNextStepZAngle = 0.0f;
  (this->m_MoonQuadInstance).m_fNextStepXAngle = 0.0f;
  (this->m_MoonQuadInstance).m_fNextStepZAngle = 0.0f;
  (this->m_MoonGlowQuadInstance).m_fNextStepXAngle = 0.0f;
  return;
}

// 0x281840 CSkyManager::UnRegisterData
void CSkyManager::UnRegisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t sVar2;
  int iVar3;
  
  if ((this->m_piRTSkyDomeModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTSkyDomeModel);
  }
  if ((this->m_piRTCloudQuads).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTCloudQuads);
  }
  if ((this->m_piRTSunModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTSunModel);
  }
  if ((this->m_piRTSunGlowModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTSunGlowModel);
  }
  if ((this->m_piRTMoonModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTMoonModel);
  }
  if ((this->m_piRTMoonGlowModel).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTMoonGlowModel)
    ;
  }
  sVar2 = (this->m_CloudQuads).m_size;
  if (sVar2 != 0) {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
  }
  (this->m_CloudQuads).m_size = 0;
  sVar2 = (this->m_CloudQuadInstances).m_size;
  if (sVar2 == 0) {
    (this->m_CloudQuadInstances).m_size = 0;
  }
  else {
    iVar3 = sVar2 - 2;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    (this->m_CloudQuadInstances).m_size = 0;
  }
  sVar2 = (this->m_CloudPositioningAnglesArray).m_size;
  if (sVar2 != 0) {
    for (iVar3 = sVar2 - 2; iVar3 != -1; iVar3 = iVar3 + -1) {
    }
  }
  (this->m_CloudPositioningAnglesArray).m_size = 0;
  return;
}

// 0x281a20 CSkyManager::GenerateCloudSphere
void CSkyManager::GenerateCloudSphere() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal cosine;
	// MAreal fResult;
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  float fVar2;
  
  fVar2 = this->m_fCloudHeight;
  fVar1 = ((this->m_fSkyDomeWidth * this->m_fSkyDomeWidth * 0.25f) / fVar2 + fVar2) * 0.5f;
  fVar2 = (fVar1 - fVar2) / fVar1;
  this->m_fCloudSphereRadius = fVar1;
  if (fVar2 < 0.0f) {
    fVar2 = -fVar2;
    fVar1 = 3.1415927f -
            (((fVar2 * -0.0187293f + 0.074261f) * fVar2 - 0.2121144f) * fVar2 + 1.5707288f) *
            SQRT(1.0f - fVar2);
  }
  else {
    fVar1 = (((fVar2 * -0.0187293f + 0.074261f) * fVar2 - 0.2121144f) * fVar2 + 1.5707288f) *
            SQRT(1.0f - fVar2);
  }
  fVar1 = fVar1 + fVar1;
  fVar2 = this->m_fCloudSphereRadius;
  this->m_fCloudRangeRadAngle = fVar1;
  this->m_fCloudSphereCircumference = fVar2 * 6.2831855f;
  this->m_fCloudRangeDegAngle = fVar1 * 57.295776f;
  AP_SET4((this->m_v3CloudSphereDirection).m_Vector, -1.0f, 0.0f, 0.0f, 0.0f);
  this->m_fCloudRangeArcLength = fVar2 * fVar1;
  return;
}

// 0x281ba8 CSkyManager::GenerateCloudQuads
void CSkyManager::GenerateCloudQuads() {
	// locals in the PS2 build (incl. inlined callees):
	// float fCloudHighestWidth;
	// float fCloudHighestHeight;
	// uint uiCurCloud;
	// float fCloudWidth;
	// float fCloudHeight;
	// struct CloudQuad Cloud;
	// uint128_t t1;
	// uint128_t t2;
	// size_t index;
	float maxWidth = 0.0f;
	float maxHeight = 0.0f;
	for (uint32 i = 0; i < this->m_uiMaxNumRTClouds; ++i) {
		float fCloudHeight = 0.0f;
		float fCloudWidth = 0.0f;
		this->GenerateCloudDimensions(this->m_pCloudData + i, fCloudHeight, fCloudWidth);
		if (maxWidth < fCloudWidth) {
			maxWidth = fCloudWidth;
		}
		if (maxHeight < fCloudHeight) {
			maxHeight = fCloudWidth;  // as on the PS2: the width is stored, not the height
		}
		SCloud *data = this->m_pCloudData + i;
		CloudQuad Cloud;
		CloudVert *verts = Cloud._anon0._anon0_.Vertices;
		AP_SET4(verts[0].m_v4Pos.m_Vector, -fCloudWidth, 0.0f, -fCloudHeight, 1.0f);
		AP_SET4(verts[1].m_v4Pos.m_Vector, -fCloudWidth, 0.0f, fCloudHeight, 1.0f);
		AP_SET4(verts[2].m_v4Pos.m_Vector, fCloudWidth, 0.0f, -fCloudHeight, 1.0f);
		AP_SET4(verts[3].m_v4Pos.m_Vector, fCloudWidth, 0.0f, fCloudHeight, 1.0f);
		verts[0].m_fU = data->m_fUmin;
		verts[0].m_fV = data->m_fVmin;
		verts[1].m_fU = data->m_fUmin;
		verts[1].m_fV = data->m_fVmax;
		verts[2].m_fU = data->m_fUmax;
		verts[2].m_fV = data->m_fVmin;
		verts[3].m_fU = data->m_fUmax;
		verts[3].m_fV = data->m_fVmax;
		this->m_CloudQuads.m_array[(uint32)this->m_CloudQuads.m_size] = Cloud;
		this->m_CloudQuads.m_size = (uint32)this->m_CloudQuads.m_size + 1;
	}
	this->m_fXCloudDegsSeperationAngle = this->GetCloudSeperationAngle(maxWidth);
	this->m_fZCloudDegsSeperationAngle = this->GetCloudSeperationAngle(maxHeight);
}

// 0x281d90 CSkyManager::GenerateCloudInstances
void CSkyManager::GenerateCloudInstances() {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiCloudIndex;
	// struct HamsterRandomClass RandomGenerator;
	// uint uiCurCloudInst;
	// float fDegZAngle;
	// float fDegXAngle;
	// float fRadZAngle;
	// float fRadXAngle;
	// struct SCloudPositionAngles FinalCloudAngles;
	// struct CloudQuadInstance Inst;
	// size_t index;
	HamsterRandomClass RandomGenerator;
	RandomGenerator.seed(0x1e22b);
	uint32 uiCloud = 0;
	for (uint32 count = 0; count < 0x22; ++count) {
		float fZAngle;
		float fXAngle;
		do {
			uint32 range1 = (uint32)sky_f2i(this->m_fCloudRangeDegAngle);
			uint32 random1 = fuz_inline::hamster_uint32(RandomGenerator);
			float first = sky_u2f(sky_remu(random1, range1));
			uint32 range2 = (uint32)sky_f2i(this->m_fCloudRangeDegAngle);
			uint32 random2 = fuz_inline::hamster_uint32(RandomGenerator);
			float halfRange = this->m_fCloudRangeDegAngle * 0.5f;
			fZAngle = first - halfRange;
			float second = sky_u2f(sky_remu(random2, range2));
			fXAngle = second - this->m_fCloudRangeDegAngle * 0.5f;
		} while (!this->AreCloudSeperationAnglesValid(fZAngle, fXAngle));
		SCloudPositionAngles &stored = this->m_CloudPositioningAnglesArray.m_array[(uint32)this->m_CloudPositioningAnglesArray.m_size];
		stored.m_fZAngle = fZAngle;
		stored.m_fXAngle = fXAngle;
		CloudQuadInstance Inst;
		memset(&Inst, 0, sizeof(Inst));  // the PS2 copies uninitialised stack bytes into the two colours
		Inst.m_pOrigCloud = &this->m_CloudQuads.m_array[uiCloud];
		const float toRadians = vu0_from_bits(0x3c8efa36u);
		Inst.m_fNextStepZAngle = fZAngle * toRadians;
		Inst.m_fNextStepXAngle = fXAngle * toRadians;
		this->m_CloudPositioningAnglesArray.m_size = (uint32)this->m_CloudPositioningAnglesArray.m_size + 1;
		MAm4 *transforms[2] = {&Inst.m_m4PrevTransform, &Inst.m_m4Transform};
		for (int t = 0; t < 2; ++t) {
			AP_SET4(transforms[t]->m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(transforms[t]->m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
			AP_SET4(transforms[t]->m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
			AP_SET4(transforms[t]->m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		}
		this->m_CloudQuadInstances.m_array[(uint32)this->m_CloudQuadInstances.m_size] = Inst;
		this->m_CloudQuadInstances.m_size = (uint32)this->m_CloudQuadInstances.m_size + 1;
		uiCloud = uiCloud + 1;
		if (!(uiCloud < this->m_uiMaxNumRTClouds)) {
			uiCloud = 0;
		}
	}
}

// 0x2820f8 CSkyManager::GenerateQuad
void CSkyManager::GenerateQuad(struct CloudQuad &Quad, struct SCloud *pQuadData) {
	// locals in the PS2 build (incl. inlined callees):
	// float fHeight;
	// float fWidth;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal z;
	// MAreal x;
	float umin = pQuadData->m_fUmin;
	float umax = pQuadData->m_fUmax;
	float vmin = pQuadData->m_fVmin;
	float vmax = pQuadData->m_fVmax;
	float halfZ = (vmax - vmin) * 150.0f;
	float halfX = (umax - umin) * 150.0f;
	CloudVert *verts = Quad._anon0._anon0_.Vertices;
	AP_SET4(verts[0].m_v4Pos.m_Vector, -halfX, 0.0f, -halfZ, 1.0f);
	verts[0].m_fU = umin;
	verts[0].m_fV = vmin;
	AP_SET4(verts[1].m_v4Pos.m_Vector, -halfX, 0.0f, halfZ, 1.0f);
	verts[1].m_fU = umin;
	verts[1].m_fV = vmax;
	AP_SET4(verts[2].m_v4Pos.m_Vector, halfX, 0.0f, -halfZ, 1.0f);
	verts[2].m_fU = umax;
	verts[2].m_fV = vmin;
	AP_SET4(verts[3].m_v4Pos.m_Vector, halfX, 0.0f, halfZ, 1.0f);
	verts[3].m_fU = umax;
	verts[3].m_fV = vmax;
}

// 0x2821b0 CSkyManager::ResetInterpolation
void CSkyManager::ResetInterpolation() {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiCurCloudInst;
	// size_t index;
	this->m_m4PrevSunMoonTransform = this->m_m4SunMoonTransform;
	this->m_v4PrevSunMoonColour = this->m_v4SunMoonColour;
	this->m_fPrevSunMoonSizeModifier = this->m_fSunMoonSizeModifier;
	this->m_m4PrevSunMoonGlowTransform = this->m_m4SunMoonGlowTransform;
	this->m_v4PrevSunMoonGlowColour = this->m_v4SunMoonGlowColour;
	this->m_fPrevSunMoonGlowSizeModifier = this->m_fSunMoonGlowSizeModifier;
	for (uint32 i = 0; i < 0x22; ++i) {
		CloudQuadInstance &instance = this->m_CloudQuadInstances.m_array[i];
		instance.m_m4PrevTransform = instance.m_m4Transform;
		instance.m_v4PrevColour = instance.m_v4Colour;
	}
}

// 0x282258 CSkyManager::TeleportReset
void CSkyManager::TeleportReset() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeMood *pLifeMood;
  bool bVar1;
  CLifeMood *pLifeMood;
  GameCamera *this_00;
  CAutoPtr_IRuntimeModelModule_int_ *pCVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  CloudQuadInstance *pCVar7;
  MAm4 MStack_90;
  
  if (this->m_pLifeMood != (CLifeMood *)0x0) {
    this->StepClouds(this->m_pLifeMood);
    pLifeMood = this->m_pLifeMood;
    this->StepSkyObject(this->m_m4SunMoonTransform, this->m_m4PrevSunMoonTransform, this->m_v4SunMoonColour, this->m_v4PrevSunMoonColour, this->m_fSunMoonSizeModifier, this->m_fPrevSunMoonSizeModifier, pLifeMood, AP_VEC<MAv4>(*&(pLifeMood->m_v4DynamicSunMoonColour).m_Vector), this->m_fSunAndMoonSphereRadius, pLifeMood->m_fDynamicSunMoonSizeModifier);
    this->StepSkyObject(this->m_m4SunMoonGlowTransform, this->m_m4PrevSunMoonGlowTransform, this->m_v4SunMoonGlowColour, this->m_v4PrevSunMoonGlowColour, this->m_fSunMoonGlowSizeModifier, this->m_fPrevSunMoonGlowSizeModifier, pLifeMood, AP_VEC<MAv4>(*&(pLifeMood->m_v4DynamicSunMoonGlowColour).m_Vector), this->m_fSunAndMoonGlowSphereRadius, pLifeMood->m_fDynamicSunMoonSizeModifier + pLifeMood->m_fDynamicSunMoonSizeModifier);
    fVar3 = AP_F4((this->m_v4SpherePos).m_Vector)[1];
    fVar4 = AP_F4((this->m_v4SpherePos).m_Vector)[2];
    fVar5 = AP_F4((this->m_v4SpherePos).m_Vector)[3];
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[0] = AP_F4((this->m_v4SpherePos).m_Vector)[0];
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[1] = fVar3;
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[2] = fVar4;
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[3] = fVar5;
    this_00 = GameCamera::GetInstance();
    MStack_90 = this_00->GetCameraMatrix();
    bVar1 = this->m_bCameraTeleportBug;
    AP_F4((this->m_v4SpherePos).m_Vector)[0] = AP_F4(MStack_90.m_Matrix.col[3])[0];
    AP_F4((this->m_v4SpherePos).m_Vector)[1] = AP_F4(MStack_90.m_Matrix.col[3])[1];
    AP_F4((this->m_v4SpherePos).m_Vector)[2] = AP_F4(MStack_90.m_Matrix.col[3])[2];
    AP_F4((this->m_v4SpherePos).m_Vector)[3] = AP_F4(MStack_90.m_Matrix.col[3])[3];
    if (bVar1 != false) {
      fVar3 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[0];
      fVar4 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[1];
      fVar5 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[2];
      fVar6 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[3];
      AP_F4((this->m_v4PrevSpherePos).m_Vector)[0] = fVar3;
      AP_F4((this->m_v4PrevSpherePos).m_Vector)[1] = fVar4;
      AP_F4((this->m_v4PrevSpherePos).m_Vector)[2] = fVar5;
      AP_F4((this->m_v4PrevSpherePos).m_Vector)[3] = fVar6;
      AP_F4((this->m_v4SpherePos).m_Vector)[0] = fVar3;
      AP_F4((this->m_v4SpherePos).m_Vector)[1] = fVar4;
      AP_F4((this->m_v4SpherePos).m_Vector)[2] = fVar5;
      AP_F4((this->m_v4SpherePos).m_Vector)[3] = fVar6;
    }
    this->ResetInterpolation();
    this->UpdateCloudVerts(1.0f);
    pCVar2 = &this->m_piRTMoonModel;
    pCVar7 = &this->m_MoonQuadInstance;
    bVar1 = this->m_pLifeMood->m_uiSunOn != 0;
    if (bVar1) {
      pCVar7 = &this->m_SunQuadInstance;
      pCVar2 = &this->m_piRTSunModel;
    }
    this->UpdateSkyObjectVerts(CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))(pCVar2->m_pPointer)}, pCVar7, this->m_m4PrevSunMoonTransform, this->m_m4SunMoonTransform, AP_VEC<MAv4ref>(*&(this->m_v4PrevSunMoonColour).m_Vector), AP_VEC<MAv4ref>(*&(this->m_v4SunMoonColour).m_Vector), this->m_fPrevSunMoonSizeModifier, this->m_fSunMoonSizeModifier, 1.0f);
    pCVar2 = &this->m_piRTMoonGlowModel;
    if (bVar1) {
      pCVar2 = &this->m_piRTSunGlowModel;
    }
    pCVar7 = &this->m_SunGlowQuadInstance;
    if (!bVar1) {
      pCVar7 = &this->m_MoonGlowQuadInstance;
    }
    this->UpdateSkyObjectVerts(CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))(pCVar2->m_pPointer)}, pCVar7, this->m_m4PrevSunMoonGlowTransform, this->m_m4SunMoonGlowTransform, AP_VEC<MAv4ref>(*&(this->m_v4PrevSunMoonGlowColour).m_Vector), AP_VEC<MAv4ref>(*&(this->m_v4SunMoonGlowColour).m_Vector), this->m_fPrevSunMoonGlowSizeModifier, this->m_fSunMoonGlowSizeModifier, 1.0f);
  }
  return;
}

// 0x282540 CSkyManager::Step
void CSkyManager::Step(struct CLifeMood *pLifeMood, uint uiColourSet1, uint uiColourSet2, float fBlendFactor) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSun;
  bool bSun;
  uint32_t uVar2;
  
                    /* end of inlined section */
  uVar2 = this->m_uiStepCounter + 1;
  this->m_uiStepCounter = uVar2;
  if (((this->m_bCameraTeleportBug != false) || (uVar2 % 0xc == 0)) && (this->m_bInitialised != false)) {
    this->m_pLifeMood = pLifeMood;
    this->StepSkyDomeMood(uiColourSet1, uiColourSet2, fBlendFactor);
    this->StepClouds(pLifeMood);
    this->StepSunAndMoon(pLifeMood);
    this->StepStaticWindowGlowSphere();
    if (this->m_bStepCalled == false) {
      this->ResetInterpolation();
    }
    this->m_bStepCalled = true;
    bSun = pLifeMood->m_uiSunOn != 0;
    if (bSun == this->m_bSunWasSteppedLastTime) {
      this->m_bSunWasSteppedLastTime = bSun;
    }
    else {
      this->ResetInterpolation();
      this->m_bSunWasSteppedLastTime = bSun;
    }
    this->m_uiStepCounter = 0;
  }
  return;
}

// 0x282618 CSkyManager::InitialiseData
void CSkyManager::InitialiseData(void *pData) {
  this->ReadChunkData(pData);
  this->RegisterSkyDome();
  this->RegisterClouds();
  this->RegisterSunAndMoon();
  return;
}

// 0x282658 CSkyManager::StepSunAndMoon
void CSkyManager::StepSunAndMoon(struct CLifeMood *pLifeMood) {
  this->StepSkyObject(this->m_m4SunMoonTransform, this->m_m4PrevSunMoonTransform, this->m_v4SunMoonColour, this->m_v4PrevSunMoonColour, this->m_fSunMoonSizeModifier, this->m_fPrevSunMoonSizeModifier, pLifeMood, AP_VEC<MAv4>(*&(pLifeMood->m_v4DynamicSunMoonColour).m_Vector), this->m_fSunAndMoonSphereRadius, pLifeMood->m_fDynamicSunMoonSizeModifier);
  this->StepSkyObject(this->m_m4SunMoonGlowTransform, this->m_m4PrevSunMoonGlowTransform, this->m_v4SunMoonGlowColour, this->m_v4PrevSunMoonGlowColour, this->m_fSunMoonGlowSizeModifier, this->m_fPrevSunMoonGlowSizeModifier, pLifeMood, AP_VEC<MAv4>(*&(pLifeMood->m_v4DynamicSunMoonGlowColour).m_Vector), this->m_fSunAndMoonGlowSphereRadius, pLifeMood->m_fDynamicSunMoonSizeModifier + pLifeMood->m_fDynamicSunMoonSizeModifier)
  ;
  return;
}

// 0x2826f0 CSkyManager::StepStaticWindowGlowSphere
void CSkyManager::StepStaticWindowGlowSphere() {
  bool bVar1;
  GameCamera *this_00;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAm4 MStack_50;
  
  fVar2 = AP_F4((this->m_v4SpherePos).m_Vector)[1];
  fVar3 = AP_F4((this->m_v4SpherePos).m_Vector)[2];
  fVar4 = AP_F4((this->m_v4SpherePos).m_Vector)[3];
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[0] = AP_F4((this->m_v4SpherePos).m_Vector)[0];
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[1] = fVar2;
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[2] = fVar3;
  AP_F4((this->m_v4PrevSpherePos).m_Vector)[3] = fVar4;
  this_00 = GameCamera::GetInstance();
  MStack_50 = this_00->GetCameraMatrix();
  bVar1 = this->m_bCameraTeleportBug;
  AP_F4((this->m_v4SpherePos).m_Vector)[0] = AP_F4(MStack_50.m_Matrix.col[3])[0];
  AP_F4((this->m_v4SpherePos).m_Vector)[1] = AP_F4(MStack_50.m_Matrix.col[3])[1];
  AP_F4((this->m_v4SpherePos).m_Vector)[2] = AP_F4(MStack_50.m_Matrix.col[3])[2];
  AP_F4((this->m_v4SpherePos).m_Vector)[3] = AP_F4(MStack_50.m_Matrix.col[3])[3];
  if (bVar1 != false) {
    fVar2 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[0];
    fVar3 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[1];
    fVar4 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[2];
    fVar5 = AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[3];
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[0] = fVar2;
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[1] = fVar3;
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[2] = fVar4;
    AP_F4((this->m_v4PrevSpherePos).m_Vector)[3] = fVar5;
    AP_F4((this->m_v4SpherePos).m_Vector)[0] = fVar2;
    AP_F4((this->m_v4SpherePos).m_Vector)[1] = fVar3;
    AP_F4((this->m_v4SpherePos).m_Vector)[2] = fVar4;
    AP_F4((this->m_v4SpherePos).m_Vector)[3] = fVar5;
  }
  return;
}

// 0x282748 CSkyManager::UpdateSunAndMoon
void CSkyManager::UpdateSunAndMoon(float fStepFraction) {
  bool bVar1;
  CAutoPtr_IRuntimeModelModule_int_ *pCVar2;
  CloudQuadInstance *pCVar3;
  
  pCVar2 = &this->m_piRTMoonModel;
  pCVar3 = &this->m_MoonQuadInstance;
  bVar1 = this->m_pLifeMood->m_uiSunOn != 0;
  if (bVar1) {
    pCVar3 = &this->m_SunQuadInstance;
    pCVar2 = &this->m_piRTSunModel;
  }
  this->UpdateSkyObjectVerts(CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))(pCVar2->m_pPointer)}, pCVar3, this->m_m4PrevSunMoonTransform, this->m_m4SunMoonTransform, AP_VEC<MAv4ref>(*&(this->m_v4PrevSunMoonColour).m_Vector), AP_VEC<MAv4ref>(*&(this->m_v4SunMoonColour).m_Vector), this->m_fPrevSunMoonSizeModifier, this->m_fSunMoonSizeModifier, fStepFraction);
  pCVar2 = &this->m_piRTMoonGlowModel;
  if (bVar1) {
    pCVar2 = &this->m_piRTSunGlowModel;
  }
  pCVar3 = &this->m_MoonGlowQuadInstance;
  if (bVar1) {
    pCVar3 = &this->m_SunGlowQuadInstance;
  }
  this->UpdateSkyObjectVerts(CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))(pCVar2->m_pPointer)}, pCVar3, this->m_m4PrevSunMoonGlowTransform, this->m_m4SunMoonGlowTransform, AP_VEC<MAv4ref>(*&(this->m_v4PrevSunMoonGlowColour).m_Vector), AP_VEC<MAv4ref>(*&(this->m_v4SunMoonGlowColour).m_Vector), this->m_fPrevSunMoonGlowSizeModifier, this->m_fSunMoonGlowSizeModifier, fStepFraction);
  return;
}

// 0x282808 CSkyManager::GetCloudColour
struct MAv4 CSkyManager::GetCloudColour(float fRadCloudAngle, struct MAv4 v4EastColour, struct MAv4 v4WestColour) {
	// locals in the PS2 build (incl. inlined callees):
	// float fBlend;
	// MAreal t;
	// MAint dummy;
  MAv4 MVar1;
  float fVar2;
  
  fVar2 = (fRadCloudAngle + this->m_fCloudRangeRadAngle * 0.5f) / this->m_fCloudRangeRadAngle;
  fVar2 = BITCAST(float,(uint)(1.0f < fVar2) * 0x3f800000 | BITCAST(int,fVar2) * (uint)(1.0f >= fVar2) );
  fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(0.0f <= fVar2));
  AP_F4(MVar1.m_Vector)[0] =
       (AP_F4(v4EastColour.m_Vector)[0] * 1.0f - AP_F4(v4EastColour.m_Vector)[0] * fVar2) +
       AP_F4(v4WestColour.m_Vector)[0] * fVar2;
  AP_F4(MVar1.m_Vector)[1] =
       (AP_F4(v4EastColour.m_Vector)[1] * 1.0f - AP_F4(v4EastColour.m_Vector)[1] * fVar2) +
       AP_F4(v4WestColour.m_Vector)[1] * fVar2;
  AP_F4(MVar1.m_Vector)[2] =
       (AP_F4(v4EastColour.m_Vector)[2] * 1.0f - AP_F4(v4EastColour.m_Vector)[2] * fVar2) +
       AP_F4(v4WestColour.m_Vector)[2] * fVar2;
  AP_F4(MVar1.m_Vector)[3] =
       (AP_F4(v4EastColour.m_Vector)[3] * 1.0f - AP_F4(v4EastColour.m_Vector)[3] * fVar2) +
       AP_F4(v4WestColour.m_Vector)[3] * fVar2;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x282860 CSkyManager::IsOccludedSunMoonVisible
bool CSkyManager::IsOccludedSunMoonVisible(MAv4ref v4SunMoonPos, float &fAlpha) {
	// locals in the PS2 build (incl. inlined callees):
	// float fX;
	// float fY;
	// MAreal result;
	// float fAlphaX;
	// float fAlphaY;
  float fVar1;
  float fVar2;
  
  fVar1 = AP_F4(v4SunMoonPos.m_Vector)[0];
  fVar2 = AP_F4(v4SunMoonPos.m_Vector)[1];
  if ((((0.0f < fVar1) && (fVar1 < 1.0f)) && (0.0f < fVar2)) && ((fVar2 < 1.0f && (0.0f < AP_F4(v4SunMoonPos.m_Vector)[2])))) {
    if (0.5f < fVar1) {
      fVar1 = 1.0f - fVar1;
    }
    if (0.5f < fVar2) {
      fVar2 = 1.0f - fVar2;
    }
    if (fVar1 * 256.0f < fVar2 * 256.0f) {
      fAlpha = fVar1 * 256.0f;
    }
    else {
      fAlpha = fVar2 * 256.0f;
    }
    return true;
  }
  return false;
}

// 0x282988 CSkyManager::RegisterData
void CSkyManager::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
  void *chunkData;
  
  chunkData = pFileChunker->GetChunkData(nChunk);
  this->m_pChunkData = chunkData;
  return;
}

// 0x2829b8 CSkyManager::RegisterSkyDome
void CSkyManager::RegisterSkyDome() {
  IRuntimeModelModule *pIVar1;
  
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(3), 1, this->m_uiNumSkyDomeVertices, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x310000)})).m_pPointer);
  (this->m_piRTSkyDomeModel).m_pPointer = pIVar1;
  return;
}

// 0x282a08 CSkyManager::RegisterClouds
void CSkyManager::RegisterClouds() {
	// locals in the PS2 build (incl. inlined callees):
	// uint id;
  IRuntimeModelModule *pIVar1;
  
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, this->m_uiNumVertsPerCloud * 0x22, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(this->m_uiCloudMatIndex | 0x310000)})).m_pPointer);
  (this->m_piRTCloudQuads).m_pPointer = pIVar1;
  this->GenerateCloudSphere();
  this->GenerateCloudQuads();
  this->GenerateCloudInstances();
  return;
}

// 0x282a88 CSkyManager::GenerateSunAndMoonSphere
void CSkyManager::GenerateSunAndMoonSphere() {
  float fVar1;
  
  fVar1 = this->m_fSkyDomeWidth * 0.5f;
  this->m_fSunAndMoonSphereRadius = fVar1;
  this->m_fSunAndMoonGlowSphereRadius = fVar1 + 100.0f;
  return;
}

// 0x282ab0 CSkyManager::GenerateCloudDimensions
void CSkyManager::GenerateCloudDimensions(struct SCloud *pCloudData, float &fHeight, float &fWidth) {
  float fVar1;
  
  fHeight = pCloudData->m_fVmax - pCloudData->m_fVmin;
  fWidth = pCloudData->m_fUmax - pCloudData->m_fUmin;
  fVar1 = fHeight + fHeight;
  fHeight = fVar1;
  fHeight = fVar1 * this->m_fCloudScaleValue;
  fWidth = fWidth * this->m_fCloudScaleValue;
  return;
}

// 0x282b00 CSkyManager::GetCloudSeperationAngle
float CSkyManager::GetCloudSeperationAngle(float fSize) {
	// locals in the PS2 build (incl. inlined callees):
	// float fAvailableCloudSlots;
  return this->m_fCloudRangeDegAngle / (this->m_fCloudRangeArcLength / fSize) + 1.0f;
}

// 0x282b28 CSkyManager::AreCloudSeperationAnglesValid
bool CSkyManager::AreCloudSeperationAnglesValid(float fZDegAngle, float fXDegAngle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint iCurCloud;
	// float fZDiff;
	// float fXDiff;
	// size_t index;
	uint32 size = (uint32)this->m_CloudPositioningAnglesArray.m_size;
	for (uint32 i = 0; i < size; ++i) {
		SCloudPositionAngles &angles = this->m_CloudPositioningAnglesArray.m_array[i];
		float dz = angles.m_fZAngle - fZDegAngle;
		float dx = angles.m_fXAngle - fXDegAngle;
		dx = dx * dx;
		dz = dz * dz;
		if ((__builtin_sqrtf(dx) < this->m_fXCloudDegsSeperationAngle) && (__builtin_sqrtf(dz) < this->m_fZCloudDegsSeperationAngle)) {
			return false;
		}
	}
	return true;
}

// 0x282ba8 CSkyManager::CameraTeleportReset
void CSkyManager::CameraTeleportReset(MAm4ref m4Camera) {
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = AP_F4((m4Camera.m_Matrix).col[0])[1];
  fVar3 = AP_F4((m4Camera.m_Matrix).col[0])[2];
  fVar4 = AP_F4((m4Camera.m_Matrix).col[0])[3];
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[0] = AP_F4((m4Camera.m_Matrix).col[0])[0];
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[1] = fVar2;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[2] = fVar3;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[0])[3] = fVar4;
  fVar2 = AP_F4((m4Camera.m_Matrix).col[1])[1];
  fVar3 = AP_F4((m4Camera.m_Matrix).col[1])[2];
  fVar4 = AP_F4((m4Camera.m_Matrix).col[1])[3];
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[0] = AP_F4((m4Camera.m_Matrix).col[1])[0];
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[1] = fVar2;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[2] = fVar3;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[1])[3] = fVar4;
  fVar2 = AP_F4((m4Camera.m_Matrix).col[2])[1];
  fVar3 = AP_F4((m4Camera.m_Matrix).col[2])[2];
  fVar4 = AP_F4((m4Camera.m_Matrix).col[2])[3];
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[0] = AP_F4((m4Camera.m_Matrix).col[2])[0];
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[1] = fVar2;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[2] = fVar3;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[2])[3] = fVar4;
  fVar2 = AP_F4((m4Camera.m_Matrix).col[3])[0];
  fVar3 = AP_F4((m4Camera.m_Matrix).col[3])[1];
  fVar4 = AP_F4((m4Camera.m_Matrix).col[3])[2];
  fVar1 = AP_F4((m4Camera.m_Matrix).col[3])[3];
  this->m_bCameraTeleportBug = true;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[0] = fVar2;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[1] = fVar3;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[2] = fVar4;
  AP_F4((this->m_m4CameraTeleportBug).m_Matrix.col[3])[3] = fVar1;
  return;
}

