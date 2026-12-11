// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/GameState/CState_Spooling.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CState_Spooling.cpp
#include "dpl.h"

// 0x1701c8 CState_Spooling::OnEnterState
void CState_Spooling::OnEnterState() {
	AddState(EStateType_LifeEventLoading);
	AddState(EStateType_GameRunning);
	AddState(EStateType_GameStalled);
	AddState(EStateType_GameRetry);
	AddState(EStateType_VEdit);
	AddState(EStateType_Teleport);
	AddState(EStateType_MULoadSaveProfile);
	SetWrapState(EStateType_GameRunning);
	SetNextState(EStateType_LifeEventLoading);
	m_impl.OnEnterState();
}

// 0x1702c8 CState_Spooling::OnLeaveState
void CState_Spooling::OnLeaveState() {
	m_impl.OnLeaveState();
	RemoveState(EStateType_MULoadSaveProfile);
	RemoveState(EStateType_Teleport);
	RemoveState(EStateType_VEdit);
	RemoveState(EStateType_GameRetry);
	RemoveState(EStateType_GameStalled);
	RemoveState(EStateType_GameRunning);
	RemoveState(EStateType_LifeEventLoading);
}

// 0x1703c8 CState_Spooling::Step
void CState_Spooling::Step() {
	m_impl.Step();
}

// 0x1703e8 CState_Spooling::CheckForStateChange
bool CState_Spooling::CheckForStateChange() {
	return m_impl.CheckForStateChange();
}

// 0x39d448 CState_Spooling::~CState_Spooling
CState_Spooling::~CState_Spooling() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}
