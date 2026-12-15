// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxSplash.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxSplash.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x212950 CSfxSplash::CSfxSplash
CSfxSplash::CSfxSplash(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pSmoke;
  CParticlesEmitter *pSmoke;
  
  pSmoke = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxSplash.cpp",0x24));
  pSmoke = new ((void *)(pSmoke)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0003)}, PARTICLES_SPRITE, 0x50);
  (pSmoke->m_vParticlesAcceleration).fY = -0.0045f;
  pSmoke->m_fParticlesPitch = 1.4835298f;
  pSmoke->m_fParticlesPitchVariation = 0.08726646f;
  pSmoke->m_fParticlesYawVariation = 6.2831855f;
  pSmoke->m_fParticlesStartSpeed = 0.2f;
  pSmoke->m_fParticlesStartSpeedVariation = 0.1f;
  pSmoke->m_fParticlesEndSpeed = 0.05f;
  pSmoke->m_fParticlesEndSpeedVariation = 0.01f;
  pSmoke->m_fParticlesStartSizeX = 1.0f;
  pSmoke->m_fParticlesStartSizeVariationXY = 0.5f;
  pSmoke->m_fParticlesEndSizeX = 2.0f;
  pSmoke->m_fParticlesEndSizeY = 4.0f;
  pSmoke->m_fParticlesStartColorG = 0xdb;
  pSmoke->m_fParticlesStartColorB = 0xf9;
  pSmoke->m_fParticlesStartColorA = 199;
  pSmoke->m_fParticlesStartColorVariationA = '1';
  pSmoke->m_fParticlesEndColorG = 0xe5;
  pSmoke->m_fParticlesEndColorB = 0xef;
  pSmoke->m_fParticlesEndColorVariationRGB = '\t';
  pSmoke->m_fParticlesEmittingRate = 40.0f;
  pSmoke->m_fParticlesLife = 125.0f;
  pSmoke->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pSmoke->m_vEmitterPositionVariation).fX = 1.0f;
  (pSmoke->m_vEmitterPositionVariation).fY = 0.2f;
  (pSmoke->m_vEmitterPositionVariation).fZ = 1.0f;
  (pSmoke->m_vParticlesAcceleration).fX = 0.0f;
  (pSmoke->m_vParticlesAcceleration).fZ = 0.0f;
  pSmoke->m_fParticlesYaw = 0.0f;
  pSmoke->m_bParticlesEndSizeEqualStartSize = false;
  pSmoke->m_fParticlesStartSizeY = 2.0f;
  pSmoke->m_fParticlesEndSizeVariationXY = 0.0f;
  pSmoke->m_fParticlesStartColorR = 0xdb;
  pSmoke->m_fParticlesEndColorR = 0xe5;
  pSmoke->m_fParticlesLifeVariation = 10.0f;
  this->m_Smoke = pSmoke;
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
}

// 0x212b00 CSfxSplash::Booom
bool CSfxSplash::Booom(float fPositionX, float fPositionY, float fPositionZ) {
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

// 0x212bf0 CSfxSplash::~CSfxSplash
CSfxSplash::~CSfxSplash() {
  if (this->m_Smoke != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Smoke));
    this->m_Smoke = nullptr;
  }
  return;
}

// 0x212c48 CSfxSplash::Step
void CSfxSplash::Step() {
  int iVar1;
  
  if (this->m_bRunning != true) {
    return;
  }
  iVar1 = this->m_iFrameCounter;
  if (iVar1 == 10) {
    this->m_Smoke->m_bEmitterIsEmitting = false;
  }
  else if (iVar1 < 0xb) {
    if (iVar1 != 0) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_00212cac;
    }
    this->m_Smoke->m_bEmitterIsEmitting = true;
  }
  else {
    if (iVar1 != 200) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_00212cac;
    }
    this->m_bRunning = false;
    this->m_iFrameCounter = -1;
  }
  iVar1 = this->m_iFrameCounter;
LAB_00212cac:
  this->m_iFrameCounter = iVar1 + 1;
  this->m_Smoke->m_fEmitterGameTime = this->m_Smoke->m_fEmitterGameTime + 0.5f;
  return;
}

// 0x212cd8 CSfxSplash::Reset
void CSfxSplash::Reset() {
  ((CParticlesEmitter *)(this->m_Smoke))->Reset();
  this->m_bRunning = false;
  this->m_iFrameCounter = -1;
  return;
}

