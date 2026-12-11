// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Audio/CharacterSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/CharacterSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_libc.h"

// 0x21bc60 CCharacterSoundManager::Footstep
void CCharacterSoundManager::Footstep(struct CAutoPtr_const_CCharacter_int_ piCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharFootstep *pFootstep;
	// int i;
	// struct MAv4 pos;
	// struct MAv4 vel;
	if (m_pCharPlayer == nullptr) {
		return;
	}
	CCharacter *character = const_cast<CCharacter *>(piCharacter.m_pPointer);
	SCharFootstep *pFootstep = GetFootstepSettings(character->GetGroundMaterial());
	if (pFootstep == nullptr) {
		return;
	}
	for (int i = 0; i < 2; i++) {
		if (m_cFootsteps[i].m_piChannel.m_pPointer == nullptr) {
			MAv4 pos = character->GetPosition();
			MAv4 vel = character->GetVelocity();
			int bank = pFootstep->iBank;
			int footstep = pFootstep->iFootsteps[ps2_rand() & 3];
			m_cFootsteps[i].Trigger(bank, footstep, 1.0f, (float)(int)pFootstep->iVolume * 0.01f, pos, vel);
			return;
		}
	}
}

// 0x21bda0 CCharacterSoundManager::HandlePlayerSounds
void CCharacterSoundManager::HandlePlayerSounds() {
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->CLifeSystem::GetPlayer(EPlayer1);
	if (player == nullptr) {
		m_playerEvents = 0;
		return;
	}
	CAutoPtr_CCharacter_int_ piCharacter = player->GetCharacter();
	CCharacter *character = piCharacter.m_pPointer;
	if (character == nullptr) {
		m_playerEvents = 0;
		return;
	}
	if ((m_playerEvents & 0x90) != 0) {
		if (!character->IsDriving()) {
			Footstep(CAutoPtr_const_CCharacter_int_{character});
		}
	}
	if ((m_playerEvents & 0x4000000) != 0) {
		if (character->GetWeapon().m_pPointer != nullptr) {
			CGunSoundManager *gun = (CGunSoundManager *)_7hamster_g_aSingletons[99];
			MAv4 pos = character->GetPosition();
			EWeapons weaponType = (EWeapons)character->GetWeapon().m_pPointer->GetWeaponType();
			gun->CGunSoundManager::Cock(pos, weaponType);
		}
	}
	if ((m_playerEvents & 0x2000000) != 0) {
		if (character->GetWeapon().m_pPointer != nullptr) {
			CGunSoundManager *gun = (CGunSoundManager *)_7hamster_g_aSingletons[99];
			MAv4 pos = character->GetPosition();
			EWeapons weaponType = (EWeapons)character->GetWeapon().m_pPointer->GetWeaponType();
			gun->CGunSoundManager::Reload(pos, weaponType);
		}
	}
	m_playerEvents = 0;
}

// 0x21bf68 CCharacterSoundManager::StorePlayerEvents
void CCharacterSoundManager::StorePlayerEvents() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 events;
  uint lastPlayerEvents;
  IPlayer *player;
  CAutoPtr_CCharacter_int_ CVar3;
  uint32 animationEvents;
  
  player = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayer(EPlayer1);
  if ((player != nullptr) && (CVar3 = (player)->GetCharacter(), CVar3.m_pPointer != nullptr)) {
    animationEvents = ((CVar3.m_pPointer))->GetAnimationEvents();
    lastPlayerEvents = this->m_lastPlayerEvents;
    this->m_lastPlayerEvents = animationEvents;
    this->m_playerEvents = this->m_playerEvents | animationEvents & ~lastPlayerEvents;
  }
  return;
}

// 0x21c120 CCharacterSoundManager::~CCharacterSoundManager
CCharacterSoundManager::~CCharacterSoundManager() {
	for (int i = 0; i < 4; i++) {
		if (m_pcCharacterSoundModules[i] != nullptr) {
			delete m_pcCharacterSoundModules[i];
		}
	}
	m_cLoader.CharacterSoundLoader::Release();
	// the PS2 then destroys m_cGeneralSounds[3..0], m_cFootsteps[1..0], m_cPlayerSound and m_cLoader: C++ member destruction does the same
}

// 0x21c240 CCharacterSoundManager::Initialise
void CCharacterSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharSounds *pCharHeader;
	// int i;
	uint32_t *pCharHeader = nullptr;
	if (pHeader != nullptr && pHeader->offsetCharacterSounds != 0) {
		pCharHeader = (uint32_t *)((char *)pHeader + (int32_t)pHeader->offsetCharacterSounds);
	}
	if (pCharHeader == nullptr) {
		m_pCharGlobal = nullptr;
		m_pCharPlayer = nullptr;
		m_pCharFootsteps = nullptr;
		m_nFootsteps = 0;
	} else {
		m_pCharGlobal = (pCharHeader[0] == 0) ? nullptr : (SCharGlobal *)((char *)pCharHeader + (int32_t)pCharHeader[0]);
		m_pCharPlayer = (pCharHeader[1] == 0) ? nullptr : (SCharPlayer *)((char *)pCharHeader + (int32_t)pCharHeader[1]);
		m_pCharFootsteps = (pCharHeader[3] == 0) ? nullptr : (SCharFootstep *)((char *)pCharHeader + (int32_t)pCharHeader[3]);
		m_nFootsteps = pCharHeader[2];
	}
	for (int i = 7; i >= 0; i--) {
		m_lastSample[i] = 0xffffffff;
	}
	m_lastPlayerEvents = 0;
	m_bInitialised = true;
	m_playerEvents = 0;
	m_bCharSoundEnabled = true;
}

// 0x21c2e8 CCharacterSoundManager::Release
void CCharacterSoundManager::Release() {
  this->Silence();
  this->m_bInitialised = false;
  return;
}

// 0x21c310 CCharacterSoundManager::Step
void CCharacterSoundManager::Step(struct MAv4 unused0, uint32 loadBalanceFrame) {
  if (loadBalanceFrame < 5) {
                    /* WARNING: Switch is manually overridden */
    switch(loadBalanceFrame) {
    case 0:
      ((CharacterSoundModule *)(this->m_pcCharacterSoundModules[0]))->Step();
      break;
    case 1:
      ((CharacterSoundModule *)(this->m_pcCharacterSoundModules[1]))->Step();
      break;
    case 2:
      ((CharacterSoundModule *)(this->m_pcCharacterSoundModules[2]))->Step();
      break;
    case 3:
      ((CharacterSoundModule *)(this->m_pcCharacterSoundModules[3]))->Step();
      break;
    case 4:
      this->HandlePlayerSounds();
    }
  }
  this->StorePlayerEvents();
  return;
}

// 0x21c3a8 CCharacterSoundManager::Silence
void CCharacterSoundManager::Silence() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  COneTimeSound *pCVar1;
  int i;
  
  i = 1;
  pCVar1 = this->m_cFootsteps;
  ((COneTimeSound *)(&this->m_cPlayerSound))->Stop();
  do {
    i = i + -1;
    pCVar1->Stop();
    pCVar1 = pCVar1 + 1;
  } while (-1 < i);
  pCVar1 = this->m_cGeneralSounds;
  i = 3;
  do {
    i = i + -1;
    pCVar1->Stop();
    pCVar1 = pCVar1 + 1;
  } while (-1 < i);
  this->m_playerEvents = 0;
  return;
}

// 0x21c428 CCharacterSoundManager::HealthPickup
void CCharacterSoundManager::HealthPickup() {
	if (m_pCharPlayer == nullptr) {
		return;
	}
	m_cPlayerSound.Stop();
	SCharPlayer *player = m_pCharPlayer;
	m_cPlayerSound.Trigger((int)player->iBank, (int)player->iHealth, 1.0f, (float)(int)player->iHealthVolume * 0.01f);
}

// 0x21c4a0 CCharacterSoundManager::Melee
void CCharacterSoundManager::Melee(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharPlayerMelee *pMelee;
	if (m_pCharPlayer == nullptr) {
		return;
	}
	m_cPlayerSound.Stop();
	SCharPlayerMelee *pMelee;
	if (((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 0) {
		pMelee = &m_pCharPlayer->sMelee[0];
	} else {
		pMelee = &m_pCharPlayer->sMelee[1];
	}
	m_cPlayerSound.Trigger((int)pMelee->iBank, (int)pMelee->iSample, 1.0f, (float)(int)pMelee->iVolume * 0.01f, pos);
}

// 0x21c558 CCharacterSoundManager::Fell
void CCharacterSoundManager::Fell(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	if (m_pCharPlayer == nullptr) {
		return;
	}
	for (int i = 0; i < 4; i++) {
		if (m_cGeneralSounds[i].m_piChannel.m_pPointer == nullptr) {
			m_cGeneralSounds[i].Trigger((int)m_pCharPlayer->iBank, (int)m_pCharPlayer->iFall, 1.0f, (float)(int)m_pCharPlayer->iFallVolume * 0.01f, pos);
			return;
		}
	}
}

// 0x21c5e8 CCharacterSoundManager::Splash
void CCharacterSoundManager::Splash(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	if (m_pCharGlobal == nullptr) {
		return;
	}
	for (int i = 0; i < 4; i++) {
		if (m_cGeneralSounds[i].m_piChannel.m_pPointer == nullptr) {
			m_cGeneralSounds[i].Trigger((int)m_pCharGlobal->iBank, (int)m_pCharGlobal->iSplash, 1.0f, (float)(int)m_pCharGlobal->iSplashVolume * 0.01f, pos);
			return;
		}
	}
}

// 0x21c678 CCharacterSoundManager::Thwack
void CCharacterSoundManager::Thwack(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	if (m_pCharGlobal == nullptr) {
		return;
	}
	for (int i = 0; i < 4; i++) {
		if (m_cGeneralSounds[i].m_piChannel.m_pPointer == nullptr) {
			m_cGeneralSounds[i].Trigger((int)m_pCharGlobal->iBank, (int)m_pCharGlobal->iThwack, 1.0f, (float)(int)m_pCharGlobal->iThwackVolume * 0.01f, pos);
			return;
		}
	}
}

// 0x21c708 CCharacterSoundManager::Shot
void CCharacterSoundManager::Shot(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int index;
	if (m_pCharGlobal == nullptr) {
		return;
	}
	for (int i = 0; i < 4; i++) {
		if (m_cGeneralSounds[i].m_piChannel.m_pPointer == nullptr) {
			uint32_t index = (uint32_t)ps2_rand();
			if ((index & 3) == 3) {
				return;
			}
			m_cGeneralSounds[i].Trigger((int)m_pCharGlobal->iBank, (int)m_pCharGlobal->iShot[index & 3], 1.0f, (float)(int)m_pCharGlobal->iShotVolume * 0.01f, pos);
			return;
		}
	}
}

// 0x21c7e0 CCharacterSoundManager::Kicked
void CCharacterSoundManager::Kicked(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	if (m_pCharGlobal == nullptr) {
		return;
	}
	for (int i = 0; i < 4; i++) {
		if (m_cGeneralSounds[i].m_piChannel.m_pPointer == nullptr) {
			m_cGeneralSounds[i].Trigger((int)m_pCharGlobal->iBank, (int)m_pCharGlobal->iKicked, 1.0f, (float)(int)m_pCharGlobal->iKickedVolume * 0.01f, pos);
			return;
		}
	}
}

// 0x21c870 CCharacterSoundManager::PlayCharacterSound
int CCharacterSoundManager::PlayCharacterSound(struct CAutoPtr_const_CCharacter_int_ piCharacter, uint category) {
  bool bVar1;
  ECharacterType characterType;
  int iVar2;
  
  if (category == 0) {
    bVar1 = ((piCharacter.m_pPointer))->IsDead();
    if (!bVar1) {
      goto LAB_0021c8c0;
    }
    this->m_lastSample[0] = 0xffffffff;
  }
LAB_0021c8c0:
  characterType =
       ((piCharacter.m_pPointer))->GetCharacterType();
  iVar2 = this->PlayCharacterSound(CAutoPtr_const_IMovingObject_int_{(decltype(CAutoPtr_const_IMovingObject_int_::m_pPointer))(piCharacter.m_pPointer)}, characterType, category);
  return iVar2;
}

// 0x21c900 CCharacterSoundManager::PlayCharacterSound
int CCharacterSoundManager::PlayCharacterSound(struct CAutoPtr_const_IMovingObject_int_ piMovingObject, ECharacterType characterType, uint category) {
	if (category < 8 && m_bCharSoundEnabled != false && m_pCharGlobal != nullptr) {
		int sample = ps2_rand() % 6;
		if (m_lastSample[category] != (uint32_t)sample) {
			for (int i = 0; i < 4; i++) {
				if (m_pcCharacterSoundModules[i]->m_eState == EState_Idle) {
					m_pcCharacterSoundModules[i]->Play(piMovingObject, characterType, category * 6 + sample, (float)(int)m_pCharGlobal->iSpeechVolume * 0.01f);
					m_lastSample[category] = (uint32_t)sample;
					return sample;
				}
			}
		}
	}
	return -1;
}

// 0x21ca40 CCharacterSoundManager::StopCharacterSound
void CCharacterSoundManager::StopCharacterSound(struct CAutoPtr_const_IMovingObject_int_ piMovingObject) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  CharacterSoundModule **ppCVar1;
  int i;
  
  ppCVar1 = this->m_pcCharacterSoundModules;
  i = 3;
  do {
    i = i + -1;
    if (((*ppCVar1)->m_piMovingObject).m_pPointer == piMovingObject.m_pPointer) {
      ((CharacterSoundModule *)(*ppCVar1))->Stop();
    }
    ppCVar1 = ppCVar1 + 1;
  } while (-1 < i);
  return;
}

// 0x21ca98 CCharacterSoundManager::IsCharacterPlayingSound
bool CCharacterSoundManager::IsCharacterPlayingSound(struct CAutoPtr_const_IMovingObject_int_ piMovingObject) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  CharacterSoundModule **ppCVar1;
  int i;
  
  ppCVar1 = this->m_pcCharacterSoundModules;
  i = 0;
  do {
    i = i + 1;
    if (((*ppCVar1)->m_piMovingObject).m_pPointer == piMovingObject.m_pPointer) {
      return true;
    }
    ppCVar1 = ppCVar1 + 1;
  } while (i < 4);
  return false;
}

// 0x21cad0 CCharacterSoundManager::EnableCharacterSounds
void CCharacterSoundManager::EnableCharacterSounds(bool bEnabled) {
  this->m_bCharSoundEnabled = bEnabled;
  return;
}

// 0x21cad8 CCharacterSoundManager::GetFootstepSettings
struct SCharFootstep *CCharacterSoundManager::GetFootstepSettings(int material) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 bit;
	// uint32 i;
  SCharFootstep *pSVar1;
  SCharFootstep *pSVar2;
  uint i;
  
  pSVar1 = this->m_pCharFootsteps;
  if ((pSVar1 != nullptr) && (-1 < (long)material)) {
    i = 0;
    if (this->m_nFootsteps != 0) {
      pSVar2 = pSVar1;
      do {
        i = i + 1;
        if ((pSVar2->materialBitArray & 1L << (long)material) != 0) {
          return pSVar1;
        }
        pSVar2 = pSVar2 + 1;
        pSVar1 = pSVar1 + 1;
      } while (i < this->m_nFootsteps);
    }
  }
  return nullptr;
}

