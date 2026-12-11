// STATUS: NOT STARTED

#include "CState_Game.h"

struct CAutoPtr<IRelease,int> {
	IRelease *m_pPointer;
	
	CAutoPtr<IRelease,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IRelease,int>& operator=();
	IRelease* operator->();
	IRelease* operator IRelease *();
	bool operator<();
};

struct CState_Game : CStateHandlerImpl<CStateImpl<IStateHandler> >, IUserCommand {
private:
	bool m_bChangeMode;
	
public:
	CState_Game& operator=();
	CState_Game();
	CState_Game();
	/* vtable[1] */ virtual CState_Game(CState_Game*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[7] */ virtual bool CheckForStateChange();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
};

struct SHamsterObject_OnHeap<CState_Game,hamster::ESingletonType,EStateType_Game,IState> {
	SHamsterObject_OnHeap<CState_Game,hamster::ESingletonType,EStateType_Game,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_Game,hamster::ESingletonType,EStateType_Game,IState>,hamster::SHamsterObject_InCage<CState_Game,hamster::ESingletonType,EStateType_Game,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_Game,hamster::ESingletonType,EStateType_Game,IState> {
};

struct CHamsterObject<CState_Game,hamster::ESingletonType,EStateType_Game,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_Game,hamster::ESingletonType,EStateType_Game,IState>,hamster::SHamsterObject_InCage<CState_Game,hamster::ESingletonType,EStateType_Game,IState,ECageType_End> > {
};

struct CSingleton<CState_Game,EStateType_Game,ECageType_End> : CHamsterObject<CState_Game,hamster::ESingletonType,EStateType_Game,IState,ECageType_End> {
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

list_entry<SReleaseStateEvent> fuz_detail::event::list_entry<SReleaseStateEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<SReleaseStateEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<SReleaseStateEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<SReleaseStateEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ -13312
		}
	}
};

__vtbl_ptr_type CState_Game::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -192,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -192,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Game::~CState_Game,
		/* .__delta2 = */ -14400
	},
	/* [2] = */ {
		/* .__delta = */ -192,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Game::ProcessCommand,
		/* .__delta2 = */ -8376
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CState_Game virtual table[16] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Game::~CState_Game,
		/* .__delta2 = */ -14400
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
		/* .__pfn = */ &CStateHandlerImpl<CStateImpl<IStateHandler> >::Step,
		/* .__delta2 = */ -13288
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Game::OnEnterState,
		/* .__delta2 = */ -9168
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Game::OnLeaveState,
		/* .__delta2 = */ -8872
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_Game::CheckForStateChange,
		/* .__delta2 = */ -7920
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

CSingleton<CState_Game,EStateType_Game,ECageType_End> singleton_State_Game;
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

void CState_Game::OnEnterState() {
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	CState_Game *pToCopy;
	CState_Game *from;
	CState_Game *p;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

void CState_Game::OnLeaveState() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CState_Game *pToCopy;
	CState_Game *from;
	CState_Game *p;
	CAutoPtr<IRelease,int> piRelease;
}

void CState_Game::ProcessCommand(char *szCommand) {
	SReleaseStateEvent event;
	SReleaseStateEvent event;
	SReleaseStateEvent event;
}

active* ri::singleton<shutdown_detail::active>::create_node() {}

CState_Game* CState_Game::CState_Game() {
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

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

active& ri::singleton<shutdown_detail::active>::get() {}

void CState_Game::~CState_Game(int __in_chrg) {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateImpl<IStateHandler> *this;
	IStateHandler *this;
	IState *this;
	IInterface *this;
}

IState* CStateHandlerImpl<CStateImpl<IStateHandler> >::AddState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::RemoveState(EStateType eState) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetNextState(EStateType eState) {}

bool CState_Game::CheckForStateChange() {
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
	CStateHandlerImpl<CStateImpl<IStateHandler> > *this;
}

void ri::singleton<shutdown_detail::active>::destroy_node() {}

void void hamster::DeleteSingletonObjectVar<IGameRepository>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IGameRepository *p;
	IGameRepository *pPointer;
	ECageType eCage;
	IGameRepository *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CInGameMovie>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CInGameMovie *p;
	CInGameMovie *pPointer;
	ECageType eCage;
	CInGameMovie *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CInGameSubtitles>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CInGameSubtitles *p;
	CInGameSubtitles *pPointer;
	ECageType eCage;
	CInGameSubtitles *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CWipeManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CWipeManager *p;
	CWipeManager *pPointer;
	ECageType eCage;
	CWipeManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CRumble>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CRumble *p;
	CRumble *pPointer;
	ECageType eCage;
	CRumble *ptr;
	ECageType eCage;
}

void fuz_detail::event::list_entry<SReleaseStateEvent>::fuz_event_receiver_call() {}

IStateHandler* CStateImpl<IStateHandler>::GetParentStateHandler() {}

void CStateImpl<IStateHandler>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::Step() {}

EStateType CStateHandlerImpl<CStateImpl<IStateHandler> >::GetCurrentState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::AdvanceToNextState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::GoToPreviouslySetState() {}

void CStateHandlerImpl<CStateImpl<IStateHandler> >::SetWrapState(EStateType eState) {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_Game, IState>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Game.cppwJaaaa() {}
