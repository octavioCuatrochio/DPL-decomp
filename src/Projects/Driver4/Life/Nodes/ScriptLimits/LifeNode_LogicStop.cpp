// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_LogicStop.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_LogicStop.cpp
#include "dpl.h"

// 0x1b33c0 CLifeNode_LogicStop::OnInitialise
void CLifeNode_LogicStop::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pOwner) {
	// empty in original
}

// 0x1b33c8 CLifeNode_LogicStop::OnEnable
void CLifeNode_LogicStop::OnEnable() {
	CLifeLogic *logic = m_pOwner.m_pPointer->m_piMissionLogic.m_pPointer;
	LocalisedString message;
	logic->End(message);
}

// 0x1b3410 CLifeNode_LogicStop::OnDisable
void CLifeNode_LogicStop::OnDisable() {
	// empty in original
}

// 0x3a5af0 CLifeNode_LogicStop::~CLifeNode_LogicStop
CLifeNode_LogicStop::~CLifeNode_LogicStop() {
	// empty in original: only the BaseLifeNode destructor, which C++ runs itself.
}
