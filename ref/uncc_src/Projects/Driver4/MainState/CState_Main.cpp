// STATUS: NOT STARTED

#include "CState_Main.h"

struct CState_Main : CStateHandlerImpl<CStateImpl<IStateHandler> > {
private:
	bool m_bIAmDone;
	
public:
	CState_Main& operator=();
	CState_Main();
	CState_Main();
	/* vtable[1] */ virtual CState_Main(CState_Main*, int, void);
private:
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
};

struct SHamsterObject_OnHeap<CState_Main,hamster::ESingletonType,EStateType_Main,IState> {
	SHamsterObject_OnHeap<CState_Main,hamster::ESingletonType,EStateType_Main,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Main,hamster::ESingletonType,EStateType_Main,IState>,hamster::SHamsterObject_InCage<CState_Main,hamster::ESingletonType,EStateType_Main,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Main,hamster::ESingletonType,EStateType_Main,IState> {
};

struct CHamsterObject<CState_Main,hamster::ESingletonType,EStateType_Main,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Main,hamster::ESingletonType,EStateType_Main,IState>,hamster::SHamsterObject_InCage<CState_Main,hamster::ESingletonType,EStateType_Main,IState,ECageType_End> > {
};

struct CSingleton<CState_Main,EStateType_Main,ECageType_End> : CHamsterObject<CState_Main,hamster::ESingletonType,EStateType_Main,IState,ECageType_End> {
};

typed_node<shutdown_detail::active> _Q32rit9singleton1ZQ215shutdown_detail6active59create_node__Q22rit9singleton1ZQ215shutdown_detail6active.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			}
		}
	}
};

__vtbl_ptr_type CState_Main virtual table[16] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Main::~CState_Main,
		/* .__delta2 = */ -26384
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
		/* .__pfn = */ &CState_Main::Step,
		/* .__delta2 = */ -22816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Main::OnEnterState,
		/* .__delta2 = */ -23768
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Main::OnLeaveState,
		/* .__delta2 = */ -23216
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

CSingleton<CState_Main,EStateType_Main,ECageType_End> singleton_State_Main;
bool boost::mpl::bool_<true>::value;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
active *_Q32rit9singleton1ZQ215shutdown_detail6active51get__Q22rit9singleton1ZQ215shutdown_detail6active.0$node;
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

void CState_Main::OnEnterState() {
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

void CState_Main::OnLeaveState() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

void CState_Main::Step() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

active* ri::singleton<shutdown_detail::active>::create_node() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Main, IState>::Create() {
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

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

active& ri::singleton<shutdown_detail::active>::get() {}

void CState_Main::~CState_Main(int __in_chrg) {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateImpl<IStateHandler> *this;
	IStateHandler *this;
	IState *this;
	IInterface *this;
}

IState* CStateHandlerImpl<CStateImpl<IStateHandler> >::AddState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::RemoveState(EStateType eState) {}

bool CStateHandlerImpl<CStateImpl<IStateHandler> >::CheckForStateChange() {}

void ri::singleton<shutdown_detail::active>::destroy_node() {}

void void hamster::DeleteSingletonObjectVar<IState>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IState *p;
	IState *pPointer;
	ECageType eCage;
	IState *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IGameMenuLink>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IGameMenuLink *p;
	IGameMenuLink *pPointer;
	ECageType eCage;
	IGameMenuLink *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CDebugOptions>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CDebugOptions *p;
	CDebugOptions *pPointer;
	ECageType eCage;
	CDebugOptions *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IMenuSound>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMenuSound *p;
	IMenuSound *pPointer;
	ECageType eCage;
	IMenuSound *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IMenuScreenLoader>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMenuScreenLoader *p;
	IMenuScreenLoader *pPointer;
	ECageType eCage;
	IMenuScreenLoader *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IMenuManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMenuManager *p;
	IMenuManager *pPointer;
	ECageType eCage;
	IMenuManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<ITask>(ESingletonType eSingletonType) {
	void *&r;
	ITask *p;
	ITask *pPointer;
	ECageType eCage;
	ITask *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IInitialisationData>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IInitialisationData *p;
	IInitialisationData *pPointer;
	ECageType eCage;
	IInitialisationData *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IInputManager_detail>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IInputManager_detail *p;
	IInputManager_detail *pPointer;
	ECageType eCage;
	IInputManager_detail *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CProfileSettings>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CProfileSettings *p;
	CProfileSettings *pPointer;
	ECageType eCage;
	CProfileSettings *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CMusicSystem>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CMusicSystem *p;
	CMusicSystem *pPointer;
	ECageType eCage;
	CMusicSystem *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CSoundSystem>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CSoundSystem *p;
	CSoundSystem *pPointer;
	ECageType eCage;
	CSoundSystem *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CLoadingScreen>(ESingletonType eSingletonType) {
	void *&r;
	CLoadingScreen *p;
	CLoadingScreen *pPointer;
	ECageType eCage;
	CLoadingScreen *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IGenericViewport>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IGenericViewport *p;
	IGenericViewport *pPointer;
	ECageType eCage;
	IGenericViewport *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CAutoSaveHandler>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CAutoSaveHandler *p;
	CAutoSaveHandler *pPointer;
	ECageType eCage;
	CAutoSaveHandler *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IAutoSave>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IAutoSave *p;
	IAutoSave *pPointer;
	ECageType eCage;
	IAutoSave *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IMemoryUnit>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMemoryUnit *p;
	IMemoryUnit *pPointer;
	ECageType eCage;
	IMemoryUnit *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGamepad>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CGamepad *p;
	CGamepad *pPointer;
	ECageType eCage;
	CGamepad *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGenericStringManager>(ESingletonType eSingletonType) {
	void *&r;
	CGenericStringManager *p;
	CGenericStringManager *pPointer;
	ECageType eCage;
	CGenericStringManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<ITextManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	ITextManager *p;
	ITextManager *pPointer;
	ECageType eCage;
	ITextManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IFontManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IFontManager *p;
	IFontManager *pPointer;
	ECageType eCage;
	IFontManager *ptr;
	ECageType eCage;
}

IStateHandler* CStateImpl<IStateHandler>::GetParentStateHandler() {}

void CStateImpl<IStateHandler>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

EStateType CStateHandlerImpl<CStateImpl<IStateHandler> >::GetCurrentState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::AdvanceToNextState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::GoToPreviouslySetState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetNextState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetWrapState(EStateType eState) {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Main.cppYGaaaa() {}
