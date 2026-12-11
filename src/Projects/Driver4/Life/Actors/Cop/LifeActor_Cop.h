// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Cop/LifeActor_Cop.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Cop/LifeActor_Cop.h
#include "dpl.h"

// 0x3a28c0 CLifeActor_Cop::~CLifeActor_Cop
CLifeActor_Cop::~CLifeActor_Cop() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x3a28f0 CLifeActor_Cop::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_Cop::CreateInstance() {
	struct CAutoPtr_ISpoolableMissionObject_int_ result;
	result.m_pPointer = nullptr;
	return result;
}

// 0x3a28f8 CLifeActor_Cop::GetUID
uint64 CLifeActor_Cop::GetUID() {
	return m_uid;
}

// 0x3a2900 CLifeActor_Cop::hamsterFactoryType
EFactoryType CLifeActor_Cop::hamsterFactoryType() {
	return EFactoryType_LifeActor_Cop;
}
