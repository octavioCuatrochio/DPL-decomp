// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/MainState/CControllerStateTree.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CControllerStateTree.cpp
#include "dpl.h"

// 0x1d8110 CControllerStateTree::CControllerStateTree
CControllerStateTree::CControllerStateTree() {
	struct fixed_list_hamster__ESingletonType_12_ri__fuz_container_failure_policy_ *states = &this->m_impl.m_contStates;
	states->m_allocator.m_num_freed = 0;
	states->m_allocator.m_size = 0;
	states->m_allocator.m_next_free = (struct fixed_list_node_pointers *)states;
	states->m_end.prev = &states->m_end;
	states->m_end.next = &states->m_end;
	int32 forcedLevel = gs_LevelList.GetForcedLevel();
	if (forcedLevel == -1) {
		this->m_impl.AddState(EStateType_Intro, (struct IStateHandler *)this);
		this->m_impl.AddState(EStateType_Frontend, (struct IStateHandler *)this);
		this->m_impl.AddState(EStateType_MUBootUp, (struct IStateHandler *)this);
		this->m_impl.AddState(EStateType_Game, (struct IStateHandler *)this);
		this->m_impl.AddState(EStateType_Reload, (struct IStateHandler *)this);
		this->m_impl.AddState(EStateType_GameAssets, (struct IStateHandler *)this);
		this->m_impl.AddState(EStateType_LoadEssentials, (struct IStateHandler *)this);
	} else {
		struct CInitialisationData *initialisationData = (struct CInitialisationData *)_7hamster_g_aSingletons[0x4e];
		initialisationData->SetLevel((uint32)gs_LevelList.GetForcedLevel());
		this->m_impl.AddState(EStateType_Game, (struct IStateHandler *)this);
	}
	this->m_impl.OnEnterState();
}

// 0x1d8250 CControllerStateTree::~CControllerStateTree
CControllerStateTree::~CControllerStateTree() {
	this->m_impl.OnLeaveState();
	this->m_impl.RemoveState(EStateType_LoadEssentials);
	this->m_impl.RemoveState(EStateType_GameAssets);
	this->m_impl.RemoveState(EStateType_Reload);
	this->m_impl.RemoveState(EStateType_Game);
	this->m_impl.RemoveState(EStateType_MUBootUp);
	this->m_impl.RemoveState(EStateType_Frontend);
	this->m_impl.RemoveState(EStateType_Intro);
	struct CTaskManager *taskManager = (struct CTaskManager *)_7hamster_g_aSingletons[9];
	while (taskManager->AreYouDoneYet() == false) {
		taskManager->Step();
	}
	// then the compiler resets the vptrs and deletes `this` when (__in_chrg & 1).
}
