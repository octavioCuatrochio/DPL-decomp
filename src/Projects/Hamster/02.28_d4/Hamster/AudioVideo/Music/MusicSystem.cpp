// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/AudioVideo/Music/MusicSystem.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/AudioVideo/Music/MusicSystem.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a9498 CMusicSystem::CMusicSystem
CMusicSystem::CMusicSystem() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
                    /* end of inlined section */
  _7hamster_g_aSingletons[0x1e] = hamster__CreateObject(ESingletonType_Music);
  (this->m_piMusic).m_pPointer = (struct CMusic *)(_7hamster_g_aSingletons[0x1e]);
  _7hamster_g_aSingletons[0x1f] = hamster__CreateObject(ESingletonType_CDPlayer);
  (this->m_piCDPlayer).m_pPointer = (struct CCDPlayer *)(_7hamster_g_aSingletons[0x1f]);
  this->m_pList = (SPlayList *)0x0;
  this->m_bPlaying = false;
  this->m_bWasPlaying = false;
  this->m_bPaused = false;
}

// 0x2a9500 CMusicSystem::Step
void CMusicSystem::Step() {
  char cVar1;
  EEntryType EVar2;
  bool bVar3;
  
  if (this->m_bPlaying == false) {
    return;
  }
  if (this->m_bPaused != false) {
    return;
  }
  EVar2 = (this->m_sEntry).eType;
  this->m_bWasPlaying = this->m_bPlaying;
  if (EVar2 == EEntryType_Game) {
    this->m_bPlaying = ((this->m_piMusic).m_pPointer)->m_flags != 0;
  }
  else {
    if (EVar2 != EEntryType_CD) {
      cVar1 = this->m_bWasPlaying;
      goto LAB_002a955c;
    }
    this->m_bPlaying = false;
  }
  cVar1 = this->m_bWasPlaying;
LAB_002a955c:
  if ((cVar1 != '\0') && (this->m_bPlaying == false)) {
    ((CMusic *)((this->m_piMusic).m_pPointer))->Stop();
    this->m_bPlaying = false;
    this->m_bWasPlaying = false;
    this->m_bPaused = false;
    if ((this->m_pList != nullptr) && (bVar3 = this->UpdateTrack(), bVar3)) {
      EVar2 = (this->m_sEntry).eType;
      if (EVar2 == EEntryType_Game) {
        ((CMusic *)((this->m_piMusic).m_pPointer))->Play((char *)&(this->m_sEntry).sData, false);
        this->m_bPaused = false;
        this->m_bPlaying = true;
      }
      else if (EVar2 == EEntryType_CD) {
        this->m_bPlaying = true;
        this->m_bPaused = false;
      }
    }
  }
  return;
}

// 0x2ae990 CMusicSystem::~CMusicSystem
CMusicSystem::~CMusicSystem() {
                    /* end of inlined section */
  (this->m_piMusic).m_pPointer = nullptr;
  (this->m_piCDPlayer).m_pPointer = nullptr;
  void_hamster__DeleteSingletonObjectVar_CCDPlayer_(ESingletonType_CDPlayer);
  void_hamster__DeleteSingletonObjectVar_CMusic_(ESingletonType_Music);
  return;
}

// 0x2ae9e8 CMusicSystem::SetPlayList
void CMusicSystem::SetPlayList(struct SPlayList *pList) {
  if ((pList == nullptr) || (pList->nEntries == '\0')) {
    this->m_pList = nullptr;
    return;
  }
  this->m_pList = pList;
  return;
}

// 0x2aea10 CMusicSystem::SetVolume
void CMusicSystem::SetVolume(float fVolume) {
  ((CMusic *)((this->m_piMusic).m_pPointer))->SetVolume(fVolume);
  return;
}

// 0x2aea30 CMusicSystem::Play
void CMusicSystem::Play(bool bRandomOffset) {
  EEntryType EVar1;
  bool bVar2;
  
  if (((this->m_bPlaying == false) && (this->m_pList != nullptr)) && (bVar2 = this->UpdateTrack(), bVar2)) {
    EVar1 = (this->m_sEntry).eType;
    if (EVar1 == EEntryType_Game) {
      ((CMusic *)((this->m_piMusic).m_pPointer))->Play((char *)&(this->m_sEntry).sData, bRandomOffset);
      this->m_bPaused = false;
      this->m_bPlaying = true;
    }
    else if (EVar1 == EEntryType_CD) {
      this->m_bPlaying = true;
      this->m_bPaused = false;
    }
  }
  return;
}

// 0x2aeac0 CMusicSystem::Stop
void CMusicSystem::Stop() {
  ((CMusic *)((this->m_piMusic).m_pPointer))->Stop();
  this->m_bPaused = false;
  this->m_bPlaying = false;
  this->m_bWasPlaying = false;
  return;
}

// 0x2aeaf8 CMusicSystem::Pause
void CMusicSystem::Pause() {
  if ((this->m_bPlaying != false) && (this->m_bPaused == false)) {
    ((CMusic *)((this->m_piMusic).m_pPointer))->Pause();
    this->m_bPaused = true;
  }
  return;
}

// 0x2aeb40 CMusicSystem::UnPause
void CMusicSystem::UnPause() {
  if ((this->m_bPlaying != false) && (this->m_bPaused != false)) {
    ((CMusic *)((this->m_piMusic).m_pPointer))->UnPause();
    this->m_bPaused = false;
  }
  return;
}

// 0x2aeb88 CMusicSystem::NextTrack
void CMusicSystem::NextTrack() {
  if ((this->m_bPlaying != false) && (this->m_bPaused == false)) {
    ((CMusic *)((this->m_piMusic).m_pPointer))->Stop();
  }
  return;
}

// 0x2aebc0 CMusicSystem::PrevTrack
void CMusicSystem::PrevTrack() {
  SPlayList *pList;
  
  if ((this->m_bPlaying != false) && (this->m_bPaused == false)) {
    this->m_pList->nCurrent = this->m_pList->nCurrent + -2;
    pList = this->m_pList;
    if (pList->nCurrent < '\0') {
      pList->nCurrent = pList->nEntries + 0xff;
    }
    ((CMusic *)((this->m_piMusic).m_pPointer))->Stop();
  }
  return;
}

// 0x2aec20 CMusicSystem::UpdateTrack
bool CMusicSystem::UpdateTrack() {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 index;
  SPlayList *pList;
  SPlayListEntry *pSVar2;
  uint uVar3;
  uint64_t uVar4;
  uint64_t uVar5;
  uint64_t uVar6;
  
  pList = this->m_pList;
  uVar3 = (uint)pList->playOrder[pList->nCurrent];
  if (uVar3 == 0xfe) {
    pList->nCurrent = '\0';
    uVar3 = (uint)this->m_pList->playOrder[0];
    if (uVar3 == 0xfe) {
      return false;
    }
  }
  if (uVar3 == 0xff) {
    return false;
  }
  pSVar2 = this->m_pList->pEntries + uVar3;
  uVar4 = *(uint64_t *)((pSVar2->sData).sGameTrack.szFilename + 4);
  uVar5 = *(uint64_t *)((pSVar2->sData).sGameTrack.szFilename + 0xc);
  uVar6 = *(uint64_t *)((pSVar2->sData).sGameTrack.szFilename + 0x14);
  *(uint64_t *)&this->m_sEntry = *(uint64_t *)pSVar2;
  *(uint64_t *)((this->m_sEntry).sData.sGameTrack.szFilename + 4) = uVar4;
  *(uint64_t *)((this->m_sEntry).sData.sGameTrack.szFilename + 0xc) = uVar5;
  *(uint64_t *)((this->m_sEntry).sData.sGameTrack.szFilename + 0x14) = uVar6;
  *(uint32_t *)((this->m_sEntry).sData.sGameTrack.szFilename + 0x1c) =
       *(uint32_t *)((pSVar2->sData).sGameTrack.szFilename + 0x1c);
  this->m_pList->nCurrent = this->m_pList->nCurrent + '\x01';
  return true;
}

