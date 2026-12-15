// STATUS: PORTED untested: 0x20a0b8(ctor: PS2 crashes on random input; reviewed by hand). PS2 FPU: sqrt.s of a negative = sqrt(|x|)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxExhaustSmoke.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxExhaustSmoke.cpp
#include "dpl.h"
#include <cmath>
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x20a0b8 CSfxExhaustSmoke::CSfxExhaustSmoke
CSfxExhaustSmoke::CSfxExhaustSmoke(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pSmoke;
  CParticlesEmitter *pSmoke;
  float fVar2;
  
  this->m_fAlphaRatio = 60.0f;
  pSmoke = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxExhaustSmoke.cpp",0x29));
  pSmoke = new ((void *)(pSmoke)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0x1e);
  pSmoke->m_fParticlesStartSpeed = 0.04f;
  pSmoke->m_fParticlesStartSizeVariationY = 0.01f;
  pSmoke->m_fParticlesStartSizeVariationXY = 0.025f;
  pSmoke->m_fParticlesEndSizeVariationXY = 0.05f;
  pSmoke->m_fParticlesStartColorB = 0xef;
  (pSmoke->m_vEmitterPositionVariation).fZ = 0.01f;
  (pSmoke->m_vEmitterPositionVariation).fY = 0.01f;
  (pSmoke->m_vEmitterPositionVariation).fX = 0.01f;
  pSmoke->m_fParticlesEndSpeed = 0.01f;
  pSmoke->m_fParticlesStartSizeX = 0.05f;
  pSmoke->m_fParticlesStartSizeY = 0.05f;
  pSmoke->m_fParticlesStartSizeVariationX = 0.01f;
  pSmoke->m_fParticlesStartColorR = 0xef;
  pSmoke->m_fParticlesStartColorG = 0xef;
  (pSmoke->m_vParticlesAcceleration).fY = 0.0005f;
  pSmoke->m_fParticlesPitchVariation = 0.17453292f;
  pSmoke->m_fParticlesEndSizeY = 0.3f;
  pSmoke->m_fParticlesEndSizeVariationY = 0.02f;
  pSmoke->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pSmoke->m_vParticlesAcceleration).fX = 0.0f;
  (pSmoke->m_vParticlesAcceleration).fZ = 0.0f;
  pSmoke->m_fParticlesYawVariation = 0.17453292f;
  pSmoke->m_fParticlesEndSizeX = 0.3f;
  pSmoke->m_fParticlesEndSizeVariationX = 0.02f;
  fVar2 = this->m_fAlphaRatio;
  pSmoke->m_fParticlesEndColorB = ';';
  pSmoke->m_fParticlesEndColorVariationRGB = '\t';
  pSmoke->m_fParticlesEmittingRate = 1.5f;
  pSmoke->m_fParticlesEmittingRateVariation = 0.25f;
  pSmoke->m_fParticlesStartColorVariationRGB = '\t';
  pSmoke->m_fParticlesEndColorR = ';';
  pSmoke->m_fParticlesStartColorA = (tParticlesColourType)(int)(fVar2 * 0.00390625f * 255.0f);
  pSmoke->m_fParticlesEndColorG = ';';
  pSmoke->m_fParticlesLife = 20.0f;
  pSmoke->m_fParticlesLifeVariation = 10.0f;
  this->m_Smoke = pSmoke;
  this->uiUnavailable = 0x78;
}

// 0x20a268 CSfxExhaustSmoke::Step
void CSfxExhaustSmoke::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vColor;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
  MAv4 *pMVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  MAv4 &__rv3fe77b = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetParticleColour());
  pMVar1 = &__rv3fe77b;
  fVar2 = AP_F4(pMVar1->m_Vector)[1];
  fVar3 = AP_F4(pMVar1->m_Vector)[2];
  fVar4 = AP_F4(pMVar1->m_Vector)[3];
  this->m_Smoke->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar1->m_Vector)[0] * 255.0f);
  this->m_Smoke->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar2 * 255.0f);
  this->m_Smoke->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar3 * 255.0f);
  this->m_Smoke->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_Smoke->m_fEmitterGameTime = this->m_Smoke->m_fEmitterGameTime + 0.5f;
  if (this->uiUnavailable != 0) {
    this->uiUnavailable = this->uiUnavailable - 1;
  }
  return;
}

// 0x20a330 CSfxExhaustSmoke::~CSfxExhaustSmoke
CSfxExhaustSmoke::~CSfxExhaustSmoke() {
  if (this->m_Smoke != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Smoke));
    this->m_Smoke = nullptr;
  }
  return;
}

// 0x20a388 CSfxExhaustSmoke::SetScale
void CSfxExhaustSmoke::SetScale(float scale) {
  float fVar1;
  
  fVar1 = scale * 0.05f;
  this->m_Smoke->m_fParticlesStartSizeX = fVar1;
  this->m_Smoke->m_fParticlesStartSizeY = fVar1;
  this->m_Smoke->m_fParticlesEndSizeX = scale * 0.3f;
  this->m_Smoke->m_fParticlesEndSizeY = scale * 0.3f;
  this->m_Smoke->m_fParticlesStartSizeVariationX = scale * 0.01f;
  this->m_Smoke->m_fParticlesStartSizeVariationY = scale * 0.01f;
  this->m_Smoke->m_fParticlesStartSizeVariationXY = scale * 0.025f;
  this->m_Smoke->m_fParticlesEndSizeVariationX = scale * 0.02f;
  this->m_Smoke->m_fParticlesEndSizeVariationY = scale * 0.02f;
  this->m_Smoke->m_fParticlesEndSizeVariationXY = fVar1;
  return;
}

// 0x20a430 CSfxExhaustSmoke::SetAlphaRatio
void CSfxExhaustSmoke::SetAlphaRatio(float fRatio) {
  this->m_Smoke->m_fParticlesStartColorA =
       (tParticlesColourType)(int)(this->m_fAlphaRatio * fRatio * 0.00390625f * 255.0f);
  return;
}

// 0x20a468 CSfxExhaustSmoke::SetDirection
void CSfxExhaustSmoke::SetDirection(float fDirectionX, float fDirectionY, float fDirectionZ) {
	// locals in the PS2 build (incl. inlined callees):
	// float fPitch;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// float ParticlesPitch;
  MAreal maATan22;
  float fVar2;
  
  if (fDirectionY < 0.0f) {
    fVar2 = -fDirectionY;
    fVar2 = (((fVar2 * -0.0187293f + 0.074261f) * fVar2 - 0.2121144f) * fVar2 + 1.5707288f) *
            sqrtf(fabsf(1.0f - fVar2)) - 1.5707964f;
  }
  else {
    fVar2 = 1.5707964f -
            (((fDirectionY * -0.0187293f + 0.074261f) * fDirectionY - 0.2121144f) * fDirectionY + 1.5707288f) * sqrtf(fabsf(1.0f - fDirectionY));
  }
  maATan22 = maATan2(-fDirectionX,fDirectionZ);
  this->m_Smoke->m_fParticlesYaw = maATan22;
  this->m_Smoke->m_fParticlesPitch = fVar2;
  return;
}

