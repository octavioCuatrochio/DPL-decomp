// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolVehicle/AIFelonySystemPatrolVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolVehicle/AIFelonySystemPatrolVehicle.cpp
#include "dpl.h"

// 0x13c858 AIFelonySystemPatrolVehicleClass::~AIFelonySystemPatrolVehicleClass
AIFelonySystemPatrolVehicleClass::~AIFelonySystemPatrolVehicleClass() {
	((CCharacterTargetManager *)_7hamster_g_aSingletons[ESingletonType_CharacterTargetManager])->Notify_Deletion(this, ETarget_FelonyVehicle);
}

