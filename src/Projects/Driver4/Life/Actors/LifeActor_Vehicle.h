// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/LifeActor_Vehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/LifeActor_Vehicle.h
#include "dpl.h"

// 0x3a1b60 CLifeActor_Vehicle::hamsterFactoryType
EFactoryType CLifeActor_Vehicle::hamsterFactoryType() {
	return EFactoryType_LifeActor_Vehicle;
}

// 0x3a1b68 CLifeActor_Vehicle::GetUID
uint64 CLifeActor_Vehicle::GetUID() {
	return this->m_UID;
}
