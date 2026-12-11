// STATUS: PORTED (SetPlayList out-of-range eList overflows the PS2 array: out-of-bounds trials skipped by the tester, user decision 2026-12-11)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/GameMusicManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/GameMusicManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21dc68 CGameMusicManager::CGameMusicManager
CGameMusicManager::CGameMusicManager() {
	// PS2: vtable store has no PC equivalent; the ITimeFrame link is initialised as an empty (self-linked) list node.
	this->m_next = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
	this->m_prev = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
	void *musicSystem = _7hamster_g_aSingletons[ESingletonType_MusicSystem];
	this->m_iPlayListFlags = 0;
	this->m_bActive = false;
	this->m_bPlaying = false;
	this->m_bPaused = false;
	this->m_bRandomStart = false;
	this->m_fTargetVolume = 1.0f;
	this->m_fUserVolume = 1.0f;
	this->m_fActualVolume = 1.0f;
	this->m_ePlayList = EPlayList_NUM;
	(this->m_piMusicSystem).m_pPointer = (decltype((this->m_piMusicSystem).m_pPointer))musicSystem;
	memset(this->m_sPlayLists, 0, sizeof(this->m_sPlayLists)); // PS2: 6 x 4-byte pointers = 0x18
	IInputManager_detail *inputManager = (IInputManager_detail *)_7hamster_g_aSingletons[0x76];
	CAutoPtr_const_Input_impl_int_ input0 = inputManager->get_input((EInputAction)0x1e);
	this->m_inputs[0].input_ = input0;
	this->m_inputs[0].was_pressed_ = false;
	inputManager = (IInputManager_detail *)_7hamster_g_aSingletons[0x76];
	CAutoPtr_const_Input_impl_int_ input1 = inputManager->get_input((EInputAction)0x1f);
	this->m_inputs[1].input_ = input1;
	this->m_inputs[1].was_pressed_ = false;
}

// 0x21dd88 CGameMusicManager::Activate
void CGameMusicManager::Activate(EPlayList eList, int flags) {
  CMusicSystem *this_00;
  
  if (eList < (EPlayList_NUM|EPlayList_Ambient)) {
    if (eList == EPlayList_NUM) {
      this->Deactivate();
    }
    else {
      if ((flags & 5U) != 0) {
        ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->CMusicSystem::Stop();
      }
      ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->CMusicSystem::SetPlayList(this->m_sPlayLists[eList]);
      this->m_bRandomStart = false;
      if (((flags & 2U) == 0) || (((this->m_piMusicSystem).m_pPointer)->m_bPlaying == false)) {
        if ((flags & 4U) == 0) {
          this->m_eMode = (EMode__82_10705)(EMode_None);
          this->m_fActualVolume = 1.0f;
        }
        else {
          this->m_fActualVolume = 0.0f;
          this->m_eMode = EMode_FadeIn;
        }
        this->SetMasterVolume(eList);
        this_00 = (this->m_piMusicSystem).m_pPointer;
        this->m_fTargetVolume = 1.0f;
        ((CMusicSystem *)(this_00))->CMusicSystem::Play(this->m_bRandomStart);
        this->m_bRandomStart = false;
      }
      else {
        this->m_eMode = EMode_FadeOutThenPlay;
        this->m_fActualVolume = 1.0f;
        this->m_fTargetVolume = 0.0f;
      }
      this->m_ePlayList = eList;
      this->m_iPlayListFlags = flags;
      this->m_bPlaying = true;
      this->m_bPaused = false;
      this->m_bActive = true;
    }
  }
  return;
}

// 0x21dea8 CGameMusicManager::Step
void CGameMusicManager::Step() {
  EMode__82_10705 EVar1;
  Input_impl *this_00;
  void *this_01;
  bool bVar2;
  bool bVar3;
  CMusicSystem *this_02;
  
  if (this->m_bActive == false) {
    this->m_bPlaying = false;
    goto LAB_0021e03c;
  }
  EVar1 = this->m_eMode;
  if (EVar1 == EMode_FadeOutThenPlay) {
    bVar2 = this->AdjustVolume();
    this_02 = (this->m_piMusicSystem).m_pPointer;
    if (bVar2) {
      this->m_eMode = (EMode__82_10705)(EMode_None);
      this->m_fTargetVolume = this->m_fUserVolume;
      this->m_fActualVolume = this->m_fUserVolume;
      ((CMusicSystem *)(this_02))->CMusicSystem::Stop();
      ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->CMusicSystem::Play(this->m_bRandomStart);
      this->m_bRandomStart = false;
LAB_0021e014:
      this_02 = (this->m_piMusicSystem).m_pPointer;
    }
  }
  else if ((int)EVar1 < 2) {
    if (EVar1 == EMode_None) {
      this->SetMasterVolume(this->m_ePlayList);
      this_01 = _7hamster_g_aSingletons[0x76];
      if (this->m_ePlayList == EPlayList_Game) {
        bVar2 = ((FrontendInputManager *)(_7hamster_g_aSingletons[0x76]))->FrontendInputManager::IsActionEnabled(EInputAction_Jukebox_NextTrack);
        if ((bVar2) && (bVar2 = ((FrontendInputManager *)(this_01))->FrontendInputManager::IsActionEnabled(EInputAction_Jukebox_PrevTrack), bVar2)) {
          bVar3 = ((Input_impl *)(this->m_inputs[0].input_.m_pPointer))->Input_impl::IsPressed();
          bVar2 = false;
          if (bVar3) {
            bVar2 = this->m_inputs[0].was_pressed_ == false;
          }
          if (bVar2) {
            ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->CMusicSystem::NextTrack();
          }
          else {
            bVar3 = ((Input_impl *)(this->m_inputs[1].input_.m_pPointer))->Input_impl::IsPressed();
            bVar2 = false;
            if (bVar3) {
              bVar2 = this->m_inputs[1].was_pressed_ == false;
            }
            if (bVar2) {
              ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->CMusicSystem::PrevTrack();
            }
          }
        }
      }
      this->AdjustVolume();
      this_02 = (this->m_piMusicSystem).m_pPointer;
    }
    else {
      this_02 = (this->m_piMusicSystem).m_pPointer;
    }
  }
  else if (EVar1 == EMode_FadeIn) {
    bVar2 = this->AdjustVolume();
    if (bVar2) {
      this->m_eMode = (EMode__82_10705)(EMode_None);
      this->m_fActualVolume = this->m_fTargetVolume;
      goto LAB_0021e014;
    }
    this_02 = (this->m_piMusicSystem).m_pPointer;
  }
  else {
    this_02 = (this->m_piMusicSystem).m_pPointer;
  }
  ((CMusicSystem *)(this_02))->CMusicSystem::SetVolume(this->m_fActualVolume);
  ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->CMusicSystem::Step();
  this->m_bPlaying = ((this->m_piMusicSystem).m_pPointer)->m_bPlaying;
LAB_0021e03c:
  bVar2 = ((Input_impl *)(this->m_inputs[0].input_.m_pPointer))->Input_impl::IsPressed();
  this_00 = this->m_inputs[1].input_.m_pPointer;
  this->m_inputs[0].was_pressed_ = bVar2;
  bVar2 = ((Input_impl *)(this_00))->Input_impl::IsPressed();
  this->m_inputs[1].was_pressed_ = bVar2;
  return;
}

// 0x21e068 CGameMusicManager::SetMasterVolume
void CGameMusicManager::SetMasterVolume(EPlayList eList) {
	// locals in the PS2 build (incl. inlined callees):
	// float vol;
  char cVar1;
  
  switch(eList) {
  default:
    cVar1 = (*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sAudio.iMusicVolume);
    break;
  case EPlayList_Ambient:
  case EPlayList_IGCS:
  case EPlayList_VEditTut:
    cVar1 = (*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sAudio.iSoundFXVolume);
  }
  ((CSound *)(_7hamster_g_aSingletons[ESingletonType_Sound]))->SetVolume(SoundSource_MUSIC, (float)(int)cVar1 * 0.01f);
  return;
}

// 0x21e138 CGameMusicManager::~CGameMusicManager
CGameMusicManager::~CGameMusicManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->CMusicSystem::Stop();
  (this->m_piMusicSystem).m_pPointer = (CMusicSystem *)0x0;

  void_ri__chain__unlink_ITimeFrame__ri__chain__impl__DefaultGroupId_(*((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next));

  return;
}

// 0x21e1b0 CGameMusicManager::SetPlayList
void CGameMusicManager::SetPlayList(EPlayList eList, struct SPlayList *pList) {
  this->m_sPlayLists[eList] = pList;
  return;
}

// 0x21e1c0 CGameMusicManager::Deactivate
void CGameMusicManager::Deactivate() {
  if (this->m_bActive != false) {
    ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->Stop();
    this->m_iPlayListFlags = 0;
    this->m_ePlayList = EPlayList_NUM;
    this->m_bActive = false;
    this->m_bPlaying = false;
    this->m_bPaused = false;
  }
  return;
}

// 0x21e210 CGameMusicManager::Pause
void CGameMusicManager::Pause() {
  if ((this->m_bActive != false) && (this->m_bPaused == false)) {
    ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->Pause();
    this->m_bPaused = true;
  }
  return;
}

// 0x21e258 CGameMusicManager::UnPause
void CGameMusicManager::UnPause() {
  if ((this->m_bActive != false) && (this->m_bPaused != false)) {
    ((CMusicSystem *)((this->m_piMusicSystem).m_pPointer))->UnPause();
    this->m_bPaused = false;
  }
  return;
}

// 0x21e2a0 CGameMusicManager::SetVolume
void CGameMusicManager::SetVolume(float volume) {
  this->m_fUserVolume = volume;
  return;
}

// 0x21e2a8 CGameMusicManager::AdjustVolume
bool CGameMusicManager::AdjustVolume() {
	// locals in the PS2 build (incl. inlined callees):
	// float tvol;
  float fUserVolume;
  float fActualVolume;
  
  fActualVolume = this->m_fActualVolume;
  fUserVolume = this->m_fTargetVolume * this->m_fUserVolume;
  if (fUserVolume < fActualVolume) {
    this->m_fActualVolume = fActualVolume - 0.01f;
    if (fUserVolume <= fActualVolume - 0.01f) {
      return false;
    }
  }
  else {
    if (fUserVolume <= fActualVolume) {
      return true;
    }
    this->m_fActualVolume = fActualVolume + 0.01f;
    if (fActualVolume + 0.01f <= fUserVolume) {
      return false;
    }
  }
  this->m_fActualVolume = fUserVolume;
  return true;
}

