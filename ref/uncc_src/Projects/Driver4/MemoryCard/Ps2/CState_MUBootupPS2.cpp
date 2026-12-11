// STATUS: NOT STARTED

#include "CState_MUBootupPS2.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_LoadMenus = 0,
	EState_LoadingMenus = 1,
	EState_BootupMenu = 2,
	EState_MemCardGUI = 3,
	EState_Exit = 4
};

struct CState_MUBootup : CStateImpl<IState>, IUserCommand {
private:
	time m_timeOnEntry;
	CAutoPtr<IMemoryUnitFlow,int> m_piFlow;
	EState m_state;
	char m_strPrevScr[7];
	bool m_bNoController;
	
public:
	CState_MUBootup& operator=();
	CState_MUBootup();
	CState_MUBootup();
	/* vtable[1] */ virtual CState_MUBootup(CState_MUBootup*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
	uint32 HowManyTextLanguagesSupported();
};

struct SHamsterObject_OnHeap<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState> {
	SHamsterObject_OnHeap<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState>,hamster::SHamsterObject_InCage<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState> {
};

struct CHamsterObject<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState>,hamster::SHamsterObject_InCage<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState,ECageType_End> > {
};

struct CSingleton<CState_MUBootup,EStateType_MUBootUp,ECageType_End> : CHamsterObject<CState_MUBootup,hamster::ESingletonType,EStateType_MUBootUp,IState,ECageType_End> {
};

__vtbl_ptr_type CState_MUBootup::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MUBootup::~CState_MUBootup,
		/* .__delta2 = */ -15368
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MUBootup::ProcessCommand,
		/* .__delta2 = */ -15848
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CState_MUBootup virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MUBootup::~CState_MUBootup,
		/* .__delta2 = */ -15368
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
		/* .__pfn = */ &CState_MUBootup::Step,
		/* .__delta2 = */ -16520
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MUBootup::OnEnterState,
		/* .__delta2 = */ -15256
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MUBootup::OnLeaveState,
		/* .__delta2 = */ -16664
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

CSingleton<CState_MUBootup,EStateType_MUBootUp,ECageType_End> singleton_State_MUBootup;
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

CState_MUBootup* CState_MUBootup::CState_MUBootup() {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
	creator_function_return_type p;
}

void CState_MUBootup::OnLeaveState() {
	CState_MUBootup *pToCopy;
	CState_MUBootup *from;
	CState_MUBootup *p;
	uint32 t;
}

void CState_MUBootup::Step() {
	creator_function_return_type p;
	creator_function_return_type p;
}

void CState_MUBootup::ProcessCommand(char *szCommand) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_MUBootup::~CState_MUBootup(int __in_chrg) {
	CStateImpl<IState> *this;
	int __in_chrg;
	int __in_chrg;
	IState *this;
	IInterface *this;
	int __in_chrg;
}

void CState_MUBootup::OnEnterState() {
	uint32 t;
	CState_MUBootup *pToCopy;
	CState_MUBootup *from;
	CState_MUBootup *p;
}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

uint32 CState_MUBootup::HowManyTextLanguagesSupported() {
	uint32 nCount;
	int i;
}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_MUBootup, IState>::Create() {}

void void hamster::DeleteSingletonObjectVar<IMemoryUnitFlow>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMemoryUnitFlow *p;
	IMemoryUnitFlow *pPointer;
	ECageType eCage;
	IMemoryUnitFlow *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_Ps2_CState_MUBootupPS2.cpptsaaaa() {}
