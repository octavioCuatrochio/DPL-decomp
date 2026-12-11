// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/BaseLifeNode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/BaseLifeNode.h
#include "dpl.h"

// 0x3a4df0 BaseLifeNode::OnEnable
void BaseLifeNode::OnEnable(bool &unused0, eNodeFireWire &wireToFire) {
	wireToFire = eWire_OldMethod_Used;
}

// 0x3a4e00 BaseLifeNode::OnEnable
void BaseLifeNode::OnEnable() {
	// empty in original
}

// 0x3a4e08 BaseLifeNode::OnUpdate
int BaseLifeNode::OnUpdate(bool &unused0, eNodeFireWire &wireToFire) {
	wireToFire = eWire_OldMethod_Used;
	return 1;
}

// 0x3a4e18 BaseLifeNode::OnUpdate
int BaseLifeNode::OnUpdate() {
	return 0x78;
}
