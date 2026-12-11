// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAME_H
#define PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAME_H

typedef ESingletonType EStateType;

struct IState : IInterface {
	IState& operator=();
	IState();
	IState();
	/* vtable[1] */ virtual IState(IState*, int, void);
	/* vtable[2] */ virtual IStateHandler* GetParentStateHandler();
	/* vtable[3] */ virtual void SetParentStateHandler();
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[7] */ virtual bool CheckForStateChange();
};

struct IStateHandler : IState {
	IStateHandler& operator=();
	IStateHandler();
	IStateHandler();
	/* vtable[1] */ virtual IStateHandler(IStateHandler*, int, void);
	/* vtable[8] */ virtual EStateType GetCurrentState();
	/* vtable[9] */ virtual void AdvanceToNextState();
	/* vtable[10] */ virtual void GoToPreviouslySetState();
	/* vtable[11] */ virtual void SetNextState();
	/* vtable[12] */ virtual void SetWrapState();
	/* vtable[13] */ virtual IState* AddState();
	/* vtable[14] */ virtual void RemoveState();
};

struct IRelease : IState {
	IRelease& operator=();
	IRelease();
	IRelease();
	/* vtable[1] */ virtual IRelease(IRelease*, int, void);
	/* vtable[8] */ virtual bool HasFinishedLoading();
	/* vtable[9] */ virtual void Unload();
	/* vtable[10] */ virtual bool HasFinishedUnloading();
};

struct active {
	bool b;
};

struct CAutoPtr<IStateHandler,int> {
	IStateHandler *m_pPointer;
	
	CAutoPtr<IStateHandler,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IStateHandler,int>& operator=();
	IStateHandler* operator->();
	IStateHandler* operator IStateHandler *();
	bool operator<();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<1>::type,1> {
	type x[1];
};

struct typed_node<shutdown_detail::active> {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<1>::type,1> type;
};

extern typed_node<shutdown_detail::active> _Q32rit9singleton1ZQ215shutdown_detail6active59create_node__Q22rit9singleton1ZQ215shutdown_detail6active.0$t;
extern list_entry<SReleaseStateEvent> fuz_detail::event::list_entry<SReleaseStateEvent>::end;
extern __vtbl_ptr_type CState_Game::IUserCommand virtual table[4];
extern __vtbl_ptr_type CState_Game virtual table[16];
extern CSingleton<CState_Game,EStateType_Game,ECageType_End> singleton_State_Game;
extern bool boost::mpl::bool_<true>::value;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern active *_Q32rit9singleton1ZQ215shutdown_detail6active51get__Q22rit9singleton1ZQ215shutdown_detail6active.0$node;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

active* ri::singleton<shutdown_detail::active>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
active& ri::singleton<shutdown_detail::active>::get();
void CState_Game::~CState_Game(int __in_chrg);
void ri::singleton<shutdown_detail::active>::destroy_node();
void void hamster::DeleteSingletonObjectVar<IGameRepository>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CInGameMovie>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CInGameSubtitles>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CWipeManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CRumble>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CState_Game, IState>::Create();
void ri_detail::singleton::delete_all();
void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Game.cppwJaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CSTATE_GAME_H
