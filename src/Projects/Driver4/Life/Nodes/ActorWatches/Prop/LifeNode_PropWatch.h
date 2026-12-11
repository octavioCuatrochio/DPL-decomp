// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Prop/LifeNode_PropWatch.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Prop/LifeNode_PropWatch.h
#include "dpl.h"

// 0x3a7060 CLifeNode_PropWatch::~CLifeNode_PropWatch
CLifeNode_PropWatch::~CLifeNode_PropWatch() {
	// empty in original: only the implicit BaseLifeNode::~BaseLifeNode call (and delete when
	// __in_chrg & 1); C++ emits both.
}
