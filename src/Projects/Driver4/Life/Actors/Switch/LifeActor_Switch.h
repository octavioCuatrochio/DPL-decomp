// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Switch/LifeActor_Switch.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Switch/LifeActor_Switch.h
#include "dpl.h"

// 0x3a2830 CLifeActor_Switch::~CLifeActor_Switch
CLifeActor_Switch::~CLifeActor_Switch() {
	// empty in original (only the vtable resets and optional delete, done by C++)
}

// 0x3a2868 CLifeActor_Switch::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_Switch::CreateInstance() {
	struct CAutoPtr_ISpoolableMissionObject_int_ result;
	result.m_pPointer = nullptr;
	return result;
}

// 0x3a2870 CLifeActor_Switch::GetUID
uint64 CLifeActor_Switch::GetUID() {
	return m_uid;
}

// 0x3a2878 CLifeActor_Switch::hamsterFactoryType
EFactoryType CLifeActor_Switch::hamsterFactoryType() {
	return EFactoryType_LifeActor_Switch;
}

// 0x3a2880 CLifeActor_Switch::Render
void CLifeActor_Switch::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
	// empty in original
}
