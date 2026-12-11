// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/TestVolume/CLifeActor_TestVolume.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/TestVolume/CLifeActor_TestVolume.h
#include "dpl.h"

// 0x3a1e68 CLifeActor_TestVolume::hamsterFactoryType
EFactoryType CLifeActor_TestVolume::hamsterFactoryType() {
	return EFactoryType_LifeActor_TestVolume;
}

// 0x3a1e70 CLifeActor_TestVolume::GetUID
uint64 CLifeActor_TestVolume::GetUID() {
	return m_UID;
}
