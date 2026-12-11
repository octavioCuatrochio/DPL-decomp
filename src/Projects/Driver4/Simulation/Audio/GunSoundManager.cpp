// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/GunSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/GunSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21ede0 CGunSoundManager::CGunSoundManager
CGunSoundManager::CGunSoundManager() {
  bool bVar1;
  COneTimeSound *pCVar2;
  COneTimeSound *this_00;
  COneTimeSound *this_01;
  int iVar3;
  
  pCVar2 = this->m_cGunSounds;
  iVar3 = 0x17;
  do {
    iVar3 = iVar3 + -1;
    new ((void *)(pCVar2)) COneTimeSound();
    pCVar2 = pCVar2 + 1;
  } while (iVar3 != -1);
  pCVar2 = this->m_cReloadSounds;
  iVar3 = 1;
  this_00 = this->m_cBulletSounds;
  this_01 = this->m_cShellSounds;
  do {
    iVar3 = iVar3 + -1;
    new ((void *)(pCVar2)) COneTimeSound();
    pCVar2 = pCVar2 + 1;
  } while (iVar3 != -1);
  iVar3 = 3;
  do {
    iVar3 = iVar3 + -1;
    new ((void *)(this_00)) COneTimeSound();
    this_00 = this_00 + 1;
  } while (iVar3 != -1);
  iVar3 = 2;
  do {
    iVar3 = iVar3 + -1;
    new ((void *)(this_01)) COneTimeSound();
    this_01 = this_01 + 1;
  } while (iVar3 != -1);
  (this->m_cPickupSound).m_piChannel.m_pPointer = nullptr;
  iVar3 = 1;
  do {
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
  this->m_bInitialised = false;
}

// 0x21ef00 CGunSoundManager::~CGunSoundManager
CGunSoundManager::~CGunSoundManager() {
  COneTimeSound *pCVar1;
  COneTimeSound *this2;
  COneTimeSound *this3;
  
  ((C2DSoundWrapper *)(&this->m_cPickupSound))->Stop();
  if ((this != (CGunSoundManager *)0xfffffa40) && (this->m_cShellSounds != (COneTimeSound *)&this->m_cPickupSound)) {
    for (pCVar1 = this->m_cShellSounds + 2; pCVar1->~COneTimeSound(), this->m_cShellSounds != pCVar1; pCVar1 = pCVar1 + -1) {
    }
  }
  this3 = this->m_cBulletSounds;
  pCVar1 = this->m_cReloadSounds;
  if ((this != (CGunSoundManager *)0xfffffb00) && (this3 != this->m_cShellSounds)) {
    for (this2 = this->m_cBulletSounds + 3; this2->~COneTimeSound(), this3 != this2; this2 = this2 + -1) {
    }
  }
  if ((this != (CGunSoundManager *)0xfffffb60) && (pCVar1 != this3)) {
    for (this3 = this->m_cReloadSounds + 1; this3->~COneTimeSound(), pCVar1 != this3; this3 = this3 + -1) {
    }
  }
  if (this != (CGunSoundManager *)0xffffffe0) {
    this3 = this->m_cGunSounds + 0x17;
    while (this2 = this3, this->m_cGunSounds != pCVar1) {
      this2->~COneTimeSound();
      this3 = this2 + -1;
      pCVar1 = this2;
    }
  }
  return;
}

// 0x21f038 CGunSoundManager::Silence
void CGunSoundManager::Silence() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  CSoundChannel *this_00;
  COneTimeSound *pCVar1;
  int i;
  
  pCVar1 = this->m_cGunSounds;
  i = 0x17;
  do {
    i = i + -1;
    pCVar1->Stop();
    pCVar1 = pCVar1 + 1;
  } while (-1 < i);
  pCVar1 = this->m_cReloadSounds;
  i = 1;
  do {
    i = i + -1;
    pCVar1->Stop();
    pCVar1 = pCVar1 + 1;
  } while (-1 < i);
  pCVar1 = this->m_cBulletSounds;
  i = 3;
  do {
    i = i + -1;
    pCVar1->Stop();
    pCVar1 = pCVar1 + 1;
  } while (-1 < i);
  pCVar1 = this->m_cShellSounds;
  i = 2;
  do {
    i = i + -1;
    pCVar1->Stop();
    pCVar1 = pCVar1 + 1;
  } while (-1 < i);
  this_00 = (this->m_cPickupSound).m_piChannel.m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    (this->m_cPickupSound).m_piChannel.m_pPointer = nullptr;
  }
  return;
}

// 0x21f100 CGunSoundManager::Gunshot
void CGunSoundManager::Gunshot(MAv4ref position, EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGunSound *pGun;
	// int i;
	// int index;
	SGunSound *gun = GetWeaponSampleData(weapon);
	if (gun == nullptr) return;
	signed char *sampleRandom = _16CGunSoundManager_m_sampleRandom;
	for (int i = 0; i < 24; i++) {
		if (m_cGunSounds[i].m_piChannel.m_pPointer == nullptr) {
			if (sampleRandom[m_gunIndex] == -1) m_gunIndex = 0;
			int idx = sampleRandom[m_gunIndex];
			m_gunIndex = m_gunIndex + 1;
			if (gun->iSample[idx] == -1) idx = 0;
			m_cGunSounds[i].Trigger((int)gun->iBank, (int)gun->iSample[idx], gun->fPitch[idx], (float)(int)gun->iVolume[idx] * 0.01f, position, m_zeroVector);
			// queue the shell eject: first free of the 3 slots
			for (int j = 0; j < 3; j++) {
				if (m_shells[j].iShellDelay == 0) {
					m_shells[j].eWeapon = weapon;
					m_shells[j].v4Position = position;
					m_shells[j].iShellDelay = 0x5a;
					break;
				}
			}
			return;
		}
	}
}

// 0x21f270 CGunSoundManager::Reload
void CGunSoundManager::Reload(MAv4ref position, EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// int bank;
	// int sample;
	// float pitch;
	// float volume;
	// struct CAutoPtr_const_IVehicle_int_ piVehicle;
	// struct SGunSound *pGun;
	// int i;
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
	if (player == nullptr) return;
	CAutoPtr_CCharacter_int_ character = player->GetCharacter();
	if (character.m_pPointer == nullptr) return;
	long bank = -1;
	long sample = -1;
	float pitch = 0.0f;
	float volume = 0.0f;
	bool haveData = true;
	if (character.m_pPointer->IsDriving()) {
		CAutoPtr_const_IVehicle_int_ vehicle = character.m_pPointer->GetVehicle__c();
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
		eVehicleType vehicleClass = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass();
		bool bike = false;
		if (vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped) bike = true;
		SPickups *pickups = m_pPickups;
		if (bike) {
			bank = (long)pickups->iBank;
			volume = (float)(int)pickups->iBikeReloadVolume;
			sample = (long)pickups->iBikeReload;
		} else {
			bank = (long)pickups->iBank;
			volume = (float)(int)pickups->iCarReloadVolume;
			sample = (long)pickups->iCarReload;
		}
		pitch = 1.0f;
	} else {
		SGunSound *gun = GetWeaponSampleData(weapon);
		if (gun == nullptr) {
			haveData = false;
		} else {
			volume = (float)(int)gun->iReloadVolume;
			bank = (long)gun->iBank;
			sample = (long)gun->iReloadSample;
			pitch = gun->fReloadPitch;
		}
	}
	if (haveData) volume = volume * 0.01f;
	if (bank >= 0 && sample >= 0) {
		for (int i = 0; i < 2; i++) {
			if (m_cReloadSounds[i].m_piChannel.m_pPointer == nullptr) {
				m_cReloadSounds[i].Trigger((int)bank, (int)sample, pitch, volume, position, m_zeroVector);
				return;
			}
		}
	}
}

// 0x21f4a0 CGunSoundManager::Bullet
void CGunSoundManager::Bullet(MAv4ref position, EWeapons weapon, int surface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SBulletSound *pBullet;
	// int i;
	// int index;
	SBulletSound *bullet = GetBulletSampleData(weapon, surface);
	if (bullet == nullptr) return;
	signed char *sampleRandom = _16CGunSoundManager_m_sampleRandom;
	for (int i = 0; i < 4; i++) {
		if (m_cBulletSounds[i].m_piChannel.m_pPointer == nullptr) {
			if (sampleRandom[m_bulletIndex] == -1) m_bulletIndex = 0;
			int idx = sampleRandom[m_bulletIndex];
			m_bulletIndex = m_bulletIndex + 1;
			if (bullet->iSample[idx] == -1) idx = 0;
			m_cBulletSounds[i].Trigger((int)bullet->iBank, (int)bullet->iSample[idx], bullet->fPitch[idx], (float)(int)bullet->iVolume[idx] * 0.01f, position, m_zeroVector);
			return;
		}
	}
}

// 0x21f6d8 CGunSoundManager::Initialise
void CGunSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	if (pHeader == nullptr) {
		m_pPickups = nullptr;
		m_nGuns = 0;
		m_pGuns = nullptr;
		m_nBullets = 0;
		m_pBullets = nullptr;
	} else {
		SPickups *pickups = pHeader->offsetGuns == 0 ? nullptr : (SPickups *)((char *)pHeader + pHeader->offsetGuns);
		m_pPickups = pickups;
		m_pGuns = (SGunSound *)((uintptr_t)pickups + 0xc);  // pickups + 1 (SPickups is 0xc bytes)
		m_nGuns = pHeader->nGuns;
		m_nBullets = pHeader->nBullets;
		m_pBullets = pHeader->offsetBullets == 0 ? nullptr : (SBulletSound *)((char *)pHeader + pHeader->offsetBullets);
	}
	for (int i = 2; i >= 0; i--) m_shells[i].iShellDelay = 0;
	m_bInitialised = true;
	memset(&m_zeroVector, 0, sizeof(m_zeroVector));
	m_gunIndex = 0;
	m_bulletIndex = 0;
}

// 0x21f770 CGunSoundManager::Release
void CGunSoundManager::Release() {
  this->m_bInitialised = false;
  this->m_nGuns = 0;
  this->m_nBullets = 0;
  return;
}

// 0x21f780 CGunSoundManager::Step
void CGunSoundManager::Step(struct MAv4 unused0, unsigned int unused1) {
	for (int i = 0; i < 3; i++) {
		int delay = m_shells[i].iShellDelay;
		if (delay > 0) {
			delay = delay - 1;
			m_shells[i].iShellDelay = delay;
			if (delay == 0) {
				Shell(m_shells[i].v4Position, m_shells[i].eWeapon);
			}
		}
	}
}

// 0x21f7f8 CGunSoundManager::Cock
void CGunSoundManager::Cock(MAv4ref position, EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGunSound *pGun;
	// int i;
	SGunSound *gun = GetWeaponSampleData(weapon);
	if (gun == nullptr) return;
	if ((int16)gun->iBank < 0) return;
	if ((int8)gun->iCockSample < 0) return;
	for (int i = 0; i < 2; i++) {
		if (m_cReloadSounds[i].m_piChannel.m_pPointer == nullptr) {
			m_cReloadSounds[i].Trigger((int)(int16)gun->iBank, (int)(int8)gun->iCockSample, gun->fCockPitch, (float)(int)gun->iCockVolume * 0.01f, position, m_zeroVector);
			return;
		}
	}
}

// 0x21f8c8 CGunSoundManager::Shell
void CGunSoundManager::Shell(MAv4ref position, EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGunSound *pGun;
	// int i;
	SGunSound *gun = GetWeaponSampleData(weapon);
	if (gun == nullptr) return;
	if ((int8)gun->iShellSample < 0) return;
	for (int i = 0; i < 3; i++) {
		if (m_cShellSounds[i].m_piChannel.m_pPointer == nullptr) {
			m_cShellSounds[i].Trigger((int)gun->iBank, (int)(int8)gun->iShellSample, gun->fShellPitch, (float)(int)gun->iShellVolume * 0.01f, position, m_zeroVector);
			return;
		}
	}
}

// 0x21f988 CGunSoundManager::GetWeaponSampleData
struct SGunSound *CGunSoundManager::GetWeaponSampleData(EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  int8 *piVar1;
  SGunSound *pSVar2;
  uint i;
  
  i = 0;
  if (this->m_nGuns != 0) {
    pSVar2 = this->m_pGuns;
    piVar1 = &pSVar2->gunId;
    do {
      i = i + 1;
      if ((long)*piVar1 == (long)weapon) {
        return pSVar2;
      }
      piVar1 = piVar1 + 0x30;
      pSVar2 = pSVar2 + 1;
    } while (i < this->m_nGuns);
  }
  return nullptr;
}

// 0x21f9d0 CGunSoundManager::GetBulletSampleData
struct SBulletSound *CGunSoundManager::GetBulletSampleData(EWeapons unused0, int surface) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 val;
	// uint32 i;
  SBulletSound *pSVar1;
  SBulletSound *pSVar2;
  uint i;
  
  if (-1 < (long)surface) {
    i = 0;
    if (this->m_nBullets != 0) {
      pSVar2 = this->m_pBullets;
      pSVar1 = pSVar2;
      do {
        i = i + 1;
        if ((pSVar1->materialBitArray & 1L << (long)surface) != 0) {
          return pSVar2;
        }
        pSVar1 = pSVar1 + 1;
        pSVar2 = pSVar2 + 1;
      } while (i < this->m_nBullets);
    }
  }
  return nullptr;
}

