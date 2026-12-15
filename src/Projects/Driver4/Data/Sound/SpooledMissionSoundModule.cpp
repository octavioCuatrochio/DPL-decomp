// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/SpooledMissionSoundModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/SpooledMissionSoundModule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x164528 SpooledMissionSoundModule::RegisterData
bool SpooledMissionSoundModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	SGenericSpooledBankHeader *pHeader = (SGenericSpooledBankHeader *)pFileChunker->GetChunkData(nChunk);
	if (pHeader->headerID == 0x3231534d) {
		SNDBankHeader *pSBK = nullptr;
		if (pHeader->offsetSBK != 0) {
			pSBK = (SNDBankHeader *)((char *)pHeader + pHeader->offsetSBK);
		}
		if (pSBK != nullptr) {
			this->m_bankID = pSBK->bankID;
			bool ok = ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->LoadBankFromMemory(
				this->m_addr, pSBK->bankID, pSBK, pSBK->dataOffset + pSBK->dataSize);
			if (ok) {
				void *pSub = nullptr;
				if (pHeader->offsetSUB != 0) {
					pSub = (char *)pHeader + pHeader->offsetSUB;
				}
				if (pSub == nullptr) {
					memset(this->m_pSubtitles, 0, 0x1000);
				} else {
					memcpy(this->m_pSubtitles, pSub, 0x1000);
				}
				this->m_bDone = false;
				this->m_bRegistered = true;
				return true;
			}
		}
	}
	this->m_bankID = -1;
	this->m_bDone = true;
	this->m_bRegistered = false;
	return false;
}

// 0x1646a8 SpooledMissionSoundModule::SpooledMissionSoundModule
SpooledMissionSoundModule::SpooledMissionSoundModule() {
  SSubtitleHeader *pSVar1;
  uint uVar2;
  
                    /* end of inlined section */

  pSVar1 = (SSubtitleHeader *)(malloc_dbg(0x1000,(char *)"z:/Projects/Driver4/Data/Sound/SpooledSoundModule.h",0xe));
  this->m_pSubtitles = pSVar1;

  uVar2 = ((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->CSoundSystem::AllocateSoundMemory(0xd000);
  this->m_addr = uVar2;
  this->m_bDone = true;
  this->m_bankID = -1;
  this->m_bRegistered = false;
}

// 0x164728 SpooledMissionSoundModule::~SpooledMissionSoundModule
SpooledMissionSoundModule::~SpooledMissionSoundModule() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  this->m_bRegistered = false;

  this->ReallyUnregisterData();
  ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->ReleaseSoundMemory(this->m_addr);
  // free_dbg(m_pSubtitles) at 0x164770 is the PS2's inlined ~SpooledSoundModule: C++ runs that base destructor
  // after this body (same order), so freeing here too was a double free (pause > Quit Game aborted).
  return;
}

// 0x1647a0 SpooledMissionSoundModule::ReallyUnregisterData
void SpooledMissionSoundModule::ReallyUnregisterData() {
  if (this->m_bankID != -1) {
    ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->UnloadBankFromMemory(this->m_bankID);
    this->m_bankID = -1;
  }
  this->m_bDone = true;
  return;
}

// 0x1647f0 SpooledMissionSoundModule::AreYouDoneYet
bool SpooledMissionSoundModule::AreYouDoneYet() {
  bool isBankLoadedFromMemoryYet;
  char cVar2;
  
  cVar2 = this->m_bDone;
  if ((bool)cVar2 == false) {
    isBankLoadedFromMemoryYet = ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->IsBankLoadedFromMemoryYet(this->m_bankID);
    this->m_bDone = isBankLoadedFromMemoryYet;
    cVar2 = this->m_bDone;
  }
  return (bool)cVar2;
}

