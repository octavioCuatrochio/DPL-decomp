// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CSTATE_RELEASE_H
#define PROJECTS_DRIVER4_GAMESTATE_CSTATE_RELEASE_H

struct SReleaseStateEvent {
	ESingletonType m_state;
};

struct list_entry<SReleaseStateEvent> {
	list_entry<SReleaseStateEvent> *next;
	list_entry<SReleaseStateEvent> *prev;
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} pmf;
	static list_entry<SReleaseStateEvent> end;
	
	list_entry<SReleaseStateEvent>& operator=();
	list_entry();
	list_entry();
	void fuz_event_receiver_call();
};

extern list_entry<SReleaseStateEvent> fuz_detail::event::list_entry<SReleaseStateEvent>::end;
extern __vtbl_ptr_type CState_Release virtual table[12];
extern CSingleton<CState_Release,EStateType_Release,ECageType_End> state_release;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type CStateImpl<IRelease> virtual table[12];
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_Release::~CState_Release(int __in_chrg);
void fuz::event_receiver<CState_Release, SReleaseStateEvent>::fuz_event_receiver_call(SReleaseStateEvent &r);
creator_function_return_type hamster::CHamsterObjectCreator<CState_Release, IState>::Create();
void CStateImpl<IRelease>::~CStateImpl(int __in_chrg);
void void hamster::DeleteSingletonObjectVar<CLifeSystemSpoolCentre>(ESingletonType eSingletonType);
void void fuz_detail::event::register_receiver<SReleaseStateEvent>(list_entry<SReleaseStateEvent> &node);
void void fuz_detail::event::unregister_receiver<SReleaseStateEvent>(list_entry<SReleaseStateEvent> &node);
void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_Release.cppHMaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CSTATE_RELEASE_H
