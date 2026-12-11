// STATUS: PORTED note: ctor/SetAmbientTrack/ValidatePlayList differ only in bytes past a name's NUL copied from uninitialised PS2 stack (port zero-fills); pmf = event_receiver::fuz_event_receiver_call like the PS2
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Audio/AmbientSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/AmbientSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <stdio.h>

// Rebuilds m_incarList from the profile music settings (inlined in the ctor and in event()).
static void ambient_rebuild_incar_list(CProfileSettings *profile) {
	NProfileSettings__SMusic &music = profile->m_current.sMusic;
	_20CAmbientSoundManager_m_incarList.nEntries = music.nTracks;
	_20CAmbientSoundManager_m_incarList.pEntries = music.sTracks;
	_20CAmbientSoundManager_m_incarList.nCurrent = 0;
	if (music.bShuffle == false) {
		unsigned int i = 0;
		if (_20CAmbientSoundManager_m_incarList.nEntries != 0) {
			do {
				_20CAmbientSoundManager_m_incarList.playOrder[i] = music.uTrackOrder[i];
				i = i + 1;
			} while (i < _20CAmbientSoundManager_m_incarList.nEntries);
		}
	} else {
		_20CAmbientSoundManager_m_incarList.GeneratePlayOrder(true);
		memcpy(music.uTrackOrder, _20CAmbientSoundManager_m_incarList.playOrder, sizeof(music.uTrackOrder));
	}
}


// 0x21ae70 CAmbientSoundManager::CAmbientSoundManager
CAmbientSoundManager::CAmbientSoundManager() {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *pOrder;
	// uint i;
	void_fuz_detail__event__register_receiver_SPlayListEvent_(this->m_fuz_event_list_entry);
	{
		// PS2 pointer-to-member-function constant (data 0x43f548): { delta 0, index -1, pfn = event_receiver::fuz_event_receiver_call }
		void (fuz__event_receiver_CAmbientSoundManager__SPlayListEvent_::*handler)(SPlayListEvent &) = &fuz__event_receiver_CAmbientSoundManager__SPlayListEvent_::fuz_event_receiver_call;
		void *pfn = nullptr;
		memcpy(&pfn, &handler, sizeof pfn);
		this->m_fuz_event_list_entry.pmf.__delta = 0;
		this->m_fuz_event_list_entry.pmf.__index = -1;
		this->m_fuz_event_list_entry.pmf.__pfn_or_delta2.__pfn = (void (*)())pfn;
	}
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	this->m_bInitialised = false;
	_20CAmbientSoundManager_m_onfootList.nEntries = 1;
	_20CAmbientSoundManager_m_onfootList.pEntries = _20CAmbientSoundManager_m_onfootEntries;
	_20CAmbientSoundManager_m_onfootList.nCurrent = 0;
	_20CAmbientSoundManager_m_onfootList.GeneratePlayOrder(true);
	_20CAmbientSoundManager_m_onfootList.playOrder[_20CAmbientSoundManager_m_onfootList.nEntries] = 0xfe;
	this->ValidatePlayList();
	ambient_rebuild_incar_list(profile);
	_20CAmbientSoundManager_m_incarList.playOrder[_20CAmbientSoundManager_m_incarList.nEntries] = 0xfe;
}

// 0x21b010 CAmbientSoundManager::Step
void CAmbientSoundManager::Step(MAv4ref camera, uint32 loadBalance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_CCharacter_int_ playerCharacterPtr;
	// MAv4ref point;
	// struct InteriorSceneDataModule *p;
	// struct InteriorSceneDataModule *from;
	if (loadBalance != 0) {
		return;
	}
	CGameMusicManager *music = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
	if (music->m_ePlayList == 3) {
		music->SetVolume(1.0f);
		return;
	}
	if (this->m_bEnabled == false) {
		this->SetupPlaylist(ENone, 0);
		return;
	}
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player == nullptr) {
		this->SetupPlaylist(ENone, 0);
		return;
	}
	CAutoPtr_const_CCharacter_int_ character = player->GetCharacter__c();
	if (character.m_pPointer == nullptr) {
		this->SetupPlaylist(ENone, 0);
		return;
	}
	bool onFoot = true;
	if (character.m_pPointer->IsDriving()) {
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		float musicVolume = (float)(int)profile->m_current.sAudio.iMusicVolume * vu0_from_bits(0x3c23d70au);
		if (vu0_from_bits(0x3c23d70au) <= musicVolume) {
			onFoot = false;
		}
	}
	if (!onFoot) {
		music->SetVolume(1.0f);
		this->SetupPlaylist(EInCar, 1);
		return;
	}
	this->SetupPlaylist(EOnFoot, 1);
	MAv4 point = camera;
	bool inside;
	StaticInstanceManager *instances = (StaticInstanceManager *)_7hamster_g_aSingletons[0x57];
	if (instances->m_interior == nullptr) {
		inside = false;
	} else {
		SceneDataManager *scene = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
		uint32 room = scene->m_interior_scene_data.m_pPointer->m_scene_data->GetNextRoomPointIsIn(point, 0);
		inside = (room != 0);
	}
	((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->SetVolume(inside ? vu0_from_bits(0x3e99999au) : 1.0f);
}

// 0x21b1e0 CAmbientSoundManager::SetMusicTrack
void CAmbientSoundManager::SetMusicTrack(int track) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 i;
  uint uVar1;
  unsigned char *puVar2;
  
  if ((long)(ulong)_20CAmbientSoundManager_m_incarList.nEntries <= (long)_20CAmbientSoundManager_m_incarList.nCurrent) {
    _20CAmbientSoundManager_m_incarList.nCurrent = '\0';
  }
  uVar1 = 0;
  if (_20CAmbientSoundManager_m_incarList.nEntries != '\0') {
    puVar2 = _20CAmbientSoundManager_m_incarList.playOrder;
    do {
      if ((uint)*puVar2 == track - 1U) {
        *puVar2 = _20CAmbientSoundManager_m_incarList.playOrder[_20CAmbientSoundManager_m_incarList.nCurrent];
        _20CAmbientSoundManager_m_incarList.playOrder[_20CAmbientSoundManager_m_incarList.nCurrent] = (unsigned char)(track - 1U);
        break;
      }
      uVar1 = uVar1 + 1 & 0xff;
      puVar2 = _20CAmbientSoundManager_m_incarList.playOrder + uVar1;
    } while (uVar1 < _20CAmbientSoundManager_m_incarList.nEntries);
  }
  if ((this->m_currType == EInCar) && ((*(int *)&((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->m_ePlayList) != 3)) {
    ((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->Activate(EPlayList_Game, 2);
  }
  return;
}

// 0x21b2a8 CAmbientSoundManager::ValidatePlayList
void CAmbientSoundManager::ValidatePlayList() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SPlayListEntry *pPlayList;
	// uint8 *pPlayOrder;
	// int count;
	// int offset;
	// uint8 i;
	// char fn[16];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (profile->m_current.sMusic.iUserSoundTrack < 0) {
		uint8 count = profile->m_current.sMusic.nTracks;
		int offset = 0;
		uint8 i = 0;
		if (((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() != 0) {
			offset = 0x30;
		}
		if (count != 0) {
			do {
				char fn[16];
				sprintf(fn, "MUSIC\\%02d.XA", offset + i + 1);
				SPlayListEntry entry;
				memset(&entry, 0, sizeof(entry));
				entry.eType = EEntryType_Game;
				strcpy(entry.sData.sGameTrack.szFilename, fn);
				profile->m_current.sMusic.sTracks[i] = entry;
				profile->m_current.sMusic.uTrackOrder[i] = i;
				i = (uint8)(i + 1);
			} while ((int)i < (int)count);
		}
	}
}

// 0x21b3e8 CAmbientSoundManager::event
void CAmbientSoundManager::event(struct SPlayListEvent &unused0) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *pOrder;
	// uint i;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	ambient_rebuild_incar_list(profile);
	if (this->m_currType == EInCar) {
		this->m_currType = EUnknown;
		((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->Deactivate();
	}
}

// 0x21b6c8 CAmbientSoundManager::~CAmbientSoundManager
CAmbientSoundManager::~CAmbientSoundManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */
  void_fuz_detail__event__unregister_receiver_SPlayListEvent_(this->m_fuz_event_list_entry);
  return;
}

// 0x21b710 CAmbientSoundManager::Initialise
void CAmbientSoundManager::Initialise() {
  void *this_00;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_GameMusicManager];
  ((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->SetPlayList(EPlayList_Ambient, &_20CAmbientSoundManager_m_onfootList);
  ((CGameMusicManager *)(this_00))->SetPlayList(EPlayList_Game, &_20CAmbientSoundManager_m_incarList);
  this->m_currType = EUnknown;
  this->m_bEnabled = true;
  this->m_bInitialised = true;
  return;
}

// 0x21b778 CAmbientSoundManager::Release
void CAmbientSoundManager::Release() {
  this->m_bInitialised = false;
  return;
}

// 0x21b780 CAmbientSoundManager::SetAmbientTrack
void CAmbientSoundManager::SetAmbientTrack(char *szFilename) {
	SPlayListEntry entry;
	memset(&entry, 0, sizeof(entry));
	entry.eType = EEntryType_Game;
	strcpy(entry.sData.sGameTrack.szFilename, szFilename);
	_20CAmbientSoundManager_m_onfootEntries[0] = entry;
	if (this->m_currType == EOnFoot) {
		CGameMusicManager *music = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
		if (music->m_ePlayList != 3) {
			music->Activate(EPlayList_Ambient, 2);
		}
	}
}

// 0x21b830 CAmbientSoundManager::EnableMusic
void CAmbientSoundManager::EnableMusic(bool bEnabled) {
  this->m_bEnabled = bEnabled;
  if (bEnabled) {
    this->m_currType = EUnknown;
  }
  else {
    ((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->SetVolume(1.0f);
    this->SetupPlaylist(ENone, 0);
  }
  return;
}

// 0x21b888 CAmbientSoundManager::Silence
void CAmbientSoundManager::Silence() {
  this->SetupPlaylist(ENone, 0);
  return;
}

// 0x21b8a8 CAmbientSoundManager::SetupPlaylist
void CAmbientSoundManager::SetupPlaylist(EType__82_13875 type, int flags) {
  EPlayList eList;
  
  if (type == this->m_currType) {
    return;
  }
  if (type != EOnFoot) {
    if ((int)type < 3) {
      if (type == ENone) {
        ((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->Deactivate();
        this->m_currType = ENone;
        return;
      }
      eList = EPlayList_Ambient;
      goto LAB_0021b908;
    }
    if (type == EInCar) {
      eList = EPlayList_Game;
      goto LAB_0021b908;
    }
  }
  eList = EPlayList_Ambient;
LAB_0021b908:
  ((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->Activate(eList, flags);
  this->m_currType = type;
  return;
}

