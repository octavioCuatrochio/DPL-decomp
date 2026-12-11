// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/SFXSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/SFXSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x220938 SFXSoundManager::Step
void SFXSoundManager::Step(struct MAv4 unused0, uint32 loadBalanceFrame) {
	// locals in the PS2 build (incl. inlined callees):
	// TEffectInstanceChain &chain;
	// struct const_iterator_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ i;
	// struct link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *elem;
	// struct SParticleSound *pEffect;
	// struct SChannel *pChannel;
	if (loadBalanceFrame == 0) {
		TEffectInstanceChain &chain = ((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->GetEffectDrawChain();
		link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *elem = chain.m_next;
		while (elem != &chain) {
			CParticleEffectInstance *inst = static_cast<CParticleEffectInstance *>(elem);
			if (inst->IsAlive()) {
				SParticleSound *pEffect = FindEffect(inst->GetType());
				if (pEffect != nullptr) {
					SChannel *pChannel = FindChannel(pEffect->type, inst->GetPosition());
					if (pChannel != nullptr && pChannel->bUpdated == false) {
						if (pChannel->cSound.m_piChannel.m_pPointer == nullptr) {
							int bank = pEffect->iBank;
							int sample = pEffect->iSample;
							float volume = inst->GetIntensity() * 0.01f;
							volume = volume * (float)(int)pEffect->iVolume;
							pChannel->cSound.Trigger(bank, sample, pEffect->fPitch, volume, inst->GetPosition());
							pChannel->bUpdated = true;
						} else {
							pChannel->cSound.m_pos = inst->GetPosition();
							float intensity = inst->GetIntensity();
							float volume = intensity * 0.01f * (float)(int)pEffect->iVolume;
							if (pChannel->cSound.m_piChannel.m_pPointer != nullptr) {
								pChannel->cSound.m_piChannel.m_pPointer->SetVolume(volume);
							}
							pChannel->bUpdated = true;
						}
					}
				}
			}
			elem = inst->m_next;
		}
	} else if (loadBalanceFrame == 1) {
		for (int i = 0; i < 4; i++) {
			if (m_cSounds[i].bUpdated == false) {
				m_cSounds[i].cSound.Stop();
			} else {
				m_cSounds[i].bUpdated = false;
			}
		}
	}
}

// 0x220b38 SFXSoundManager::FindChannel
struct SChannel *SFXSoundManager::FindChannel(uint type, MAv4ref position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SChannel *pFree;
	// struct MAv4 pos;
	// MAreal result;
	SChannel *pFree = nullptr;
	MAv4 pos;
	for (int i = 0; i < 4; i++) {
		SChannel &c = m_cSounds[i];
		if (c.cSound.m_piChannel.m_pPointer == nullptr) {
			c.type = 0;
			pFree = &c;
			c.bUpdated = false;
		} else if (c.type == type) {
			float dx = AP_F4(c.cSound.m_pos.m_Vector)[0] - AP_F4(position.m_Vector)[0];
			float dz = AP_F4(c.cSound.m_pos.m_Vector)[2] - AP_F4(position.m_Vector)[2];
			float dw = AP_F4(c.cSound.m_pos.m_Vector)[3] - AP_F4(position.m_Vector)[3];
			float sum = dx * dx + 0.0f; // y lane of the difference is cleared (asm 0x220b7c)
			sum = sum + dz * dz;
			sum = sum + dw * dw;
			// PS2 FPU: sqrt of a negative gives sqrt(|x|); the sum of squares is never negative
			if (sqrtf(sum) < 2.5f) {
				return &c;
			}
		}
	}
	if (pFree != nullptr) {
		pFree->type = type;
	}
	return pFree;
}

// 0x220be8 SFXSoundManager::SFXSoundManager
SFXSoundManager::SFXSoundManager() {
  SFXSoundManager *pSVar1;
  COneTimeSound *this_00;
  int iVar2;
  
  this_00 = &this->m_cSounds[0].cSound;
  iVar2 = 3;
  pSVar1 = this;
  do {
    iVar2 = iVar2 + -1;
    new ((void *)(this_00)) COneTimeSound();
    this_00 = (COneTimeSound *)&this_00[1].m_vel;
    pSVar1->m_cSounds[0].type = 0;
    pSVar1->m_cSounds[0].bUpdated = false;
    pSVar1 = (SFXSoundManager *)(pSVar1->m_cSounds + 1);
  } while (iVar2 != -1);
  this->m_bInitialised = false;
}

// 0x220c60 SFXSoundManager::~SFXSoundManager
SFXSoundManager::~SFXSoundManager() {
  SChannel *pSVar1;
  SChannel *pSVar2;
  
  if ((this != nullptr) && (pSVar2 = (SChannel *)&this->m_pEffects, this != (SFXSoundManager *)pSVar2)) {
    pSVar1 = this->m_cSounds + 3;
    do {
      pSVar2 = pSVar2 + -1;
      ((COneTimeSound *)(&pSVar1->cSound))->~COneTimeSound();
      pSVar1 = (SChannel *)(&pSVar1->cSound + -2);
    } while (this != (SFXSoundManager *)pSVar2);
  }
  return;
}

// 0x220ce0 SFXSoundManager::Initialise
void SFXSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	if (pHeader == nullptr) {
		m_pEffects = nullptr;
		m_nEffects = 0;
	} else {
		SParticleSound *pEffects = (SParticleSound *)((char *)pHeader + pHeader->offsetParticleEffects);
		if (pHeader->offsetParticleEffects == 0) {
			pEffects = nullptr;
		}
		m_pEffects = pEffects;
		m_nEffects = pHeader->nParticleEffects;
	}
	m_bInitialised = true;
}

// 0x220d18 SFXSoundManager::Release
void SFXSoundManager::Release() {
  this->Silence();
  this->m_bInitialised = false;
  return;
}

// 0x220d40 SFXSoundManager::Silence
void SFXSoundManager::Silence() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  COneTimeSound *this_00;
  uint i;
  
  this_00 = &this->m_cSounds[0].cSound;
  i = 0;
  do {
    i = i + 1;
    this_00->Stop();
    this_00 = (COneTimeSound *)&this_00[1].m_vel;
  } while (i < 4);
  return;
}

// 0x220d88 SFXSoundManager::FindEffect
struct SParticleSound *SFXSoundManager::FindEffect(uint type) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  SParticleSound *pSVar1;
  SParticleSound *pSVar2;
  uint i;
  
  i = 0;
  if (this->m_nEffects != 0) {
    pSVar2 = this->m_pEffects;
    pSVar1 = pSVar2;
    do {
      i = i + 1;
      if (pSVar1->type == type) {
        return pSVar2;
      }
      pSVar1 = pSVar1 + 1;
      pSVar2 = pSVar2 + 1;
    } while (i < this->m_nEffects);
  }
  return nullptr;
}

