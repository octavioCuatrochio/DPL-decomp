// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Helicopter/LifeActor_Helicopter.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Helicopter/LifeActor_Helicopter.h
#include "dpl.h"

// 0x3a26f0 CLifeActor_Helicopter::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_Helicopter::CreateInstance() {
	struct CAutoPtr_ISpoolableMissionObject_int_ result;
	result.m_pPointer = nullptr;
	return result;
}

// 0x3a26f8 CLifeActor_Helicopter::GetUID
uint64 CLifeActor_Helicopter::GetUID() {
	return m_uid;
}

// 0x3a2700 CLifeActor_Helicopter::hamsterFactoryType
EFactoryType CLifeActor_Helicopter::hamsterFactoryType() {
	return EFactoryType_LifeActor_Helicopter;
}
