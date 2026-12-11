// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/RestartPoint/LifeActor_RestartPoint.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/RestartPoint/LifeActor_RestartPoint.h
#include "dpl.h"

// 0x3a25b0 CLifeActor_RestartPoint::~CLifeActor_RestartPoint
CLifeActor_RestartPoint::~CLifeActor_RestartPoint() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x3a25e0 CLifeActor_RestartPoint::hamsterFactoryType
EFactoryType CLifeActor_RestartPoint::hamsterFactoryType() {
	return EFactoryType_LifeActor_RestartPoint;
}

// 0x3a25e8 CLifeActor_RestartPoint::GetUID
uint64 CLifeActor_RestartPoint::GetUID() {
	return m_uid;
}
