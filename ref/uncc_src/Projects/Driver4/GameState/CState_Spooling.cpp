// STATUS: NOT STARTED

#include "CState_Spooling.h"

struct CState_Spooling : CStateHandlerImpl<CStateImpl<IStateHandler> > {
	CState_Spooling& operator=();
	CState_Spooling();
	CState_Spooling();
	/* vtable[1] */ virtual CState_Spooling(CState_Spooling*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

struct SHamsterObject_OnHeap<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState> {
	SHamsterObject_OnHeap<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState>,hamster::SHamsterObject_InCage<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState> {
};

struct CHamsterObject<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState>,hamster::SHamsterObject_InCage<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState,ECageType_End> > {
};

struct CSingleton<CState_Spooling,EStateType_Spooling,ECageType_End> : CHamsterObject<CState_Spooling,hamster::ESingletonType,EStateType_Spooling,IState,ECageType_End> {
};

__vtbl_ptr_type CState_Spooling virtual table[16] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Spooling::~CState_Spooling,
		/* .__delta2 = */ -11192
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IStateHandler>::GetParentStateHandler,
		/* .__delta2 = */ -13304
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IStateHandler>::SetParentStateHandler,
		/* .__delta2 = */ -13296
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Spooling::Step,
		/* .__delta2 = */ 968
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Spooling::OnEnterState,
		/* .__delta2 = */ 456
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Spooling::OnLeaveState,
		/* .__delta2 = */ 712
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Spooling::CheckForStateChange,
		/* .__delta2 = */ 1000
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::GetCurrentState,
		/* .__delta2 = */ -13256
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::AdvanceToNextState,
		/* .__delta2 = */ -13224
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::GoToPreviouslySetState,
		/* .__delta2 = */ -13192
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::SetNextState,
		/* .__delta2 = */ -14280
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::SetWrapState,
		/* .__delta2 = */ -13160
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::AddState,
		/* .__delta2 = */ -14344
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::RemoveState,
		/* .__delta2 = */ -14312
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_Spooling,EStateType_Spooling,ECageType_End> g_cState_Spooling;
bool boost::mpl::bool_<true>::value;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void CState_Spooling::OnEnterState() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

void CState_Spooling::OnLeaveState() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Spooling, IState>::Create() {
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_Spooling::~CState_Spooling(int __in_chrg) {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateImpl<IStateHandler> *this;
	IStateHandler *this;
	IState *this;
	IInterface *this;
}

IState* CStateHandlerImpl<CStateImpl<IStateHandler> >::AddState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetWrapState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetNextState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::RemoveState(EStateType eState) {}

void CState_Spooling::Step() {}

bool CState_Spooling::CheckForStateChange() {}

IStateHandler* CStateImpl<IStateHandler>::GetParentStateHandler() {}

void CStateImpl<IStateHandler>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

EStateType CStateHandlerImpl<CStateImpl<IStateHandler> >::GetCurrentState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::AdvanceToNextState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::GoToPreviouslySetState() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Spooling.cppxRaaaa() {}
