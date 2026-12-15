// STATUS: PORTED untested: 0x2080c8(ctor: PS2 crashes on random input; reviewed by hand). PS2 FPU: sqrt.s of a negative = sqrt(|x|)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxBulletShell.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxBulletShell.cpp
#include "dpl.h"
#include <cmath>
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2080c8 CSfxBulletShell::CSfxBulletShell
CSfxBulletShell::CSfxBulletShell(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CParticlesEmitter *pShells;
  CParticlesEmitter *pShells;
  
  pShells = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxBulletShell.cpp",0x26));
  pShells = new ((void *)(pShells)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0007)}, PARTICLES_SPRITE, 10);
  (pShells->m_vParticlesAcceleration).fY = -0.002f;
  pShells->m_fParticlesPitchVariation = 0.34906584f;
  pShells->m_fParticlesStartSpeed = 0.05f;
  pShells->m_fParticlesStartSpeedVariation = 0.01f;
  pShells->m_fParticlesEndSpeed = 0.025f;
  pShells->m_fParticlesEndSpeedVariation = 0.0025f;
  pShells->m_fParticlesStartSizeY = 0.04f;
  pShells->m_fParticlesStartColorB = 199;
  pShells->m_fParticlesStartColorA = 0xfe;
  pShells->m_bParticlesEndColorEqualStartColor = true;
  pShells->m_fParticlesLife = 60.0f;
  pShells->m_tEmitterType = PARTICLES_EMITTER_POINT;
  (pShells->m_vParticlesAcceleration).fX = 0.0f;
  (pShells->m_vParticlesAcceleration).fZ = 0.0f;
  pShells->m_fParticlesYawVariation = 0.34906584f;
  pShells->m_bParticlesEndSizeEqualStartSize = true;
  pShells->m_fParticlesStartSizeX = 0.04f;
  pShells->m_fParticlesStartColorR = 199;
  pShells->m_fParticlesStartColorG = 199;
  this->m_Shells = pShells;
}

// 0x2081e8 CSfxBulletShell::Booom
bool CSfxBulletShell::Booom(float fPositionX, float fPositionY, float fPositionZ, float fDirectionX, float fDirectionY, float fDirectionZ) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vColor;
	// float fPitch;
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
	// float ParticlesPitch;
  CParticlesEmitter *pCVar1;
  MAv4 *pMVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAreal MVar6;
  
  MAv4 &__rv14f935 = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetParticleColour());
  pMVar2 = &__rv14f935;
  fVar3 = AP_F4(pMVar2->m_Vector)[1];
  fVar4 = AP_F4(pMVar2->m_Vector)[2];
  fVar5 = AP_F4(pMVar2->m_Vector)[3];
  this->m_Shells->m_fParticlesBrightnessR =
       (tParticlesColourType)(int)(AP_F4(pMVar2->m_Vector)[0] * 255.0f);
  this->m_Shells->m_fParticlesBrightnessG = (tParticlesColourType)(int)(fVar3 * 255.0f);
  this->m_Shells->m_fParticlesBrightnessB = (tParticlesColourType)(int)(fVar4 * 255.0f);
  this->m_Shells->m_fParticlesBrightnessRGB = (tParticlesColourType)(int)(fVar5 * 255.0f);
  pCVar1 = this->m_Shells;
  pCVar1->m_vEmitterPosition[0].fZ = fPositionZ;
  pCVar1->m_vEmitterPosition[0].fX = fPositionX;
  pCVar1->m_vEmitterPosition[0].fY = fPositionY;
  this->m_Shells->m_bEmitterIsEmitting = true;
  if (fDirectionY < 0.0f) {
    fVar3 = -fDirectionY;
    fVar3 = (((fVar3 * -0.0187293f + 0.074261f) * fVar3 - 0.2121144f) * fVar3 + 1.5707288f) *
            sqrtf(fabsf(1.0f - fVar3)) - 1.5707964f;
  }
  else {
    fVar3 = 1.5707964f -
            (((fDirectionY * -0.0187293f + 0.074261f) * fDirectionY - 0.2121144f) * fDirectionY + 1.5707288f) * sqrtf(fabsf(1.0f - fDirectionY));
  }
  MVar6 = maATan2(-fDirectionX,fDirectionZ);
  this->m_Shells->m_fParticlesYaw = MVar6;
  this->m_Shells->m_fParticlesPitch = fVar3;
  this->m_Shells->m_fParticlesEmissionCounter = this->m_Shells->m_fParticlesEmissionCounter + 1.0f;
  return true;
}

// 0x208410 CSfxBulletShell::~CSfxBulletShell
CSfxBulletShell::~CSfxBulletShell() {
  if (this->m_Shells != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Shells));
    this->m_Shells = nullptr;
  }
  return;
}

// 0x208468 CSfxBulletShell::Draw
void CSfxBulletShell::Draw(struct CAutoPtr_IViewport_int_ pViewport, float fDrawTimeFraction) {
  uint auStack_20 [4];
  
  auStack_20[0] = 0;
  ((CParticlesEmitter *)(this->m_Shells))->CParticlesEmitter::Draw(pViewport, fDrawTimeFraction, (auStack_20)[0]);
  return;
}

