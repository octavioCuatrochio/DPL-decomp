// STATUS: PORTED untested: 0x26b2c0(PS2 crashed on every input: mocked CreateObject returns garbage; reviewed against asm)
// bucket: auto   PS2 file: Projects/Driver4/Simulation/Characters/WeaponsStore.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/WeaponsStore.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26a150 CWeaponsStore::Initialise
void CWeaponsStore::Initialise() {
	// Hand-written from the asm (0x26a150): each entry is built in a stack temporary (inlined weapons.h
	// constructors) and copied whole into m_aWeapons[i] / m_sWeaponDamageValues[i].
	struct WeaponInit { EWeapons w; type__6_11361 g; uint32 clip; int anim; uint8 prio; float range, delay; bool aut; float minDev, maxDev; uint32 carry; float d[5]; int rt; };
	static const WeaponInit table[18] = {
		{eWeapon70_Revolver, REVOLVER, 8, 1, 0, 60.0f, 0.2f, false, 0.0f, 0.07f, 0, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon70_Glock, GLOCK18, 10, 1, 1, 60.0f, 0.2f, false, 0.0f, 0.07f, 0, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon70_Magnum, MAGNUM, 7, 1, 2, 90.0f, 1.0f, false, 0.0f, 0.06f, 70, {1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 1},
		{eWeapon70_Uzi, UZI, 32, 1, 3, 70.0f, 0.1f, true, 0.0f, 0.14f, 960, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon70_AR10, AR10, 30, 2, 4, 120.0f, 0.1f, true, 0.0f, 0.1f, 600, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon70_Shotgun, SHOTGUN, 8, 2, 5, 20.0f, 1.0f, false, 0.0f, 0.1f, 160, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon70_GrenadeLauncher, GRENADELAUNCHER, 1, 2, 6, 50.0f, 0.1f, false, 0.0f, 0.1f, 10, {0.3f, 0.3f, 0.3f, 0.3f, 0.3f}, 1},
		{eWeapon00_Beretta, BERETTA, 10, 1, 7, 70.0f, 0.2f, false, 0.0f, 0.05f, 0, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon00_DesertEagle, DESERTEAGLE, 8, 1, 8, 70.0f, 0.5f, false, 0.0f, 0.05f, 120, {0.5f, 0.5f, 0.5f, 0.5f, 0.5f}, 1},
		{eWeapon00_P90, P90, 50, 1, 9, 70.0f, 0.1f, true, 0.0f, 0.1f, 2000, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon00_MP7, MP7, 40, 2, 10, 100.0f, 0.1f, true, 0.0f, 0.085f, 1200, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon00_Styer, STYER, 30, 2, 11, 120.0f, 0.1f, true, 0.0f, 0.07f, 900, {0.3f, 0.3f, 0.3f, 0.3f, 0.3f}, 1},
		{eWeapon00_Bullpup, BULLPUP, 12, 2, 12, 20.0f, 0.95f, true, 0.0f, 0.07f, 240, {0.2f, 0.2f, 0.2f, 0.2f, 0.2f}, 1},
		{eWeapon00_HK69, ROCKETLAUNCHER, 1, 1, 13, 50.0f, 1.0f, false, 0.0f, 0.1f, 10, {0.3f, 0.3f, 0.3f, 0.3f, 0.3f}, 1},
		{eWeapon00_MiniGun, MINIGUN, 100, 2, 14, 80.0f, 0.05f, true, 0.0f, 0.1f, 500, {0.3f, 0.3f, 0.3f, 0.3f, 0.3f}, 1},
		{eWeapon70_Grenade, AR10, 0, 1, 15, 1234.5f, 0.0f, false, 0.05f, 0.1f, 0, {0.1f, 0.6f, 0.3f, 0.0f, 0.0f}, 2},
		{eWeapon00_Rocket, AR10, 0, 1, 16, 1234.5f, 0.0f, false, 0.05f, 0.1f, 0, {0.1f, 0.6f, 0.3f, 0.0f, 0.0f}, 2},
		{eWeapon70_SpeedGun, SPEEDGUN, 0, 1, 17, 1234.5f, 0.0f, false, 0.05f, 0.1f, 0, {0.1f, 0.6f, 0.3f, 0.0f, 0.0f}, 2},
	};
	for (int i = 0; i < 18; i++) {
		const WeaponInit &t = table[i];
		WeaponData &wd = this->m_aWeapons[i];
		wd.m_eWeapon = t.w;
		wd.m_gadget = t.g;
		wd.m_clipSize = t.clip;
		wd.ammoLeft = t.clip;
		wd.m_eWeaponAnimType = (eWeaponAnimType)t.anim;
		wd.m_priority = t.prio;
		wd.maxRange = t.range;
		wd.m_fireDelay = t.delay;
		wd.m_automatic = t.aut;
		wd.m_fMinDeviation = t.minDev;
		wd.m_fMaxDeviation = t.maxDev;
		wd.m_maxAmmoCarryable = t.carry;
		SWeaponDamage &dv = this->m_sWeaponDamageValues[i];
		for (int k = 0; k < 5; k++) dv.m_fDamageValues[k] = t.d[k];
		dv.m_eRangeType = (eRangeType)t.rt;
	}
	this->m_fLinearRangeLimits[0] = 10.0f;
	this->m_fLinearRangeLimits[1] = 50.0f;
	this->m_fLinearRangeLimits[2] = 100.0f;
	this->m_fLinearRangeLimits[3] = 150.0f;
	this->m_fLinearRangeLimits[4] = 200.0f;
	this->m_fBlastDamageLimits[0] = 3.0f;
	this->m_fBlastDamageLimits[1] = 6.0f;
	this->m_fBlastDamageLimits[2] = 8.0f;
	this->m_fBlastDamageLimits[3] = 10.0f;
	this->m_fBlastDamageLimits[4] = 10.0f;
	hamster__CreateCageObject(ECageType_Weapon, 10);
}

// 0x26b2c0 CWeaponsStore::GetWeapon
struct CAutoPtr_IWeapon_int_ CWeaponsStore::GetWeapon(EWeapons eWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// struct WeaponData *pWeapon;
	// creator_function_return_type p;
	// uint32 i;
  IWeapon *pIVar1;
  EWeapons EVar2;
  WeaponData *pWVar3;
  uint i;
  WeaponData *weaponDataPtr;
  WeaponData *pWVar5;
  
  pIVar1 = (IWeapon *)(hamster__CreateObject(EFactoryType_Weapon));
  hamster__GetFactoryName(EFactoryType_Weapon);
  pWVar3 = this->m_aWeapons;
  weaponDataPtr = (WeaponData *)0x0;
  i = 0;
  EVar2 = pWVar3->m_eWeapon;
  pWVar5 = pWVar3;
  while( true ) {
    if (EVar2 == eWeapon) {
      weaponDataPtr = pWVar5;
    }
    i = i + 1;
    pWVar5 = pWVar5 + 1;
    pWVar3 = pWVar3 + 1;
    if ((0x11 < i) || (weaponDataPtr != (WeaponData *)0x0)) break;
    EVar2 = pWVar3->m_eWeapon;
  }
  (pIVar1)->Initialise(weaponDataPtr, 0, false, 0);
  return CAutoPtr_IWeapon_int_{(decltype(CAutoPtr_IWeapon_int_::m_pPointer))(pIVar1)};
}

// 0x26b368 CWeapon::Reload
bool CWeapon::Reload() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bReload;
	// uint32 ammoWanted;
  bool bReload;
  uint32 ammoWanted;
  WeaponData *pWVar3;
  
  bReload = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_InfiniteAmmo);
  if (this->m_bInfiniteClips == false) {
    if (!bReload) {
      bReload = (this)->CanReload();
      if (!bReload) {
        return false;
      }
      ammoWanted = this->m_totalAmmo - (this->m_weaponData->m_clipSize - this->m_ammo);
      if ((int)ammoWanted < 0) {
        ammoWanted = this->m_ammo + this->m_totalAmmo;
        this->m_totalAmmo = 0;
      }
      else {
        this->m_totalAmmo = ammoWanted;
        ammoWanted = this->m_weaponData->m_clipSize;
      }
      this->m_ammo = ammoWanted;
      return true;
    }
    pWVar3 = this->m_weaponData;
  }
  else {
    pWVar3 = this->m_weaponData;
  }
  this->m_ammo = pWVar3->m_clipSize;
  return true;
}

// 0x26b468 CWeaponsStore::~CWeaponsStore
CWeaponsStore::~CWeaponsStore() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  hamster__DeleteCageObject(ECageType_Weapon);

  return;
}

// 0x26b4c8 CWeaponsStore::weaponData
struct WeaponData &CWeaponsStore::weaponData(EWeapons weapon) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int weaponDataIndex;
  WeaponData *pWVar1;
  WeaponData *pWVar2;
  WeaponData *pWVar3;
  uint weaponDataIndex;
  
  pWVar2 = this->m_aWeapons;
  weaponDataIndex = 0;
  pWVar1 = pWVar2;
  pWVar3 = pWVar2;
  do {
    weaponDataIndex = weaponDataIndex + 1;
    if (pWVar1->m_eWeapon == weapon) {
      return *(pWVar3);
    }
    pWVar3 = pWVar3 + 1;
    pWVar1 = pWVar1 + 1;
  } while (weaponDataIndex < 0x12);
  return *(pWVar2);
}

// 0x26b508 CWeaponsStore::GetDamage
float CWeaponsStore::GetDamage(EWeapons eWeapon, float range) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// float damage;
	// float *LimitsToUse;
	// uint j;
	// Hand-written from the asm (0x26b508).
	uint32 i = 0;
	while (i < 18 && this->m_aWeapons[i].m_eWeapon != eWeapon) i++;
	if (i >= 18) return 0.0f;
	const float *LimitsToUse = this->m_fLinearRangeLimits;
	uint j = 0;
	if (!(range < LimitsToUse[0])) {
		for (j = 1;; j++) {
			if (j >= 5) return 0.0f;
			if (range < LimitsToUse[j]) break;
		}
	}
	return this->m_sWeaponDamageValues[i].m_fDamageValues[j];
}

// 0x26b5a8 CWeaponsStore::GetAnimType
eWeaponAnimType CWeaponsStore::GetAnimType(EWeapons eWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  uint i;
  eWeaponAnimType *peVar2;
  
  peVar2 = &this->m_aWeapons[0].m_eWeaponAnimType;
  i = 0;
  do {
    i = i + 1;
    if (((WeaponData *)(peVar2 + -4))->m_eWeapon == eWeapon) {
      return *peVar2;
    }
    peVar2 = peVar2 + 0xc;
  } while (i < 0x12);
  return eWeaponAnimType_Bad;
}

// 0x26b5d8 CWeaponsStore::GetRange
float CWeaponsStore::GetRange(EWeapons eWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  uint i;
  float *pfVar2;
  
  pfVar2 = &this->m_aWeapons[0].maxRange;
  i = 0;
  do {
    i = i + 1;
    if (((WeaponData *)(pfVar2 + -6))->m_eWeapon == eWeapon) {
      return *pfVar2;
    }
    pfVar2 = pfVar2 + 0xc;
  } while (i < 0x12);
  return 0.0f;
}

// 0x26b610 CWeaponsStore::GetMinDeviation
float CWeaponsStore::GetMinDeviation(EWeapons eWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  uint i;
  float *pfVar2;
  
  pfVar2 = &this->m_aWeapons[0].m_fMinDeviation;
  i = 0;
  do {
    i = i + 1;
    if (((WeaponData *)(pfVar2 + -9))->m_eWeapon == eWeapon) {
      return *pfVar2;
    }
    pfVar2 = pfVar2 + 0xc;
  } while (i < 0x12);
  return 0.0f;
}

// 0x26b648 CWeaponsStore::GetMaxDeviation
float CWeaponsStore::GetMaxDeviation(EWeapons eWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  uint i;
  float *pfVar2;
  
  pfVar2 = &this->m_aWeapons[0].m_fMaxDeviation;
  i = 0;
  do {
    i = i + 1;
    if (((WeaponData *)(pfVar2 + -10))->m_eWeapon == eWeapon) {
      return *pfVar2;
    }
    pfVar2 = pfVar2 + 0xc;
  } while (i < 0x12);
  return 0.0f;
}

// 0x26b680 CWeaponsStore::Step
void CWeaponsStore::Step() {
  return;
}

// 0x26b688 CWeapon::CWeapon
CWeapon::CWeapon() {
	// PS2 vtable store (CWeapon_virtual_table): no PC equivalent
	this->m_weaponData = nullptr;
	this->m_totalAmmo = 0;
	this->m_ammo = 0;
	this->m_bInfiniteClips = false;
	this->m_fireCounter = 0;
	this->m_accuracyCounter = 0;
	WeaponData &weaponDataRef = ((IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore])->weaponData((EWeapons)0);
	this->CWeapon::Initialise(&weaponDataRef, 0, false, 0);
}

// 0x26b708 CWeapon::Initialise
void CWeapon::Initialise(struct WeaponData *weaponDataPtr, int32 totalAmmo, bool infiniteClips, int32 fireCounter) {
  EWeapons eWeapon;
  uint32 uVar2;
  
  this->m_weaponData = weaponDataPtr;
  uVar2 = weaponDataPtr->m_clipSize;
  this->m_bInfiniteClips = infiniteClips;
  this->m_ammo = uVar2;
  if (infiniteClips) {
    this->m_totalAmmo = 999;
  }
  this->m_totalAmmo = totalAmmo;
  if (this->m_bInfiniteClips == false) {
    uVar2 = (this)->GetMaxAmmoCarryable();
    if (this->m_totalAmmo <= uVar2) {
      this->m_fireCounter = fireCounter;
      goto LAB_0026b788;
    }
    uVar2 = (this)->GetMaxAmmoCarryable();
    this->m_totalAmmo = uVar2;
  }
  this->m_fireCounter = fireCounter;
LAB_0026b788:
  eWeapon = this->m_weaponData->m_eWeapon;
  if ((eWeapon == eWeapon70_Revolver) || (eWeapon == eWeapon00_Beretta)) {
    this->m_totalAmmo = 999;
    this->m_bInfiniteClips = true;
  }
  return;
}

// 0x26b7c8 CWeapon::AddClip
void CWeapon::AddClip(uint32 numClips) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 maxammo;
  uint32 maxammo;
  
  if (this->m_bInfiniteClips == false) {
    this->m_totalAmmo = this->m_totalAmmo + numClips * this->m_weaponData->m_clipSize;
    maxammo = (this)->GetMaxAmmoCarryable();
    if (maxammo < this->m_totalAmmo) {
      this->m_totalAmmo = maxammo;
    }
  }
  return;
}

// 0x26b838 CWeapon::AddAmmo
void CWeapon::AddAmmo(uint32 numAmmo) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 maxammo;
  uint32 maxammo;
  
  if (this->m_bInfiniteClips == false) {
    this->m_totalAmmo = this->m_totalAmmo + numAmmo;
    maxammo = (this)->GetMaxAmmoCarryable();
    if (maxammo < this->m_totalAmmo) {
      this->m_totalAmmo = maxammo;
    }
  }
  return;
}

// 0x26b898 CWeapon::SetInfiniteAmmo
void CWeapon::SetInfiniteAmmo(bool infinitAmmo) {
  if (infinitAmmo) {
    this->m_totalAmmo = 999;
  }
  this->m_bInfiniteClips = infinitAmmo;
  return;
}

// 0x26b8b0 CWeapon::CanShoot
bool CWeapon::CanShoot() {
  bool bVar1;
  
  bVar1 = false;
  if (this->m_ammo != 0) {
    bVar1 = this->m_fireCounter == 0;
  }
  return bVar1;
}

// 0x26b8d0 CWeapon::IsFireCounterZero
bool CWeapon::IsFireCounterZero() {
  return this->m_fireCounter == 0;
}

// 0x26b8e0 CWeapon::CanReload
bool CWeapon::CanReload() {
  bool isCheatActive;
  bool bVar2;
  
  isCheatActive = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_InfiniteAmmo);
  bVar2 = false;
  if ((this->m_totalAmmo != 0) || (isCheatActive)) {
    bVar2 = this->m_ammo != this->m_weaponData->m_clipSize;
  }
  return bVar2;
}

// 0x26b940 CWeapon::Shoot
bool CWeapon::Shoot() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bShoot;
  uint32 ammo;
  int iVar2;
  float fireDelay;
  
  ammo = this->m_ammo;
  if (ammo != 0) {
    this->m_ammo = ammo - 1;
  }
  this->m_fireCounter = (int)(this->m_weaponData->m_fireDelay * 120.0f);
  fireDelay = this->m_weaponData->m_fireDelay;
  iVar2 = this->m_accuracyCounter + (int)((fireDelay + fireDelay) * 120.0f);
  this->m_accuracyCounter = iVar2;
  if (0x78 < iVar2) {
    this->m_accuracyCounter = 0x78;
  }
  return ammo != 0;
}

// 0x26b9b8 CWeapon::Step
void CWeapon::Step() {
  if (0 < this->m_fireCounter) {
    this->m_fireCounter = this->m_fireCounter + -1;
  }
  if (0 < this->m_accuracyCounter) {
    this->m_accuracyCounter = this->m_accuracyCounter + -1;
  }
  return;
}

// 0x26b9e0 CWeapon::ReloadSingleBullet
bool CWeapon::ReloadSingleBullet() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bReload;
  bool bReload;
  WeaponData *pWVar2;
  
  bReload = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_InfiniteAmmo);
  if (this->m_bInfiniteClips == false) {
    if (!bReload) {
      bReload = (this)->CanReload();
      if (bReload) {
        this->m_ammo = this->m_ammo + 1;
        this->m_totalAmmo = this->m_totalAmmo - 1;
        return true;
      }
      return false;
    }
    pWVar2 = this->m_weaponData;
  }
  else {
    pWVar2 = this->m_weaponData;
  }
  if (this->m_ammo < pWVar2->m_clipSize) {
    this->m_ammo = this->m_ammo + 1;
  }
  return true;
}

// 0x26ba88 CWeapon::GetWeaponType
EWeapons CWeapon::GetWeaponType() {
  return this->m_weaponData->m_eWeapon;
}

// 0x26ba98 CWeapon::GetAmmo
uint32 CWeapon::GetAmmo() {
  return this->m_ammo;
}

// 0x26baa0 CWeapon::SetAmmo
void CWeapon::SetAmmo(uint32 ammo) {
  this->m_ammo = ammo;
  return;
}

// 0x26baa8 CWeapon::SetTotalAmmo
void CWeapon::SetTotalAmmo(uint32 totalAmmo) {
  uint32 uVar1;
  
  uVar1 = (this)->GetMaxAmmoCarryable();
  if (uVar1 < totalAmmo) {
    uVar1 = (this)->GetMaxAmmoCarryable();
    this->m_totalAmmo = uVar1;
  }
  else {
    this->m_totalAmmo = totalAmmo;
  }
  return;
}

// 0x26bb10 CWeapon::GetMaxAmmoCarryable
uint32 CWeapon::GetMaxAmmoCarryable() {
  bool isCheatActive;
  uint32 uVar2;
  
  isCheatActive = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_DoubleAmmoCapacity);
  if (isCheatActive) {
    uVar2 = this->m_weaponData->m_maxAmmoCarryable << 1;
  }
  else {
    uVar2 = this->m_weaponData->m_maxAmmoCarryable;
  }
  return uVar2;
}

// 0x26bb58 CWeapon::GetClipSize
uint32 CWeapon::GetClipSize() {
  return this->m_weaponData->m_clipSize;
}

// 0x26bb68 CWeapon::HasInfinteAmmo
bool CWeapon::HasInfinteAmmo() {
  return this->m_bInfiniteClips;
}

// 0x26bb70 CWeapon::IsAutomatic
bool CWeapon::IsAutomatic() {
  return this->m_weaponData->m_automatic;
}

// 0x26bb80 CWeapon::GetWeaponData
struct WeaponData *CWeapon::GetWeaponData() {
  return this->m_weaponData;
}

// 0x26bb88 CWeapon::GetCurrentDeviation
float CWeapon::GetCurrentDeviation() {
  float fMinDeviation;
  
  fMinDeviation = this->m_weaponData->m_fMinDeviation;
  return fMinDeviation + (this->m_weaponData->m_fMaxDeviation - fMinDeviation) * 0.008333334f *
                 (float)this->m_accuracyCounter;
}

// 0x3b5658 CWeaponsStore::CWeaponsStore
CWeaponsStore::CWeaponsStore() {
  WeaponData *pWVar1;
  SWeaponDamage *pSVar2;
  int iVar3;
  
  iVar3 = 0x11;

  pWVar1 = this->m_aWeapons;
  do {
    pWVar1->m_eWeapon = eWeapon_Invalid;
    iVar3 = iVar3 + -1;
    pWVar1->m_gadget = REVOLVER;
    pWVar1->m_clipSize = 0;
    pWVar1->ammoLeft = 0;
    pWVar1->m_eWeaponAnimType = eWeaponAnimType_1Handed;
    pWVar1->m_priority = '\0';
    pWVar1->maxRange = 0.0f;
    pWVar1->m_fireDelay = 0.0f;
    pWVar1->m_automatic = false;
    pWVar1->m_fMinDeviation = 0.0f;
    pWVar1->m_fMaxDeviation = 0.0f;
    pWVar1->m_maxAmmoCarryable = 0;
    pWVar1 = pWVar1 + 1;
  } while (iVar3 != -1);
  iVar3 = 0x11;
  pSVar2 = this->m_sWeaponDamageValues;
  do {
    pSVar2->m_fDamageValues[0] = 0.0f;
    iVar3 = iVar3 + -1;
    pSVar2->m_fDamageValues[1] = 0.0f;
    pSVar2->m_fDamageValues[2] = 0.0f;
    pSVar2->m_fDamageValues[3] = 0.0f;
    pSVar2->m_fDamageValues[4] = 0.0f;
    pSVar2->m_eRangeType = eInvalidRange;
    pSVar2 = pSVar2 + 1;
  } while (iVar3 != -1);
}

