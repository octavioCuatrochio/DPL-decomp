// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Environment/LifeMood.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Environment/LifeMood.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>
#include <string.h>
#include <strings.h>

// 0x1d1950 CLifeMood::CLifeMood
CLifeMood::CLifeMood() {
	// locals in the PS2 build (incl. inlined callees):
	// float a;
	// float s;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;

  (this->m_Fog).fFarDistance = 36.78f;
  (this->m_Fog).fNearDistance = 4.63f;
  (this->m_Fog).fFarValue = 80.0f;
  AP_SET4((this->ambientLight).m_Vector, 0.3984375f, 0.3984375f, 0.3984375f, 1.0f);
  AP_SET4((this->dirLight).vColour.m_Vector, 1.1015625f, 1.1015625f, 1.1015625f, 1.0f);
  AP_SET4((this->dirLight).vDir.m_Vector, 0.579f, -0.573f, -0.579f, 0.0f);
  AP_SET4((this->shadow).vDir.m_Vector, 0.455f, -0.766f, -0.455f, 0.0f);
  AP_SET4((this->m_Fog).colour.m_Vector, 0.5f, 0.5f, 0.6f, 1.0f);
  AP_SET4((this->m_fogColour2).m_Vector, -1.0f, -1.0f, -1.0f, -1.0f);
  AP_SET4((this->m_v4DynamicSunMoonGlowColour).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->shinyRoadColour).m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  AP_SET4((this->shinyWaterColour).m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  AP_SET4((this->shoreWaveColour).m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  AP_SET4((this->carSpecColour).m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  AP_SET4((this->particleColour).m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  AP_SET4((this->m_v4NearWaterColour).m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  (this->m_Fog).fNearValue = 0.0f;
  AP_SET4((this->m_v4DynamicSkyEastCloudColour).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_v4DynamicSkyWestCloudColour).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_v4DynamicSunMoonColour).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_fDynamicSunMoonSizeModifier = 0.0f;
  this->m_fDynamicSunMoonGlowSizeModifier = 0.0f;
  this->m_fTreeShadowOpacity = 1.0f;
  this->m_fStreetLampOpacity = 1.0f;
  this->m_fStreetLampSizeXModifier = 1.0f;
  this->m_fStreetLampSizeYModifier = 1.0f;
  this->m_fNightTimeLighting = 0.0f;
  this->m_bExtraFogBlend = false;
  this->m_uiDynamicSkyDomeIndex = 0;
  this->m_uiSunOn = 0;
  this->m_uiMoonOn = 0;
  this->m_uiStaticWindowSphereSubstance = 0;
  this->m_uiStreetLampSubstance = 0;
  this->m_nightTime = false;
  this->m_lightGlow = true;
  AP_SET4((this->m_v4DirectionalFadeColour).m_Vector, 1.0f, 0.0f, 1.0f, 1.0f);
  this->m_vehicleShadowRequired = true;
  this->m_vehicleBlobShadowRequired = true;
  this->m_headlightIntensity = 0.6f;
  this->m_carSpecIntensityAwaySun = 0.78f;
  this->m_lightGlowIntensity = 0.2f;
  this->m_treeOffset = 0.25f;
  this->m_treeColourVariation = 0.32f;
  this->m_treeBrightnessVariation = 0.3f;
  AP_SET4((this->m_treeWallColour).m_Vector, 1.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_v4ProjectedHeadlightColour).m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
  this->m_fCarEnvironmentLerpFactor = 0.35f;
  this->m_vehicleHeadlightBeams = false;
  this->m_vehicleHeadlightFlares = false;
  this->m_vehicleLampBlurs = false;
  this->m_vehicleLitInstance = false;
  this->m_treeRange = 0.35f;
}

// 0x1d1be8 CLifeMood::BlendMoods
void CLifeMood::BlendMoods(struct CLifeMood &mood1, struct CLifeMood &mood2, float blendFactor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 thisFogColour;
	// struct MAv4 nextFogColour;
	// MAreal t;
	// MAint dummy;
	// struct MAv4 sunDir;
	// struct MAm4 camMat;
	// struct MAv4 dir;
	// MAreal dot;
	auto *mood1__p = &mood1;
	auto *mood2__p = &mood2;
  float fVar1;
  GameCamera *this_00;
  float fVar2;
  float fVar3;
  MAreal MVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  MAm4 camMat;
  MAv4 thisFogColour;
  MAv4 nextFogColour;
  
  fVar9 = 1.0f;
  fVar1 = AP_F4((mood2__p->ambientLight).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->ambientLight).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->ambientLight).m_Vector)[3];
  fVar7 = AP_F4((mood1__p->ambientLight).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->ambientLight).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->ambientLight).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->ambientLight).m_Vector)[3];
  AP_F4((this->ambientLight).m_Vector)[0] =
       (fVar7 * 1.0f - fVar7 * blendFactor) + AP_F4((mood2__p->ambientLight).m_Vector)[0] * blendFactor;
  AP_F4((this->ambientLight).m_Vector)[1] = (fVar8 * 1.0f - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->ambientLight).m_Vector)[2] = (fVar5 * 1.0f - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->ambientLight).m_Vector)[3] = (fVar6 * 1.0f - fVar6 * blendFactor) + fVar3 * blendFactor;
  fVar8 = AP_F4((mood2__p->dirLight).vDir.m_Vector)[1];
  fVar5 = AP_F4((mood2__p->dirLight).vDir.m_Vector)[2];
  fVar6 = AP_F4((mood2__p->dirLight).vDir.m_Vector)[3];
  fVar1 = AP_F4((mood1__p->dirLight).vDir.m_Vector)[0];
  fVar2 = AP_F4((mood1__p->dirLight).vDir.m_Vector)[1];
  fVar3 = AP_F4((mood1__p->dirLight).vDir.m_Vector)[2];
  fVar7 = AP_F4((mood1__p->dirLight).vDir.m_Vector)[3];
  AP_F4((this->dirLight).vDir.m_Vector)[0] =
       (fVar1 * 1.0f - fVar1 * blendFactor) + AP_F4((mood2__p->dirLight).vDir.m_Vector)[0] * blendFactor;
  AP_F4((this->dirLight).vDir.m_Vector)[1] = (fVar2 * 1.0f - fVar2 * blendFactor) + fVar8 * blendFactor;
  AP_F4((this->dirLight).vDir.m_Vector)[2] = (fVar3 * 1.0f - fVar3 * blendFactor) + fVar5 * blendFactor;
  AP_F4((this->dirLight).vDir.m_Vector)[3] = (fVar7 * 1.0f - fVar7 * blendFactor) + fVar6 * blendFactor;
  fVar1 = AP_F4((mood2__p->dirLight).vColour.m_Vector)[1];
  fVar2 = AP_F4((mood2__p->dirLight).vColour.m_Vector)[2];
  fVar3 = AP_F4((mood2__p->dirLight).vColour.m_Vector)[3];
  fVar7 = AP_F4((mood1__p->dirLight).vColour.m_Vector)[0];
  fVar8 = AP_F4((mood1__p->dirLight).vColour.m_Vector)[1];
  fVar5 = AP_F4((mood1__p->dirLight).vColour.m_Vector)[2];
  fVar6 = AP_F4((mood1__p->dirLight).vColour.m_Vector)[3];
  AP_F4((this->dirLight).vColour.m_Vector)[0] =
       (fVar7 * 1.0f - fVar7 * blendFactor) + AP_F4((mood2__p->dirLight).vColour.m_Vector)[0] * blendFactor;
  AP_F4((this->dirLight).vColour.m_Vector)[1] = (fVar8 * 1.0f - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->dirLight).vColour.m_Vector)[2] = (fVar5 * 1.0f - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->dirLight).vColour.m_Vector)[3] = (fVar6 * 1.0f - fVar6 * blendFactor) + fVar3 * blendFactor;
  fVar8 = AP_F4((mood2__p->shadow).vDir.m_Vector)[1];
  fVar5 = AP_F4((mood2__p->shadow).vDir.m_Vector)[2];
  fVar6 = AP_F4((mood2__p->shadow).vDir.m_Vector)[3];
  fVar1 = AP_F4((mood1__p->shadow).vDir.m_Vector)[0];
  fVar2 = AP_F4((mood1__p->shadow).vDir.m_Vector)[1];
  fVar3 = AP_F4((mood1__p->shadow).vDir.m_Vector)[2];
  fVar7 = AP_F4((mood1__p->shadow).vDir.m_Vector)[3];
  AP_F4((this->shadow).vDir.m_Vector)[0] =
       (fVar1 * 1.0f - fVar1 * blendFactor) + AP_F4((mood2__p->shadow).vDir.m_Vector)[0] * blendFactor;
  AP_F4((this->shadow).vDir.m_Vector)[1] = (fVar2 * 1.0f - fVar2 * blendFactor) + fVar8 * blendFactor;
  AP_F4((this->shadow).vDir.m_Vector)[2] = (fVar3 * 1.0f - fVar3 * blendFactor) + fVar5 * blendFactor;
  AP_F4((this->shadow).vDir.m_Vector)[3] = (fVar7 * 1.0f - fVar7 * blendFactor) + fVar6 * blendFactor;
  fVar1 = AP_F4((mood2__p->shadow).vColour.m_Vector)[1];
  fVar2 = AP_F4((mood2__p->shadow).vColour.m_Vector)[2];
  fVar3 = AP_F4((mood2__p->shadow).vColour.m_Vector)[3];
  fVar7 = AP_F4((mood1__p->shadow).vColour.m_Vector)[0];
  fVar8 = AP_F4((mood1__p->shadow).vColour.m_Vector)[1];
  fVar5 = AP_F4((mood1__p->shadow).vColour.m_Vector)[2];
  fVar6 = AP_F4((mood1__p->shadow).vColour.m_Vector)[3];
  AP_F4((this->shadow).vColour.m_Vector)[0] =
       (fVar7 * 1.0f - fVar7 * blendFactor) + AP_F4((mood2__p->shadow).vColour.m_Vector)[0] * blendFactor;
  AP_F4((this->shadow).vColour.m_Vector)[1] = (fVar8 * 1.0f - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->shadow).vColour.m_Vector)[2] = (fVar5 * 1.0f - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->shadow).vColour.m_Vector)[3] = (fVar6 * 1.0f - fVar6 * blendFactor) + fVar3 * blendFactor;
  MVar4 = LinearInterpolate((mood1__p->m_Fog).fNearDistance,(mood2__p->m_Fog).fNearDistance,blendFactor);
  (this->m_Fog).fNearDistance = MVar4;
  MVar4 = LinearInterpolate((mood1__p->m_Fog).fNearValue,(mood2__p->m_Fog).fNearValue,blendFactor);
  (this->m_Fog).fNearValue = MVar4;
  MVar4 = LinearInterpolate((mood1__p->m_Fog).fFarDistance,(mood2__p->m_Fog).fFarDistance,blendFactor);
  (this->m_Fog).fFarDistance = MVar4;
  MVar4 = LinearInterpolate((mood1__p->m_Fog).fFarValue,(mood2__p->m_Fog).fFarValue,blendFactor);
  (this->m_Fog).fFarValue = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_fNightTimeLighting,mood2__p->m_fNightTimeLighting,blendFactor);
  this->m_fNightTimeLighting = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_headlightIntensity,mood2__p->m_headlightIntensity,blendFactor);
  this->m_headlightIntensity = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_carSpecIntensityAwaySun,mood2__p->m_carSpecIntensityAwaySun, blendFactor);
  this->m_carSpecIntensityAwaySun = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_lightGlowIntensity,mood2__p->m_lightGlowIntensity,blendFactor);
  this->m_lightGlowIntensity = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_treeRange,mood2__p->m_treeRange,blendFactor);
  this->m_treeRange = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_treeOffset,mood2__p->m_treeOffset,blendFactor);
  this->m_treeOffset = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_treeColourVariation,mood2__p->m_treeColourVariation,blendFactor);
  this->m_treeColourVariation = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_treeBrightnessVariation,mood2__p->m_treeBrightnessVariation, blendFactor);
  this->m_treeBrightnessVariation = MVar4;
  fVar8 = AP_F4((mood2__p->m_treeWallColour).m_Vector)[1];
  fVar5 = AP_F4((mood2__p->m_treeWallColour).m_Vector)[2];
  fVar6 = AP_F4((mood2__p->m_treeWallColour).m_Vector)[3];
  fVar1 = AP_F4((mood1__p->m_treeWallColour).m_Vector)[0];
  fVar2 = AP_F4((mood1__p->m_treeWallColour).m_Vector)[1];
  fVar3 = AP_F4((mood1__p->m_treeWallColour).m_Vector)[2];
  fVar7 = AP_F4((mood1__p->m_treeWallColour).m_Vector)[3];
  AP_F4((this->m_treeWallColour).m_Vector)[0] =
       (fVar1 * fVar9 - fVar1 * blendFactor) + AP_F4((mood2__p->m_treeWallColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_treeWallColour).m_Vector)[1] = (fVar2 * fVar9 - fVar2 * blendFactor) + fVar8 * blendFactor
  ;
  AP_F4((this->m_treeWallColour).m_Vector)[2] = (fVar3 * fVar9 - fVar3 * blendFactor) + fVar5 * blendFactor
  ;
  AP_F4((this->m_treeWallColour).m_Vector)[3] = (fVar7 * fVar9 - fVar7 * blendFactor) + fVar6 * blendFactor
  ;
  fVar1 = AP_F4((mood2__p->m_v4ProjectedHeadlightColour).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->m_v4ProjectedHeadlightColour).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->m_v4ProjectedHeadlightColour).m_Vector)[3];
  fVar7 = AP_F4((mood1__p->m_v4ProjectedHeadlightColour).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->m_v4ProjectedHeadlightColour).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->m_v4ProjectedHeadlightColour).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->m_v4ProjectedHeadlightColour).m_Vector)[3];
  AP_F4((this->m_v4ProjectedHeadlightColour).m_Vector)[0] =
       (fVar7 * fVar9 - fVar7 * blendFactor) +
       AP_F4((mood2__p->m_v4ProjectedHeadlightColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_v4ProjectedHeadlightColour).m_Vector)[1] =
       (fVar8 * fVar9 - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->m_v4ProjectedHeadlightColour).m_Vector)[2] =
       (fVar5 * fVar9 - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->m_v4ProjectedHeadlightColour).m_Vector)[3] =
       (fVar6 * fVar9 - fVar6 * blendFactor) + fVar3 * blendFactor;
  MVar4 = LinearInterpolate(mood1__p->m_fCarEnvironmentLerpFactor,mood2__p->m_fCarEnvironmentLerpFactor, blendFactor);
  this->m_fCarEnvironmentLerpFactor = MVar4;
  fVar7 = AP_F4((mood1__p->m_v4DirectionalFadeColour).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->m_v4DirectionalFadeColour).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->m_v4DirectionalFadeColour).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->m_v4DirectionalFadeColour).m_Vector)[3];
  fVar1 = AP_F4((mood2__p->m_v4DirectionalFadeColour).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->m_v4DirectionalFadeColour).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->m_v4DirectionalFadeColour).m_Vector)[3];
  AP_F4((this->m_v4DirectionalFadeColour).m_Vector)[0] =
       (fVar7 * fVar9 - fVar7 * blendFactor) +
       AP_F4((mood2__p->m_v4DirectionalFadeColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_v4DirectionalFadeColour).m_Vector)[1] =
       (fVar8 * fVar9 - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->m_v4DirectionalFadeColour).m_Vector)[2] =
       (fVar5 * fVar9 - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->m_v4DirectionalFadeColour).m_Vector)[3] =
       (fVar6 * fVar9 - fVar6 * blendFactor) + fVar3 * blendFactor;
  AP_F4(thisFogColour.m_Vector)[0] = AP_F4((mood1__p->m_Fog).colour.m_Vector)[0];
  AP_F4(thisFogColour.m_Vector)[1] = AP_F4((mood1__p->m_Fog).colour.m_Vector)[1];
  AP_F4(thisFogColour.m_Vector)[2] = AP_F4((mood1__p->m_Fog).colour.m_Vector)[2];
  AP_F4(thisFogColour.m_Vector)[3] = AP_F4((mood1__p->m_Fog).colour.m_Vector)[3];
  AP_F4(nextFogColour.m_Vector)[0] = AP_F4((mood2__p->m_Fog).colour.m_Vector)[0];
  AP_F4(nextFogColour.m_Vector)[1] = AP_F4((mood2__p->m_Fog).colour.m_Vector)[1];
  AP_F4(nextFogColour.m_Vector)[2] = AP_F4((mood2__p->m_Fog).colour.m_Vector)[2];
  AP_F4(nextFogColour.m_Vector)[3] = AP_F4((mood2__p->m_Fog).colour.m_Vector)[3];
  if ((mood1__p->m_bExtraFogBlend != false) || (mood2__p->m_bExtraFogBlend != false)) {
    fVar1 = AP_F4((this->dirLight).vDir.m_Vector)[0];
    fVar2 = AP_F4((this->dirLight).vDir.m_Vector)[2];
    fVar3 = AP_F4((this->dirLight).vDir.m_Vector)[3];
    // dirLight.vDir with y = 0, normalised (vrsqrt); camera matrix col[2] with y = 0, normalised; dot * 0.5 + 0.5
    {
      float d[4] = {fVar1, 0.0f, fVar2, fVar3};
      float dq = vu0_rsqrt(1.0f, (((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]));
      for (int k = 0; k < 4; k++) d[k] = d[k] * dq;
      this_00 = GameCamera::GetInstance();
      camMat = this_00->GetCameraMatrix();
      float c[4];
      memcpy(c, &camMat.m_Matrix.col[2], 16);
      c[1] = 0.0f;
      float cq = vu0_rsqrt(1.0f, (((c[0] * c[0] + c[1] * c[1]) + c[2] * c[2]) + c[3] * c[3]));
      for (int k = 0; k < 4; k++) c[k] = c[k] * cq;
      float dot = ((c[0] * d[0] + c[1] * d[1]) + c[2] * d[2]) + c[3] * d[3];
      fVar1 = dot * 0.5f + 0.5f;
    }
    if (mood1__p->m_bExtraFogBlend != false) {
      fVar3 = AP_F4((mood1__p->m_Fog).colour.m_Vector)[0];
      fVar7 = AP_F4((mood1__p->m_Fog).colour.m_Vector)[1];
      fVar8 = AP_F4((mood1__p->m_Fog).colour.m_Vector)[2];
      fVar5 = AP_F4((mood1__p->m_Fog).colour.m_Vector)[3];
      fVar2 = 1.0f - fVar1;
      AP_F4(thisFogColour.m_Vector)[0] =
           (fVar3 * fVar9 - fVar3 * fVar2) + AP_F4((mood1__p->m_fogColour2).m_Vector)[0] * fVar2;
      AP_F4(thisFogColour.m_Vector)[1] =
           (fVar7 * fVar9 - fVar7 * fVar2) + AP_F4((mood1__p->m_fogColour2).m_Vector)[1] * fVar2;
      AP_F4(thisFogColour.m_Vector)[2] =
           (fVar8 * fVar9 - fVar8 * fVar2) + AP_F4((mood1__p->m_fogColour2).m_Vector)[2] * fVar2;
      AP_F4(thisFogColour.m_Vector)[3] =
           (fVar5 * fVar9 - fVar5 * fVar2) + AP_F4((mood1__p->m_fogColour2).m_Vector)[3] * fVar2;
    }
    if (mood2__p->m_bExtraFogBlend != false) {
      fVar2 = AP_F4((mood2__p->m_Fog).colour.m_Vector)[0];
      fVar3 = AP_F4((mood2__p->m_Fog).colour.m_Vector)[1];
      fVar7 = AP_F4((mood2__p->m_Fog).colour.m_Vector)[2];
      fVar8 = AP_F4((mood2__p->m_Fog).colour.m_Vector)[3];
      fVar1 = 1.0f - fVar1;
      AP_F4(nextFogColour.m_Vector)[0] =
           (fVar2 * fVar9 - fVar2 * fVar1) + AP_F4((mood2__p->m_fogColour2).m_Vector)[0] * fVar1;
      AP_F4(nextFogColour.m_Vector)[1] =
           (fVar3 * fVar9 - fVar3 * fVar1) + AP_F4((mood2__p->m_fogColour2).m_Vector)[1] * fVar1;
      AP_F4(nextFogColour.m_Vector)[2] =
           (fVar7 * fVar9 - fVar7 * fVar1) + AP_F4((mood2__p->m_fogColour2).m_Vector)[2] * fVar1;
      AP_F4(nextFogColour.m_Vector)[3] =
           (fVar8 * fVar9 - fVar8 * fVar1) + AP_F4((mood2__p->m_fogColour2).m_Vector)[3] * fVar1;
    }
  }
  AP_F4((this->m_Fog).colour.m_Vector)[0] =
       (AP_F4(thisFogColour.m_Vector)[0] * fVar9 - AP_F4(thisFogColour.m_Vector)[0] * blendFactor) +
       AP_F4(nextFogColour.m_Vector)[0] * blendFactor;
  AP_F4((this->m_Fog).colour.m_Vector)[1] =
       (AP_F4(thisFogColour.m_Vector)[1] * fVar9 - AP_F4(thisFogColour.m_Vector)[1] * blendFactor) +
       AP_F4(nextFogColour.m_Vector)[1] * blendFactor;
  AP_F4((this->m_Fog).colour.m_Vector)[2] =
       (AP_F4(thisFogColour.m_Vector)[2] * fVar9 - AP_F4(thisFogColour.m_Vector)[2] * blendFactor) +
       AP_F4(nextFogColour.m_Vector)[2] * blendFactor;
  AP_F4((this->m_Fog).colour.m_Vector)[3] =
       (AP_F4(thisFogColour.m_Vector)[3] * fVar9 - AP_F4(thisFogColour.m_Vector)[3] * blendFactor) +
       AP_F4(nextFogColour.m_Vector)[3] * blendFactor;
  fVar8 = AP_F4((mood2__p->carSpecColour).m_Vector)[1];
  fVar5 = AP_F4((mood2__p->carSpecColour).m_Vector)[2];
  fVar6 = AP_F4((mood2__p->carSpecColour).m_Vector)[3];
  fVar1 = AP_F4((mood1__p->carSpecColour).m_Vector)[0];
  fVar2 = AP_F4((mood1__p->carSpecColour).m_Vector)[1];
  fVar3 = AP_F4((mood1__p->carSpecColour).m_Vector)[2];
  fVar7 = AP_F4((mood1__p->carSpecColour).m_Vector)[3];
  AP_F4((this->carSpecColour).m_Vector)[0] =
       (fVar1 * fVar9 - fVar1 * blendFactor) + AP_F4((mood2__p->carSpecColour).m_Vector)[0] * blendFactor;
  AP_F4((this->carSpecColour).m_Vector)[1] = (fVar2 * fVar9 - fVar2 * blendFactor) + fVar8 * blendFactor;
  AP_F4((this->carSpecColour).m_Vector)[2] = (fVar3 * fVar9 - fVar3 * blendFactor) + fVar5 * blendFactor;
  AP_F4((this->carSpecColour).m_Vector)[3] = (fVar7 * fVar9 - fVar7 * blendFactor) + fVar6 * blendFactor;
  fVar1 = AP_F4((mood2__p->particleColour).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->particleColour).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->particleColour).m_Vector)[3];
  fVar7 = AP_F4((mood1__p->particleColour).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->particleColour).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->particleColour).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->particleColour).m_Vector)[3];
  AP_F4((this->particleColour).m_Vector)[0] =
       (fVar7 * fVar9 - fVar7 * blendFactor) + AP_F4((mood2__p->particleColour).m_Vector)[0] * blendFactor;
  AP_F4((this->particleColour).m_Vector)[1] = (fVar8 * fVar9 - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->particleColour).m_Vector)[2] = (fVar5 * fVar9 - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->particleColour).m_Vector)[3] = (fVar6 * fVar9 - fVar6 * blendFactor) + fVar3 * blendFactor;
  fVar8 = AP_F4((mood2__p->shoreWaveColour).m_Vector)[1];
  fVar5 = AP_F4((mood2__p->shoreWaveColour).m_Vector)[2];
  fVar6 = AP_F4((mood2__p->shoreWaveColour).m_Vector)[3];
  fVar1 = AP_F4((mood1__p->shoreWaveColour).m_Vector)[0];
  fVar2 = AP_F4((mood1__p->shoreWaveColour).m_Vector)[1];
  fVar3 = AP_F4((mood1__p->shoreWaveColour).m_Vector)[2];
  fVar7 = AP_F4((mood1__p->shoreWaveColour).m_Vector)[3];
  AP_F4((this->shoreWaveColour).m_Vector)[0] =
       (fVar1 * fVar9 - fVar1 * blendFactor) + AP_F4((mood2__p->shoreWaveColour).m_Vector)[0] * blendFactor;
  AP_F4((this->shoreWaveColour).m_Vector)[1] = (fVar2 * fVar9 - fVar2 * blendFactor) + fVar8 * blendFactor;
  AP_F4((this->shoreWaveColour).m_Vector)[2] = (fVar3 * fVar9 - fVar3 * blendFactor) + fVar5 * blendFactor;
  AP_F4((this->shoreWaveColour).m_Vector)[3] = (fVar7 * fVar9 - fVar7 * blendFactor) + fVar6 * blendFactor;
  fVar1 = AP_F4((mood2__p->shinyRoadColour).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->shinyRoadColour).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->shinyRoadColour).m_Vector)[3];
  fVar7 = AP_F4((mood1__p->shinyRoadColour).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->shinyRoadColour).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->shinyRoadColour).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->shinyRoadColour).m_Vector)[3];
  AP_F4((this->shinyRoadColour).m_Vector)[0] =
       (fVar7 * fVar9 - fVar7 * blendFactor) + AP_F4((mood2__p->shinyRoadColour).m_Vector)[0] * blendFactor;
  AP_F4((this->shinyRoadColour).m_Vector)[1] = (fVar8 * fVar9 - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->shinyRoadColour).m_Vector)[2] = (fVar5 * fVar9 - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->shinyRoadColour).m_Vector)[3] = (fVar6 * fVar9 - fVar6 * blendFactor) + fVar3 * blendFactor;
  this->m_nightTime = mood1__p->m_nightTime;
  this->m_vehicleHeadlightBeams = mood1__p->m_vehicleHeadlightBeams;
  this->m_vehicleHeadlightFlares = mood1__p->m_vehicleHeadlightFlares;
  this->m_vehicleLampBlurs = mood1__p->m_vehicleLampBlurs;
  this->m_vehicleLitInstance = mood1__p->m_vehicleLitInstance;
  this->m_vehicleShadowRequired = mood1__p->m_vehicleShadowRequired;
  this->m_vehicleBlobShadowRequired = mood1__p->m_vehicleBlobShadowRequired;
  fVar8 = AP_F4((mood2__p->m_v4DynamicSkyEastCloudColour).m_Vector)[1];
  fVar5 = AP_F4((mood2__p->m_v4DynamicSkyEastCloudColour).m_Vector)[2];
  fVar6 = AP_F4((mood2__p->m_v4DynamicSkyEastCloudColour).m_Vector)[3];
  fVar1 = AP_F4((mood1__p->m_v4DynamicSkyEastCloudColour).m_Vector)[0];
  fVar2 = AP_F4((mood1__p->m_v4DynamicSkyEastCloudColour).m_Vector)[1];
  fVar3 = AP_F4((mood1__p->m_v4DynamicSkyEastCloudColour).m_Vector)[2];
  fVar7 = AP_F4((mood1__p->m_v4DynamicSkyEastCloudColour).m_Vector)[3];
  AP_F4((this->m_v4DynamicSkyEastCloudColour).m_Vector)[0] =
       (fVar1 * fVar9 - fVar1 * blendFactor) +
       AP_F4((mood2__p->m_v4DynamicSkyEastCloudColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_v4DynamicSkyEastCloudColour).m_Vector)[1] =
       (fVar2 * fVar9 - fVar2 * blendFactor) + fVar8 * blendFactor;
  AP_F4((this->m_v4DynamicSkyEastCloudColour).m_Vector)[2] =
       (fVar3 * fVar9 - fVar3 * blendFactor) + fVar5 * blendFactor;
  AP_F4((this->m_v4DynamicSkyEastCloudColour).m_Vector)[3] =
       (fVar7 * fVar9 - fVar7 * blendFactor) + fVar6 * blendFactor;
  fVar1 = AP_F4((mood2__p->m_v4DynamicSkyWestCloudColour).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->m_v4DynamicSkyWestCloudColour).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->m_v4DynamicSkyWestCloudColour).m_Vector)[3];
  fVar7 = AP_F4((mood1__p->m_v4DynamicSkyWestCloudColour).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->m_v4DynamicSkyWestCloudColour).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->m_v4DynamicSkyWestCloudColour).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->m_v4DynamicSkyWestCloudColour).m_Vector)[3];
  AP_F4((this->m_v4DynamicSkyWestCloudColour).m_Vector)[0] =
       (fVar7 * fVar9 - fVar7 * blendFactor) +
       AP_F4((mood2__p->m_v4DynamicSkyWestCloudColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_v4DynamicSkyWestCloudColour).m_Vector)[1] =
       (fVar8 * fVar9 - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->m_v4DynamicSkyWestCloudColour).m_Vector)[2] =
       (fVar5 * fVar9 - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->m_v4DynamicSkyWestCloudColour).m_Vector)[3] =
       (fVar6 * fVar9 - fVar6 * blendFactor) + fVar3 * blendFactor;
  fVar8 = AP_F4((mood2__p->m_v4DynamicSunMoonColour).m_Vector)[1];
  fVar5 = AP_F4((mood2__p->m_v4DynamicSunMoonColour).m_Vector)[2];
  fVar6 = AP_F4((mood2__p->m_v4DynamicSunMoonColour).m_Vector)[3];
  fVar1 = AP_F4((mood1__p->m_v4DynamicSunMoonColour).m_Vector)[0];
  fVar2 = AP_F4((mood1__p->m_v4DynamicSunMoonColour).m_Vector)[1];
  fVar3 = AP_F4((mood1__p->m_v4DynamicSunMoonColour).m_Vector)[2];
  fVar7 = AP_F4((mood1__p->m_v4DynamicSunMoonColour).m_Vector)[3];
  AP_F4((this->m_v4DynamicSunMoonColour).m_Vector)[0] =
       (fVar1 * fVar9 - fVar1 * blendFactor) +
       AP_F4((mood2__p->m_v4DynamicSunMoonColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_v4DynamicSunMoonColour).m_Vector)[1] =
       (fVar2 * fVar9 - fVar2 * blendFactor) + fVar8 * blendFactor;
  AP_F4((this->m_v4DynamicSunMoonColour).m_Vector)[2] =
       (fVar3 * fVar9 - fVar3 * blendFactor) + fVar5 * blendFactor;
  AP_F4((this->m_v4DynamicSunMoonColour).m_Vector)[3] =
       (fVar7 * fVar9 - fVar7 * blendFactor) + fVar6 * blendFactor;
  fVar1 = AP_F4((mood2__p->m_v4DynamicSunMoonGlowColour).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->m_v4DynamicSunMoonGlowColour).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->m_v4DynamicSunMoonGlowColour).m_Vector)[3];
  fVar7 = AP_F4((mood1__p->m_v4DynamicSunMoonGlowColour).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->m_v4DynamicSunMoonGlowColour).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->m_v4DynamicSunMoonGlowColour).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->m_v4DynamicSunMoonGlowColour).m_Vector)[3];
  AP_F4((this->m_v4DynamicSunMoonGlowColour).m_Vector)[0] =
       (fVar7 * fVar9 - fVar7 * blendFactor) +
       AP_F4((mood2__p->m_v4DynamicSunMoonGlowColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_v4DynamicSunMoonGlowColour).m_Vector)[1] =
       (fVar8 * fVar9 - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->m_v4DynamicSunMoonGlowColour).m_Vector)[2] =
       (fVar5 * fVar9 - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->m_v4DynamicSunMoonGlowColour).m_Vector)[3] =
       (fVar6 * fVar9 - fVar6 * blendFactor) + fVar3 * blendFactor;
  MVar4 = LinearInterpolate(mood1__p->m_fDynamicSunMoonSizeModifier, mood2__p->m_fDynamicSunMoonSizeModifier,blendFactor);
  this->m_fDynamicSunMoonSizeModifier = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_fDynamicSunMoonGlowSizeModifier, mood2__p->m_fDynamicSunMoonGlowSizeModifier,blendFactor);
  this->m_fDynamicSunMoonGlowSizeModifier = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_fStreetLampOpacity,mood2__p->m_fStreetLampOpacity,blendFactor);
  this->m_fStreetLampOpacity = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_fTreeShadowOpacity,mood2__p->m_fTreeShadowOpacity,blendFactor);
  this->m_fTreeShadowOpacity = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_fStreetLampSizeXModifier,mood2__p->m_fStreetLampSizeXModifier, blendFactor);
  this->m_fStreetLampSizeXModifier = MVar4;
  MVar4 = LinearInterpolate(mood1__p->m_fStreetLampSizeYModifier,mood2__p->m_fStreetLampSizeYModifier, blendFactor);
  this->m_fStreetLampSizeYModifier = MVar4;
  this->m_uiStreetLampSubstance = mood1__p->m_uiStreetLampSubstance;
  this->m_uiStaticWindowSphereSubstance = mood1__p->m_uiStaticWindowSphereSubstance;
  this->m_uiSunOn = mood1__p->m_uiSunOn;
  this->m_uiMoonOn = mood1__p->m_uiMoonOn;
  this->m_lightGlow = mood1__p->m_lightGlow;
  fVar7 = AP_F4((mood1__p->m_v4NearWaterColour).m_Vector)[0];
  fVar8 = AP_F4((mood1__p->m_v4NearWaterColour).m_Vector)[1];
  fVar5 = AP_F4((mood1__p->m_v4NearWaterColour).m_Vector)[2];
  fVar6 = AP_F4((mood1__p->m_v4NearWaterColour).m_Vector)[3];
  fVar1 = AP_F4((mood2__p->m_v4NearWaterColour).m_Vector)[1];
  fVar2 = AP_F4((mood2__p->m_v4NearWaterColour).m_Vector)[2];
  fVar3 = AP_F4((mood2__p->m_v4NearWaterColour).m_Vector)[3];
  AP_F4((this->m_v4NearWaterColour).m_Vector)[0] =
       (fVar7 * fVar9 - fVar7 * blendFactor) +
       AP_F4((mood2__p->m_v4NearWaterColour).m_Vector)[0] * blendFactor;
  AP_F4((this->m_v4NearWaterColour).m_Vector)[1] =
       (fVar8 * fVar9 - fVar8 * blendFactor) + fVar1 * blendFactor;
  AP_F4((this->m_v4NearWaterColour).m_Vector)[2] =
       (fVar5 * fVar9 - fVar5 * blendFactor) + fVar2 * blendFactor;
  AP_F4((this->m_v4NearWaterColour).m_Vector)[3] =
       (fVar6 * fVar9 - fVar6 * blendFactor) + fVar3 * blendFactor;
  return;
}

// 0x1d2128 CLifeMood::AreYouDoneYet
bool CLifeMood::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDataRequest dataRequests[55];
	// char Token[32];
	// bool found;
	// uint i;
	// uint value;
	// uint128_t t1;
	// uint128_t t2;
	// uint64_t result64;
	// uint128_t resultI;
	// Hand-written from the asm (0x1d2128).
	CTextFileParser *parser = &this->m_fileParser;
	if (!parser->AreYouDoneYet()) return false;
	float *const carSpecIntensity = &((float *)&this->carSpecColour)[3];
	float *const shinyRoadIntensity = &((float *)&this->shinyRoadColour)[3];
	float *const shoreWaveIntensity = &((float *)&this->shoreWaveColour)[3];
	float *const particleIntensity = &((float *)&this->particleColour)[3];
	SDataRequest dataRequests[55] = {
		{(char *)"LIGHT_AMBIENT_COLOUR", EDT_MAV4, &this->ambientLight},
		{(char *)"LIGHT_DIRECTIONAL_COLOUR", EDT_MAV4, &this->dirLight.vColour},
		{(char *)"LIGHT_DIRECTIONAL_VECTOR", EDT_MAV4, &this->dirLight},
		{(char *)"SHADOW_VECTOR", EDT_MAV4, &this->shadow},
		{(char *)"FOG_NEARDISTANCE", EDT_FLOAT, &this->m_Fog.fNearDistance},
		{(char *)"FOG_NEARVALUE", EDT_FLOAT, &this->m_Fog.fNearValue},
		{(char *)"FOG_FARDISTANCE", EDT_FLOAT, &this->m_Fog.fFarDistance},
		{(char *)"FOG_FARVALUE", EDT_FLOAT, &this->m_Fog.fFarValue},
		{(char *)"FOG_COLOUR", EDT_MAV4, &this->m_Fog.colour},
		{(char *)"CAR_SPECULAR_COLOUR", EDT_MAV4, &this->carSpecColour},
		{(char *)"CAR_SPECULAR_INTENSITY", EDT_FLOAT, carSpecIntensity},
		{(char *)"CAR_SPECULAR_INTENSITY_AWAY_SUN", EDT_FLOAT, &this->m_carSpecIntensityAwaySun},
		{(char *)"NEAR_WATER_COLOUR", EDT_MAV4, &this->m_v4NearWaterColour},
		{(char *)"SHINY_ROAD_TINT", EDT_MAV4, &this->shinyRoadColour},
		{(char *)"SHINY_ROAD_INTENSITY", EDT_FLOAT, shinyRoadIntensity},
		{(char *)"SHINY_WATER_TINT", EDT_MAV4, &this->shinyWaterColour},
		{(char *)"SHORE_WAVE_COLOUR", EDT_MAV4, &this->shoreWaveColour},
		{(char *)"SHORE_WAVE_INTENSITY", EDT_FLOAT, shoreWaveIntensity},
		{(char *)"PARTICLE_COLOUR", EDT_MAV4, &this->particleColour},
		{(char *)"PARTICLE_INTENSITY", EDT_MAV4, particleIntensity},   // EDT_MAV4 in the original (sic)
		{(char *)"DYNAMIC_SKYDOME_INDEX", EDT_UINT, &this->m_uiDynamicSkyDomeIndex},
		{(char *)"FOG_COLOUR_2", EDT_MAV4, &this->m_fogColour2},
		{(char *)"DYNAMIC_SKYDOME_EAST_CLOUDS", EDT_MAV4, &this->m_v4DynamicSkyEastCloudColour},
		{(char *)"DYNAMIC_SKYDOME_WEST_CLOUDS", EDT_MAV4, &this->m_v4DynamicSkyWestCloudColour},
		{(char *)"DYNAMIC_SUN_ON", EDT_UINT, &this->m_uiSunOn},
		{(char *)"DYNAMIC_MOON_ON", EDT_UINT, &this->m_uiMoonOn},
		{(char *)"SUN_MOON_COLOUR", EDT_MAV4, &this->m_v4DynamicSunMoonColour},
		{(char *)"SUN_MOON_GLOW_COLOUR", EDT_MAV4, &this->m_v4DynamicSunMoonGlowColour},
		{(char *)"SUN_MOON_SIZE_MODIFIER", EDT_FLOAT, &this->m_fDynamicSunMoonSizeModifier},
		{(char *)"SUN_MOON_GLOW_SIZE_MODIFIER", EDT_FLOAT, &this->m_fDynamicSunMoonGlowSizeModifier},
		{(char *)"SKY_STATIC_SPHERE_SUBSTANCE", EDT_UINT, &this->m_uiStaticWindowSphereSubstance},
		{(char *)"STREET_LIGHT_OPACITY", EDT_FLOAT, &this->m_fStreetLampOpacity},
		{(char *)"TREE_SHADOW_OPACITY", EDT_FLOAT, &this->m_fTreeShadowOpacity},
		{(char *)"STREET_LAMP_SIZE_X_MODIFIER", EDT_FLOAT, &this->m_fStreetLampSizeXModifier},
		{(char *)"STREET_LAMP_SIZE_Y_MODIFIER", EDT_FLOAT, &this->m_fStreetLampSizeYModifier},
		{(char *)"STREET_LAMP_SUBSTANCE", EDT_UINT, &this->m_uiStreetLampSubstance},
		{(char *)"NIGHT_TIME_LIGHTING", EDT_FLOAT, &this->m_fNightTimeLighting},
		{(char *)"NIGHT_TIME", EDT_BOOL, &this->m_nightTime},
		{(char *)"VEHICLE_HEADLIGHT_BEAMS", EDT_BOOL, &this->m_vehicleHeadlightBeams},
		{(char *)"VEHICLE_HEADLIGHT_FLARES", EDT_BOOL, &this->m_vehicleHeadlightFlares},
		{(char *)"VEHICLE_LAMP_BLURS", EDT_BOOL, &this->m_vehicleLampBlurs},
		{(char *)"VEHICLE_LIT_INSTANCE", EDT_BOOL, &this->m_vehicleLitInstance},
		{(char *)"VEHICLE_SHADOW", EDT_BOOL, &this->m_vehicleShadowRequired},
		{(char *)"VEHICLE_BLOB_SHADOW", EDT_BOOL, &this->m_vehicleBlobShadowRequired},
		{(char *)"HEAD_LIGHT_INTENSITY", EDT_FLOAT, &this->m_headlightIntensity},
		{(char *)"ENABLE_LIGHT_GLOW", EDT_BOOL, &this->m_lightGlow},
		{(char *)"LIGHT_GLOW_INTENSITY", EDT_FLOAT, &this->m_lightGlowIntensity},
		{(char *)"TREE_RANGE", EDT_FLOAT, &this->m_treeRange},
		{(char *)"TREE_OFFSET", EDT_FLOAT, &this->m_treeOffset},
		{(char *)"TREE_COLOUR_VARIATION", EDT_FLOAT, &this->m_treeColourVariation},
		{(char *)"TREE_BRIGHTNESS_VARIATION", EDT_FLOAT, &this->m_treeBrightnessVariation},
		{(char *)"TREE_WALL_COLOUR", EDT_MAV4, &this->m_treeWallColour},
		{(char *)"PROJECTED_HEADLIGHT_COLOUR", EDT_MAV4, &this->m_v4ProjectedHeadlightColour},
		{(char *)"CAR_ENVIRONMENT_LERP_FACTOR", EDT_FLOAT, &this->m_fCarEnvironmentLerpFactor},
		{(char *)"DIRECTIONAL_FADE_COLOUR", EDT_MAV4, &this->m_v4DirectionalFadeColour},
	};
	char Token[32];
	char *&file = this->m_pBuffer;
	parser->SkipWhiteSpace(file);
	while (parser->GetCharCode(file) != CC_EOF) {
		parser->ScanWord(Token, file, 0x20);
		bool found = false;
		uint i = 0;
		do {
			if (strcasecmp(dataRequests[i].nameTag, Token) == 0) {
				switch (dataRequests[i].dataType) {
				case EDT_STRING:
					found = true;
					parser->ScanString((char *)dataRequests[i].dataAddress, file, 0x80);
					break;
				case EDT_UINT:
					found = true;
					parser->ScanUINT((uint *)dataRequests[i].dataAddress, file);
					break;
				case EDT_FLOAT:
					found = true;
					parser->ScanFloat((MAreal *)dataRequests[i].dataAddress, file);
					break;
				case EDT_MAV4:
					found = true;
					parser->ScanMAv4((MAv4 *)dataRequests[i].dataAddress, file);
					break;
				case EDT_BOOL: {
					found = true;
					// ScanUINT leaves value unwritten on non-numeric text: the PS2 then stores != 0 of a stack word
					// nothing wrote (sp + 0x540). 0 here: no read of an unset local; real mood files always have a number.
					uint value = 0;
					parser->ScanUINT(&value, file);
					*(bool *)dataRequests[i].dataAddress = value != 0;
					break;
				}
				default:
					break;
				}
			}
			i++;
		} while (i < 55 && !found);
		if (!found) parser->SkipLine(file);
	}
	parser->Close();
	// Inlined approxEqual of m_fogColour2 against (-1,-1,-1,-1): tolerance max(|c - 1|, 1) * 5e-6 (0x36a7c5ac);
	// "equal" = the sign bit of |(-1) - c| - tolerance is set in all four lanes (ppac5/ppach).
	float c[4];
	memcpy(c, &this->m_fogColour2, 16);
	this->m_bLoaded = true;
	bool allEqual = true;
	for (int k = 0; k < 4; k++) {
		float tolerance = fabsf(-1.0f + c[k]);
		if (!(tolerance > 1.0f)) tolerance = 1.0f;                      // vmaxw with vf0w
		tolerance = tolerance * 5e-06f;
		float diff = fabsf(-1.0f - c[k]) - tolerance;
		if (!signbit(diff)) allEqual = false;
	}
	this->m_bExtraFogBlend = !allEqual;
	return true;
}

// 0x1d2cf8 CLifeMood::LoadMood
void CLifeMood::LoadMood(char *moodFile) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeMood *pToCopy;
	// struct CLifeMood *from;
	// struct CLifeMood *p;
	// struct ITask *from;
  char *pcVar1;
  
                    /* end of inlined section */
  pcVar1 = ((CTextFileParser *)(&this->m_fileParser))->CTextFileParser::OpenFile(moodFile);
  this->m_pBuffer = pcVar1;
  if (pcVar1 != (char *)0x0) {
    ((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{(decltype(CAutoPtr_ITask_int_::m_pPointer))(this)});
  }
  this->m_bLoaded = false;
  return;
}

