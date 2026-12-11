// STATUS: NOT STARTED

#include "CState_Frontend.h"

struct CState_Frontend : CStateHandlerImpl<CStateImpl<IStateHandler> >, IUserCommand {
private:
	time m_timeOnEntry;
	bool m_bNoController;
	
public:
	CState_Frontend& operator=();
	CState_Frontend();
	CState_Frontend();
	/* vtable[1] */ virtual CState_Frontend(CState_Frontend*, int, void);
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand, char *szParameters);
private:
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
	void EnterGame(uint32 nLevel);
	void ContinueGame();
	void ProcessDevelopmentCommand(char *szCommand, char *szParameters);
	bool StartsWith(char *str, char *start);
};

struct SHamsterObject_OnHeap<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState> {
	SHamsterObject_OnHeap<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState>,hamster::SHamsterObject_InCage<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState> {
};

struct CHamsterObject<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState>,hamster::SHamsterObject_InCage<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState,ECageType_End> > {
};

struct CSingleton<CState_Frontend,EStateType_Frontend,ECageType_End> : CHamsterObject<CState_Frontend,hamster::ESingletonType,EStateType_Frontend,IState,ECageType_End> {
};

__vtbl_ptr_type CState_Frontend virtual table[16] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Frontend::~CState_Frontend,
		/* .__delta2 = */ -27200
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
		/* .__pfn = */ &CState_Frontend::Step,
		/* .__delta2 = */ -25848
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Frontend::OnEnterState,
		/* .__delta2 = */ -28664
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Frontend::OnLeaveState,
		/* .__delta2 = */ -28336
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

__vtbl_ptr_type CState_Frontend::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -192,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -192,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Frontend::~CState_Frontend,
		/* .__delta2 = */ -27200
	},
	/* [2] = */ {
		/* .__delta = */ -192,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Frontend::ProcessCommand,
		/* .__delta2 = */ -27768
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_Frontend,EStateType_Frontend,ECageType_End> singleton_State_Frontend;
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

void CState_Frontend::OnEnterState() {
	uint32 t;
	creator_function_return_type p;
	CState_Frontend *pToCopy;
	CState_Frontend *from;
	CState_Frontend *p;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

void CState_Frontend::OnLeaveState() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CState_Frontend *pToCopy;
	CState_Frontend *from;
	CState_Frontend *p;
	uint32 t;
}

void CState_Frontend::ProcessCommand(char *szCommand, char *szParameters) {
	CState_Frontend *this;
	char *str;
}

void CState_Frontend::ProcessDevelopmentCommand(char *szCommand, char *szParameters) {
	static short unsigned int utfName[128];
	UTF16 *dest;
	char *ascii;
	UTF16 *dest;
	char *ascii;
	UTF16 *dest;
	char *ascii;
	uint32 nTemp;
	uint32 nTemp;
}

void CState_Frontend::EnterGame(uint32 nLevel) {
	uint32 level;
}

void CState_Frontend::ContinueGame() {}

CState_Frontend* CState_Frontend::CState_Frontend() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateImpl<IStateHandler> *this;
	IStateHandler *this;
	IState *this;
	IInterface *this;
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

void CState_Frontend::~CState_Frontend(int __in_chrg) {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateImpl<IStateHandler> *this;
	IStateHandler *this;
	IState *this;
	IInterface *this;
}

bool CState_Frontend::StartsWith(char *str, char *start) {}

IState* CStateHandlerImpl<CStateImpl<IStateHandler> >::AddState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::RemoveState(EStateType eState) {}

void CState_Frontend::Step() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetNextState(EStateType eState) {}

IStateHandler* CStateImpl<IStateHandler>::GetParentStateHandler() {}

void void hamster::DeleteSingletonObjectVar<CFrontendMusic>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CFrontendMusic *p;
	CFrontendMusic *pPointer;
	ECageType eCage;
	CFrontendMusic *ptr;
	ECageType eCage;
}

void CStateImpl<IStateHandler>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateHandlerImpl<CStateImpl<IStateHandler> >::CheckForStateChange() {}

EStateType CStateHandlerImpl<CStateImpl<IStateHandler> >::GetCurrentState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::AdvanceToNextState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::GoToPreviouslySetState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetWrapState(EStateType eState) {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Frontend, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Frontend.cppyIaaaa() {}
