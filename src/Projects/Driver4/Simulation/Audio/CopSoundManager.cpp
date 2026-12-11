// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Audio/CopSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/CopSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21d848 CCopSoundManager::~CCopSoundManager
CCopSoundManager::~CCopSoundManager() {

  return;
}

// 0x21d898 CCopSoundManager::Initialise
void CCopSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	// PS2: header = the SCopSounds block after the game sound header (none if the offset is 0);
	// when the era is 1 the block is skipped by one entry; then the six banks listed are loaded
	SCopSounds *pSVar1 = 0;
	if (pHeader != 0) {
		pSVar1 = (SCopSounds *)((char *)&pHeader->headerID + (int32_t)pHeader->offsetCopSounds); // 32-bit wrapping pointer add
		if (pHeader->offsetCopSounds == 0) {
			pSVar1 = 0;
		}
	}
	this->m_pHeader = pSVar1;
	if (pSVar1 != 0) {
		long lVar3 = ((CInitialisationData *)(_7hamster_g_aSingletons[ESingletonType_InitialisationData]))->GetEra();
		int iVar5 = 0;
		if (lVar3 == 1) {
			this->m_pHeader = this->m_pHeader + 1;
		}
		int iVar4 = 5;
		pSVar1 = this->m_pHeader;
		while (true) {
			iVar4 = iVar4 - 1;
			short *psVar2 = (short *)((char *)pSVar1->iBank + iVar5);
			iVar5 = iVar5 + 2;
			this->LoadBank((int)*psVar2);
			if (iVar4 < 0) {
				break;
			}
			pSVar1 = this->m_pHeader;
		}
	}
	this->m_nSpeechList = 0;
	this->m_bInitialised = true;
	this->m_iSpeechIndex = 0;
}

// 0x21d950 CCopSoundManager::Release
void CCopSoundManager::Release() {
	// PS2: if there is a header, stop the channel and unload the six banks listed in iBank, then drop the header;
	// always clears m_bInitialised
	if (this->m_pHeader != 0) {
		int iVar4 = 0;
		this->m_cChannel.Stop();
		int iVar3 = 5;
		SCopSounds *pSVar1 = this->m_pHeader;
		while (true) {
			iVar3 = iVar3 - 1;
			short *psVar2 = (short *)((char *)pSVar1->iBank + iVar4);
			iVar4 = iVar4 + 2;
			this->UnloadBank((int)*psVar2);
			if (iVar3 < 0) {
				break;
			}
			pSVar1 = this->m_pHeader;
		}
		this->m_pHeader = 0;
	}
	this->m_bInitialised = false;
}

// 0x21d9c8 CCopSoundManager::Step
void CCopSoundManager::Step(uint32 loadBalanceFrame) {
	int bank;
	int sample;
	int volume;
	if (loadBalanceFrame == 1 && this->m_pHeader != 0 && this->m_iSpeechIndex < this->m_nSpeechList &&
	    this->m_cChannel.m_piChannel.m_pPointer == 0) {
		int index = this->m_iSpeechIndex;
		this->m_iSpeechIndex = index + 1;
		this->GetSample(this->m_eSpeechList[index], bank, sample, volume);
		if (-1 < bank && -1 < sample && 0 < volume) {
			this->m_cChannel.Trigger(bank, sample, 1.0f, (float)volume * 0.01f);
		}
	}
}

// 0x21da80 CCopSoundManager::Silence
void CCopSoundManager::Silence() {
  this->m_nSpeechList = 0;
  this->m_iSpeechIndex = 0;
  ((COneTimeSound *)(&this->m_cChannel))->Stop();
  return;
}

// 0x21daa8 CCopSoundManager::TriggerSpeech
void CCopSoundManager::TriggerSpeech(ECopSpeech *pSampleList, int nSamples) {
	// locals in the PS2 build (incl. inlined callees):
	// int bank;
	// int sample;
	// int volume;
	// int i;
  ECopSpeech EVar1;
  int i;
  ECopSpeech *pEVar3;
  int bank;
  int sample;
  int volume;
  
  if ((this->m_pHeader != (SCopSounds *)0x0) && (0 < nSamples)) {
    ((COneTimeSound *)(&this->m_cChannel))->COneTimeSound::Stop();
    this->m_iSpeechIndex = 0;
    this->m_nSpeechList = nSamples;
    if (0 < nSamples) {
      pEVar3 = this->m_eSpeechList;
      do {
        EVar1 = *pSampleList;
        nSamples = nSamples + -1;
        pSampleList = pSampleList + 1;
        *pEVar3 = EVar1;
        pEVar3 = pEVar3 + 1;
      } while (nSamples != 0);
    }
    i = this->m_iSpeechIndex;
    this->m_iSpeechIndex = i + 1;
    this->GetSample(this->m_eSpeechList[i], bank, sample, volume);
    if (((-1 < bank) && (-1 < sample)) && (0 < volume)) {
      ((COneTimeSound *)(&this->m_cChannel))->COneTimeSound::Trigger(bank, sample, 1.0f, (float)volume * 0.01f);
    }
  }
  return;
}

// 0x21dba8 CCopSoundManager::GetSample
void CCopSoundManager::GetSample(ECopSpeech eSample, int &bank, int &sample, int &volume) {
	if ((int)eSample < 0) {
		bank = -1;
		sample = -1;
		volume = 0;
		return;
	}
	bank = this->m_pHeader->iBank[(int)eSample >> 4];
	sample = (int)eSample & 0xf;
	volume = this->m_pHeader->iVolume;
}

// 0x21dbf8 CCopSoundManager::LoadBank
void CCopSoundManager::LoadBank(int bank) {
  if (-1 < bank) {
    ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->LoadBank(bank);
  }
  return;
}

// 0x21dc20 CCopSoundManager::UnloadBank
void CCopSoundManager::UnloadBank(int bank) {
  if (-1 < bank) {
    ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->UnloadBank(bank);
  }
  return;
}

