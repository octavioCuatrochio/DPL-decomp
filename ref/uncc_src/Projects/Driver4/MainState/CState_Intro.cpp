// STATUS: NOT STARTED

#include "CState_Intro.h"

struct CState_Intro : CStateImpl<IState> {
private:
	int m_state;
	
public:
	CState_Intro& operator=();
	CState_Intro();
	/* vtable[1] */ virtual CState_Intro(CState_Intro*, int, void);
	CState_Intro();
	/* vtable[4] */ virtual void Step();
};

struct SHamsterObject_OnHeap<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState> {
	SHamsterObject_OnHeap<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState>,hamster::SHamsterObject_InCage<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState> {
};

struct CHamsterObject<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState>,hamster::SHamsterObject_InCage<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState,ECageType_End> > {
};

struct CSingleton<CState_Intro,EStateType_Intro,ECageType_End> : CHamsterObject<CState_Intro,hamster::ESingletonType,EStateType_Intro,IState,ECageType_End> {
};

__vtbl_ptr_type CState_Intro virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Intro::~CState_Intro,
		/* .__delta2 = */ -26656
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
		/* .__pfn = */ &CState_Intro::Step,
		/* .__delta2 = */ -25160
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

CSingleton<CState_Intro,EStateType_Intro,ECageType_End> state_intro;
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

void CState_Intro::Step() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_Intro::~CState_Intro(int __in_chrg) {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

CState_Intro* CState_Intro::CState_Intro() {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

void CStateImpl<IState>::OnEnterState() {}

void CStateImpl<IState>::OnLeaveState() {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Intro, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Intro.cppfEaaaa() {}
