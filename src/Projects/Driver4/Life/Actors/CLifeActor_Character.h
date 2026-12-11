// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/CLifeActor_Character.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/CLifeActor_Character.h
#include "dpl.h"

// 0x3a1418 CLifeActor_Character::hamsterFactoryType
EFactoryType CLifeActor_Character::hamsterFactoryType() {
	return EFactoryType_LifeActor_Character;
}

// 0x3a1420 CLifeActor_Character::GetUID
uint64 CLifeActor_Character::GetUID() {
	return this->m_UID;
}

// 0x3a1428 CLifeActor_Character::Render
void CLifeActor_Character::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
	// empty in original
}
