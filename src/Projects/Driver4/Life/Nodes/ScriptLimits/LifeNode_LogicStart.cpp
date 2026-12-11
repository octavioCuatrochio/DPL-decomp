// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_LogicStart.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_LogicStart.cpp
#include "dpl.h"

// 0x1b3290 CLifeNode_LogicStart::OnInitialise
void CLifeNode_LogicStart::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ unused0, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// empty in original
}

// 0x1b3298 CLifeNode_LogicStart::OnEnable
void CLifeNode_LogicStart::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	if (!g_bGamePaused) {
		if (!getLifeInstanceManager().WaitingForCreation()) {
			enabled = false;
			wireToFire = eWire_Success;
		}
	}
}

// 0x1b32f0 CLifeNode_LogicStart::OnDisable
void CLifeNode_LogicStart::OnDisable() {
	// empty in original
}

// 0x1b32f8 CLifeNode_LogicStart::OnUpdate
int CLifeNode_LogicStart::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	if (!getLifeInstanceManager().WaitingForCreation() && m_pOwner.m_pPointer->IsAudioLoaded()) {
		enabled = false;
		wireToFire = eWire_Success;
	}
	return 1;
}

// 0x3a5a90 CLifeNode_LogicStart::~CLifeNode_LogicStart
CLifeNode_LogicStart::~CLifeNode_LogicStart() {
	// empty in original: only the BaseLifeNode destructor, which C++ runs itself.
}
