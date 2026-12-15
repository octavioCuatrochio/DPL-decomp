// STATUS: PORTED untested: 0x211fb0(ctor: PS2 crashes on random input; reviewed by hand)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxSparks.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxSparks.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "vu0_math.h"
#include <cmath>
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x211fb0 CSfxSparks::CSfxSparks
CSfxSparks::CSfxSparks(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pSparks;
  CParticlesEmitter *pSparks;
  
  pSparks = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxSparks.cpp",0x2b));
  pSparks = new ((void *)(pSparks)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0002)}, PARTICLES_LINE, 100);
  (pSparks->m_vEmitterPositionVariation).fX = 0.025f;
  (pSparks->m_vParticlesAcceleration).fY = -0.0025f;
  pSparks->m_fParticlesPitchVariation = 0.7853982f;
  pSparks->m_fParticlesStartSpeed = 0.08f;
  pSparks->m_fParticlesEndSpeed = 0.06f;
  pSparks->m_fParticlesEndSpeedVariation = 0.02f;
  pSparks->m_fParticlesStartSizeVariationX = 3.0f;
  pSparks->m_fParticlesEndColorR = 0xef;
  pSparks->m_fParticlesEndColorG = 199;
  pSparks->m_fParticlesEndColorB = 0xa9;
  pSparks->m_fParticlesEndColorVariationRGB = '\x0e';
  pSparks->m_fParticlesLife = 10.0f;
  pSparks->m_fParticlesLifeVariation = 2.0f;
  pSparks->m_fParticlesEndColorA = 0xf9;
  pSparks->m_fParticlesYawVariation = 0.17453292f;
  pSparks->m_bEmitterIsBeingMovedExternally = true;
  pSparks->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pSparks->m_vEmitterPositionVariation).fZ = 0.025f;
  (pSparks->m_vEmitterPositionVariation).fY = 0.025f;
  (pSparks->m_vParticlesAcceleration).fX = 0.0f;
  (pSparks->m_vParticlesAcceleration).fZ = 0.0f;
  pSparks->m_fParticlesStartSpeedVariation = 0.02f;
  pSparks->m_fParticlesStartSizeX = 10.0f;
  pSparks->m_fParticlesStartColorR = 0xef;
  pSparks->m_fParticlesStartColorG = 199;
  pSparks->m_fParticlesStartColorB = 0xa9;
  pSparks->m_fParticlesStartColorVariationRGB = '\x0e';
  pSparks->m_fParticlesEmittingRate = 10.0f;
  pSparks->m_fParticlesEmittingRateVariation = 2.0f;
  pSparks->m_fParticlesStartColorA = '\0';
  this->m_Sparks = pSparks;
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
}

// 0x212120 CSfxSparks::Booom
bool CSfxSparks::Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ, float fStrenght) {
	// locals in the PS2 build (incl. inlined callees):
	// float fPitch;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
	// float ParticlesPitch;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 vel;
  CParticlesEmitter *pCVar1;
  bool bVar2;
  MAreal maATan22;
  float fVar4;
  
  if (this->m_bRunning == false) {
    if (fDirectionY < 0.0f) {
      fVar4 = -fDirectionY;
      fVar4 = (((fVar4 * -0.0187293f + 0.074261f) * fVar4 - 0.2121144f) * fVar4 + 1.5707288f) *
              sqrtf(fabsf(1.0f - fVar4)) - 1.5707964f;
    }
    else {
      fVar4 = 1.5707964f -
              (((fDirectionY * -0.0187293f + 0.074261f) * fDirectionY - 0.2121144f) * fDirectionY + 1.5707288f) * sqrtf(fabsf(1.0f - fDirectionY));
    }
    maATan22 = maATan2(-fDirectionX,fDirectionZ);
    pCVar1 = this->m_Sparks;
    pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
    pCVar1->m_vEmitterPosition[0].fX = fPositionX;
    pCVar1->m_vEmitterPosition[0].fY = fPositionY;
    bVar2 = true;
    this->m_Sparks->m_fParticlesYaw = maATan22;
    this->m_Sparks->m_fParticlesPitch = fVar4;
    this->m_Sparks->m_fParticlesStartSpeed = 0.025f;
    this->m_Sparks->m_fParticlesStartSpeedVariation = 0.0175f;
    this->m_Sparks->m_fParticlesEndSpeed = 0.025f;
    this->m_Sparks->m_fParticlesEndSpeedVariation = 0.0175f;
    this->m_Sparks->m_fParticlesEmittingRate = 2.5f;
    this->m_Sparks->m_fParticlesEmittingRateVariation = 0.5f;
    this->m_Sparks->m_fParticlesLife = 10.0f;
    pCVar1 = this->m_Sparks;
    (pCVar1->m_vEmitterVelocity).fX = 0.0f;
    (pCVar1->m_vEmitterVelocity).fY = 0.0f;
    pCVar1->m_bEmitterIsMoving = true;
    (pCVar1->m_vEmitterVelocity).fZ = 0.0f;
    this->m_Sparks->m_fParticlesYawVariation = 0.7853982f;
    this->m_bRunning = true;
    this->m_iLifeTime = 0x1e;
    this->m_iEmitTime = 0x14;
    this->m_iFrameCounter = 0;
  }
  else {
    bVar2 = false;
  }
  return bVar2;
}

// 0x212388 CSfxSparks::Scrape
void CSfxSparks::Scrape(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ, float fStrenght) {
	// locals in the PS2 build (incl. inlined callees):
	// float fPitch;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
	// float ParticlesPitch;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 vel;
  CParticlesEmitter *pCVar1;
  MAreal maATan22;
  float fVar3;
  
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
  pCVar1 = this->m_Sparks;
  pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
  pCVar1->m_vEmitterPosition[0].fX = fPositionX;
  pCVar1->m_vEmitterPosition[0].fY = fPositionY;
  this->m_Sparks->m_fParticlesYaw = maATan22;
  this->m_Sparks->m_fParticlesPitch = fVar3;
  this->m_Sparks->m_fParticlesStartSpeed = fStrenght * 0.05f;
  this->m_Sparks->m_fParticlesStartSpeedVariation = fStrenght * 0.035f;
  this->m_Sparks->m_fParticlesEndSpeed = fStrenght * 0.05f;
  this->m_Sparks->m_fParticlesEndSpeedVariation = fStrenght * 0.035f;
  this->m_Sparks->m_fParticlesEmittingRate = 5.0f;
  this->m_Sparks->m_fParticlesEmittingRateVariation = 1.0f;
  this->m_Sparks->m_fParticlesLife = 10.0f;
  pCVar1 = this->m_Sparks;
  (pCVar1->m_vEmitterVelocity).fX = 0.0f;
  (pCVar1->m_vEmitterVelocity).fY = 0.0f;
  pCVar1->m_bEmitterIsMoving = true;
  (pCVar1->m_vEmitterVelocity).fZ = 0.0f;
  this->m_Sparks->m_fParticlesYawVariation = 0.7853982f;
  this->m_bRunning = true;
  this->m_iLifeTime = 0x1e;
  this->m_iEmitTime = 5;
  this->m_iFrameCounter = 0;
  return;
}

// 0x2125d0 CSfxSparks::Scrape
void CSfxSparks::Scrape(struct MAv3 pos, struct MAv3 dir, struct MAv3 vel, float fStrenght) {
	// locals in the PS2 build (incl. inlined callees):
	// float fPitch;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
	// float ParticlesPitch;
	// MAreal s;
	// MAreal dummy;
	// struct MAv3 vel;
  CParticlesEmitter *pCVar1;
  float dir_x;
  float dir_z;
  MAreal maATan22;
  float fVar5;
  float fVar6;
  
  // VU0: vmul.xyzw; vaddy.x; vaddz.x; vrsqrt Q = 1 / sqrt(x); vmulq (every op truncates on the VU/FPU).
  float dx = AP_F4(dir.m_Vector)[0];
  float dy = AP_F4(dir.m_Vector)[1];
  float dz = AP_F4(dir.m_Vector)[2];
  float lenSq = vu0_add(vu0_add(vu0_mul(dx, dx), vu0_mul(dy, dy)), vu0_mul(dz, dz));
  float q = vu0_rsqrt(1.0f, lenSq);
  dir_x = vu0_mul(dx, q);
  fVar5 = vu0_mul(dy, q);
  dir_z = vu0_mul(dz, q);
  if (2.0f < fStrenght) {
    fStrenght = 2.0f;
  }
  {
    // PS2 FPU: every op truncates; sqrt.s of a negative takes sqrt(|x|)
    const float c1 = -0.0187293f, c2 = 0.074261f, c3 = 0.2121144f, c4 = 1.5707288f, c5 = 1.5707964f;
    float t = (fVar5 < 0.0f) ? -fVar5 : fVar5;
    float sq = vu0_t(__builtin_sqrt(__builtin_fabs((double)vu0_sub(1.0f, t))));
    float prod = vu0_mul(vu0_add(vu0_mul(vu0_sub(vu0_mul(vu0_add(vu0_mul(t, c1), c2), t), c3), t), c4), sq);
    fVar5 = (fVar5 < 0.0f) ? vu0_sub(prod, c5) : vu0_sub(c5, prod);
  }
  maATan22 = maATan2(dir_x, -dir_z);
  pCVar1 = this->m_Sparks;
  pCVar1->m_vEmitterPosition[0].fZ = AP_F4(pos.m_Vector)[2];
  pCVar1->m_vEmitterPosition[0].fX = AP_F4(pos.m_Vector)[0];
  pCVar1->m_vEmitterPosition[0].fY = AP_F4(pos.m_Vector)[1];
  this->m_Sparks->m_fParticlesYaw = maATan22;
  this->m_Sparks->m_fParticlesPitch = fVar5;
  this->m_Sparks->m_fParticlesLife = 20.0f;
  this->m_Sparks->m_fParticlesStartSpeed = fStrenght * 0.025f;
  this->m_Sparks->m_fParticlesStartSpeedVariation = 0.0125f;
  this->m_Sparks->m_fParticlesEndSpeed = fStrenght * 0.025f;
  this->m_Sparks->m_fParticlesEndSpeedVariation = 0.0125f;
  this->m_Sparks->m_fParticlesEmittingRate = fStrenght * 6.25f;
  this->m_Sparks->m_fParticlesEmittingRateVariation = 1.0f;
  this->m_Sparks->m_fParticlesYawVariation = 0.17453292f;
  pCVar1 = this->m_Sparks;
  (pCVar1->m_vEmitterVelocity).fX = AP_F4(vel.m_Vector)[0] * 0.008333334f;
  (pCVar1->m_vEmitterVelocity).fY = AP_F4(vel.m_Vector)[1] * 0.008333334f;
  (pCVar1->m_vEmitterVelocity).fZ = AP_F4(vel.m_Vector)[2] * 0.008333334f;
  pCVar1->m_bEmitterIsMoving = true;
  this->m_iLifeTime = 0x1e;
  this->m_bRunning = true;
  this->m_iEmitTime = 0x14;
  this->m_iFrameCounter = 0;
  return;
}

// 0x212870 CSfxSparks::~CSfxSparks
CSfxSparks::~CSfxSparks() {
  if (this->m_Sparks != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Sparks));
    this->m_Sparks = nullptr;
  }
  return;
}

// 0x2128c8 CSfxSparks::Step
void CSfxSparks::Step() {
  int iVar1;
  
  if (this->m_bRunning == true) {
    if (this->m_iFrameCounter == 0) {
      this->m_Sparks->m_bEmitterIsEmitting = true;
      iVar1 = this->m_iFrameCounter;
    }
    else {
      iVar1 = this->m_iFrameCounter;
    }
    if (iVar1 == this->m_iEmitTime) {
      this->m_Sparks->m_bEmitterIsEmitting = false;
      iVar1 = this->m_iFrameCounter;
    }
    else {
      iVar1 = this->m_iFrameCounter;
    }
    if (iVar1 == this->m_iLifeTime) {
      this->m_bRunning = false;
      this->m_iFrameCounter = -1;
      iVar1 = this->m_iFrameCounter;
    }
    else {
      iVar1 = this->m_iFrameCounter;
    }
    this->m_iFrameCounter = iVar1 + 1;
    this->m_Sparks->m_fEmitterGameTime = this->m_Sparks->m_fEmitterGameTime + 0.5f;
  }
  return;
}

