// STATUS: NOT STARTED

#include "CState_LifeEventLoading.h"

struct CState_LifeEventLoading : CStateImpl<IState> {
	CState_LifeEventLoading& operator=();
	CState_LifeEventLoading();
	CState_LifeEventLoading();
	/* vtable[1] */ virtual CState_LifeEventLoading(CState_LifeEventLoading*, int, void);
private:
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
};

struct SHamsterObject_OnHeap<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState> {
	SHamsterObject_OnHeap<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState>,hamster::SHamsterObject_InCage<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState> {
};

struct CHamsterObject<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState>,hamster::SHamsterObject_InCage<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState,ECageType_End> > {
};

struct CSingleton<CState_LifeEventLoading,EStateType_LifeEventLoading,ECageType_End> : CHamsterObject<CState_LifeEventLoading,hamster::ESingletonType,EStateType_LifeEventLoading,IState,ECageType_End> {
};

__vtbl_ptr_type CState_LifeEventLoading virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LifeEventLoading::~CState_LifeEventLoading,
		/* .__delta2 = */ -12392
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
		/* .__pfn = */ &CState_LifeEventLoading::Step,
		/* .__delta2 = */ -896
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LifeEventLoading::OnEnterState,
		/* .__delta2 = */ -1032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LifeEventLoading::OnLeaveState,
		/* .__delta2 = */ -960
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

CSingleton<CState_LifeEventLoading,EStateType_LifeEventLoading,ECageType_End> state_lifeeventloading;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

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

void CState_LifeEventLoading::~CState_LifeEventLoading(int __in_chrg) {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

void CState_LifeEventLoading::OnEnterState() {}

void CState_LifeEventLoading::OnLeaveState() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CState_LifeEventLoading::Step() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_LifeEventLoading, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_CState_LifeEventLoading.cppGNaaaa() {}
