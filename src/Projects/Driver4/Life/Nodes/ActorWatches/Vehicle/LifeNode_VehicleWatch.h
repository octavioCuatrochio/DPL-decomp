// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Vehicle/LifeNode_VehicleWatch.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Vehicle/LifeNode_VehicleWatch.h
#include "dpl.h"

// 0x3a6ed8 CLifeNode_VehicleWatch::~CLifeNode_VehicleWatch
CLifeNode_VehicleWatch::~CLifeNode_VehicleWatch() {
	// empty in original apart from ~WireCollection(m_wireCollection) and ~BaseLifeNode; C++ runs both after this (empty) body.
}
