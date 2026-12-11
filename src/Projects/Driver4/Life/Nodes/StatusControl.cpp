// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/StatusControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/StatusControl.cpp
#include "dpl.h"

// 0x1a8d78 CStatusControlNode::OnInitialise
void CStatusControlNode::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ properties, struct CAutoPtr_CLifeEventData_int_ unused1) {
	properties.m_pPointer->GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
	properties.m_pPointer->GetEnum((char *)"Sub Mission ID", this->m_subEventID);
	properties.m_pPointer->GetEnum((char *)"Status", this->m_status);
}

// 0x1a8de0 CStatusControlNode::OnEnable
void CStatusControlNode::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	if (GetLifeProgression().SetLifeEventStatus(this->m_subEventID, this->m_status, true)) {
		wireToFire = eWire_Success;
	} else {
		wireToFire = eWire_Fail;
	}
	enabled = false;
}

// 0x1a8e48 CStatusControlNode::OnDisable
void CStatusControlNode::OnDisable() {
	// empty in original
}

// 0x3a4e90 CStatusControlNode::~CStatusControlNode
CStatusControlNode::~CStatusControlNode() {
	// empty in original: the compiler destroys m_wireCollection, then calls
	// BaseLifeNode::~BaseLifeNode and deletes `this` when (__in_chrg & 1).
}
