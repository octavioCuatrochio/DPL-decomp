// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Camera/LifeActor_Camera.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Camera/LifeActor_Camera.h
#include "dpl.h"

// 0x3a2010 CLifeActor_Camera::GetUID
uint64 CLifeActor_Camera::GetUID() {
	return m_uid;
}

// 0x3a2018 CLifeActor_Camera::hamsterFactoryType
EFactoryType CLifeActor_Camera::hamsterFactoryType() {
	return EFactoryType_LifeActor_Camera;
}
