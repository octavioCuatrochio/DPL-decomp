// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/SpecialEffect/LifeActor_SpecialEffect.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/SpecialEffect/LifeActor_SpecialEffect.h
#include "dpl.h"

// 0x3a27d0 CLifeActor_SpecialEffect::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_SpecialEffect::CreateInstance() {
	struct CAutoPtr_ISpoolableMissionObject_int_ result;
	result.m_pPointer = nullptr;
	return result;
}

// 0x3a27d8 CLifeActor_SpecialEffect::GetUID
uint64 CLifeActor_SpecialEffect::GetUID() {
	return m_uid;
}

// 0x3a27e0 CLifeActor_SpecialEffect::hamsterFactoryType
EFactoryType CLifeActor_SpecialEffect::hamsterFactoryType() {
	return EFactoryType_LifeActor_SpecialEffect;
}

// 0x3a27e8 CLifeActor_SpecialEffect::Render
void CLifeActor_SpecialEffect::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
	// empty in original
}
