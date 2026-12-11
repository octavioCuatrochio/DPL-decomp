// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Vehicle/LifeNode_VehicleControl.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Vehicle/LifeNode_VehicleControl.h
#include "dpl.h"

// 0x3a7700 CLifeNode_VehicleControl::~CLifeNode_VehicleControl
CLifeNode_VehicleControl::~CLifeNode_VehicleControl() {
	// empty in original: only the implicit BaseLifeNode::~BaseLifeNode call (and delete when
	// __in_chrg & 1); C++ emits both.
}
