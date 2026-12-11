// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/GoonVehicleControl/LifeNode_GoonVehicleControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/GoonVehicleControl/LifeNode_GoonVehicleControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ca640 CLifeNode_GoonVehicleControl::OnInitialise
void CLifeNode_GoonVehicleControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Max Chasers", *(((int *)&this->m_maxChasers)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Vehicle Type", *(((int *)&this->m_vehicleType)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Character Type 01", *(((int *)&this->m_characterType_1)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Character Type 02", *(((int *)&this->m_characterType_2)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Impact Softness", *(((float *)&this->m_impactSoftness)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Weapon 1", *(((int *)&this->m_weapon1)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Weapon 1", *(((int *)&this->m_weapon2)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Speed", *(((float *)&this->m_speed)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Acceleration", *(((float *)&this->m_acceleration)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Traction", *(((float *)&this->m_traction)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Hand Of Tom", *(((float *)&this->m_handOfTom)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Pursuit Mode", *(((int *)&this->m_pursuitMode)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", *(((int *)&this->m_flags)));
  return;
}

// 0x1ca778 CLifeNode_GoonVehicleControl::OnEnable
void CLifeNode_GoonVehicleControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool bEnabled = this->IsEnabled();
	AIFelonySystemFelonyManagerClass *felonyManager = (AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b];
	if (!bEnabled) {
		AIFelonySystemPatrolCarTypeEnum patrolType = (AIFelonySystemPatrolCarTypeEnum)1;
		felonyManager->SetChaseCarMaxChasers((uint8)this->m_maxChasers, patrolType);
		felonyManager->SetChaseCarArmourLevel(this->m_impactSoftness, patrolType);
		felonyManager->AddChaseCarVehicleType((tVehicleModelUID)this->m_vehicleType, false, patrolType);
		if (this->m_characterType_1 != -1) {
			felonyManager->AddChaseCarCharacterType((ECharacterType)this->m_characterType_1, patrolType);
		}
		if (this->m_characterType_2 != -1) {
			felonyManager->AddChaseCarCharacterType((ECharacterType)this->m_characterType_2, patrolType);
		}
		felonyManager->AddChaseCarWeaponType((EWeapons)this->m_weapon1, patrolType);
		felonyManager->AddChaseCarWeaponType((EWeapons)this->m_weapon2, patrolType);
		enabled = false;
		wireToFire = eWire_Success;
	}
}

// 0x1ca900 CLifeNode_GoonVehicleControl::OnDisable
void CLifeNode_GoonVehicleControl::OnDisable() {
  return;
}

// 0x1ca908 CLifeNode_GoonVehicleControl::OnUpdate
int CLifeNode_GoonVehicleControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x400;
}

