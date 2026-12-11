// STATUS: PARTIAL all written. FAIL only on PC pointers passed through 32-bit ints (tester gap): Play 0x167300 / Step 0x167678 SetCallback (PC fn pointer + address of m_channels), Initialise 0x167550 AddTask uParam = m_pHeader address truncated
// bucket: manual   PS2 file: Projects/Driver4/Frontend/CFrontendMusic.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Frontend/CFrontendMusic.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x167300 CFrontendMusic::Play
void CFrontendMusic::Play() {
	// PS2: user param of SetCallback is the address of m_channels (a 32-bit int on PS2; truncated on PC)
	SMenuMusic *pSVar1 = this->m_pHeader;
	if (pSVar1 != nullptr && (int16)pSVar1->iLeftBank >= 0 && (int16)pSVar1->iRightBank >= 0) {
		if (this->m_channels[0].m_piChannel.m_pPointer == nullptr) {
			CAutoPtr_ISound2D_int_ ch = ((CSound *)_7hamster_g_aSingletons[0x1c])->GetMusicChannel((int)(int16)pSVar1->iLeftBank, (int)pSVar1->iLeftSample);
			this->m_channels[0].m_piChannel.m_pPointer = ch.m_pPointer;
			if (ch.m_pPointer != nullptr) {
				((CSoundChannel *)ch.m_pPointer)->SetCallback((SoundCallback)CMusicSoundWrapper::SoundCallback, (int)(intptr_t)this->m_channels);
				((CSoundChannel *)this->m_channels[0].m_piChannel.m_pPointer)->Play(1.0f, 1.0f);
			}
		}
		if (this->m_channels[1].m_piChannel.m_pPointer == nullptr) {
			CAutoPtr_ISound2D_int_ ch = ((CSound *)_7hamster_g_aSingletons[0x1c])->GetMusicChannel((int)(int16)this->m_pHeader->iRightBank, (int)this->m_pHeader->iRightSample);
			this->m_channels[1].m_piChannel.m_pPointer = ch.m_pPointer;
			if (ch.m_pPointer != nullptr) {
				((CSoundChannel *)ch.m_pPointer)->SetCallback((SoundCallback)CMusicSoundWrapper::SoundCallback, (int)(intptr_t)(this->m_channels + 1));
				((CSoundChannel *)this->m_channels[1].m_piChannel.m_pPointer)->Play(1.0f, 1.0f);
			}
		}
	}
}

// 0x1673e8 CFrontendMusic::LoadBanks
void CFrontendMusic::LoadBanks() {
  int16 iLeftBank2;
  void *this_00;
  SMenuMusic *pSVar2;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_SoundSystem];
  if (this->m_pHeader != nullptr) {
    iLeftBank2 = this->m_pHeader->iLeftBank;
    if ((short)iLeftBank2 < 0) {
      pSVar2 = this->m_pHeader;
    }
    else {
      ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->LoadBank((int)(short)iLeftBank2);
      pSVar2 = this->m_pHeader;
    }
    if (-1 < (short)pSVar2->iRightBank) {
      ((CSoundSystem *)(this_00))->LoadBank((int)(short)pSVar2->iRightBank);
    }
  }
  ((CSoundSystem *)(this_00))->FlushCache();
  return;
}

// 0x167490 CFrontendMusic::~CFrontendMusic
CFrontendMusic::~CFrontendMusic() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  CFrontendMusic *pCVar1;
  CFrontendMusic *this_00;

  this->Stop();
  this->UnloadBanks();
  if (this->m_pHeader != nullptr) {
    free_dbg(this->m_pHeader);
  }
  if (this != (CFrontendMusic *)0xfffffff4) {
    this_00 = this + 1;
    pCVar1 = this;
    while ((CFrontendMusic *)this->m_channels != this_00) {
      this_00 = (CFrontendMusic *)(pCVar1->m_channels + 1);
      (((CMusicSoundWrapper *)this_00))->CMusicSoundWrapper::Stop();
      pCVar1 = (CFrontendMusic *)(pCVar1[-1].m_channels + 1);
    }
  }

  return;
}

// 0x167550 CFrontendMusic::Initialise
void CFrontendMusic::Initialise(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// struct CFrontendMusic *pToCopy;
	// struct CFrontendMusic *from;
	// struct CFrontendMusic *p;
	// struct ITaskParam *from;
	int size;
	RI_HFILE iHandle = fileOpen(szFilename, 0);
	this->m_hFile = iHandle;
	if (iHandle != -1) {
		size = fileSize(iHandle);
		if (0 < size) {
			SMenuMusic *lpData = (SMenuMusic *)memalign_dbg(0x40, size, (char *)"z:/Projects/Driver4/Frontend/CFrontendMusic.cpp", 0x26);
			this->m_pHeader = lpData;
			if (lpData != nullptr) {
				fileRead(this->m_hFile, lpData, size);
				// PS2: uParam is the 32-bit address of the loaded header (truncated on PC)
				((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITaskParam_int_{this}, (int)(intptr_t)this->m_pHeader);
			}
		}
	}
}

// 0x1675f8 CFrontendMusic::AreYouDoneYet
bool CFrontendMusic::AreYouDoneYet(int param) {
	// PS2 asm: param is a pointer to the file data; its first word is compared with 'MM30' (0x30334d4d)
	bool bVar1 = fileIsBusy(this->m_hFile);
	bool bVar2 = false;
	if (!bVar1) {
		fileClose(this->m_hFile);
		this->m_hFile = -1;
		if (*(uint32_t *)(uintptr_t)param == 0x30334d4d) {
			this->LoadBanks();
			bVar2 = true;
		} else {
			free_dbg(this->m_pHeader);
			this->m_pHeader = nullptr;
			bVar2 = true;
		}
	}
	return bVar2;
}

// 0x167678 CFrontendMusic::Step
void CFrontendMusic::Step() {
  if ((this->m_pHeader != nullptr) && ((this->m_channels[0].m_piChannel.m_pPointer == nullptr || (this->m_channels[1].m_piChannel.m_pPointer == nullptr)))) {
    this->Stop();
    this->Play();
  }
  return;
}

// 0x1676d0 CFrontendMusic::Stop
void CFrontendMusic::Stop() {
  CSoundChannel *pCVar1;
  
  pCVar1 = this->m_channels[0].m_piChannel.m_pPointer;
  if (pCVar1 == nullptr) {
    pCVar1 = this->m_channels[1].m_piChannel.m_pPointer;
  }
  else {
    pCVar1->Release();
    this->m_channels[0].m_piChannel.m_pPointer = nullptr;
    pCVar1 = this->m_channels[1].m_piChannel.m_pPointer;
  }
  if (pCVar1 != nullptr) {
    pCVar1->Release();
    this->m_channels[1].m_piChannel.m_pPointer = nullptr;
  }
  return;
}

// 0x167720 CFrontendMusic::UnloadBanks
void CFrontendMusic::UnloadBanks() {
  int16 iVar1;
  
  if (this->m_pHeader != nullptr) {
    iVar1 = this->m_pHeader->iLeftBank;
    if (-1 < (short)iVar1) {
      ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->UnloadBank((int)(short)iVar1);
    }
    iVar1 = this->m_pHeader->iRightBank;
    if (-1 < (short)iVar1) {
      ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->UnloadBank((int)(short)iVar1);
    }
    ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->FlushCache();
  }
  return;
}

