// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/sfxSeasparkles.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxSeasparkles.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x210a68 CSfxSeaSparkles::CSfxSeaSparkles
CSfxSeaSparkles::CSfxSeaSparkles(struct CAutoPtr_IModelContainer_int_ pModelContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vSunColor;
	// struct CParticlesEmitter *pSparkles;
	// uint128_t t1;
	// uint128_t t2;
	// float fParticlesBrightnessR;
	// float fParticlesBrightnessG;
	// float fParticlesBrightnessB;
	// float fParticlesBrightnessRGB;
  CParticlesEmitter *pSparkles;
  
  ((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetSunMoonColour();
  pSparkles = (CParticlesEmitter *)(operator_new(sizeof(CParticlesEmitter),(char *)"z:/Projects/Driver4/Sfx/sfxSeasparkles.cpp",0x2a));
  pSparkles = new ((void *)(pSparkles)) CParticlesEmitter(pModelContainer, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0016)}, PARTICLES_SPRITE, 0x96);
  pSparkles->m_bParticlesEndColorEqualStartColor = true;
  pSparkles->m_bParticlesEndSizeEqualStartSize = true;
  pSparkles->m_tEmitterType = PARTICLES_EMITTER_QUAD;
  pSparkles->m_fParticlesStartColorA = 0xfe;
  pSparkles->m_fParticlesStartColorR = 0xfe;
  pSparkles->m_fParticlesStartColorG = 0xfe;
  pSparkles->m_fParticlesStartColorB = 0xfe;
  pSparkles->m_fParticlesStartSizeY = 0.4f;
  pSparkles->m_fParticlesStartSizeX = 0.4f;
  pSparkles->m_fParticlesBrightnessR = 0xff;
  pSparkles->m_fParticlesBrightnessG = 0xff;
  pSparkles->m_fParticlesBrightnessB = 0xff;
  pSparkles->m_fParticlesEmittingRate = 5.0f;
  pSparkles->m_fParticlesEmittingRateVariation = 0.5f;
  pSparkles->m_fParticlesLife = 30.0f;
  pSparkles->m_fParticlesLifeVariation = 3.0f;
  pSparkles->m_fParticlesBrightnessRGB = 0xff;
  this->m_Sparkles = pSparkles;
  this->uiUnavailable = 0x78;
}

// 0x210bc8 CSfxSeaSparkles::~CSfxSeaSparkles
CSfxSeaSparkles::~CSfxSeaSparkles() {
  if (this->m_Sparkles != nullptr) {
    delete ((CParticlesEmitter *)(this->m_Sparkles));
    this->m_Sparkles = nullptr;
  }
  return;
}

