// STATUS: NOT STARTED

#include "CLoadState.h"

struct CLoadState : CStateImpl<IState> {
private:
	bool m_bCallLoad;
	
public:
	CLoadState& operator=();
	CLoadState();
	CLoadState();
	/* vtable[1] */ virtual CLoadState(CLoadState*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
};

struct SHamsterObject_OnHeap<CLoadState,hamster::ESingletonType,EStateType_Loading,IState> {
	SHamsterObject_OnHeap<CLoadState,hamster::ESingletonType,EStateType_Loading,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLoadState,hamster::ESingletonType,EStateType_Loading,IState>,hamster::SHamsterObject_InCage<CLoadState,hamster::ESingletonType,EStateType_Loading,IState,ECageType_End> > : SHamsterObject_OnHeap<CLoadState,hamster::ESingletonType,EStateType_Loading,IState> {
};

struct CHamsterObject<CLoadState,hamster::ESingletonType,EStateType_Loading,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLoadState,hamster::ESingletonType,EStateType_Loading,IState>,hamster::SHamsterObject_InCage<CLoadState,hamster::ESingletonType,EStateType_Loading,IState,ECageType_End> > {
};

struct CSingleton<CLoadState,EStateType_Loading,ECageType_End> : CHamsterObject<CLoadState,hamster::ESingletonType,EStateType_Loading,IState,ECageType_End> {
};

__vtbl_ptr_type CLoadState virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLoadState::~CLoadState,
		/* .__delta2 = */ -28296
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
		/* .__pfn = */ &CLoadState::Step,
		/* .__delta2 = */ -31824
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLoadState::OnEnterState,
		/* .__delta2 = */ -31584
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLoadState::OnLeaveState,
		/* .__delta2 = */ -31488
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

CSingleton<CLoadState,EStateType_Loading,ECageType_End> state_Loading;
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

void CLoadState::Step() {
	IDataManager *piDataManager;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLoadState::~CLoadState(int __in_chrg) {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

void CLoadState::OnEnterState() {}

void CLoadState::OnLeaveState() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLoadState, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CLoadState.cpptIaaaa() {}
