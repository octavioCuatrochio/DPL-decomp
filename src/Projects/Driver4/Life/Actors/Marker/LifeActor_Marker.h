// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Marker/LifeActor_Marker.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Marker/LifeActor_Marker.h
#include "dpl.h"

// 0x3a1db0 CLifeActor_Marker::~CLifeActor_Marker
CLifeActor_Marker::~CLifeActor_Marker() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x3a1de0 CLifeActor_Marker::GetUID
uint64 CLifeActor_Marker::GetUID() {
	return m_uid;
}

// 0x3a1de8 CLifeActor_Marker::hamsterFactoryType
EFactoryType CLifeActor_Marker::hamsterFactoryType() {
	return EFactoryType_LifeActor_Marker;
}
