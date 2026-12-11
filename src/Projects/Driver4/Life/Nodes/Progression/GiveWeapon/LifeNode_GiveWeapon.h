// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Progression/GiveWeapon/LifeNode_GiveWeapon.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Progression/GiveWeapon/LifeNode_GiveWeapon.h
#include "dpl.h"

// 0x3a7658 CLifeNode_GiveWeapon::~CLifeNode_GiveWeapon
CLifeNode_GiveWeapon::~CLifeNode_GiveWeapon() {
	// empty in original: only the implicit BaseLifeNode::~BaseLifeNode call (and delete when
	// __in_chrg & 1); C++ emits both.
}
