// STATUS: NOT STARTED

#include "CState_Reload.h"

struct CState_Reload : CStateImpl<IState> {
	CState_Reload& operator=();
	CState_Reload();
	CState_Reload();
	/* vtable[1] */ virtual CState_Reload(CState_Reload*, int, void);
private:
	/* vtable[5] */ virtual void OnEnterState();
};

struct SHamsterObject_OnHeap<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState> {
	SHamsterObject_OnHeap<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState>,hamster::SHamsterObject_InCage<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState> {
};

struct CHamsterObject<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState>,hamster::SHamsterObject_InCage<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState,ECageType_End> > {
};

struct CSingleton<CState_Reload,EStateType_Reload,ECageType_End> : CHamsterObject<CState_Reload,hamster::ESingletonType,EStateType_Reload,IState,ECageType_End> {
};

uint32 gReloadLevel = 4294967295;
CSingleton<CState_Reload,EStateType_Reload,ECageType_End> singleton_State_Reload;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CState_Reload virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Reload::~CState_Reload,
		/* .__delta2 = */ -22032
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
		/* .__pfn = */ &CStateImpl<IState>::Step,
		/* .__delta2 = */ -26720
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Reload::OnEnterState,
		/* .__delta2 = */ -21984
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::OnLeaveState,
		/* .__delta2 = */ -27320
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Reload, IState>::Create() {}

void CState_Reload::~CState_Reload(int __in_chrg) {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CState_Reload::OnEnterState() {
	char szFont[256];
	ERendererMode old;
}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

void CStateImpl<IState>::Step() {}

void CStateImpl<IState>::OnLeaveState() {}

bool CStateImpl<IState>::CheckForStateChange() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Reload.cppxAaaaa() {}
