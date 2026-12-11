// STATUS: NOT STARTED

#include "CState_ChooseCity.h"

struct IAttractMode {
	__vtbl_ptr_type *$vf10679;
	
	IAttractMode& operator=();
	IAttractMode();
	IAttractMode();
	/* vtable[1] */ virtual void EnterAttractMode();
};

struct CAutoPtr<IAttractMode,int> {
	IAttractMode *m_pPointer;
	
	CAutoPtr<IAttractMode,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IAttractMode,int>& operator=();
	IAttractMode* operator->();
	IAttractMode* operator IAttractMode *();
	bool operator<();
};

struct CAttractModeTimer : IUserCommand {
private:
	uint32 m_delay;
	uint32 m_timer;
	CAutoPtr<IAttractMode,int> m_piObj;
	
public:
	CAttractModeTimer& operator=();
	CAttractModeTimer();
	CAttractModeTimer();
	/* vtable[1] */ virtual CAttractModeTimer(CAttractModeTimer*, int, void);
	void Initialise();
	void Reset();
	void Step();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
};

struct CState_ChooseCity : CStateImpl<IState>, IAttractMode, IUserCommand {
private:
	CAttractModeTimer m_attractMode;
	EMenu m_activeMenu;
	
public:
	CState_ChooseCity& operator=();
	CState_ChooseCity();
	CState_ChooseCity();
	/* vtable[1] */ virtual CState_ChooseCity(CState_ChooseCity*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[1] */ virtual void EnterAttractMode();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
private:
	void HandleController();
};

struct SHamsterObject_OnHeap<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState> {
	SHamsterObject_OnHeap<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState>,hamster::SHamsterObject_InCage<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState> {
};

struct CHamsterObject<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState>,hamster::SHamsterObject_InCage<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState,ECageType_End> > {
};

struct CSingleton<CState_ChooseCity,EStateType_ChooseCity,ECageType_End> : CHamsterObject<CState_ChooseCity,hamster::ESingletonType,EStateType_ChooseCity,IState,ECageType_End> {
};

__vtbl_ptr_type CState_ChooseCity::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_ChooseCity::~CState_ChooseCity,
		/* .__delta2 = */ -27752
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_ChooseCity::ProcessCommand,
		/* .__delta2 = */ -28880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CState_ChooseCity::IAttractMode virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_ChooseCity::EnterAttractMode,
		/* .__delta2 = */ -28888
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CState_ChooseCity virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_ChooseCity::~CState_ChooseCity,
		/* .__delta2 = */ -27752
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
		/* .__pfn = */ &CState_ChooseCity::Step,
		/* .__delta2 = */ -28960
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_ChooseCity::OnEnterState,
		/* .__delta2 = */ -29336
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_ChooseCity::OnLeaveState,
		/* .__delta2 = */ -29072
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

CSingleton<CState_ChooseCity,EStateType_ChooseCity,ECageType_End> singleton_State_ChooseCity;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CAttractModeTimer virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAttractModeTimer::~CAttractModeTimer,
		/* .__delta2 = */ -27552
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAttractModeTimer::ProcessCommand,
		/* .__delta2 = */ -27432
	},
	/* [3] = */ {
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

void CState_ChooseCity::OnEnterState() {
	CState_ChooseCity *pToCopy;
	CState_ChooseCity *from;
	CState_ChooseCity *p;
}

CState_ChooseCity* CState_ChooseCity::CState_ChooseCity() {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_ChooseCity::~CState_ChooseCity(int __in_chrg) {
	CStateImpl<IState> *this;
	int __in_chrg;
	int __in_chrg;
	IState *this;
	IInterface *this;
	int __in_chrg;
}

void CState_ChooseCity::OnLeaveState() {
	CState_ChooseCity *pToCopy;
	CState_ChooseCity *from;
	CState_ChooseCity *p;
}

void CState_ChooseCity::Step() {}

void CState_ChooseCity::EnterAttractMode() {}

void CState_ChooseCity::HandleController() {}

void CState_ChooseCity::ProcessCommand(char *szCommand) {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_ChooseCity, IState>::Create() {}

void CAttractModeTimer::~CAttractModeTimer(int __in_chrg) {
	CAttractModeTimer *pToCopy;
	CAttractModeTimer *from;
	CAttractModeTimer *p;
	IUserCommand *from;
	IUserCommand *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CAttractModeTimer::ProcessCommand(char *szCommand) {
	CAttractModeTimer *this;
}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_ChooseCity.cppTIaaaa() {}
