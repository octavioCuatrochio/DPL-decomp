// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Progression/GiveWeapon/LifeNode_GiveWeapon.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Progression/GiveWeapon/LifeNode_GiveWeapon.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c5478 CLifeNode_GiveWeapon::OnEnable
void CLifeNode_GiveWeapon::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacterWeapons_int_ cw;
	// bool infinite;
	// struct CAutoPtr_CCharacter_int_ pPlayerCharacter;
	if (this->IsEnabled()) return;
	if (m_weapon != -1) {
		CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
		IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		if (player == nullptr) {
			enabled = false;
			wireToFire = eWire_Success;
			return;
		}
		CAutoPtr_IPlayerDriverBehaviour_int_ driver = player->GetDriverBehaviour();
		CAutoPtr_CCharacterWeapons_int_ cw = driver.m_pPointer->GetGunBelt();
		bool infinite = (m_weapon == 0 || m_weapon == 7);
		CAutoPtr_CCharacter_int_ ch = player->GetCharacter();
		CAutoPtr_IWeapon_int_ cur = ch.m_pPointer->GetWeapon__c();
		EWeapons toAdd;
		bool done = false;
		if (cur.m_pPointer == nullptr) {
			toAdd = (EWeapons)m_weapon;
		} else {
			if (cur.m_pPointer->GetWeaponType() == (EWeapons)m_weapon) {
				cur.m_pPointer->AddClip(1);
				enabled = false;
				wireToFire = eWire_Success;
				return;
			}
			toAdd = (EWeapons)m_weapon;
		}
		if (cw.m_pPointer->AddWeapon(toAdd, 1, infinite)) {
			enabled = false;
			wireToFire = eWire_Success;
			return;
		}
		if (cw.m_pPointer->CheckWeaponPriority((EWeapons)m_weapon)) {
			if (!cw.m_pPointer->SetBestWeapon(true)) {
				enabled = false;
				wireToFire = eWire_Success;
				return;
			}
			if (!cw.m_pPointer->SelectWeapon()) {
				enabled = false;
				wireToFire = eWire_Success;
				return;
			}
			CAutoPtr_CCharacter_int_ ch2 = player->GetCharacter();
			CAutoPtr_IWeapon_int_ cur2 = ch2.m_pPointer->GetWeapon__c();
			if (cur2.m_pPointer != nullptr) {
				ch2.m_pPointer->DrawWeapon(cw.m_pPointer->GetWeapon());
			}
		}
	}
	enabled = false;
	wireToFire = eWire_Success;
}

// 0x1c57b0 CLifeNode_GiveWeapon::OnInitialise
void CLifeNode_GiveWeapon::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  (*(uint32_t *)&this->m_weapon) = 0xffffffff;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Weapon", *(((int *)&this->m_weapon)));
  return;
}

// 0x1c57e8 CLifeNode_GiveWeapon::OnDisable
void CLifeNode_GiveWeapon::OnDisable() {
  return;
}

// 0x1c57f0 CLifeNode_GiveWeapon::OnUpdate
int CLifeNode_GiveWeapon::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

