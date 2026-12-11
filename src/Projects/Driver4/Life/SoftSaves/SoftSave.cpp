// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/SoftSaves/SoftSave.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/SoftSaves/SoftSave.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d3090 SCharacterSoftSaveState::SetState
void SCharacterSoftSaveState::SetState(struct CAutoPtr_CLifeInstance_Character_int_ pMICharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IPlayerDriverBehaviour_int_ pDB;
	// struct CAutoPtr_CCharacterWeapons_int_ gb;
	// int i;
	if (pMICharacter.m_pPointer == nullptr) {
		return;
	}
	CLifeInstance_Character *ch = pMICharacter.m_pPointer;
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->CLifeSystem::GetPlayer(EPlayer1);
	CCharacter *character = ch->GetCharacter();
	if (character->IsDead()) {
		m_fHealth = static_cast<ILifePlayer *>(player)->GetMaxHealth();
	}
	ch->setHealth(m_fHealth);
	ch->SetArmour(m_fVulnerability);
	ch->SetFelony(m_characterFelony[0], (AIFelonySystemPatrolCarTypeEnum)0);
	ch->SetFelony(m_characterFelony[1], (AIFelonySystemPatrolCarTypeEnum)1);
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	profile->CProfileSettings::SetMoney(m_money);
	CAutoPtr_IPlayerDriverBehaviour_int_ db = player->GetDriverBehaviour();
	CAutoPtr_CCharacterWeapons_int_ gb = db.m_pPointer->GetGunBelt();
	if (!profile->CProfileSettings::IsCheatActive(eCheat_AllWeapons)) {
		gb.m_pPointer->CCharacterWeapons::ClearAllWeapons();
		for (int i = 0; i < m_numWeapons; i++) {
			gb.m_pPointer->CCharacterWeapons::AddWeaponAmmo((EWeapons)m_weapons[i].m_weapon, m_weapons[i].m_ammo, 0);
		}
		gb.m_pPointer->CCharacterWeapons::SelectWeapon();
	}
}

// 0x1d3240 SCharacterSoftSaveState::SaveState
void SCharacterSoftSaveState::SaveState(struct CAutoPtr_CLifeInstance_Character_int_ pMICharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IPlayerDriverBehaviour_int_ pDB;
	// struct CAutoPtr_CCharacterWeapons_int_ gb;
	// int i;
	// struct CAutoPtr_IWeapon_int_ pW;
	if (pMICharacter.m_pPointer == nullptr) {
		return;
	}
	CLifeInstance_Character *ch = pMICharacter.m_pPointer;
	m_fHealth = ch->health();
	m_fVulnerability = ch->CLifeInstance_Character::GetArmour();
	m_characterFelony[0] = ch->GetFelony((AIFelonySystemPatrolCarTypeEnum)0);
	m_characterFelony[1] = ch->GetFelony((AIFelonySystemPatrolCarTypeEnum)1);
	m_matrix = ch->GetMatrix();
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->CLifeSystem::GetPlayer(EPlayer1);
	CAutoPtr_IPlayerDriverBehaviour_int_ db = player->GetDriverBehaviour();
	CAutoPtr_CCharacterWeapons_int_ gb = db.m_pPointer->GetGunBelt();
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	m_numWeapons = 0;
	m_money = profile->m_current.sGameSettings.iMoney;
	m_iWeapon = gb.m_pPointer->CCharacterWeapons::GetWeaponType();
	for (int w = 0; w < 15; w++) {
		CAutoPtr_IWeapon_int_ weapon = gb.m_pPointer->CCharacterWeapons::FindSpecificWeapon((EWeapons)w);
		if (weapon.m_pPointer != nullptr) {
			m_weapons[m_numWeapons].m_weapon = w;
			m_weapons[m_numWeapons].m_ammo = weapon.m_pPointer->totalAmmo();
			m_numWeapons++;
		}
	}
}

// 0x1d3400 SVehicleSoftSaveState::SaveLifeInstanceState
void SVehicleSoftSaveState::SaveLifeInstanceState(struct CAutoPtr_CLifeInstance_Vehicle_int_ pMIVehicle) {
	if (pMIVehicle.m_pPointer == nullptr) {
		return;
	}
	CLifeInstance_Vehicle *veh = pMIVehicle.m_pPointer;
	m_bCanSmashStuff = veh->GetSmashStuff();
	m_matrix = static_cast<IMovingObject *>(static_cast<ILifeInstance_Vehicle *>(veh))->GetMatrix();
	m_vehicleFelony[0] = veh->GetFelony((AIFelonySystemPatrolCarTypeEnum)0);
	m_vehicleFelony[1] = veh->GetFelony((AIFelonySystemPatrolCarTypeEnum)1);
}

// 0x1d34c8 SVehicleSoftSaveState::SaveState
void SVehicleSoftSaveState::SaveState(struct CAutoPtr_IVehicle_int_ pVehicle) {
	m_bCanSmashStuff = true;
	// the PS2 reads the matrix before the null check
	m_matrix = static_cast<IMovingObject *>(pVehicle.m_pPointer)->GetMatrix();
	if (pVehicle.m_pPointer == nullptr) {
		return;
	}
	m_softSave_customCarPtr = pVehicle.m_pPointer->GetCustomCarData();
	if (m_softSave_customCarPtr != nullptr) {
		m_softSave_customCar = *m_softSave_customCarPtr;
	}
	m_softSave_vehiclePropsPtr = pVehicle.m_pPointer->GetVehicleProperties();
	if (m_softSave_vehiclePropsPtr != nullptr) {
		m_softSave_vehicleProps = *m_softSave_vehiclePropsPtr;
	}
	garage_store__SetSoftSavedVehicle(pVehicle);
}

// 0x1d3710 SVehicleSoftSaveState::SetState
void SVehicleSoftSaveState::SetState(struct CAutoPtr_CLifeInstance_Vehicle_int_ pMIVehicle) {
	if (pMIVehicle.m_pPointer == nullptr) {
		return;
	}
	CLifeInstance_Vehicle *veh = pMIVehicle.m_pPointer;
	veh->SetISoftness(m_fISoftness);
	veh->SetESoftness(m_fESoftness);
	veh->SetIFragility(m_fIFragility);
	veh->SetInvincibleTyres(m_bInvincibleTyres);
	veh->SetMustangHandling(m_bMustangHandling);
	veh->SetTintValue(m_iTintValue);
	veh->SetSmashStuff(m_bCanSmashStuff);
	veh->SetFelony(m_vehicleFelony[0], (AIFelonySystemPatrolCarTypeEnum)0);
}

// 0x1d3960 SCharacterSoftSaveState::SCharacterSoftSaveState
SCharacterSoftSaveState::SCharacterSoftSaveState() {
                    /* end of inlined section */
  this->m_iWeapon = -1;
  this->m_fVulnerability = 1.0f;
  this->m_fHealth = 1.0f;
  this->m_characterFelony[0] = 0.0f;
  this->m_characterFelony[1] = 0.0f;
}

// 0x1d3988 SVehicleSoftSaveState::SVehicleSoftSaveState
SVehicleSoftSaveState::SVehicleSoftSaveState() {
  ((sCustomCar *)(&this->m_softSave_customCar))->Reset();
  ((cVehicleProperties *)(&this->m_softSave_vehicleProps))->SetDefaults();
  this->m_iTintValue = -1;
  this->m_fIFragility = 1.0f;
  this->m_ePhysicsPriority = eVehicleControlCivAIBeached;
  this->m_fISoftness = 1.0f;
  this->m_fESoftness = 1.0f;
  this->m_bInvincibleTyres = false;
  this->m_bMustangHandling = false;
  this->m_bCanSmashStuff = false;
  this->m_vehicleFelony[0] = 0.0f;
  this->m_vehicleFelony[1] = 0.0f;
  this->m_softSave_customCarPtr = nullptr;
  this->m_softSave_vehiclePropsPtr = nullptr;
}

// 0x1d3a00 SVehicleSoftSaveState::SetVehicleState
void SVehicleSoftSaveState::SetVehicleState(struct CAutoPtr_IVehicle_int_ pVehicle) {
	if (m_softSave_customCarPtr == nullptr) {
		return;
	}
	*m_softSave_customCarPtr = m_softSave_customCar;
	if (m_softSave_vehiclePropsPtr == &_12garage_store_modprops) {
		_12garage_store_modprops = m_softSave_vehicleProps;
	}
	pVehicle.m_pPointer->SetCustomCarData(m_softSave_customCarPtr, m_softSave_vehiclePropsPtr, nullptr);
	garage_store__SetRestoredSoftSavedVehicle(pVehicle);
}

