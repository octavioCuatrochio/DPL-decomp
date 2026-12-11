// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/CSoundSystem.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Sound/CSoundSystem.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a95f0 CSoundSystem::CSoundSystem
CSoundSystem::CSoundSystem() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  int iVar1;
  void *pvVar2;
  CSound *this_00;
  ELanguage EVar3;
  
                    /* end of inlined section */

  this_00 = (CSound *)(hamster__CreateObject(ESingletonType_Sound));
  _7hamster_g_aSingletons[0x1c] = this_00;
  (this->m_piSound).m_pPointer = this_00;
  ((CSound *)(this_00))->CSound::Initialise();
  pvVar2 = _7hamster_g_aSingletons[8];
  (this->m_piSConf).m_pPointer = (struct ISystemConfig *)(_7hamster_g_aSingletons[8]);
  iVar1 = *(int *)pvVar2;
  EVar3 = ((CSystemConfig *)(pvVar2))->GetAudioLanguage();
  this->m_iDevice = 0;
  this->m_bInitialised = false;
  this->m_szFilename[0] = '\0';
  this->m_iMixerRate = 0xac44;
  this->m_iLoadingBankFromMemory = -1;
  this->m_eLanguage = EVar3;
  memset(this->m_banksLoaded,0,0x160);
  memset(this->m_bankStatus,0,0x160);
}

// 0x2aece0 CSoundSystem::~CSoundSystem
CSoundSystem::~CSoundSystem() {
                    /* end of inlined section */
  ((CSound *)((this->m_piSound).m_pPointer))->Release();
  (this->m_piSound).m_pPointer = nullptr;
  void_hamster__DeleteSingletonObjectVar_CSound_(ESingletonType_Sound);

  return;
}

// 0x2aed40 CSoundSystem::Initialise
bool CSoundSystem::Initialise(char *szFilename) {
  bool initialise;
  
  this->m_bInitialised = true;
  strcpy(this->m_szFilename,szFilename);
  initialise = ((CBankLoader *)(&this->m_cBankLoader))->Initialise(this->m_szFilename);
  return initialise;
}

// 0x2aed88 CSoundSystem::Release
void CSoundSystem::Release() {
  this->FlushCache();
  ((CBankLoader *)(&this->m_cBankLoader))->Release();
  (this->m_piSConf).m_pPointer = nullptr;
  memset(this->m_banksLoaded,0,0x160);
  memset(this->m_bankStatus,0,0x160);
  this->m_bInitialised = false;
  return;
}

// 0x2aede0 CSoundSystem::LoadBank
bool CSoundSystem::LoadBank(int bankID) {
  char cVar1;
  signed char sVar2;
  
  if (this->m_bInitialised == false) {
    return false;
  }
  if (0x15f < (uint)bankID) {
    return false;
  }
  cVar1 = this->m_banksLoaded[bankID] + '\x01';
  this->m_banksLoaded[bankID] = cVar1;
  if (cVar1 == '\x01') {
    switch(this->m_bankStatus[bankID]) {
    case '\0':
    case '\x06':
      sVar2 = '\x01';
      break;
    default:
      goto switchD_002aee50_caseD_1;
    case '\x05':
      sVar2 = '\x04';
    }
    this->m_bankStatus[bankID] = sVar2;
  }
switchD_002aee50_caseD_1:
  return true;
}

// 0x2aee80 CSoundSystem::UnloadBank
void CSoundSystem::UnloadBank(int bankID) {
  char cVar1;
  
  if (((this->m_bInitialised != false) && ((uint)bankID < 0x160)) && (cVar1 = this->m_banksLoaded[bankID], this->m_banksLoaded[bankID] = cVar1 + -1, cVar1 == '\x01' )) {
    switch(this->m_bankStatus[bankID]) {
    case '\x01':
    case '\x06':
      this->m_bankStatus[bankID] = '\0';
      return;
    case '\x04':
      this->m_bankStatus[bankID] = '\x05';
    }
  }
  return;
}

// 0x2aef00 CSoundSystem::IsBankLoaded
bool CSoundSystem::IsBankLoaded(int bankID) {
  bool bVar1;
  
  if ((this->m_bInitialised == false) || (bVar1 = true, this->m_bankStatus[bankID] != '\x04')) {
    bVar1 = false;
  }
  return bVar1;
}

// 0x2aef28 CSoundSystem::AllocateSoundMemory
uint CSoundSystem::AllocateSoundMemory(uint size) {
  uint uVar1;
  
  if (this->m_bInitialised == false) {
    uVar1 = 0;
  }
  else {
    this->CheckAndWaitForAsyncOp();
    uVar1 = ((CBankLoader *)(&this->m_cBankLoader))->AllocateSoundMemory(size);
  }
  return uVar1;
}

// 0x2aef78 CSoundSystem::ReleaseSoundMemory
void CSoundSystem::ReleaseSoundMemory(uint ramAddr) {
  if (this->m_bInitialised != false) {
    this->CheckAndWaitForAsyncOp();
    ((CBankLoader *)(&this->m_cBankLoader))->ReleaseSoundMemory(ramAddr);
  }
  return;
}

// 0x2aefc0 CSoundSystem::LoadBankFromMemory
bool CSoundSystem::LoadBankFromMemory(uint ramAddr, int bankID, void *pData, uint dataSize) {
	// PS2 asm: if initialised: wait for async op; if bankID < 0x160 (unsigned): if already loaded (count > 0) bump the
	// count and return true; else if the bank header word at +4 is non-zero, load it via CBankLoader, mark status 2,
	// bump the count, set the loading bank id and return true. Otherwise return false.
	bool bVar1;
	signed char *psVar2;
	if (this->m_bInitialised) {
		this->CheckAndWaitForAsyncOp();
		if ((uint)bankID < 0x160) {
			psVar2 = this->m_banksLoaded + bankID;
			if (*psVar2 > 0) {
				*psVar2 = *psVar2 + 1;
				return true;
			}
			if (*(int32_t *)((char *)pData + 4) != 0) {
				bVar1 = this->m_cBankLoader.LoadBankFromMemory(ramAddr, bankID, pData, dataSize);
				if (bVar1) {
					this->m_bankStatus[bankID] = 2;
					*psVar2 = *psVar2 + 1;
					this->m_iLoadingBankFromMemory = bankID;
					return true;
				}
			}
		}
	}
	return false;
}

// 0x2af0a0 CSoundSystem::IsBankLoadedFromMemoryYet
bool CSoundSystem::IsBankLoadedFromMemoryYet(int bankID) {
  bool isBankLoadedFromMemoryYet;
  
  if (this->m_bInitialised != false) {
    if (this->m_bankStatus[bankID] == '\x04') {
      return true;
    }
    isBankLoadedFromMemoryYet = ((CBankLoader *)(&this->m_cBankLoader))->IsBankLoadedFromMemoryYet(bankID);
    if (isBankLoadedFromMemoryYet) {
      this->m_bankStatus[bankID] = '\x04';
      this->m_iLoadingBankFromMemory = -1;
      return true;
    }
  }
  return false;
}

// 0x2af118 CSoundSystem::UnloadBankFromMemory
void CSoundSystem::UnloadBankFromMemory(int bankID) {
  char cVar1;
  
  if (this->m_bInitialised != false) {
    this->CheckAndWaitForAsyncOp();
    if (((uint)bankID < 0x160) && (cVar1 = this->m_banksLoaded[bankID], this->m_banksLoaded[bankID] = cVar1 + -1, cVar1 == '\x01')) {
      ((CBankLoader *)(&this->m_cBankLoader))->UnloadBankFromMemory(bankID);
      this->m_bankStatus[bankID] = '\0';
    }
  }
  return;
}

// 0x2af190 CSoundSystem::FlushCache
void CSoundSystem::FlushCache() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  bool loadBank;
  signed char *psVar2;
  signed char *psVar3;
  int i;
  
  if (this->m_bInitialised != false) {
    psVar3 = this->m_bankStatus;
    this->CheckAndWaitForAsyncOp();
    i = 0;
    psVar2 = psVar3;
    do {
      if (*psVar2 == '\x05') {
        ((CBankLoader *)(&this->m_cBankLoader))->UnloadBank(i);
        *psVar2 = '\0';
      }
      i = i + 1;
      psVar2 = psVar2 + 1;
    } while (i < 0x160);
    i = 0;
    do {
      if (*psVar3 == '\x01') {
        loadBank = ((CBankLoader *)(&this->m_cBankLoader))->LoadBank(i);
        if (loadBank) {
          *psVar3 = '\x04';
        }
        else {
          *psVar3 = '\x06';
        }
      }
      i = i + 1;
      psVar3 = psVar3 + 1;
    } while (i < 0x160);
  }
  return;
}

// 0x2af270 CSoundSystem::CheckAndWaitForAsyncOp
void CSoundSystem::CheckAndWaitForAsyncOp() {
	// locals in the PS2 build (incl. inlined callees):
	// int bankID;
  char cVar1;
  int bankID;
  bool bVar2;
  bool isBankLoadedFromMemoryYet;
  
  if ((this->m_bInitialised == false) || (this->m_iLoadingBankFromMemory < 0)) {
    return;
  }
  cVar1 = this->m_bInitialised;
  do {
    bankID = this->m_iLoadingBankFromMemory;
    if (cVar1 == '\0') {
LAB_002af2e8:
      bVar2 = false;
    }
    else {
      bVar2 = true;
      if (this->m_bankStatus[bankID] != '\x04') {
        isBankLoadedFromMemoryYet = ((CBankLoader *)(&this->m_cBankLoader))->IsBankLoadedFromMemoryYet(bankID);
        bVar2 = true;
        if (!isBankLoadedFromMemoryYet) goto LAB_002af2e8;
        this->m_bankStatus[bankID] = '\x04';
        this->m_iLoadingBankFromMemory = -1;
      }
    }
    if (bVar2) {
      return;
    }
    cVar1 = this->m_bInitialised;
  } while( true );
}

