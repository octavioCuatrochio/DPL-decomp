// STATUS: PORTED untested: 0x2135b0(CSfxWheelDust ctor: PS2 crashes on random input; reviewed by hand)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxWheelDust.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxWheelDust.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cmath>

// 0x2135b0 CSfxWheelDust::CSfxWheelDust
CSfxWheelDust::CSfxWheelDust(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pDust;
	// struct CParticlesEmitter *pMud;
	// struct CParticlesEmitter *pGrass;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  CParticlesEmitter *pCVar7;
  
  pCVar7 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxWheelDust.cpp",0x26));
  fVar1 = 0.01f;
  pCVar7 = new ((void *)(pCVar7)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0x14);
  fVar2 = 0.08f;
  fVar3 = 4.16f;
  fVar4 = 10.0f;
  fVar5 = 0.4f;
  fVar6 = 80.0f;
  pCVar7->m_fParticlesYawVariation = 6.2831855f;
  pCVar7->m_fParticlesPitch = 1.5707964f;
  pCVar7->m_fParticlesPitchVariation = 0.5235988f;
  pCVar7->m_fParticlesEmittingRate = 0.24f;
  (pCVar7->m_vEmitterPositionVariation).fZ = 0.0001f;
  (pCVar7->m_vEmitterPositionVariation).fY = 0.0001f;
  (pCVar7->m_vEmitterPositionVariation).fX = 0.0001f;
  (pCVar7->m_vParticlesAcceleration).fY = 0.0001f;
  pCVar7->m_fParticlesStartSpeed = fVar1;
  pCVar7->m_fParticlesStartSpeedVariation = fVar1;
  pCVar7->m_fParticlesEndSpeed = fVar1;
  pCVar7->m_fParticlesEndSpeedVariation = fVar1;
  pCVar7->m_fParticlesStartSizeX = 0.8f;
  pCVar7->m_fParticlesStartSizeY = 0.8f;
  pCVar7->m_fParticlesStartSizeVariationX = 0.08f;
  pCVar7->m_fParticlesStartSizeVariationY = 0.08f;
  pCVar7->m_fParticlesStartSizeVariationXY = 0.4f;
  pCVar7->m_fParticlesEndSizeX = 4.16f;
  pCVar7->m_fParticlesEndSizeY = 4.16f;
  pCVar7->m_fParticlesEndSizeVariationX = 0.05f;
  pCVar7->m_fParticlesEndSizeVariationY = 0.05f;
  pCVar7->m_fParticlesEndSizeVariationXY = 1.0f;
  pCVar7->m_fParticlesEmittingRateVariation = 0.3f;
  pCVar7->m_fParticlesLife = 80.0f;
  pCVar7->m_fParticlesLifeVariation = 10.0f;
  pCVar7->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar7->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar7->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_Dust = pCVar7;
  pCVar7 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxWheelDust.cpp",0x42));
  pCVar7 = new ((void *)(pCVar7)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0x40);
  pCVar7->m_fParticlesStartSizeVariationY = fVar2;
  pCVar7->m_fParticlesStartSizeVariationXY = fVar5;
  pCVar7->m_fParticlesEndSizeY = fVar3;
  pCVar7->m_fParticlesEmittingRate = 0.8f;
  pCVar7->m_fParticlesEmittingRateVariation = 0.3f;
  pCVar7->m_fParticlesLife = fVar6;
  (pCVar7->m_vEmitterPositionVariation).fZ = 0.0001f;
  (pCVar7->m_vEmitterPositionVariation).fY = 0.0001f;
  (pCVar7->m_vEmitterPositionVariation).fX = 0.0001f;
  (pCVar7->m_vParticlesAcceleration).fY = 0.0001f;
  pCVar7->m_fParticlesYawVariation = 0.2617994f;
  pCVar7->m_fParticlesPitchVariation = 0.2617994f;
  pCVar7->m_fParticlesStartSpeed = fVar1;
  pCVar7->m_fParticlesStartSpeedVariation = fVar1;
  pCVar7->m_fParticlesEndSpeed = fVar1;
  pCVar7->m_fParticlesEndSpeedVariation = fVar1;
  pCVar7->m_fParticlesStartSizeX = 0.8f;
  pCVar7->m_fParticlesStartSizeY = 0.8f;
  pCVar7->m_fParticlesStartSizeVariationX = fVar2;
  pCVar7->m_fParticlesEndSizeX = fVar3;
  pCVar7->m_fParticlesEndSizeVariationX = 0.05f;
  pCVar7->m_fParticlesEndSizeVariationY = 0.05f;
  pCVar7->m_fParticlesEndSizeVariationXY = 1.0f;
  pCVar7->m_fParticlesLifeVariation = fVar4;
  pCVar7->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar7->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar7->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_Mud = pCVar7;
  pCVar7 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxWheelDust.cpp",0x5d));
  pCVar7 = new ((void *)(pCVar7)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0003)}, PARTICLES_SPRITE, 100);
  (pCVar7->m_vEmitterPositionVariation).fX = 0.0001f;
  (pCVar7->m_vParticlesAcceleration).fY = -0.0015f;
  pCVar7->m_fParticlesPitch = 0.34906584f;
  pCVar7->m_fParticlesPitchVariation = 0.2617994f;
  pCVar7->m_fParticlesStartSpeedVariation = 0.025f;
  pCVar7->m_fParticlesEndSpeedVariation = 0.02f;
  pCVar7->m_fParticlesStartSizeY = 0.1f;
  pCVar7->m_fParticlesEndSizeY = 0.5f;
  pCVar7->m_fParticlesEndSizeVariationY = fVar1;
  pCVar7->m_fParticlesEndSizeVariationXY = 0.05f;
  pCVar7->m_fParticlesEmittingRateVariation = 1.0f;
  pCVar7->m_fParticlesLife = 40.0f;
  pCVar7->m_fParticlesLifeVariation = fVar4;
  (pCVar7->m_vEmitterPositionVariation).fZ = 0.0001f;
  (pCVar7->m_vEmitterPositionVariation).fY = 0.0001f;
  pCVar7->m_fParticlesYawVariation = 0.2617994f;
  pCVar7->m_fParticlesStartSpeed = 0.025f;
  pCVar7->m_fParticlesEndSpeed = 0.02f;
  pCVar7->m_fParticlesStartSizeX = 0.1f;
  pCVar7->m_fParticlesStartSizeVariationX = fVar1;
  pCVar7->m_fParticlesStartSizeVariationY = fVar1;
  pCVar7->m_fParticlesStartSizeVariationXY = 0.05f;
  pCVar7->m_fParticlesEndSizeX = 0.5f;
  pCVar7->m_fParticlesEndSizeVariationX = fVar1;
  pCVar7->m_fParticlesEmittingRate = fVar4;
  pCVar7->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar7->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar7->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_Grass = pCVar7;
  this->m_WheelDustColor = CSFXBULLETIMPACT_SAND;
  this->SetColor(CSFXBULLETIMPACT_GRASS);
  this->uiUnavailable = 0x78;
}

// 0x213940 CSfxWheelDust::SetMudDirection
void CSfxWheelDust::SetMudDirection(float fDirectionX, float fDirectionY, float fDirectionZ, float fStrenght) {
	// locals in the PS2 build (incl. inlined callees):
	// float fPitch;
	// float fYaw;
	// struct CParticlesEmitter *pMud;
	// struct CParticlesEmitter *pGrass;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// float ParticlesYaw;
	// float ParticlesPitch;
  CParticlesEmitter *pCVar1;
  MAreal maATan22;
  float fVar3;
  
  // PS2 FPU: sqrt.s of a negative takes sqrt(|x|) (no NaN).
  if (fDirectionY < 0.0f) {
    fVar3 = -fDirectionY;
    fVar3 = (((fVar3 * -0.0187293f + 0.074261f) * fVar3 - 0.2121144f) * fVar3 + 1.5707288f) *
            sqrtf(fabsf(1.0f - fVar3)) - 1.5707964f;
  }
  else {
    fVar3 = 1.5707964f -
            (((fDirectionY * -0.0187293f + 0.074261f) * fDirectionY - 0.2121144f) * fDirectionY + 1.5707288f) * sqrtf(fabsf(1.0f - fDirectionY));
  }
  maATan22 = maATan2(-fDirectionX,fDirectionZ);
  pCVar1 = this->m_Mud;
  pCVar1->m_fParticlesPitch = fVar3;
  pCVar1->m_fParticlesStartSpeed = fStrenght * 0.05f;
  pCVar1->m_fParticlesStartSpeedVariation = fStrenght * 0.035f;
  pCVar1->m_fParticlesEndSpeedVariation = 0.0f;
  pCVar1->m_fParticlesYaw = maATan22;
  pCVar1->m_fParticlesEndSpeed = 0.0f;
  if (fStrenght < 2.0f) {
    fStrenght = 2.0f;
  }
  pCVar1 = this->m_Grass;
  pCVar1->m_fParticlesYaw = maATan22;
  pCVar1->m_fParticlesStartSpeed = fStrenght * 0.05f;
  pCVar1->m_fParticlesStartSpeedVariation = fStrenght * 0.035f;
  pCVar1->m_fParticlesEndSpeed = 0.0f;
  pCVar1->m_fParticlesEmittingRate = 15.0f - fStrenght * 1.5f;
  pCVar1->m_fParticlesEndSpeedVariation = 0.0f;
  return;
}

// 0x213b00 CSfxWheelDust::SetColor
void CSfxWheelDust::SetColor(tWheelDustColor iWheelDustColor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pDust;
	// struct CParticlesEmitter *pMud;
	// struct CParticlesEmitter *pGrass;
  CParticlesEmitter *pCVar1;
  
  if (iWheelDustColor != this->m_WheelDustColor) {
    if (iWheelDustColor == CSFXBULLETIMPACT_GRASS) {
      pCVar1 = this->m_Dust;
    }
    else {
      pCVar1 = this->m_Dust;
      if (iWheelDustColor == CSFXBULLETIMPACT_SAND) {
        pCVar1->m_fParticlesEndColorVariationA = '\0';
        pCVar1->m_fParticlesStartColorR = 0xc0;
        pCVar1->m_fParticlesStartColorG = 0xb4;
        pCVar1->m_fParticlesStartColorB = 0xa2;
        pCVar1->m_fParticlesStartColorA = 0x8b;
        pCVar1->m_fParticlesStartColorVariationRGB = '\x13';
        pCVar1->m_fParticlesStartColorVariationA = ';';
        pCVar1->m_fParticlesEndColorR = 0xe0;
        pCVar1->m_fParticlesEndColorG = 0xd2;
        pCVar1->m_fParticlesEndColorB = 0xbd;
        pCVar1->m_fParticlesEndColorA = '\0';
        pCVar1->m_fParticlesEndColorVariationRGB = '\x13';
        pCVar1 = this->m_Mud;
        pCVar1->m_fParticlesStartColorR = 0xc0;
        pCVar1->m_fParticlesStartColorA = 0x8b;
        pCVar1->m_fParticlesStartColorVariationA = ';';
        pCVar1->m_fParticlesEndColorR = 0xe0;
        pCVar1->m_fParticlesEndColorG = 0xd2;
        pCVar1->m_fParticlesEndColorB = 0xbd;
        pCVar1->m_fParticlesEndColorVariationA = '\0';
        pCVar1->m_fParticlesStartColorG = 0xb4;
        pCVar1->m_fParticlesStartColorB = 0xa2;
        pCVar1->m_fParticlesStartColorVariationRGB = '\x13';
        pCVar1->m_fParticlesEndColorA = '\0';
        pCVar1->m_fParticlesEndColorVariationRGB = '\x13';
        pCVar1 = this->m_Grass;
        pCVar1->m_fParticlesStartColorR = 0xa2;
        pCVar1->m_fParticlesStartColorG = 0x96;
        pCVar1->m_fParticlesStartColorB = 0x84;
        pCVar1->m_fParticlesStartColorA = 0xe5;
        pCVar1->m_fParticlesStartColorVariationA = '\x13';
        pCVar1->m_fParticlesStartColorVariationRGB = '\0';
        pCVar1->m_fParticlesEndColorR = 0xc2;
        pCVar1->m_fParticlesEndColorG = 0xb4;
        pCVar1->m_fParticlesEndColorB = 0x9f;
        pCVar1->m_fParticlesEndColorA = ',';
        pCVar1->m_fParticlesEndColorVariationRGB = '\t';
        pCVar1->m_fParticlesEndColorVariationA = '\0';
        this->m_WheelDustColor = CSFXBULLETIMPACT_SAND;
        return;
      }
    }
    pCVar1->m_fParticlesEndColorVariationA = '\0';
    pCVar1->m_fParticlesStartColorR = 'p';
    pCVar1->m_fParticlesStartColorG = 'd';
    pCVar1->m_fParticlesStartColorB = 'R';
    pCVar1->m_fParticlesStartColorA = 0x8b;
    pCVar1->m_fParticlesStartColorVariationRGB = '\x13';
    pCVar1->m_fParticlesStartColorVariationA = ';';
    pCVar1->m_fParticlesEndColorR = 0x90;
    pCVar1->m_fParticlesEndColorG = 0x82;
    pCVar1->m_fParticlesEndColorB = 'm';
    pCVar1->m_fParticlesEndColorA = '\0';
    pCVar1->m_fParticlesEndColorVariationRGB = '\x13';
    pCVar1 = this->m_Mud;
    pCVar1->m_fParticlesStartColorR = 'p';
    pCVar1->m_fParticlesStartColorG = 'd';
    pCVar1->m_fParticlesStartColorB = 'R';
    pCVar1->m_fParticlesStartColorA = 0x8b;
    pCVar1->m_fParticlesStartColorVariationA = ';';
    pCVar1->m_fParticlesEndColorR = 0x90;
    pCVar1->m_fParticlesEndColorG = 0x82;
    pCVar1->m_fParticlesEndColorB = 'm';
    pCVar1->m_fParticlesEndColorVariationA = '\0';
    pCVar1->m_fParticlesStartColorVariationRGB = '\x13';
    pCVar1->m_fParticlesEndColorA = '\0';
    pCVar1->m_fParticlesEndColorVariationRGB = '\x13';
    pCVar1 = this->m_Grass;
    pCVar1->m_fParticlesStartColorA = 0xe5;
    pCVar1->m_fParticlesStartColorR = '1';
    pCVar1->m_fParticlesStartColorG = ',';
    pCVar1->m_fParticlesStartColorB = '\x13';
    pCVar1->m_fParticlesStartColorVariationRGB = '\0';
    pCVar1->m_fParticlesStartColorVariationA = '\x13';
    pCVar1->m_fParticlesEndColorR = '1';
    pCVar1->m_fParticlesEndColorB = '\x13';
    pCVar1->m_fParticlesEndColorA = ',';
    pCVar1->m_fParticlesEndColorVariationRGB = '\t';
    pCVar1->m_fParticlesEndColorVariationA = '\0';
    pCVar1->m_fParticlesEndColorG = ',';
    this->m_WheelDustColor = CSFXBULLETIMPACT_GRASS;
  }
  return;
}

// 0x213d08 CSfxWheelDust::StartEmittingDust
void CSfxWheelDust::StartEmittingDust() {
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
  this->m_Dust->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar1->m_Vector)[0] * 255.0f);
  this->m_Dust->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar2 * 255.0f);
  this->m_Dust->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar3 * 255.0f);
  this->m_Dust->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_Dust->m_bEmitterIsEmitting = true;
  return;
}

// 0x213db0 CSfxWheelDust::StartEmittingMud
void CSfxWheelDust::StartEmittingMud() {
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
  this->m_Mud->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar1->m_Vector)[0] * 255.0f);
  this->m_Mud->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar2 * 255.0f);
  this->m_Mud->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar3 * 255.0f);
  this->m_Mud->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_Mud->m_bEmitterIsEmitting = true;
  return;
}

// 0x213e58 CSfxWheelDust::StartEmittingGrass
void CSfxWheelDust::StartEmittingGrass() {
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
  this->m_Grass->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar1->m_Vector)[0] * 255.0f);
  this->m_Grass->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar2 * 255.0f);
  this->m_Grass->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar3 * 255.0f);
  this->m_Grass->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_Grass->m_bEmitterIsEmitting = true;
  return;
}

// 0x213f00 CSfxWheelDust::~CSfxWheelDust
CSfxWheelDust::~CSfxWheelDust() {
  CParticlesEmitter *this_00;
  
  if (this->m_Grass != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Grass));
    this->m_Grass = nullptr;
  }
  if (this->m_Mud == nullptr) {
    this_00 = this->m_Dust;
  }
  else {
    delete ((CParticlesEmitter *)(this->m_Mud));
    this->m_Mud = nullptr;
    this_00 = this->m_Dust;
  }
  if (this_00 != nullptr) {
    delete this_00;
    this->m_Dust = nullptr;
  }
  return;
}

// 0x213f88 CSfxWheelDust::SetWheelPosition
void CSfxWheelDust::SetWheelPosition(float fPositionX, float fPositionY, float fPositionZ) {
	// locals in the PS2 build (incl. inlined callees):
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
  CParticlesEmitter *pCVar1;
  
  pCVar1 = this->m_Dust;
  pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
  pCVar1->m_vEmitterPosition[0].fX = fPositionX;
  pCVar1->m_vEmitterPosition[0].fY = fPositionY;
  pCVar1 = this->m_Mud;
  pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
  pCVar1->m_vEmitterPosition[0].fX = fPositionX;
  pCVar1->m_vEmitterPosition[0].fY = fPositionY;
  pCVar1 = this->m_Grass;
  pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
  pCVar1->m_vEmitterPosition[0].fX = fPositionX;
  pCVar1->m_vEmitterPosition[0].fY = fPositionY;
  return;
}

// 0x213fc8 CSfxWheelDust::Step
void CSfxWheelDust::Step() {
  this->m_Dust->m_fEmitterGameTime = this->m_Dust->m_fEmitterGameTime + 0.5f;
  this->m_Mud->m_fEmitterGameTime = this->m_Mud->m_fEmitterGameTime + 0.5f;
  this->m_Grass->m_fEmitterGameTime = this->m_Grass->m_fEmitterGameTime + 0.5f;
  if (this->uiUnavailable != 0) {
    this->uiUnavailable = this->uiUnavailable - 1;
  }
  return;
}

// 0x214018 CSfxWheelDust::Draw
void CSfxWheelDust::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction) {
	// PS2: one 4-word stack scratch array, each emitter draws with its own slot (&aux[0], &aux[1], &aux[2])
	uint auStack_40[4];
	auStack_40[0] = 0;
	((CParticlesEmitter *)(this->m_Dust))->Draw(pViewport, fDrawTimeFraction, auStack_40[0]);
	auStack_40[1] = 0;
	((CParticlesEmitter *)(this->m_Mud))->Draw(pViewport, fDrawTimeFraction, auStack_40[1]);
	auStack_40[2] = 0;
	((CParticlesEmitter *)(this->m_Grass))->Draw(pViewport, fDrawTimeFraction, auStack_40[2]);
}

// 0x214090 CSfxWheelDust::Reset
void CSfxWheelDust::Reset() {
  ((CParticlesEmitter *)(this->m_Dust))->Reset();
  ((CParticlesEmitter *)(this->m_Mud))->Reset();
  ((CParticlesEmitter *)(this->m_Grass))->Reset();
  this->uiUnavailable = 0x78;
  return;
}

