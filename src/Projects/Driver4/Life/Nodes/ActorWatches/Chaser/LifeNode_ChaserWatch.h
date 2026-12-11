// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Chaser/LifeNode_ChaserWatch.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Chaser/LifeNode_ChaserWatch.h
#include "dpl.h"

// 0x3a7230 CLifeNode_ChaserWatch::~CLifeNode_ChaserWatch
CLifeNode_ChaserWatch::~CLifeNode_ChaserWatch() {
	// empty in original: only the implicit BaseLifeNode::~BaseLifeNode call (and delete when
	// __in_chrg & 1); C++ emits both.
}
