// STATUS: NOT STARTED

#include "CControllerStateTree.h"

struct CControllerStateTree : CStateHandlerImpl<CStateImpl<IStateHandler> > {
};

struct SHamsterObject_OnHeap<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState> {
	SHamsterObject_OnHeap<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState>,hamster::SHamsterObject_InCage<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState,ECageType_End> > : SHamsterObject_OnHeap<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState> {
};

struct CHamsterObject<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState>,hamster::SHamsterObject_InCage<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState,ECageType_End> > {
};

struct CSingleton<CControllerStateTree,ESingletonType_ControllerStateTree,ECageType_End> : CHamsterObject<CControllerStateTree,hamster::ESingletonType,ESingletonType_ControllerStateTree,IState,ECageType_End> {
};

__vtbl_ptr_type CControllerStateTree virtual table[16] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CControllerStateTree::~CControllerStateTree,
		/* .__delta2 = */ -32176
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
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::Step,
		/* .__delta2 = */ -13288
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::OnEnterState,
		/* .__delta2 = */ -28432
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::OnLeaveState,
		/* .__delta2 = */ -28400
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::CheckForStateChange,
		/* .__delta2 = */ -28368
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

CSingleton<CControllerStateTree,ESingletonType_ControllerStateTree,ECageType_End> singleton_ControllerStateTree;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CControllerStateTree* CControllerStateTree::CControllerStateTree() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateImpl<IStateHandler> *this;
	IStateHandler *this;
	IState *this;
	IInterface *this;
	impl *this;
	CAutoPtr<IState,int> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

void CControllerStateTree::~CControllerStateTree(int __in_chrg) {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	int __in_chrg;
	int __in_chrg;
	CStateImpl<IStateHandler> *this;
	IStateHandler *this;
	int __in_chrg;
	int __in_chrg;
	IState *this;
	IInterface *this;
	int __in_chrg;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

IState* CStateHandlerImpl<CStateImpl<IStateHandler> >::AddState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::OnEnterState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::OnLeaveState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::RemoveState(EStateType eState) {}

IStateHandler* CStateImpl<IStateHandler>::GetParentStateHandler() {}

void CStateImpl<IStateHandler>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::Step() {}

bool CStateHandlerImpl<CStateImpl<IStateHandler> >::CheckForStateChange() {}

EStateType CStateHandlerImpl<CStateImpl<IStateHandler> >::GetCurrentState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::AdvanceToNextState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::GoToPreviouslySetState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetNextState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetWrapState(EStateType eState) {}

creator_function_return_type hamster::CHamsterObjectCreator<CControllerStateTree, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CControllerStateTree.cpppKaaaa() {}
