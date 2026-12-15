// STATUS: PORTED untested: 0x208490(ctor: PS2 crashes on every random input; auto body kept, reviewed by hand only)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxDebris.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxDebris.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// PS2 FPU: sqrt.s of a negative input returns sqrt(|x|) (no NaN on the EE)
static inline float ps2_sqrt(float v) {
  return sqrtf(v < 0.0f ? -v : v);
}

// 0x208490 CSfxDebris::CSfxDebris
CSfxDebris::CSfxDebris(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pDebris1;
	// struct CParticlesEmitter *pDebris2;
	// struct CParticlesEmitter *pDebris3;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  CParticlesEmitter *pCVar7;
  
  pCVar7 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxDebris.cpp",0x24));
  pCVar7 = new ((void *)(pCVar7)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0006)}, PARTICLES_SPRITE, 0x19);
  fVar1 = 0.1f;
  fVar2 = 0.05f;
  fVar3 = 0.0025f;
  fVar4 = 25.0f;
  fVar5 = 30.0f;
  fVar6 = 10.0f;
  pCVar7->m_fParticlesStartColorB = '\x13';
  pCVar7->m_fParticlesStartColorR = '\x13';
  pCVar7->m_fParticlesStartColorG = '\x13';
  (pCVar7->m_vEmitterPositionVariation).fX = 0.2f;
  (pCVar7->m_vEmitterPositionVariation).fY = 0.2f;
  (pCVar7->m_vEmitterPositionVariation).fZ = 0.2f;
  (pCVar7->m_vParticlesAcceleration).fY = -0.002f;
  pCVar7->m_fParticlesYawVariation = 1.0471976f;
  pCVar7->m_fParticlesPitchVariation = 1.0471976f;
  pCVar7->m_fParticlesStartSpeed = 0.05f;
  pCVar7->m_fParticlesStartSpeedVariation = 0.01f;
  pCVar7->m_fParticlesEndSpeed = 0.025f;
  pCVar7->m_fParticlesEndSpeedVariation = 0.0025f;
  pCVar7->m_bParticlesEndSizeEqualStartSize = true;
  pCVar7->m_fParticlesStartSizeX = 0.1f;
  pCVar7->m_fParticlesStartSizeY = 0.1f;
  pCVar7->m_fParticlesStartSizeVariationXY = 0.09f;
  pCVar7->m_fParticlesStartColorA = 0xff;
  pCVar7->m_fParticlesStartColorVariationRGB = '\t';
  pCVar7->m_bParticlesEndColorEqualStartColor = true;
  pCVar7->m_fParticlesEmittingRate = 25.0f;
  pCVar7->m_fParticlesLife = 30.0f;
  pCVar7->m_fParticlesLifeVariation = 10.0f;
  pCVar7->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar7->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar7->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_Debris1 = pCVar7;
  pCVar7 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxDebris.cpp",0x3f));
  pCVar7 = new ((void *)(pCVar7)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0006)}, PARTICLES_SPRITE, 0x19);
  pCVar7->m_fParticlesStartColorVariationRGB = '\x1d';
  pCVar7->m_fParticlesStartColorB = ';';
  (pCVar7->m_vEmitterPositionVariation).fX = 0.2f;
  (pCVar7->m_vEmitterPositionVariation).fY = 0.2f;
  (pCVar7->m_vEmitterPositionVariation).fZ = 0.2f;
  (pCVar7->m_vParticlesAcceleration).fY = -0.002f;
  pCVar7->m_fParticlesYawVariation = 1.0471976f;
  pCVar7->m_fParticlesPitchVariation = 1.0471976f;
  pCVar7->m_fParticlesStartSpeed = fVar2;
  pCVar7->m_fParticlesStartSpeedVariation = 0.01f;
  pCVar7->m_fParticlesEndSpeed = 0.025f;
  pCVar7->m_fParticlesEndSpeedVariation = fVar3;
  pCVar7->m_bParticlesEndSizeEqualStartSize = true;
  pCVar7->m_fParticlesStartSizeX = fVar1;
  pCVar7->m_fParticlesStartSizeY = fVar1;
  pCVar7->m_fParticlesStartSizeVariationXY = 0.09f;
  pCVar7->m_fParticlesStartColorR = ';';
  pCVar7->m_fParticlesStartColorG = ';';
  pCVar7->m_fParticlesStartColorA = 0xff;
  pCVar7->m_bParticlesEndColorEqualStartColor = true;
  pCVar7->m_fParticlesEmittingRate = fVar4;
  pCVar7->m_fParticlesLife = fVar5;
  pCVar7->m_fParticlesLifeVariation = fVar6;
  pCVar7->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar7->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar7->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_Debris2 = pCVar7;
  pCVar7 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxDebris.cpp",0x5a));
  pCVar7 = new ((void *)(pCVar7)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0006)}, PARTICLES_SPRITE, 0x19);
  (pCVar7->m_vEmitterPositionVariation).fZ = 0.2f;
  (pCVar7->m_vParticlesAcceleration).fY = -0.002f;
  pCVar7->m_fParticlesPitchVariation = 1.0471976f;
  pCVar7->m_fParticlesStartSpeed = fVar2;
  pCVar7->m_fParticlesStartSpeedVariation = 0.01f;
  pCVar7->m_fParticlesEndSpeed = 0.025f;
  pCVar7->m_fParticlesEndSpeedVariation = fVar3;
  pCVar7->m_fParticlesStartSizeY = fVar1;
  pCVar7->m_fParticlesStartSizeVariationXY = 0.09f;
  pCVar7->m_fParticlesStartColorB = '\t';
  pCVar7->m_fParticlesStartColorA = 0xff;
  pCVar7->m_bParticlesEndColorEqualStartColor = true;
  pCVar7->m_fParticlesEmittingRate = fVar4;
  pCVar7->m_fParticlesLife = fVar5;
  pCVar7->m_fParticlesLifeVariation = fVar6;
  (pCVar7->m_vEmitterPositionVariation).fX = 0.2f;
  (pCVar7->m_vEmitterPositionVariation).fY = 0.2f;
  pCVar7->m_fParticlesYawVariation = 1.0471976f;
  pCVar7->m_bParticlesEndSizeEqualStartSize = true;
  pCVar7->m_fParticlesStartSizeX = fVar1;
  pCVar7->m_fParticlesStartColorR = '\t';
  pCVar7->m_fParticlesStartColorG = '\t';
  pCVar7->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pCVar7->m_vParticlesAcceleration).fX = 0.0f;
  (pCVar7->m_vParticlesAcceleration).fZ = 0.0f;
  this->m_Debris3 = pCVar7;
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
}

// 0x2087b8 CSfxDebris::SetDebrisVelocity
void CSfxDebris::SetDebrisVelocity(float fVelocity) {
	// locals in the PS2 build (incl. inlined callees):
	// float fStartSpeedVariation;
	// float fEndSpeed;
	// float fEndSpeedVariation;
	// float fYawPitchVariation;
	// float ParticlesStartSpeedVariation;
	// float ParticlesEndSpeed;
	// float ParticlesEndSpeedVariation;
	// float ParticlesYawVariation;
	// float ParticlesPitchVariation;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  if (0.0f <= fVelocity) {
    if (35.0f < fVelocity) {
      fVelocity = 35.0f;
    }
  }
  else {
    fVelocity = 0.0f;
  }
  fVar5 = fVelocity * 0.016666668f;
  this->m_Debris1->m_fParticlesStartSpeed = fVar5;
  fVar2 = fVar5 * 0.2f;
  fVar3 = fVar5 * 0.5f;
  this->m_Debris1->m_fParticlesStartSpeedVariation = fVar2;
  fVar4 = fVar3 * 0.1f;
  fVar1 = (35.0f - fVar5) * 0.029919932f;
  this->m_Debris1->m_fParticlesEndSpeed = fVar3;
  this->m_Debris1->m_fParticlesEndSpeedVariation = fVar4;
  this->m_Debris1->m_fParticlesYawVariation = fVar1;
  this->m_Debris1->m_fParticlesPitchVariation = fVar1;
  this->m_Debris2->m_fParticlesStartSpeed = fVar5;
  this->m_Debris2->m_fParticlesStartSpeedVariation = fVar2;
  this->m_Debris2->m_fParticlesEndSpeed = fVar3;
  this->m_Debris2->m_fParticlesEndSpeedVariation = fVar4;
  this->m_Debris2->m_fParticlesYawVariation = fVar1;
  this->m_Debris2->m_fParticlesPitchVariation = fVar1;
  this->m_Debris3->m_fParticlesStartSpeed = fVar5;
  this->m_Debris3->m_fParticlesStartSpeedVariation = fVar2;
  this->m_Debris3->m_fParticlesEndSpeed = fVar3;
  this->m_Debris3->m_fParticlesEndSpeedVariation = fVar4;
  this->m_Debris3->m_fParticlesYawVariation = fVar1;
  this->m_Debris3->m_fParticlesPitchVariation = fVar1;
  return;
}

// 0x2088d8 CSfxDebris::Booom
bool CSfxDebris::Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ) {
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
    this->m_Debris1->m_fParticlesBrightnessR = (tParticlesColourType)(int)(fVar4 * 255.0f);
    this->m_Debris1->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar5 * 255.0f);
    this->m_Debris1->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar6 * 255.0f);
    this->m_Debris1->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar7 * 255.0f);
    this->m_Debris2->m_fParticlesBrightnessR = (tParticlesColourType)(int)(fVar4 * 255.0f);
    this->m_Debris2->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar5 * 255.0f);
    this->m_Debris2->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar6 * 255.0f);
    this->m_Debris2->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar7 * 255.0f);
    this->m_Debris3->m_fParticlesBrightnessR = (tParticlesColourType)(int)(fVar4 * 255.0f);
    this->m_Debris3->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar5 * 255.0f);
    this->m_Debris3->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar6 * 255.0f);
    this->m_Debris3->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar7 * 255.0f);
    pCVar1 = this->m_Debris1;
    pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
    pCVar1->m_vEmitterPosition[0].fX = fPositionX;
    pCVar1->m_vEmitterPosition[0].fY = fPositionY;
    pCVar1 = this->m_Debris2;
    pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
    pCVar1->m_vEmitterPosition[0].fX = fPositionX;
    pCVar1->m_vEmitterPosition[0].fY = fPositionY;
    pCVar1 = this->m_Debris3;
    pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
    pCVar1->m_vEmitterPosition[0].fX = fPositionX;
    pCVar1->m_vEmitterPosition[0].fY = fPositionY;
    if (fDirectionY < 0.0f) {
      fVar4 = -fDirectionY;
      fVar4 = (((fVar4 * -0.0187293f + 0.074261f) * fVar4 - 0.2121144f) * fVar4 + 1.5707288f) *
              ps2_sqrt(1.0f - fVar4) - 1.5707964f;
    }
    else {
      fVar4 = 1.5707964f -
              (((fDirectionY * -0.0187293f + 0.074261f) * fDirectionY - 0.2121144f) * fDirectionY + 1.5707288f) * ps2_sqrt(1.0f - fDirectionY);
    }
    MVar8 = maATan2(-fDirectionX,fDirectionZ);
    bVar2 = true;
    this->m_Debris1->m_fParticlesYaw = MVar8;
    this->m_Debris1->m_fParticlesPitch = fVar4;
    this->m_Debris2->m_fParticlesYaw = MVar8;
    this->m_Debris2->m_fParticlesPitch = fVar4;
    this->m_Debris3->m_fParticlesYaw = MVar8;
    this->m_Debris3->m_fParticlesPitch = fVar4;
    this->m_bRunning = true;
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}

// 0x208bf0 CSfxDebris::Step
void CSfxDebris::Step() {
  int iVar1;
  
  if (this->m_bRunning != true) {
    return;
  }
  iVar1 = this->m_iFrameCounter;
  if (iVar1 == 10) {
    this->m_Debris1->m_bEmitterIsEmitting = false;
    this->m_Debris2->m_bEmitterIsEmitting = false;
    this->m_Debris3->m_bEmitterIsEmitting = false;
  }
  else if (iVar1 < 0xb) {
    if (iVar1 != 0) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_00208c74;
    }
    this->m_Debris1->m_bEmitterIsEmitting = true;
    this->m_Debris2->m_bEmitterIsEmitting = true;
    this->m_Debris3->m_bEmitterIsEmitting = true;
  }
  else {
    if (iVar1 != 400) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_00208c74;
    }
    this->m_bRunning = false;
    this->m_iFrameCounter = -1;
  }
  iVar1 = this->m_iFrameCounter;
LAB_00208c74:
  this->m_iFrameCounter = iVar1 + 1;
  this->m_Debris1->m_fEmitterGameTime = this->m_Debris1->m_fEmitterGameTime + 0.5f;
  this->m_Debris2->m_fEmitterGameTime = this->m_Debris2->m_fEmitterGameTime + 0.5f;
  this->m_Debris3->m_fEmitterGameTime = this->m_Debris3->m_fEmitterGameTime + 0.5f;
  return;
}

// 0x208cc0 CSfxDebris::~CSfxDebris
CSfxDebris::~CSfxDebris() {
  CParticlesEmitter *this_00;
  
  if (this->m_Debris3 != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Debris3));
    this->m_Debris3 = nullptr;
  }
  if (this->m_Debris2 == nullptr) {
    this_00 = this->m_Debris1;
  }
  else {
    delete ((CParticlesEmitter *)(this->m_Debris2));
    this->m_Debris2 = nullptr;
    this_00 = this->m_Debris1;
  }
  if (this_00 != nullptr) {
    delete this_00;
    this->m_Debris1 = nullptr;
  }
  return;
}

// 0x208d48 CSfxDebris::SetDebrisColor
void CSfxDebris::SetDebrisColor(float fColorR, float fColorG, float fColorB) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pDebris3;
  CParticlesEmitter *pDebris3;
  
  pDebris3 = this->m_Debris3;
  pDebris3->m_fParticlesStartColorB =
       (tParticlesColourType)(int)(fColorB * 0.0013020834f * 255.0f);
  pDebris3->m_fParticlesStartColorR =
       (tParticlesColourType)(int)(fColorR * 0.0013020834f * 255.0f);
  pDebris3->m_fParticlesStartColorG =
       (tParticlesColourType)(int)(fColorG * 0.0013020834f * 255.0f);
  return;
}

// 0x208da0 CSfxDebris::SetDebrisAmount
void CSfxDebris::SetDebrisAmount(float fDebrisAmount) {
	// locals in the PS2 build (incl. inlined callees):
	// float fNewDebrisAmount;
	// float ParticlesEmitsPerFrame;
  float fVar1;
  
  fVar1 = (float)(int)(fDebrisAmount * 25.0f);
  this->m_Debris1->m_fParticlesEmittingRate = fVar1;
  this->m_Debris2->m_fParticlesEmittingRate = fVar1;
  this->m_Debris3->m_fParticlesEmittingRate = fVar1;
  return;
}

// 0x208de0 CSfxDebris::Draw
void CSfxDebris::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction) {
	// PS2 asm: one zeroed substance word per emitter (stack words 0, 4, 8), passed by reference
	uint auStack[4];
	auStack[0] = 0;
	this->m_Debris1->Draw(pViewport, fDrawTimeFraction, auStack[0]);
	auStack[1] = 0;
	this->m_Debris2->Draw(pViewport, fDrawTimeFraction, auStack[1]);
	auStack[2] = 0;
	this->m_Debris3->Draw(pViewport, fDrawTimeFraction, auStack[2]);
}

// 0x208e58 CSfxDebris::Reset
void CSfxDebris::Reset() {
  ((CParticlesEmitter *)(this->m_Debris1))->Reset();
  ((CParticlesEmitter *)(this->m_Debris2))->Reset();
  ((CParticlesEmitter *)(this->m_Debris3))->Reset();
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
  return;
}

