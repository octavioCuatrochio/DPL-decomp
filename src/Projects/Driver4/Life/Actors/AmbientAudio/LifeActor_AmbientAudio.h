// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/AmbientAudio/LifeActor_AmbientAudio.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/AmbientAudio/LifeActor_AmbientAudio.h
#include "dpl.h"

// 0x3a2620 CLifeActor_AmbientAudio::~CLifeActor_AmbientAudio
CLifeActor_AmbientAudio::~CLifeActor_AmbientAudio() {
	// empty in original (only the vtable resets and optional delete, done by C++)
}

// 0x3a2658 CLifeActor_AmbientAudio::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ CLifeActor_AmbientAudio::CreateInstance() {
	struct CAutoPtr_ISpoolableMissionObject_int_ result;
	result.m_pPointer = nullptr;
	return result;
}

// 0x3a2660 CLifeActor_AmbientAudio::GetUID
uint64 CLifeActor_AmbientAudio::GetUID() {
	return m_uid;
}

// 0x3a2668 CLifeActor_AmbientAudio::hamsterFactoryType
EFactoryType CLifeActor_AmbientAudio::hamsterFactoryType() {
	return EFactoryType_LifeActor_AmbientAudio;
}
