// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxHelicopterSmoke.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxHelicopterSmoke.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x20dd18 CSfxHelicopterSmoke::CSfxHelicopterSmoke
CSfxHelicopterSmoke::CSfxHelicopterSmoke(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vColor;
	// struct CParticlesEmitter *pSmoke;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
  MAv4 *pMVar1;
  CParticlesEmitter *pSmoke;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  this->m_fAlphaRatio = 60.0f;
  MAv4 &__rv3fe77b = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetParticleColour());
  pMVar1 = &__rv3fe77b;
  fVar3 = AP_F4(pMVar1->m_Vector)[0];
  fVar4 = AP_F4(pMVar1->m_Vector)[1];
  fVar5 = AP_F4(pMVar1->m_Vector)[2];
  fVar6 = AP_F4(pMVar1->m_Vector)[3];
  pSmoke = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxHelicopterSmoke.cpp",0x2c));
  pSmoke = new ((void *)(pSmoke)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0x32);
  (pSmoke->m_vEmitterPositionVariation).fZ = 0.4f;
  (pSmoke->m_vEmitterPositionVariation).fX = 0.4f;
  pSmoke->m_fParticlesStartSpeed = 0.5f;
  (pSmoke->m_vParticlesAcceleration).fY = 0.00275f;
  pSmoke->m_fParticlesPitch = 1.5707964f;
  pSmoke->m_fParticlesStartSizeVariationXY = 0.1f;
  pSmoke->m_fParticlesEndSizeVariationXY = 2.0f;
  pSmoke->m_fParticlesStartSpeedVariation = 0.1f;
  pSmoke->m_fParticlesStartSizeX = 0.1f;
  pSmoke->m_fParticlesStartSizeY = 0.1f;
  pSmoke->m_fParticlesEndSizeVariationX = 2.0f;
  pSmoke->m_fParticlesEndSizeVariationY = 2.0f;
  pSmoke->m_fParticlesStartColorR = '\t';
  pSmoke->m_fParticlesStartColorG = '\t';
  pSmoke->m_fParticlesStartColorB = '\t';
  (pSmoke->m_vEmitterPositionVariation).fY = 0.2f;
  pSmoke->m_fParticlesPitchVariation = 0.04363323f;
  pSmoke->m_fParticlesStartSizeVariationY = 0.05f;
  pSmoke->m_fParticlesEndSizeY = 8.0f;
  (pSmoke->m_vParticlesAcceleration).fX = 0.0f;
  (pSmoke->m_vParticlesAcceleration).fZ = 0.0f;
  pSmoke->m_fParticlesYaw = 0.0f;
  pSmoke->m_fParticlesYawVariation = 0.04363323f;
  pSmoke->m_fParticlesStartSizeVariationX = 0.05f;
  pSmoke->m_fParticlesEndSizeX = 8.0f;
  fVar7 = this->m_fAlphaRatio;
  pSmoke->m_fParticlesEndColorB = '\x1d';
  pSmoke->m_fParticlesEndColorR = '\x1d';
  pSmoke->m_fParticlesEndColorG = '\x1d';
  pSmoke->m_fParticlesStartColorVariationRGB = '\t';
  pSmoke->m_fParticlesEndColorVariationRGB = '\x13';
  pSmoke->m_fParticlesStartColorA = (tParticlesColourType)(int)(fVar7 * 0.00390625f * 255.0f);
  pSmoke->m_fParticlesBrightnessR = (tParticlesColourType)(int)(fVar3 * 255.0f);
  pSmoke->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar4 * 255.0f);
  pSmoke->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar5 * 255.0f);
  pSmoke->m_fParticlesEmittingRate = 1.0f;
  pSmoke->m_fParticlesEmittingRateVariation = 0.25f;
  pSmoke->m_fParticlesLife = 40.0f;
  pSmoke->m_fParticlesLifeVariation = 10.0f;
  pSmoke->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar6 * 255.0f);
  this->m_Smoke = pSmoke;
  this->m_bRunning = false;
}

// 0x20df40 CSfxHelicopterSmoke::~CSfxHelicopterSmoke
CSfxHelicopterSmoke::~CSfxHelicopterSmoke() {
  if (this->m_Smoke != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Smoke));
    this->m_Smoke = nullptr;
  }
  return;
}

// 0x20dfb0 CSfxHelicopterSmoke::Step
void CSfxHelicopterSmoke::Step() {
  if (this->m_bRunning == true) {
    this->m_Smoke->m_fEmitterGameTime = this->m_Smoke->m_fEmitterGameTime + 0.5f;
  }
  return;
}

