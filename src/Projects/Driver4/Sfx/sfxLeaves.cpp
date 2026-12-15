// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxLeaves.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxLeaves.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x20dfe8 CSfxLeaves::CSfxLeaves
CSfxLeaves::CSfxLeaves(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pDust;
  CParticlesEmitter *pDust;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  fVar2 = 0.0f;
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  this->m_pDust = (CParticlesEmitter *)0x0;
  pDust = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxLeaves.cpp",0x26));
  pDust = new ((void *)(pDust)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0009)}, PARTICLES_SPRITE, 0x14);
  (pDust->m_vEmitterPositionVariation).fX = 0.0001f;
  pDust->m_fParticlesYaw = 0.2617994f;
  pDust->m_fParticlesYawVariation = 0.17453292f;
  pDust->m_fParticlesPitch = 2.7052603f;
  pDust->m_fParticlesPitchVariation = 0.34906584f;
  (pDust->m_vParticlesAcceleration).fY = -0.00055555557f;
  pDust->m_fParticlesStartSpeed = 0.083333336f;
  pDust->m_fParticlesStartSpeedVariation = 0.016666668f;
  pDust->m_fParticlesEndSizeY = 0.7f;
  pDust->m_fParticlesEmittingRate = 0.041666668f;
  pDust->m_fParticlesEmittingRateVariation = 0.020833334f;
  pDust->m_fParticlesLife = 240.0f;
  pDust->m_fParticlesLifeVariation = 60.0f;
  pDust->m_fParticlesStartColorVariationA = ';';
  pDust->m_fParticlesEndColorB = 0xff;
  pDust->m_fParticlesEndColorA = 0xf9;
  pDust->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pDust->m_vEmitterPositionVariation).fZ = 0.0001f;
  (pDust->m_vEmitterPositionVariation).fY = 0.0001f;
  (pDust->m_vParticlesAcceleration).fX = 0.0f;
  (pDust->m_vParticlesAcceleration).fZ = 0.0f;
  pDust->m_fParticlesEndSpeed = 0.0f;
  pDust->m_fParticlesEndSpeedVariation = 0.0f;
  pDust->m_fParticlesStartSizeX = 0.7f;
  pDust->m_fParticlesStartSizeY = 0.7f;
  pDust->m_fParticlesEndSizeX = 0.7f;
  pDust->m_fParticlesStartColorR = 0xff;
  pDust->m_fParticlesStartColorG = 0xff;
  pDust->m_fParticlesStartColorB = 0xff;
  pDust->m_fParticlesStartColorA = 0xf9;
  pDust->m_fParticlesStartColorVariationRGB = '\x13';
  pDust->m_fParticlesEndColorR = 0xff;
  pDust->m_fParticlesEndColorG = 0xff;
  pDust->m_fParticlesEndColorVariationRGB = '\x13';
  pDust->m_fParticlesEndColorVariationA = '\0';
  this->m_pDust = pDust;
  AP_F4((this->m_v4Velocity).m_Vector)[0] = fVar2 - fVar2;
  AP_F4((this->m_v4Velocity).m_Vector)[1] = fVar3 - fVar3;
  AP_F4((this->m_v4Velocity).m_Vector)[2] = fVar4 - fVar4;
  AP_F4((this->m_v4Velocity).m_Vector)[3] = fVar5 - fVar5;
  AP_F4((this->m_v4Direction).m_Vector)[0] = fVar2 - fVar2;
  AP_F4((this->m_v4Direction).m_Vector)[1] = fVar3 - fVar3;
  AP_F4((this->m_v4Direction).m_Vector)[2] = fVar4 - fVar4;
  AP_F4((this->m_v4Direction).m_Vector)[3] = fVar5 - fVar5;
  this->uiUnavailable = 0x78;
}

// 0x20e1a8 CSfxLeaves::Step
void CSfxLeaves::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fLength;
	// struct MAv4 &rhs;
	// MAreal result;
	// float fEmissionRateVar;
  CParticlesEmitter *pDust;
  MAreal MVar2;
  float fVar3;
  float v4Velocity_y;
  float v4Velocity_z;
  float v4Velocity_w;
  
  MVar2 = maATan2(-AP_F4((this->m_v4Direction).m_Vector)[0],AP_F4((this->m_v4Direction).m_Vector)[2]);
  this->m_pDust->m_fParticlesYaw = MVar2;
  this->m_pDust->m_fParticlesYawVariation = 1.7453293f;
  fVar3 = AP_F4((this->m_v4Velocity).m_Vector)[0];
  v4Velocity_y = AP_F4((this->m_v4Velocity).m_Vector)[1];
  v4Velocity_z = AP_F4((this->m_v4Velocity).m_Vector)[2];
  v4Velocity_w = AP_F4((this->m_v4Velocity).m_Vector)[3];
  fVar3 = SQRT(fVar3 * fVar3 + v4Velocity_y * v4Velocity_y + v4Velocity_z * v4Velocity_z + v4Velocity_w * v4Velocity_w);
  if ((6.0f <= fVar3) || (fVar3 <= -6.0f)) {
    this->m_pDust->m_fParticlesStartSpeed = fVar3 * 0.004166667f;
    this->m_pDust->m_fParticlesEmittingRate = fVar3 * 0.008333334f;
    this->m_pDust->m_fParticlesEmittingRateVariation = fVar3 * 0.5f * 0.012500001f;
  }
  else {
    this->m_pDust->m_fParticlesEmittingRate = 0.0f;
    this->m_pDust->m_fParticlesEmittingRateVariation = 0.0f;
  }
  this->m_pDust->m_fParticlesPitch = 1.7453293f;
  this->m_pDust->m_fParticlesPitchVariation = 0.87266463f;
  pDust = this->m_pDust;
  (pDust->m_vParticlesAcceleration).fY = -0.00055555557f;
  (pDust->m_vParticlesAcceleration).fZ = 0.0f;
  (pDust->m_vParticlesAcceleration).fX = 0.0f;
  this->m_pDust->m_fParticlesStartSpeedVariation = 0.0f;
  this->m_pDust->m_fParticlesEndSpeed = 0.0f;
  this->m_pDust->m_fParticlesEndSpeedVariation = 0.0f;
  this->m_pDust->m_fParticlesStartSizeX = 1.0f;
  this->m_pDust->m_fParticlesStartSizeY = 1.0f;
  this->m_pDust->m_fParticlesStartSizeVariationX = 0.4f;
  this->m_pDust->m_fParticlesStartSizeVariationY = 0.4f;
  this->m_pDust->m_fParticlesEndSizeX = 1.0f;
  this->m_pDust->m_fParticlesEndSizeY = 1.0f;
  this->m_pDust->m_fParticlesEndSizeVariationX = 0.4f;
  this->m_pDust->m_fParticlesEndSizeVariationY = 0.4f;
  this->m_pDust->m_fParticlesLife = 60.0f;
  this->m_pDust->m_fParticlesLifeVariation = 0.0f;
  this->m_pDust->m_fParticlesStartColorA = 0xff;
  this->m_pDust->m_fParticlesStartColorVariationA = '\0';
  this->m_pDust->m_fParticlesEndColorA = 0xff;
  this->m_pDust->m_fParticlesEndColorVariationA = '\0';
  this->m_pDust->m_fEmitterGameTime = this->m_pDust->m_fEmitterGameTime + 0.5f;
  if (this->uiUnavailable != 0) {
    this->uiUnavailable = this->uiUnavailable - 1;
  }
  return;
}

// 0x20e3c8 CSfxLeaves::StartEmittingLeaves
void CSfxLeaves::StartEmittingLeaves() {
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
  this->m_pDust->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar1->m_Vector)[0] * 255.0f);
  this->m_pDust->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar2 * 255.0f);
  this->m_pDust->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar3 * 255.0f);
  this->m_pDust->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_pDust->m_bEmitterIsEmitting = true;
  return;
}

// 0x20e470 CSfxLeaves::~CSfxLeaves
CSfxLeaves::~CSfxLeaves() {
  if (this->m_pDust != nullptr) {
    delete ((CParticlesEmitter *)(this->m_pDust));
    this->m_pDust = nullptr;
  }
  return;
}

// 0x20e4c8 CSfxLeaves::SetWheelPosition
void CSfxLeaves::SetWheelPosition(float fPositionX, float fPositionY, float fPositionZ) {
  CParticlesEmitter *pDust;
  
  pDust = this->m_pDust;
  pDust->m_vEmitterPosition[0].fZ = fPositionZ;
  pDust->m_vEmitterPosition[0].fX = fPositionX;
  pDust->m_vEmitterPosition[0].fY = fPositionY;
  return;
}

// 0x20e4e0 CSfxLeaves::SetVelocity
void CSfxLeaves::SetVelocity(MAv4ref v4Velocity) {
  AP_COPY4((this->m_v4Velocity).m_Vector, v4Velocity.m_Vector);
  return;
}

// 0x20e4e8 CSfxLeaves::SetDirection
void CSfxLeaves::SetDirection(MAv4ref v4Dir) {
  AP_SET4((this->m_v4Direction).m_Vector, 0.0f - AP_F4(v4Dir.m_Vector)[0], 0.0f - AP_F4(v4Dir.m_Vector)[1], 0.0f - AP_F4(v4Dir.m_Vector)[2], (1.0f - AP_F4(v4Dir.m_Vector)[3]) - 1.0f);
  return;
}

// 0x20e508 CSfxLeaves::Draw
void CSfxLeaves::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction) {
  uint auStack_20 [4];
  
  auStack_20[0] = 0;
  ((CParticlesEmitter *)(this->m_pDust))->CParticlesEmitter::Draw(pViewport, fDrawTimeFraction, (auStack_20)[0]);
  return;
}

// 0x20e530 CSfxLeaves::Reset
void CSfxLeaves::Reset() {
  ((CParticlesEmitter *)(this->m_pDust))->Reset();
  this->uiUnavailable = 0x78;
  return;
}

