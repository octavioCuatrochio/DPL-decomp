// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Collectable/LifeActor_Collectable.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Collectable/LifeActor_Collectable.h
#include "dpl.h"

// 0x3a1f80 CLifeActor_Collectable::GetUID
uint64 CLifeActor_Collectable::GetUID() {
	return m_uid;
}

// 0x3a1f88 CLifeActor_Collectable::hamsterFactoryType
EFactoryType CLifeActor_Collectable::hamsterFactoryType() {
	return EFactoryType_LifeActor_Collectable;
}
