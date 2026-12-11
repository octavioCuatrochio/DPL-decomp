// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Actors/Path/LifeActor_Path.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Path/LifeActor_Path.h
#include "dpl.h"

// 0x3a1d70 Life::Actor::Path::Class::~Class
Life__Actor__Path__Class::~Life__Actor__Path__Class() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x3a1da0 Life::Actor::Path::Class::hamsterFactoryType
EFactoryType Life__Actor__Path__Class::hamsterFactoryType() {
	return EFactoryType_LifeActor_Path;
}

// 0x3a1da8 Life::Actor::Path::Class::GetUID
uint64 Life__Actor__Path__Class::GetUID() {
	return m_UID;
}
