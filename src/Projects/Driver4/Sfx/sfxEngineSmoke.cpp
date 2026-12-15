// STATUS: PORTED untested: 0x209e98(PS2 crashes on every input: new and emitter ctor results are mocked garbage; reviewed twice against asm)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxEngineSmoke.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxEngineSmoke.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2098a0 CSfxEngineSmoke::SetFixedParameters
void CSfxEngineSmoke::SetFixedParameters() {
  CParticlesEmitter *pCVar1;
  
  this->m_pSmoke->m_tEmitterType = PARTICLES_EMITTER_POINT;
  pCVar1 = this->m_pSmoke;
  (pCVar1->m_vEmitterPositionVariation).fZ = 0.1f;
  (pCVar1->m_vEmitterPositionVariation).fX = 0.1f;
  (pCVar1->m_vEmitterPositionVariation).fY = 0.05f;
  pCVar1 = this->m_pSmoke;
  (pCVar1->m_vParticlesAcceleration).fY = 0.001f;
  (pCVar1->m_vParticlesAcceleration).fZ = 0.0f;
  (pCVar1->m_vParticlesAcceleration).fX = 0.0f;
  this->m_pSmoke->m_fParticlesYawVariation = 0.0f;
  this->m_pSmoke->m_fParticlesPitch = 0.0f;
  this->m_pSmoke->m_fParticlesPitchVariation = 0.0f;
  this->m_pSmoke->m_fParticlesStartSizeX = 0.25f;
  this->m_pSmoke->m_fParticlesStartSizeY = 0.25f;
  this->m_pSmoke->m_fParticlesStartSizeVariationX = 0.005f;
  this->m_pSmoke->m_fParticlesStartSizeVariationY = 0.005f;
  this->m_pSmoke->m_fParticlesStartSizeVariationXY = 0.025f;
  this->m_pSmoke->m_fParticlesEndSizeX = 3.0f;
  this->m_pSmoke->m_fParticlesEndSizeY = 3.0f;
  this->m_pSmoke->m_fParticlesEndSizeVariationX = 0.5f;
  this->m_pSmoke->m_fParticlesEndSizeVariationY = 0.5f;
  this->m_pSmoke->m_fParticlesEndSizeVariationXY = 1.0f;
  this->m_pSmoke->m_fParticlesEmittingRate = 0.5f;
  this->m_pSmoke->m_fParticlesEmittingRateVariation = 0.3f;
  this->m_pSmoke->m_fParticlesLife = 50.0f;
  this->m_pSmoke->m_fParticlesLifeVariation = 10.0f;
  this->m_pSmoke->m_bEmitterIsBeingMovedExternally = true;
  this->m_pFire->m_tEmitterType = PARTICLES_EMITTER_POINT;
  pCVar1 = this->m_pFire;
  (pCVar1->m_vEmitterPositionVariation).fX = 0.1f;
  (pCVar1->m_vEmitterPositionVariation).fZ = 0.1f;
  (pCVar1->m_vEmitterPositionVariation).fY = 0.1f;
  pCVar1 = this->m_pFire;
  (pCVar1->m_vParticlesAcceleration).fY = 0.003f;
  (pCVar1->m_vParticlesAcceleration).fZ = 0.0f;
  (pCVar1->m_vParticlesAcceleration).fX = 0.0f;
  this->m_pFire->m_fParticlesYawVariation = 6.2831855f;
  this->m_pFire->m_fParticlesPitch = 1.5707964f;
  this->m_pFire->m_fParticlesPitchVariation = 0.5235988f;
  this->m_pFire->m_fParticlesStartSpeed = 0.025f;
  this->m_pFire->m_fParticlesEndSpeed = -0.025f;
  this->m_pFire->m_fParticlesStartSizeX = 0.6f;
  this->m_pFire->m_fParticlesStartSizeY = 0.6f;
  this->m_pFire->m_fParticlesStartSizeVariationX = 0.01f;
  this->m_pFire->m_fParticlesStartSizeVariationY = 0.01f;
  this->m_pFire->m_fParticlesStartSizeVariationXY = 0.05f;
  this->m_pFire->m_fParticlesEndSizeX = 0.2f;
  this->m_pFire->m_fParticlesEndSizeY = 0.2f;
  this->m_pFire->m_fParticlesEndSizeVariationX = 0.01f;
  this->m_pFire->m_fParticlesEndSizeVariationY = 0.01f;
  this->m_pFire->m_fParticlesEndSizeVariationXY = 0.05f;
  this->m_pFire->m_fParticlesStartColorR = 0xdb;
  this->m_pFire->m_fParticlesStartColorG = 0xb3;
  this->m_pFire->m_fParticlesStartColorB = '/';
  this->m_pFire->m_fParticlesStartColorA = 'c';
  this->m_pFire->m_fParticlesStartColorVariationRGB = '\"';
  this->m_pFire->m_fParticlesEndColorR = 'v';
  this->m_pFire->m_fParticlesEndColorG = '\v';
  this->m_pFire->m_fParticlesEndColorB = '\x01';
  this->m_pFire->m_fParticlesEmittingRate = 2.5f;
  this->m_pFire->m_fParticlesEmittingRateVariation = 0.5f;
  this->m_pFire->m_fParticlesLife = 20.0f;
  this->m_pFire->m_fParticlesLifeVariation = 1.0f;
  return;
}

// 0x209b68 CSfxEngineSmoke::SetVariableParameters
void CSfxEngineSmoke::SetVariableParameters() {
	// locals in the PS2 build (incl. inlined callees):
	// float StartColour;
	// float EndColour;
	// float alpha;
	// struct MAv4 vColor;
	// float speed;
	// float scale;
	// float yaw;
	// float yawvar;
	// float pitch;
	// float pitchvar;
	// float fParticlesStartColorR;
	// float fParticlesStartColorG;
	// float fParticlesStartColorB;
	// float fParticlesStartColorA;
	// float fParticlesEndColorR;
	// float fParticlesEndColorG;
	// float fParticlesEndColorB;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
	// MAreal result;
	// float oldyawvar;
	// float oldpitch;
	// float oldpitchvar;
	// float oldspeed;
	// float oldfrac;
	// float ParticlesYaw;
	// float ParticlesYawVariation;
	// float ParticlesPitch;
	// float ParticlesPitchVariation;
	// float ParticlesStartSpeed;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
  CParticlesEmitter *pCVar1;
  float fVar2;
  MAv4 *pMVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  tParticlesColourType tVar7;
  MAreal MVar8;
  MAreal MVar9;
  float fVar10;
  float fVar11;
  
  if (this->m_fSmokeRatio < 0.9f) {
    fVar4 = 0.5859375f;
    fVar5 = 0.6640625f;
    fVar6 = this->m_fSmokeRatio * 0.9765625f;
  }
  else {
    fVar4 = 0.0390625f;
    fVar5 = 0.1171875f;
    fVar6 = 0.390625f;
  }
  fVar2 = 0.1f;
  tVar7 = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_pSmoke->m_fParticlesStartColorR = tVar7;
  this->m_pSmoke->m_fParticlesStartColorG = tVar7;
  fVar10 = 0.0f;
  this->m_pSmoke->m_fParticlesStartColorB = tVar7;
  this->m_pSmoke->m_fParticlesStartColorA = (tParticlesColourType)(int)(fVar6 * 255.0f);
  this->m_pSmoke->m_fParticlesStartColorVariationRGB =
       (tParticlesColourType)(int)(fVar4 * 0.1f * 255.0f);
  tVar7 = (tParticlesColourType)(int)(fVar5 * 255.0f);
  this->m_pSmoke->m_fParticlesEndColorR = tVar7;
  this->m_pSmoke->m_fParticlesEndColorG = tVar7;
  this->m_pSmoke->m_fParticlesEndColorB = tVar7;
  this->m_pSmoke->m_fParticlesEndColorVariationRGB =
       (tParticlesColourType)(int)(fVar5 * 0.1f * 255.0f);
  MAv4 &__rv0df30f = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetParticleColour());
  pMVar3 = &__rv0df30f;
  fVar4 = AP_F4(pMVar3->m_Vector)[1];
  fVar5 = AP_F4(pMVar3->m_Vector)[2];
  fVar6 = AP_F4(pMVar3->m_Vector)[3];
  this->m_pSmoke->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar3->m_Vector)[0] * 255.0f);
  this->m_pSmoke->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_pSmoke->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar5 * 255.0f);
  this->m_pSmoke->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar6 * 255.0f);
  fVar4 = AP_F4((this->m_v4Direction).m_Vector)[0];
  fVar5 = AP_F4((this->m_v4Direction).m_Vector)[1];
  fVar6 = AP_F4((this->m_v4Direction).m_Vector)[2];
  fVar11 = AP_F4((this->m_v4Direction).m_Vector)[3];
  fVar4 = SQRT(fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6 + fVar11 * fVar11);
  if (2.0f < fVar4) {
    fVar10 = (fVar4 - 2.0f) * 0.022f;
  }
  MVar8 = maATan2(-AP_F4((this->m_v4Direction).m_Vector)[0],AP_F4((this->m_v4Direction).m_Vector)[2]);
  fVar6 = AP_F4((this->m_v4Direction).m_Vector)[0];
  fVar5 = AP_F4((this->m_v4Direction).m_Vector)[2];
  MVar9 = maATan2(AP_F4((this->m_v4Direction).m_Vector)[1],SQRT(fVar6 * fVar6 + fVar5 * fVar5));
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  if (fVar4 < 10.0f) {
    fVar4 = fVar4 * fVar2;
    fVar5 = 1.0f - fVar4;
    fVar6 = fVar5 * 0.2617994f;
    fVar10 = fVar10 * fVar4 + fVar5 * 0.05f;
    MVar9 = MVar9 * fVar4 + fVar5 * 1.5707964f;
    fVar5 = fVar5 * 6.2831855f;
    MVar8 = MVar8 * fVar4;
  }
  this->m_pSmoke->m_fParticlesYaw = MVar8;
  this->m_pSmoke->m_fParticlesYawVariation = fVar5;
  this->m_pSmoke->m_fParticlesPitch = MVar9;
  this->m_pSmoke->m_fParticlesPitchVariation = fVar6;
  this->m_pSmoke->m_fParticlesStartSpeed = fVar10;
  pCVar1 = this->m_pSmoke;
  fVar5 = AP_F4((this->m_v4Position).m_Vector)[1];
  fVar4 = AP_F4((this->m_v4Position).m_Vector)[2];
  pCVar1->m_vEmitterPosition[0].fX = AP_F4((this->m_v4Position).m_Vector)[0];
  pCVar1->m_vEmitterPosition[0].fZ = fVar4;
  pCVar1->m_vEmitterPosition[0].fY = fVar5;
  fVar5 = AP_F4((this->m_v4Position).m_Vector)[1];
  pCVar1 = this->m_pFire;
  fVar4 = AP_F4((this->m_v4Position).m_Vector)[0];
  pCVar1->m_vEmitterPosition[0].fZ = AP_F4((this->m_v4Position).m_Vector)[2];
  pCVar1->m_vEmitterPosition[0].fX = fVar4;
  pCVar1->m_vEmitterPosition[0].fY = fVar5 + -0.2f;
  return;
}

// 0x209e98 CSfxEngineSmoke::CSfxEngineSmoke
CSfxEngineSmoke::CSfxEngineSmoke(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
  CParticlesEmitter *pCVar1;
  
  this->m_fSmokeRatio = 0.0f;
  pCVar1 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxEngineSmoke.cpp",0x29));
  pCVar1 = new ((void *)(pCVar1)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0000)}, PARTICLES_SPRITE, 0x19);
  this->m_pSmoke = pCVar1;
  pCVar1 = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxEngineSmoke.cpp",0x2a));
  pCVar1 = new ((void *)(pCVar1)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0004)}, PARTICLES_SPRITE, 0x32);
  this->m_pFire = pCVar1;
  this->SetFixedParameters();
  this->uiUnavailable = 0x78;
}

// 0x209f48 CSfxEngineSmoke::~CSfxEngineSmoke
CSfxEngineSmoke::~CSfxEngineSmoke() {
  if (this->m_pFire != nullptr) {
    delete ((CParticlesEmitter *)(this->m_pFire));
    this->m_pFire = nullptr;
  }
  if (this->m_pSmoke != nullptr) {
    delete ((CParticlesEmitter *)(this->m_pSmoke));
    this->m_pSmoke = nullptr;
  }
  return;
}

// 0x209fb8 CSfxEngineSmoke::Step
void CSfxEngineSmoke::Step() {
  this->m_pSmoke->m_fEmitterGameTime = this->m_pSmoke->m_fEmitterGameTime + 0.5f;
  this->m_pFire->m_fEmitterGameTime = this->m_pFire->m_fEmitterGameTime + 0.5f;
  if (this->uiUnavailable != 0) {
    this->uiUnavailable = this->uiUnavailable - 1;
  }
  return;
}

// 0x209ff8 CSfxEngineSmoke::Draw
void CSfxEngineSmoke::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction) {
	// PS2: variable parameters first, then both emitters are drawn with a zeroed substance word each
	this->SetVariableParameters();
	uint uiSubstance0 = 0;
	this->m_pSmoke->Draw(pViewport, fDrawTimeFraction, uiSubstance0);
	uint uiSubstance1 = 0;
	this->m_pFire->Draw(pViewport, fDrawTimeFraction, uiSubstance1);
}

// 0x20a068 CSfxEngineSmoke::Reset
void CSfxEngineSmoke::Reset() {
  ((CParticlesEmitter *)(this->m_pSmoke))->Reset();
  ((CParticlesEmitter *)(this->m_pFire))->Reset();
  this->uiUnavailable = 0x78;
  return;
}

// 0x20a0a0 CSfxEngineSmoke::GetActiveParticleNumber
unsigned int CSfxEngineSmoke::GetActiveParticleNumber() {
  return this->m_pSmoke->m_uiParticlesCurrentNumber + this->m_pFire->m_uiParticlesCurrentNumber;
}

