// STATUS: PORTED untested: 0x208e98(PS2 crashes on all random inputs; reviewed against asm: field stores match)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/sfxDebrisGlass.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxDebrisGlass.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x208e98 CSfxDebrisGlass::CSfxDebrisGlass
CSfxDebrisGlass::CSfxDebrisGlass(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pDebris;
  CParticlesEmitter *pDebris;
  
  pDebris = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxDebrisGlass.cpp",0x22));
  pDebris = new ((void *)(pDebris)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0006)}, PARTICLES_SPRITE, 0x14);
  pDebris->m_tEmitterType = PARTICLES_EMITTER_QUAD;
  (pDebris->m_vParticlesAcceleration).fY = -0.001f;
  pDebris->m_fParticlesPitchVariation = 1.0471976f;
  pDebris->m_fParticlesStartSpeed = 0.02f;
  pDebris->m_fParticlesStartSpeedVariation = 0.001f;
  pDebris->m_fParticlesEndSpeed = 0.005f;
  pDebris->m_fParticlesEndSpeedVariation = 0.0005f;
  pDebris->m_fParticlesStartSizeY = 0.07f;
  pDebris->m_fParticlesStartSizeVariationXY = 0.05f;
  pDebris->m_fParticlesStartColorG = 199;
  pDebris->m_fParticlesStartColorB = 0xcc;
  pDebris->m_fParticlesStartColorA = ';';
  pDebris->m_bParticlesEndColorEqualStartColor = true;
  pDebris->m_fParticlesEmittingRate = 20.0f;
  pDebris->m_fParticlesLife = 35.0f;
  pDebris->m_fParticlesLifeVariation = 10.0f;
  (pDebris->m_vParticlesAcceleration).fX = 0.0f;
  (pDebris->m_vParticlesAcceleration).fZ = 0.0f;
  pDebris->m_fParticlesYawVariation = 1.0471976f;
  pDebris->m_bParticlesEndSizeEqualStartSize = true;
  pDebris->m_fParticlesStartSizeX = 0.07f;
  pDebris->m_fParticlesStartColorR = 199;
  this->m_Debris = pDebris;
  this->m_iFrameCounter = 0;
  this->m_bRunning = false;
}

// 0x208ff0 CSfxDebrisGlass::~CSfxDebrisGlass
CSfxDebrisGlass::~CSfxDebrisGlass() {
  if (this->m_Debris != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Debris));
    this->m_Debris = nullptr;
  }
  return;
}

// 0x209050 CSfxDebrisGlass::SetDebrisVelocity
void CSfxDebrisGlass::SetDebrisVelocity(float fVelocity) {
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
  this->m_Debris->m_fParticlesYawVariation = fVar1;
  this->m_Debris->m_fParticlesPitchVariation = fVar1;
  this->m_Debris->m_fParticlesStartSpeed = fVar2;
  this->m_Debris->m_fParticlesStartSpeedVariation = fVar2 * 0.05f;
  this->m_Debris->m_fParticlesEndSpeed = fVar2 * 0.25f;
  this->m_Debris->m_fParticlesEndSpeedVariation = fVar2 * 0.25f * 0.01f;
  return;
}

// 0x209110 CSfxDebrisGlass::Booom
bool CSfxDebrisGlass::Booom(float fPosition1X, float fPosition1Y, float fPosition1Z, float fPosition2X, float fPosition2Y, float fPosition2Z, float fPosition3X, float fPosition3Y, float fPosition3Z, float fPosition4X, float fPosition4Y, float fPosition4Z, float fDirectionX, float fDirectionY, float fDirectionZ) {
	// locals in the PS2 build (incl. inlined callees):
	// float fPosition3Z;
	// float fPosition4X;
	// float fPosition4Y;
	// float fPosition4Z;
	// float fDirectionX;
	// float fDirectionY;
	// struct MAv4 vColor;
	// float fPitch;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
	// float fPosition0X;
	// float fPosition0Y;
	// float fPosition0Z;
	// float fPosition1X;
	// float fPosition1Y;
	// float fPosition1Z;
	// float fPosition2X;
	// float fPosition2Y;
	// float fPosition2Z;
	// float fPosition3X;
	// float fPosition3Y;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// float ParticlesPitch;
	if (this->m_bRunning != false) {
		return false;
	}
	MAv4 colour = ((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->GetParticleColour();
	float r = AP_F4(colour.m_Vector)[0];
	float g = AP_F4(colour.m_Vector)[1];
	float b = AP_F4(colour.m_Vector)[2];
	float a = AP_F4(colour.m_Vector)[3];
	this->m_Debris->m_fParticlesBrightnessR = (tParticlesColourType)(int)(r * 255.0f);
	this->m_Debris->m_fParticlesBrightnessG = (tParticlesColourType)(int)(g * 255.0f);
	this->m_Debris->m_fParticlesBrightnessB = (tParticlesColourType)(int)(b * 255.0f);
	this->m_Debris->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(a * 255.0f);
	CParticlesEmitter *pEmitter = this->m_Debris;
	pEmitter->m_vEmitterPosition[0].fX = fPosition1X;
	pEmitter->m_vEmitterPosition[0].fY = fPosition1Y;
	pEmitter->m_vEmitterPosition[0].fZ = fPosition1Z;
	pEmitter->m_vEmitterPosition[1].fX = fPosition2X;
	pEmitter->m_vEmitterPosition[1].fY = fPosition2Y;
	pEmitter->m_vEmitterPosition[1].fZ = fPosition2Z;
	pEmitter->m_vEmitterPosition[2].fX = fPosition3X;
	pEmitter->m_vEmitterPosition[2].fY = fPosition3Y;
	pEmitter->m_vEmitterPosition[3].fZ = fPosition4Z;
	pEmitter->m_vEmitterPosition[2].fZ = fPosition3Z;
	pEmitter->m_vEmitterPosition[3].fX = fPosition4X;
	pEmitter->m_vEmitterPosition[3].fY = fPosition4Y;
	float fPitch;
	if (fDirectionY < 0.0f) {
		float x = -fDirectionY;
		float root = x < 1.0f ? sqrtf(1.0f - x) : sqrtf(x - 1.0f);  // PS2 FPU: sqrt of a negative = sqrt(|x|)
		fPitch = (((x * -0.0187293f + 0.074261f) * x - 0.2121144f) * x + 1.5707288f) * root - 1.5707964f;
	} else {
		float root = fDirectionY <= 1.0f ? sqrtf(1.0f - fDirectionY) : sqrtf(fDirectionY - 1.0f);
		fPitch = 1.5707964f - (((fDirectionY * -0.0187293f + 0.074261f) * fDirectionY - 0.2121144f) * fDirectionY + 1.5707288f) * root;
	}
	MAreal fYaw = maATan2(-fDirectionX, fDirectionZ);
	this->m_Debris->m_fParticlesYaw = fYaw;
	this->m_Debris->m_fParticlesPitch = fPitch;
	this->m_bRunning = true;
	return true;
}

// 0x209388 CSfxDebrisGlass::Step
void CSfxDebrisGlass::Step() {
  int iVar1;
  
  if (this->m_bRunning != true) {
    return;
  }
  iVar1 = this->m_iFrameCounter;
  if (iVar1 == 0x28) {
    this->m_Debris->m_bEmitterIsEmitting = false;
  }
  else if (iVar1 < 0x29) {
    if (iVar1 != 0) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_002093ec;
    }
    this->m_Debris->m_bEmitterIsEmitting = true;
  }
  else {
    if (iVar1 != 400) {
      iVar1 = this->m_iFrameCounter;
      goto LAB_002093ec;
    }
    this->m_bRunning = false;
    this->m_iFrameCounter = -1;
  }
  iVar1 = this->m_iFrameCounter;
LAB_002093ec:
  this->m_iFrameCounter = iVar1 + 1;
  this->m_Debris->m_fEmitterGameTime = this->m_Debris->m_fEmitterGameTime + 0.5f;
  return;
}

