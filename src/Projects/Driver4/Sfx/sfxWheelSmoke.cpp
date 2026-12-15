// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxWheelSmoke.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxWheelSmoke.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2140d0 CSfxWheelSmoke::CSfxWheelSmoke
CSfxWheelSmoke::CSfxWheelSmoke(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct tParticlesVector vDefaultPosition;
	// struct CParticlesEmitter *pWheel;
	// struct tParticlesVector vPosition;
  CParticlesEmitter *pWheel;
  
  pWheel = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxWheelSmoke.cpp",0x2b));
  pWheel = new ((void *)(pWheel)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0x3c);
  pWheel->m_tEmitterType = PARTICLES_EMITTER_POINT;
  pWheel->m_vEmitterPosition[0].fX = 0.0f;
  pWheel->m_vEmitterPosition[0].fY = 0.0f;
  pWheel->m_vEmitterPosition[0].fZ = 0.0f;
  (pWheel->m_vParticlesAcceleration).fY = 0.0004f;
  pWheel->m_fParticlesYawVariation = 6.2831855f;
  pWheel->m_fParticlesEndSpeedVariation = 0.01f;
  (pWheel->m_vEmitterPositionVariation).fY = 0.01f;
  pWheel->m_fParticlesStartSpeed = 0.01f;
  pWheel->m_fParticlesStartSpeedVariation = 0.01f;
  pWheel->m_fParticlesEndSpeed = 0.01f;
  (pWheel->m_vEmitterPositionVariation).fZ = 0.2f;
  pWheel->m_fParticlesPitch = 1.5707964f;
  pWheel->m_fParticlesPitchVariation = 0.5235988f;
  pWheel->m_fParticlesStartSizeY = 0.8f;
  pWheel->m_fParticlesStartSizeVariationY = 0.08f;
  pWheel->m_fParticlesStartSizeVariationXY = 0.4f;
  pWheel->m_fParticlesEndSizeY = 2.5f;
  pWheel->m_fParticlesEndSizeVariationY = 0.1f;
  pWheel->m_fParticlesStartColorB = 0xef;
  (pWheel->m_vEmitterPositionVariation).fX = 0.2f;
  (pWheel->m_vParticlesAcceleration).fX = 0.0f;
  (pWheel->m_vParticlesAcceleration).fZ = 0.0f;
  pWheel->m_fParticlesStartSizeX = 0.8f;
  pWheel->m_fParticlesStartSizeVariationX = 0.08f;
  pWheel->m_fParticlesEndSizeX = 2.5f;
  pWheel->m_fParticlesEndSizeVariationX = 0.1f;
  pWheel->m_fParticlesEndSizeVariationXY = 0.5f;
  pWheel->m_fParticlesStartColorR = 0xef;
  pWheel->m_fParticlesStartColorG = 0xef;
  pWheel->m_fParticlesStartColorVariationRGB = '\t';
  pWheel->m_fParticlesEndColorR = 0xb3;
  pWheel->m_fParticlesEndColorG = 0xb3;
  pWheel->m_fParticlesEndColorB = 0xe5;
  pWheel->m_fParticlesEndColorVariationRGB = '\t';
  pWheel->m_fParticlesEmittingRate = 1.0f;
  pWheel->m_fParticlesEmittingRateVariation = 0.5f;
  pWheel->m_fParticlesLife = 60.0f;
  pWheel->m_fParticlesLifeVariation = 10.0f;
  this->m_Wheel = pWheel;
  this->uiUnavailable = 0x78;
}

// 0x2142b8 CSfxWheelSmoke::StartEmittingSmoke
void CSfxWheelSmoke::StartEmittingSmoke() {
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
  this->m_Wheel->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar1->m_Vector)[0] * 255.0f);
  this->m_Wheel->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar2 * 255.0f);
  this->m_Wheel->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar3 * 255.0f);
  this->m_Wheel->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_Wheel->m_bEmitterIsEmitting = true;
  return;
}

// 0x214360 CSfxWheelSmoke::~CSfxWheelSmoke
CSfxWheelSmoke::~CSfxWheelSmoke() {
  if (this->m_Wheel != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Wheel));
    this->m_Wheel = nullptr;
  }
  return;
}

