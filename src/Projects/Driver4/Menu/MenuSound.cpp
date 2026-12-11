// STATUS: PARTIAL all written. FAIL only on PC pointers passed through 32-bit ints (tester gap): PlaySample 0x1e7c70 SetCallback (PC fn pointer + wrapper address as int), Initialise 0x1e7e08 AddTask uParam = loaded data address truncated
// bucket: manual   PS2 file: Projects/Driver4/Menu/MenuSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/MenuSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x1e7b30 CMenuSound::~CMenuSound
CMenuSound::~CMenuSound() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int __in_chrg;
  int16 iVar1;
  C2DSoundWrapper *pCVar2;
  CMenuSound *pCVar3;
  CSoundChannel *pCVar4;
  CMusicSoundWrapper *pCVar5;
  C2DSoundWrapper *this_00;
  int iVar6;
  
  iVar6 = 4;

  pCVar5 = this->m_music;

  do {
    pCVar4 = (((C2DSoundWrapper *)(pCVar5 + -5))->m_piChannel).m_pPointer;
    if (pCVar4 == nullptr) {
      pCVar4 = (pCVar5->m_piChannel).m_pPointer;
    }
    else {
      pCVar4->Release();
      (((C2DSoundWrapper *)(pCVar5 + -5))->m_piChannel).m_pPointer = nullptr;
      pCVar4 = (pCVar5->m_piChannel).m_pPointer;
    }
    iVar6 = iVar6 + -1;
    if (pCVar4 != nullptr) {
      pCVar4->Release();
      (pCVar5->m_piChannel).m_pPointer = nullptr;
    }
    pCVar5 = pCVar5 + 1;
  } while (-1 < iVar6);
  iVar1 = (this->m_info).iBank;
  if (-1 < (short)iVar1) {
    ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->UnloadBank((int)(short)iVar1);
  }
  pCVar5 = this->m_music;
  if ((this != (CMenuSound *)0xffffffd4) && (pCVar3 = this, (CMenuSound *)pCVar5 != this + 1)) {
    for (; ((CMusicSoundWrapper *)(pCVar3->m_music + 4))->Stop(), pCVar5 != pCVar3->m_music + 4; pCVar3 = (CMenuSound *)(pCVar3[-1].m_music + 4)) {
    }
  }
  if ((this != (CMenuSound *)0xffffffe8) && (this->m_sound != (C2DSoundWrapper *)pCVar5)) {
    pCVar2 = this->m_sound;
    do {
      this_00 = pCVar2 + 4;
      this_00->Stop();
      pCVar2 = pCVar2 + -1;
    } while (this->m_sound != this_00);
  }

  return;
}

// 0x1e7c70 CMenuSound::PlaySample
void CMenuSound::PlaySample(EMenuSample sample, bool bUseMusicVol) {
	// locals in the PS2 build (incl. inlined callees):
	// int8 s;
	// int i;
	// int sample;
	if ((int16)this->m_info.iBank < 0) {
		return;
	}
	long sampleId;
	if (sample == EMenuSample_Accept) {
		sampleId = (long)this->m_info.iAcceptSample;
	} else if ((int)sample < 2) {
		if (sample != EMenuSample_Move) {
			return;
		}
		sampleId = (long)this->m_info.iMoveSample;
	} else {
		if (sample != EMenuSample_Cancel) {
			return;
		}
		sampleId = (long)this->m_info.iCancelSample;
	}
	if (-1 < sampleId) {
		CSound *sound = (CSound *)_7hamster_g_aSingletons[0x1c];
		if (bUseMusicVol) {
			for (int i = 0; i < 5; i++) {
				CMusicSoundWrapper *wrapper = &this->m_music[i];
				if (wrapper->m_piChannel.m_pPointer == nullptr) {
					CAutoPtr_ISound2D_int_ ch = sound->GetMusicChannel((int)(int16)this->m_info.iBank, (int)sampleId);
					wrapper->m_piChannel.m_pPointer = ch.m_pPointer;
					if (ch.m_pPointer == nullptr) {
						return;
					}
					// PS2: user param is the 32-bit address of the wrapper (truncated on PC)
					((CSoundChannel *)ch.m_pPointer)->SetCallback((SoundCallback)CMusicSoundWrapper::SoundCallback, (int)(intptr_t)wrapper);
					((CSoundChannel *)wrapper->m_piChannel.m_pPointer)->Play(1.0f, 1.0f);
					return;
				}
			}
		} else {
			for (int i = 0; i < 5; i++) {
				C2DSoundWrapper *wrapper = &this->m_sound[i];
				if (wrapper->m_piChannel.m_pPointer == nullptr) {
					CAutoPtr_ISound2D_int_ ch = sound->Get2DChannel((int)(int16)this->m_info.iBank, (int)sampleId);
					wrapper->m_piChannel.m_pPointer = ch.m_pPointer;
					if (ch.m_pPointer == nullptr) {
						return;
					}
					((CSoundChannel *)ch.m_pPointer)->SetCallback((SoundCallback)C2DSoundWrapper::SoundCallback, (int)(intptr_t)wrapper);
					((CSoundChannel *)wrapper->m_piChannel.m_pPointer)->Play(1.0f, 1.0f);
					return;
				}
			}
		}
	}
}

// 0x1e7e08 CMenuSound::Initialise
void CMenuSound::Initialise(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// void *pData;
	// struct CMenuSound *pToCopy;
	// struct CMenuSound *from;
	// struct CMenuSound *p;
	this->m_info.iBank = (int16)0xffff;
	RI_HFILE iHandle = fileOpen(szFilename, 0);
	this->m_hFile = iHandle;
	if (iHandle != -1) {
		int size = fileSize(iHandle);
		if (0 < size) {
			void *pData = memalign_dbg(0x40, size, (char *)"z:/Projects/Driver4/Menu/MenuSound.cpp", 0x54);
			if (pData != nullptr) {
				fileRead(this->m_hFile, pData, size);
				// PS2: uParam is the 32-bit address of the loaded data (truncated on PC)
				((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITaskParam_int_{static_cast<ITaskParam *>(this)}, (int)(intptr_t)pData);
			}
		}
	}
}

// 0x1e7ec8 CMenuSound::AreYouDoneYet
bool CMenuSound::AreYouDoneYet(int param) {
	// PS2 asm: param is a pointer to the loaded file data; its first word is compared with 'MS30' (0x3033534d)
	bool busy = fileIsBusy(this->m_hFile);
	bool done = false;
	if (!busy) {
		const uint8_t *data = (const uint8_t *)(uintptr_t)param;
		if (*(const uint32_t *)data == 0x3033534d) {
			memcpy(&this->m_info, data, 12);
			if (-1 < (int16)this->m_info.iBank) {
				((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->LoadBank((int)(int16)this->m_info.iBank);
			}
		} else {
			this->m_info.iBank = (int16)0xffff;
		}
		fileClose(this->m_hFile);
		this->m_hFile = -1;
		free_dbg((void *)(uintptr_t)param);
		done = true;
	}
	return done;
}

// 0x3ac600 CMenuSound::CMenuSound
CMenuSound::CMenuSound() {
  C2DSoundWrapper *pCVar1;
  CMusicSoundWrapper *pCVar2;
  int iVar3;

  pCVar1 = this->m_sound;
  iVar3 = 4;
  do {
    (pCVar1->m_piChannel).m_pPointer = nullptr;
    iVar3 = iVar3 + -1;
    pCVar1 = pCVar1 + 1;
  } while (iVar3 != -1);
  iVar3 = 4;
  pCVar2 = this->m_music;
  do {
    (pCVar2->m_piChannel).m_pPointer = nullptr;
    iVar3 = iVar3 + -1;
    pCVar2 = pCVar2 + 1;
  } while (iVar3 != -1);
}

