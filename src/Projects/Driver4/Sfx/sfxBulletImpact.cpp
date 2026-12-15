// STATUS: PORTED untested: 0x2077d8(ctor: PS2 crashes on random input) | untested asm-reviewed line by line 2026-12-12
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxBulletImpact.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxBulletImpact.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2077d8 CSfxBulletImpact::CSfxBulletImpact
CSfxBulletImpact::CSfxBulletImpact(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pSmoke;
	// struct CParticlesEmitter *pDebris;
  float fVar1;
  float fVar2;
  float fVar3;
  CParticlesEmitter *pCVar4;
  
  pCVar4 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxBulletImpact.cpp",0x26));
  fVar1 = 0.01f;
  pCVar4 = new ((void *)(pCVar4)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0xf);
  fVar2 = 0.05f;
  fVar3 = 20.0f;
  (pCVar4->m_vParticlesAcceleration).fY = -0.0002f;
  pCVar4->m_fParticlesPitchVariation = 0.2617994f;
  pCVar4->m_fParticlesEndSpeed = 0.015f;
  pCVar4->m_fParticlesEndSizeY = 0.25f;
  pCVar4->m_fParticlesEmittingRate = 3.0f;
  pCVar4->m_fParticlesEmittingRateVariation = 1.0f;
  pCVar4->m_fParticlesYawVariation = 0.2617994f;
  pCVar4->m_fParticlesEndSizeX = 0.25f;
  pCVar4->m_fParticlesStartSpeed = fVar1;
  pCVar4->m_fParticlesStartSpeedVariation = fVar1;
  pCVar4->m_fParticlesEndSpeedVariation = 0.005f;
  pCVar4->m_fParticlesStartSizeX = 0.05f;
  pCVar4->m_fParticlesStartSizeY = 0.05f;
  pCVar4->m_fParticlesStartSizeVariationX = 0.005f;
  pCVar4->m_fParticlesStartSizeVariationY = 0.005f;
  pCVar4->m_fParticlesStartSizeVariationXY = 0.025f;
  pCVar4->m_fParticlesEndSizeVariationX = 0.005f;
  pCVar4->m_fParticlesEndSizeVariationY = 0.005f;
  pCVar4->m_fParticlesEndSizeVariationXY = 0.025f;
  pCVar4->m_fParticlesLife = 20.0f;
  pCVar4->m_fParticlesLifeVariation = 5.0f;
  pCVar4->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar4->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar4->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_Smoke = pCVar4;
  pCVar4 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxBulletImpact.cpp",0x41));
  pCVar4 = new ((void *)(pCVar4)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0006)}, PARTICLES_SPRITE, 5);
  (pCVar4->m_vEmitterPositionVariation).fX = 0.2f;
  (pCVar4->m_vParticlesAcceleration).fY = -0.002f;
  pCVar4->m_fParticlesPitchVariation = 0.7853982f;
  pCVar4->m_fParticlesStartSpeed = fVar2;
  pCVar4->m_fParticlesStartSpeedVariation = fVar1;
  pCVar4->m_fParticlesEndSpeed = 0.025f;
  pCVar4->m_fParticlesEndSpeedVariation = 0.0025f;
  pCVar4->m_fParticlesStartSizeY = 0.03f;
  pCVar4->m_fParticlesStartSizeVariationXY = 0.005f;
  pCVar4->m_bParticlesEndColorEqualStartColor = true;
  pCVar4->m_fParticlesEmittingRate = 2.0f;
  pCVar4->m_fParticlesLife = fVar3;
  pCVar4->m_fParticlesLifeVariation = 5.0f;
  (pCVar4->m_vEmitterPositionVariation).fZ = 0.2f;
  (pCVar4->m_vEmitterPositionVariation).fY = 0.2f;
  pCVar4->m_fParticlesYawVariation = 0.7853982f;
  pCVar4->m_bParticlesEndSizeEqualStartSize = true;
  pCVar4->m_fParticlesStartSizeX = 0.03f;
  pCVar4->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar4->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar4->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_BulletImpactColor = CSFXBULLETIMPACT_BROWN;
  this->m_Debris = pCVar4;
  this->SetImpactColor(CSFXBULLETIMPACT_WHITE);
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
}

// 0x207a38 CSfxBulletImpact::SetImpactColor
void CSfxBulletImpact::SetImpactColor(tBulletImpactColor iBulletImpactColor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pSmoke;
	// struct CParticlesEmitter *pDebris;
  CParticlesEmitter *pCVar1;
  
  if (iBulletImpactColor != this->m_BulletImpactColor) {
    if (iBulletImpactColor == CSFXBULLETIMPACT_LIGHT_BROWN) {
      pCVar1 = this->m_Smoke;
      pCVar1->m_fParticlesStartColorG = 0xc2;
      pCVar1->m_fParticlesEndColorVariationRGB = '\x13';
      pCVar1->m_fParticlesStartColorR = 0xd6;
      pCVar1->m_fParticlesStartColorB = 0x9f;
      pCVar1->m_fParticlesStartColorA = 'c';
      pCVar1->m_fParticlesEndColorR = 0xe2;
      pCVar1->m_fParticlesEndColorG = 0xd4;
      pCVar1->m_fParticlesEndColorB = 0xb6;
      pCVar1->m_fParticlesStartColorVariationR = '\x04';
      pCVar1->m_fParticlesStartColorVariationG = '\x04';
      pCVar1->m_fParticlesStartColorVariationB = '\x04';
      pCVar1->m_fParticlesStartColorVariationRGB = '\x13';
      pCVar1->m_fParticlesEndColorVariationR = '\x04';
      pCVar1->m_fParticlesEndColorVariationG = '\x04';
      pCVar1->m_fParticlesEndColorVariationB = '\x04';
      pCVar1 = this->m_Debris;
      pCVar1->m_fParticlesStartColorVariationRGB = '1';
      pCVar1->m_fParticlesStartColorR = 0x86;
      pCVar1->m_fParticlesStartColorG = '|';
      pCVar1->m_fParticlesStartColorB = 'O';
      pCVar1->m_fParticlesStartColorA = 0xff;
      pCVar1->m_fParticlesStartColorVariationB = '\x04';
LAB_00207bb8:
      pCVar1->m_fParticlesStartColorVariationR = '\x04';
      pCVar1->m_fParticlesStartColorVariationG = '\x04';
      this->m_BulletImpactColor = iBulletImpactColor;
      return;
    }
    if ((int)iBulletImpactColor < 2) {
      pCVar1 = this->m_Smoke;
      if (iBulletImpactColor == CSFXBULLETIMPACT_BROWN) {
        pCVar1->m_fParticlesStartColorR = 0xb8;
        pCVar1->m_fParticlesStartColorG = 0xa4;
        pCVar1->m_fParticlesEndColorVariationRGB = '\'';
        pCVar1->m_fParticlesStartColorB = 0x81;
        pCVar1->m_fParticlesStartColorA = 'c';
        pCVar1->m_fParticlesEndColorR = 0xce;
        pCVar1->m_fParticlesEndColorG = 0xc0;
        pCVar1->m_fParticlesEndColorB = 0xa2;
        pCVar1->m_fParticlesStartColorVariationR = '\x04';
        pCVar1->m_fParticlesStartColorVariationG = '\x04';
        pCVar1->m_fParticlesStartColorVariationB = '\x04';
        pCVar1->m_fParticlesStartColorVariationRGB = '1';
        pCVar1->m_fParticlesEndColorVariationR = '\x04';
        pCVar1->m_fParticlesEndColorVariationG = '\x04';
        pCVar1->m_fParticlesEndColorVariationB = '\x04';
        pCVar1 = this->m_Debris;
        pCVar1->m_fParticlesStartColorVariationRGB = '1';
        pCVar1->m_fParticlesStartColorR = 'h';
        pCVar1->m_fParticlesStartColorG = 'T';
        pCVar1->m_fParticlesStartColorB = ';';
        pCVar1->m_fParticlesStartColorA = 0xff;
        pCVar1->m_fParticlesStartColorVariationB = '\x04';
        pCVar1->m_fParticlesStartColorVariationR = '\x04';
        pCVar1->m_fParticlesStartColorVariationG = '\x04';
        this->m_BulletImpactColor = CSFXBULLETIMPACT_BROWN;
        return;
      }
    }
    else if (iBulletImpactColor == CSFXBULLETIMPACT_WHITE) {
      pCVar1 = this->m_Smoke;
    }
    else {
      pCVar1 = this->m_Smoke;
      if (iBulletImpactColor == CSFXBULLETIMPACT_TRANSPARENT_WHITE) {
        pCVar1->m_fParticlesEndColorVariationRGB = '\'';
        pCVar1->m_fParticlesStartColorB = 0xb3;
        pCVar1->m_fParticlesEndColorB = 0xbd;
        pCVar1->m_fParticlesStartColorR = 0xb3;
        pCVar1->m_fParticlesStartColorG = 0xb3;
        pCVar1->m_fParticlesStartColorA = '\'';
        pCVar1->m_fParticlesStartColorVariationR = '\x04';
        pCVar1->m_fParticlesStartColorVariationG = '\x04';
        pCVar1->m_fParticlesStartColorVariationB = '\x04';
        pCVar1->m_fParticlesStartColorVariationRGB = '1';
        pCVar1->m_fParticlesEndColorR = 0xbd;
        pCVar1->m_fParticlesEndColorG = 0xbd;
        pCVar1->m_fParticlesEndColorVariationR = '\x04';
        pCVar1->m_fParticlesEndColorVariationG = '\x04';
        pCVar1->m_fParticlesEndColorVariationB = '\x04';
        pCVar1 = this->m_Debris;
        pCVar1->m_fParticlesStartColorVariationRGB = '1';
        pCVar1->m_fParticlesStartColorB = 'c';
        pCVar1->m_fParticlesStartColorA = 0xff;
        pCVar1->m_fParticlesStartColorVariationB = '\x04';
        pCVar1->m_fParticlesStartColorR = 'c';
        pCVar1->m_fParticlesStartColorG = 'c';
        goto LAB_00207bb8;
      }
    }
    pCVar1->m_fParticlesStartColorB = 0xb3;
    pCVar1->m_fParticlesEndColorVariationRGB = '\'';
    pCVar1->m_fParticlesEndColorB = 0xbd;
    pCVar1->m_fParticlesStartColorR = 0xb3;
    pCVar1->m_fParticlesStartColorG = 0xb3;
    pCVar1->m_fParticlesStartColorA = 'c';
    pCVar1->m_fParticlesStartColorVariationR = '\x04';
    pCVar1->m_fParticlesStartColorVariationG = '\x04';
    pCVar1->m_fParticlesStartColorVariationB = '\x04';
    pCVar1->m_fParticlesStartColorVariationRGB = '1';
    pCVar1->m_fParticlesEndColorR = 0xbd;
    pCVar1->m_fParticlesEndColorG = 0xbd;
    pCVar1->m_fParticlesEndColorVariationR = '\x04';
    pCVar1->m_fParticlesEndColorVariationG = '\x04';
    pCVar1->m_fParticlesEndColorVariationB = '\x04';
    pCVar1 = this->m_Debris;
    pCVar1->m_fParticlesStartColorVariationRGB = '1';
    pCVar1->m_fParticlesStartColorB = 'c';
    pCVar1->m_fParticlesStartColorA = 0xff;
    pCVar1->m_fParticlesStartColorVariationB = '\x04';
    pCVar1->m_fParticlesStartColorR = 'c';
    pCVar1->m_fParticlesStartColorG = 'c';
    pCVar1->m_fParticlesStartColorVariationR = '\x04';
    pCVar1->m_fParticlesStartColorVariationG = '\x04';
    this->m_BulletImpactColor = CSFXBULLETIMPACT_WHITE;
  }
  return;
}

// 0x207cd0 CSfxBulletImpact::Booom
bool CSfxBulletImpact::Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vColor;
	// float fPitch;
	// float fYaw;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// float ParticlesYaw;
	// float ParticlesPitch;
  CParticlesEmitter *pCVar1;
  bool bVar2;
  MAv4 *pMVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAreal MVar8;
  
  if (this->m_bRunning == false) {
    MAv4 &__rvcb0031 = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetParticleColour());
    pMVar3 = &__rvcb0031;
    fVar4 = AP_F4(pMVar3->m_Vector)[0];
    fVar5 = AP_F4(pMVar3->m_Vector)[1];
    fVar6 = AP_F4(pMVar3->m_Vector)[2];
    fVar7 = AP_F4(pMVar3->m_Vector)[3];
    this->m_Smoke->m_fParticlesBrightnessR = (tParticlesColourType)(int)(fVar4 * 255.0f);
    this->m_Smoke->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar5 * 255.0f);
    this->m_Smoke->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar6 * 255.0f);
    this->m_Smoke->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar7 * 255.0f);
    this->m_Debris->m_fParticlesBrightnessR = (tParticlesColourType)(int)(fVar4 * 255.0f);
    this->m_Debris->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar5 * 255.0f);
    this->m_Debris->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar6 * 255.0f);
    this->m_Debris->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar7 * 255.0f);
    pCVar1 = this->m_Smoke;
    pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
    pCVar1->m_vEmitterPosition[0].fX = fPositionX;
    pCVar1->m_vEmitterPosition[0].fY = fPositionY;
    pCVar1 = this->m_Debris;
    pCVar1->m_vEmitterPosition[0].fX = fPositionX;
    pCVar1->m_vEmitterPosition[0].fY = fPositionY;
    pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
    if (fDirectionY < 0.0f) {
      fVar4 = -fDirectionY;
      fVar4 = (((fVar4 * -0.0187293f + 0.074261f) * fVar4 - 0.2121144f) * fVar4 + 1.5707288f) *
              SQRT(__builtin_fabsf(1.0f - fVar4)) /* PS2 FPU: sqrt.s of a negative uses |x| */ - 1.5707964f;
    }
    else {
      fVar4 = 1.5707964f -
              (((fDirectionY * -0.0187293f + 0.074261f) * fDirectionY - 0.2121144f) * fDirectionY + 1.5707288f) * SQRT(__builtin_fabsf(1.0f - fDirectionY));
    }
    MVar8 = maATan2(-fDirectionX,fDirectionZ);
    bVar2 = true;
    this->m_Smoke->m_fParticlesYaw = MVar8;
    this->m_Smoke->m_fParticlesPitch = fVar4;
    this->m_Debris->m_fParticlesYaw = MVar8;
    this->m_Debris->m_fParticlesPitch = fVar4;
    this->m_bRunning = true;
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}

// 0x207f68 CSfxBulletImpact::~CSfxBulletImpact
CSfxBulletImpact::~CSfxBulletImpact() {
  if (this->m_Debris != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Debris));
    this->m_Debris = nullptr;
  }
  if (this->m_Smoke != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Smoke));
    this->m_Smoke = nullptr;
  }
  return;
}

// 0x207fd8 CSfxBulletImpact::Step
void CSfxBulletImpact::Step() {
  int iVar1;
  
  if (this->m_bRunning != true) {
    return;
  }
  iVar1 = this->m_iFrameCounter;
  if (iVar1 == 10) {
    this->m_Smoke->m_bEmitterIsEmitting = false;
    this->m_Debris->m_bEmitterIsEmitting = false;
  }
  else if (iVar1 < 0xb) {
    if (iVar1 != 0) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_0020804c;
    }
    this->m_Smoke->m_bEmitterIsEmitting = true;
    this->m_Debris->m_bEmitterIsEmitting = true;
  }
  else {
    if (iVar1 != 200) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_0020804c;
    }
    this->m_bRunning = false;
    this->m_iFrameCounter = -1;
  }
  iVar1 = this->m_iFrameCounter;
LAB_0020804c:
  this->m_iFrameCounter = iVar1 + 1;
  this->m_Smoke->m_fEmitterGameTime = this->m_Smoke->m_fEmitterGameTime + 0.5f;
  this->m_Debris->m_fEmitterGameTime = this->m_Debris->m_fEmitterGameTime + 0.5f;
  return;
}

// 0x208088 CSfxBulletImpact::Reset
void CSfxBulletImpact::Reset() {
  ((CParticlesEmitter *)(this->m_Smoke))->Reset();
  ((CParticlesEmitter *)(this->m_Debris))->Reset();
  this->m_bRunning = false;
  this->m_iFrameCounter = -1;
  return;
}

