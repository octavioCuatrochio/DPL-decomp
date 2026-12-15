// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxDebrisSmoke.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxDebrisSmoke.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x209418 CSfxDebrisSmoke::CSfxDebrisSmoke
CSfxDebrisSmoke::CSfxDebrisSmoke(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pSmoke;
  CParticlesEmitter *pSmoke;
  
  pSmoke = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxDebrisSmoke.cpp",0x27));
  pSmoke = new ((void *)(pSmoke)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 100);
  (pSmoke->m_vEmitterPositionVariation).fX = 0.2f;
  pSmoke->m_fParticlesEndSpeedVariation = 0.0005f;
  pSmoke->m_fParticlesEndSizeVariationY = 0.1f;
  (pSmoke->m_vEmitterPositionVariation).fZ = 0.2f;
  (pSmoke->m_vEmitterPositionVariation).fY = 0.2f;
  pSmoke->m_fParticlesStartSizeX = 0.1f;
  pSmoke->m_fParticlesStartSizeY = 0.1f;
  pSmoke->m_fParticlesEndSizeVariationX = 0.1f;
  (pSmoke->m_vParticlesAcceleration).fY = 0.0002f;
  pSmoke->m_fParticlesPitchVariation = 1.0471976f;
  pSmoke->m_fParticlesStartSpeed = 0.02f;
  pSmoke->m_fParticlesStartSpeedVariation = 0.002f;
  pSmoke->m_fParticlesEndSpeed = 0.005f;
  pSmoke->m_fParticlesStartSizeVariationY = 0.01f;
  pSmoke->m_fParticlesStartSizeVariationXY = 0.05f;
  pSmoke->m_fParticlesEndSizeY = 1.0f;
  pSmoke->m_fParticlesEndSizeVariationXY = 0.5f;
  pSmoke->m_fParticlesStartColorR = '}';
  pSmoke->m_fParticlesStartColorG = 'w';
  pSmoke->m_fParticlesStartColorB = 'm';
  pSmoke->m_fParticlesStartColorA = ';';
  pSmoke->m_fParticlesStartColorVariationA = '\x13';
  pSmoke->m_fParticlesEndColorR = 0xa3;
  pSmoke->m_fParticlesEndColorG = 0x9d;
  pSmoke->m_fParticlesEndColorB = 0x91;
  pSmoke->m_fParticlesEndColorVariationRGB = '\t';
  pSmoke->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pSmoke->m_vParticlesAcceleration).fX = 0.0f;
  (pSmoke->m_vParticlesAcceleration).fZ = 0.0f;
  pSmoke->m_fParticlesYawVariation = 1.0471976f;
  pSmoke->m_fParticlesStartSizeVariationX = 0.01f;
  pSmoke->m_fParticlesEndSizeX = 1.0f;
  pSmoke->m_fParticlesStartColorVariationRGB = '\t';
  pSmoke->m_fParticlesEmittingRate = 20.0f;
  pSmoke->m_fParticlesEmittingRateVariation = 5.0f;
  pSmoke->m_fParticlesLife = 40.0f;
  pSmoke->m_fParticlesLifeVariation = 10.0f;
  this->m_Smoke = pSmoke;
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
}

// 0x2095e8 CSfxDebrisSmoke::Booom
bool CSfxDebrisSmoke::Booom(float fPositionX, float fPositionY, float fPositionZ) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vColor;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
  bool bVar1;
  CParticlesEmitter *pCVar2;
  MAv4 *pMVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  bVar1 = this->m_bRunning == false;
  if (bVar1) {
    MAv4 &__rvcb0031 = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetParticleColour());
    pMVar3 = &__rvcb0031;
    fVar4 = AP_F4(pMVar3->m_Vector)[1];
    fVar5 = AP_F4(pMVar3->m_Vector)[2];
    fVar6 = AP_F4(pMVar3->m_Vector)[3];
    this->m_Smoke->m_fParticlesBrightnessR =
         (tParticlesColourType)(int)(AP_F4(pMVar3->m_Vector)[0] * 255.0f);
    this->m_Smoke->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar4 * 255.0f);
    this->m_Smoke->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar5 * 255.0f);
    this->m_Smoke->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar6 * 255.0f);
    pCVar2 = this->m_Smoke;
    pCVar2->m_vEmitterPosition[0].fZ = fPositionZ;
    pCVar2->m_vEmitterPosition[0].fX = fPositionX;
    pCVar2->m_vEmitterPosition[0].fY = fPositionY;
    this->m_bRunning = true;
  }
  return bVar1;
}

// 0x2096d8 CSfxDebrisSmoke::~CSfxDebrisSmoke
CSfxDebrisSmoke::~CSfxDebrisSmoke() {
  if (this->m_Smoke != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Smoke));
    this->m_Smoke = nullptr;
  }
  return;
}

// 0x209730 CSfxDebrisSmoke::SetVelocity
void CSfxDebrisSmoke::SetVelocity(float fVelocity) {
	// locals in the PS2 build (incl. inlined callees):
	// float fStartSpeedVariation;
	// float fEndSpeed;
	// float fEndSpeedVariation;
	// float fYawPitchVariation;
	// float ParticlesYawVariation;
	// float ParticlesPitchVariation;
	// float ParticlesStartSpeedVariation;
	// float ParticlesEndSpeed;
	// float ParticlesEndSpeedVariation;
  float fVar1;
  float fVar2;
  
  if (0.0f <= fVelocity) {
    if (35.0f < fVelocity) {
      fVelocity = 35.0f;
    }
  }
  else {
    fVelocity = 0.0f;
  }
  fVar2 = fVelocity * 0.016666668f;
  fVar1 = (35.0f - fVar2) * 0.029919932f;
  this->m_Smoke->m_fParticlesYawVariation = fVar1;
  this->m_Smoke->m_fParticlesPitchVariation = fVar1;
  this->m_Smoke->m_fParticlesStartSpeed = fVar2;
  this->m_Smoke->m_fParticlesStartSpeedVariation = fVar2 * 0.01f;
  this->m_Smoke->m_fParticlesEndSpeed = fVar2 * 0.25f;
  this->m_Smoke->m_fParticlesEndSpeedVariation = fVar2 * 0.25f * 0.01f;
  return;
}

// 0x2097e8 CSfxDebrisSmoke::Step
void CSfxDebrisSmoke::Step() {
  int iVar1;
  
  if (this->m_bRunning != true) {
    return;
  }
  iVar1 = this->m_iFrameCounter;
  if (iVar1 == 100) {
    this->m_bRunning = false;
    this->m_iFrameCounter = -1;
  }
  else {
    if (100 < iVar1) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_00209848;
    }
    if (iVar1 == 0) {
      this->m_Smoke->m_bEmitterIsEmitting = true;
    }
    else {
      if (iVar1 != 10) {
        iVar1 = this->m_iFrameCounter;
        goto LAB_00209848;
      }
      this->m_Smoke->m_bEmitterIsEmitting = false;
    }
  }
  iVar1 = this->m_iFrameCounter;
LAB_00209848:
  this->m_iFrameCounter = iVar1 + 1;
  this->m_Smoke->m_fEmitterGameTime = this->m_Smoke->m_fEmitterGameTime + 0.5f;
  return;
}

// 0x209870 CSfxDebrisSmoke::Reset
void CSfxDebrisSmoke::Reset() {
  ((CParticlesEmitter *)(this->m_Smoke))->Reset();
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
  return;
}

