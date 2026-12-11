// STATUS: NOT STARTED

#include "CState_LoadEssentials.h"

struct CState_LoadEssentials : CStateImpl<IState> {
	CState_LoadEssentials& operator=();
	CState_LoadEssentials();
	CState_LoadEssentials();
	/* vtable[1] */ virtual CState_LoadEssentials(CState_LoadEssentials*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[4] */ virtual void Step();
	/* vtable[6] */ virtual void OnLeaveState();
};

struct SHamsterObject_OnHeap<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState> {
	SHamsterObject_OnHeap<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState>,hamster::SHamsterObject_InCage<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState> {
};

struct CHamsterObject<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState>,hamster::SHamsterObject_InCage<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState,ECageType_End> > {
};

struct CSingleton<CState_LoadEssentials,EStateType_LoadEssentials,ECageType_End> : CHamsterObject<CState_LoadEssentials,hamster::ESingletonType,EStateType_LoadEssentials,IState,ECageType_End> {
};

__vtbl_ptr_type CState_LoadEssentials virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LoadEssentials::~CState_LoadEssentials,
		/* .__delta2 = */ -26560
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::GetParentStateHandler,
		/* .__delta2 = */ -12880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::SetParentStateHandler,
		/* .__delta2 = */ -12544
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LoadEssentials::Step,
		/* .__delta2 = */ -23872
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LoadEssentials::OnEnterState,
		/* .__delta2 = */ -24400
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LoadEssentials::OnLeaveState,
		/* .__delta2 = */ -23808
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::CheckForStateChange,
		/* .__delta2 = */ -12536
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_LoadEssentials,EStateType_LoadEssentials,ECageType_End> singleton_State_LoadEssentials;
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

void CState_LoadEssentials::OnEnterState() {
	creator_function_return_type p;
	creator_function_return_type p;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_LoadEssentials::~CState_LoadEssentials(int __in_chrg) {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CState_LoadEssentials::Step() {}

void CState_LoadEssentials::OnLeaveState() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_LoadEssentials, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_LoadEssentials.cppSHaaaa() {}
