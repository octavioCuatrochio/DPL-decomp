// STATUS: PORTED untested: 0x20daa0(ctor: PS2 crashed on random inputs; stores reviewed against asm)
// bucket: auto   PS2 file: Projects/Driver4/Sfx/sfxGunSmoke.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxGunSmoke.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x20daa0 CSfxGunSmoke::CSfxGunSmoke
CSfxGunSmoke::CSfxGunSmoke(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pSmoke;
  CParticlesEmitter *pSmoke;
  
  pSmoke = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxGunSmoke.cpp",0x26));
  pSmoke = new ((void *)(pSmoke)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0x32);
  (pSmoke->m_vEmitterPositionVariation).fX = 0.0075f;
  (pSmoke->m_vParticlesAcceleration).fY = 0.0002f;
  pSmoke->m_fParticlesPitchVariation = 0.7853982f;
  pSmoke->m_fParticlesStartSizeY = 0.004f;
  pSmoke->m_fParticlesStartSizeVariationY = 0.0004f;
  pSmoke->m_fParticlesEndSizeY = 0.1f;
  pSmoke->m_fParticlesEndSizeVariationY = 0.002f;
  pSmoke->m_fParticlesEndSizeVariationXY = 0.08f;
  pSmoke->m_fParticlesStartColorB = 0x8b;
  pSmoke->m_fParticlesStartColorA = '\'';
  pSmoke->m_fParticlesStartColorVariationA = '\x13';
  pSmoke->m_fParticlesEndColorB = 199;
  pSmoke->m_fParticlesEndColorVariationRGB = '\x1d';
  pSmoke->m_fParticlesEmittingRateVariation = 5.0f;
  pSmoke->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pSmoke->m_vEmitterPositionVariation).fZ = 0.0075f;
  (pSmoke->m_vEmitterPositionVariation).fY = 0.0075f;
  (pSmoke->m_vParticlesAcceleration).fX = 0.0f;
  (pSmoke->m_vParticlesAcceleration).fZ = 0.0f;
  pSmoke->m_fParticlesYawVariation = 0.7853982f;
  pSmoke->m_fParticlesStartSpeed = 0.004f;
  pSmoke->m_fParticlesEndSpeed = 0.002f;
  pSmoke->m_fParticlesStartSizeX = 0.004f;
  pSmoke->m_fParticlesStartSizeVariationX = 0.0004f;
  pSmoke->m_fParticlesStartSizeVariationXY = 0.002f;
  pSmoke->m_fParticlesEndSizeX = 0.1f;
  pSmoke->m_fParticlesEndSizeVariationX = 0.002f;
  pSmoke->m_fParticlesStartColorR = 0x8b;
  pSmoke->m_fParticlesStartColorG = 0x8b;
  pSmoke->m_fParticlesStartColorVariationRGB = '\x1d';
  pSmoke->m_fParticlesEndColorR = 199;
  pSmoke->m_fParticlesEndColorG = 199;
  pSmoke->m_fParticlesEmittingRate = 10.0f;
  pSmoke->m_fParticlesLife = 30.0f;
  pSmoke->m_fParticlesLifeVariation = 10.0f;
  this->m_Smoke = pSmoke;
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
}

// 0x20dc28 CSfxGunSmoke::~CSfxGunSmoke
CSfxGunSmoke::~CSfxGunSmoke() {
  if (this->m_Smoke != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Smoke));
    this->m_Smoke = nullptr;
  }
  return;
}

// 0x20dc80 CSfxGunSmoke::Step
void CSfxGunSmoke::Step() {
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
      goto LAB_0020dce4;
    }
    this->m_Smoke->m_bEmitterIsEmitting = true;
  }
  else {
    if (iVar1 != 0xa0) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_0020dce4;
    }
    this->m_bRunning = false;
    this->m_iFrameCounter = -1;
  }
  iVar1 = this->m_iFrameCounter;
LAB_0020dce4:
  this->m_iFrameCounter = iVar1 + 1;
  this->m_Smoke->m_fEmitterGameTime = this->m_Smoke->m_fEmitterGameTime + 0.5f;
  return;
}

