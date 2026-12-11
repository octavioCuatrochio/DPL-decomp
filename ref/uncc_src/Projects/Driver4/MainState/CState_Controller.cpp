// STATUS: NOT STARTED

#include "CState_Controller.h"

struct CState_Controller : CStateImpl<IState> {
	CState_Controller& operator=();
	CState_Controller();
	CState_Controller();
	/* vtable[1] */ virtual CState_Controller(CState_Controller*, int, void);
private:
	/* vtable[4] */ virtual void Step();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

struct SHamsterObject_OnHeap<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState> {
	SHamsterObject_OnHeap<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState>,hamster::SHamsterObject_InCage<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState> {
};

struct CHamsterObject<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState>,hamster::SHamsterObject_InCage<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState,ECageType_End> > {
};

struct CSingleton<CState_Controller,EStateType_Controller,ECageType_End> : CHamsterObject<CState_Controller,hamster::ESingletonType,EStateType_Controller,IState,ECageType_End> {
};

__vtbl_ptr_type CState_Controller virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Controller::~CState_Controller,
		/* .__delta2 = */ -27376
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
		/* .__pfn = */ &CState_Controller::Step,
		/* .__delta2 = */ -28792
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::OnEnterState,
		/* .__delta2 = */ -27328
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
		/* .__pfn = */ &CState_Controller::CheckForStateChange,
		/* .__delta2 = */ -28744
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_Controller,EStateType_Controller,ECageType_End> singleton_State_Controller;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_Controller::~CState_Controller(int __in_chrg) {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

void CState_Controller::Step() {}

bool CState_Controller::CheckForStateChange() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

void CStateImpl<IState>::OnEnterState() {}

void CStateImpl<IState>::OnLeaveState() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Controller, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Controller.cpp9zaaaa() {}
