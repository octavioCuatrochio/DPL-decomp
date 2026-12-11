// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Instances/CLifeInstance_Vehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Instances/CLifeInstance_Vehicle.h
#include "dpl.h"

// 0x3a3678 CLifeInstance_Vehicle::GetVehicleType
int CLifeInstance_Vehicle::GetVehicleType() {
	return (int)this->m_eVehicleType;
}

// 0x3a3680 CLifeInstance_Vehicle::SetOwnerLifeEventID
void CLifeInstance_Vehicle::SetOwnerLifeEventID(int eID) {
	this->m_ownerLifeEventID = eID;
}

// 0x3a3688 CLifeInstance_Vehicle::GetOwnerLifeEventID
int CLifeInstance_Vehicle::GetOwnerLifeEventID() {
	return this->m_ownerLifeEventID;
}

// 0x3a3690 CLifeInstance_Vehicle::initialGameStepIndex
unsigned int CLifeInstance_Vehicle::initialGameStepIndex() {
	return this->m_initialGameStepIndex;
}

// 0x3a3698 CLifeInstance_Vehicle::initialPosition
struct MAv4 &CLifeInstance_Vehicle::initialPosition() {
	return this->m_initialPosition;
}

// 0x3a36a0 CLifeInstance_Vehicle::positionChangePerGameStep
struct MAv4 &CLifeInstance_Vehicle::positionChangePerGameStep() {
	return this->m_positionChangePerGameStep;
}
