// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_FRAMEWORK_SOURCE_FRAMEWORK_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_FRAMEWORK_SOURCE_FRAMEWORK_H

struct IInterface {
	__vtbl_ptr_type *$vf3609;
};

struct IUserCommand : IInterface {
	IUserCommand& operator=();
	IUserCommand();
	IUserCommand();
	/* vtable[1] */ virtual IUserCommand(IUserCommand*, int, void);
	/* vtable[2] */ virtual void ProcessCommand();
};

struct link<ITimeFrame,ri::chain::impl::DefaultGroupId> {
private:
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *m_next;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *m_prev;
};

struct ITask : IInterface {
	ITask& operator=();
	ITask();
	ITask();
	/* vtable[1] */ virtual ITask(ITask*, int, void);
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct ITaskParam : IInterface {
	ITaskParam& operator=();
	ITaskParam();
	ITaskParam();
	/* vtable[1] */ virtual ITaskParam(ITaskParam*, int, void);
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct CAutoPtr<IState,int> {
	IState *m_pPointer;
	
	CAutoPtr<IState,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IState,int>& operator=();
	IState* operator->();
	IState* operator IState *();
	bool operator<();
};

struct fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	EStateType& front();
	EStateType& front();
	EStateType& back();
	EStateType& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	EStateType& operator*();
	EStateType* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::ESingletonType, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

// warning: multiple differing types with the same name (size not equal)
struct impl {
private:
	CAutoPtr<IState,int> m_piCurrentState;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> m_contStates;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_iPreviousState;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_iCurrentState;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_iNextState;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_iWrapState;
	
public:
	impl& operator=();
	impl();
	impl();
	impl(impl*, int, void);
	EStateType GetCurrentState();
	void AdvanceToNextState();
	void GoToPreviouslySetState();
	void SetNextState(EStateType eState);
	void SetWrapState(EStateType eState);
	void OnEnterState();
	void OnLeaveState();
	bool CheckForStateChange();
	void Step();
	IState* AddState(EStateType eState, IStateHandler *piParent);
	void RemoveState(EStateType eState);
private:
	void SetCurrentState();
};

struct head<ITimeFrame,ri::chain::impl::DefaultGroupId> : link<ITimeFrame,ri::chain::impl::DefaultGroupId> {
	head(head<ITimeFrame,ri::chain::impl::DefaultGroupId>*, int, void);
	head();
	const_iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> begin();
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> begin();
	const_iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> end();
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> end();
	ITimeFrame& front();
	ITimeFrame& front();
	ITimeFrame& back();
	ITimeFrame& back();
	bool empty();
	void clear();
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> insert();
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> insert();
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> erase();
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> erase();
	size_t size();
	void push_front();
	void push_back();
	void splice();
	void splice();
private:
	head();
	head<ITimeFrame,ri::chain::impl::DefaultGroupId>& operator=();
};

struct CLoop {
private:
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> m_timeframes;
	
public:
	CLoop& operator=();
	CLoop();
	CLoop();
	CLoop(CLoop*, int, void);
	void DoLoopIteration(difference diff);
	void AddTimeFrame(ITimeFrame *piTimeFrame, float fHertz);
	void RemoveTimeFrame(ITimeFrame *piTimeFrame);
};

struct CAutoPtr<IInterface,int> {
	IInterface *m_pPointer;
	
	CAutoPtr<IInterface,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IInterface,int>& operator=();
	IInterface* operator->();
	IInterface* operator IInterface *();
	bool operator<();
};

struct CAutoPtr<IRendererHandler,int> {
	IRendererHandler *m_pPointer;
	
	CAutoPtr<IRendererHandler,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IRendererHandler,int>& operator=();
	IRendererHandler* operator->();
	IRendererHandler* operator IRendererHandler *();
	bool operator<();
};

struct IFramework : IDrawToViewport {
private:
	bool m_bAllowPause;
	CAutoPtr<IInterface,int> m_piHamsterInitialisationData;
	CAutoPtr<ILoop,int> m_piLoop;
	CAutoPtr<IRenderer,int> m_piMainRenderer;
	CAutoPtr<IRendererHandler,int> m_piRendererHandler;
	static EStateType m_eFirstState;
	static uint32 m_nStepRateInHz;
	
public:
	IFramework& operator=();
	IFramework();
	IFramework();
	/* vtable[1] */ virtual IFramework(IFramework*, int, void);
	/* vtable[3] */ virtual bool Initialise();
	void Run();
	void EnableLoopPause();
	void DisableLoopPause();
	void Abort(UTF16 *epitaph);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
private:
	/* vtable[4] */ virtual bool SystemProcessing();
	void Run_impl();
};

struct IRendererHandler : IInterface {
	IRendererHandler& operator=();
	IRendererHandler();
	IRendererHandler();
	/* vtable[1] */ virtual IRendererHandler(IRendererHandler*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual CAutoPtr<IRenderer,int> CreateRenderer();
	/* vtable[4] */ virtual void DeleteRenderer();
	/* vtable[5] */ virtual void SetMinimumFrameRate();
	/* vtable[6] */ virtual void SetMaximumFrameRate();
	/* vtable[7] */ virtual void DrawIfReady();
};

extern __vtbl_ptr_type CStatusText virtual table[6];
extern __vtbl_ptr_type IFramework virtual table[6];
extern __vtbl_ptr_type CTaskManager virtual table[8];
extern __vtbl_ptr_type CUserCommandProxy virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CUserCommandProxy,EObjectType_UserCommandProxy,ECageType_End> g_cUserCommandProxy;
extern CSingleton<CTaskManager,ESingletonType_TaskManager,ECageType_End> singleton_HamsterTaskManager;
extern CSingleton<CLoop,EObjectType_Loop,ECageType_End> m_cLoop;
extern CFactory<CLoop,EFactoryType_BackupLoop,ECageType_End> m_cBackupLoop;
extern CSingleton<CStatusText,ESingletonType_StatusText,ECageType_End> g_cStatusText;
extern CSingleton<mouse_control_detail::CMouseControl,EObjectType_MouseControl,ECageType_End> g_cMouseControl;
extern CSingleton<CUserMenu_Main,EObjectType_UserMainMenu,ECageType_End> g_cMainMenu;
extern CFactory<CUserMenu_Sub,EObjectType_UserSubmenu,ECageType_End> g_cSubmenu;
extern CSingleton<CFramework_PS2,EObjectType_Framework,ECageType_End> g_cFrameworkPS2;
extern CSingleton<CHamsterInitialisation,EObjectType_HamsterInitialisation,ECageType_End> singleton_HamsterInitialisation;
extern UTF16 *framework_abort_detail::string;
extern arg<1> {anonymous}::_1;
extern arg<2> {anonymous}::_2;
extern arg<3> {anonymous}::_3;
extern arg<4> {anonymous}::_4;
extern arg<5> {anonymous}::_5;
extern arg<6> {anonymous}::_6;
extern arg<7> {anonymous}::_7;
extern arg<8> {anonymous}::_8;
extern arg<9> {anonymous}::_9;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CHamsterInitialisation virtual table[3];
extern __vtbl_ptr_type CFramework_PS2 virtual table[7];
extern __vtbl_ptr_type CUserMenu_Main virtual table[9];
extern __vtbl_ptr_type CUserMenu_Sub virtual table[7];
extern __vtbl_ptr_type mouse_control_detail::CMouseControl virtual table[22];

void CTaskManager::~CTaskManager(int __in_chrg);
void IFramework::~IFramework(int __in_chrg);
void framework_abort_detail::set_up(IFramework *pFramework);
void maLoadVu0MicroCode();
MAreal maATan2(MAreal y, MAreal x);
int initialisedProperLike(MAm3 &rhs);
int initialisedProperLike(MAm4 &rhs);
IUserCommand** IUserCommand ** find<IUserCommand **, hamster::CAutoPtr<IUserCommand, int> >(IUserCommand **__first, IUserCommand **__last, CAutoPtr<IUserCommand,int> &__val);
void void hamster::DeleteSingletonObjectVar<CLoop>(ESingletonType eSingletonType);
iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> ri::chain::impl::iterator<ITimeFrame, ri::chain::impl::DefaultGroupId> min_element<ri::chain::impl::iterator<ITimeFrame, ri::chain::impl::DefaultGroupId>, FStepOccursBefore>(iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> __first, iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> __last, FStepOccursBefore __comp);
CFramework_PS2* hamster::SHamsterNew<CFramework_PS2>::New();
void CUserCommandProxy::~CUserCommandProxy(int __in_chrg);
void CStatusText::~CStatusText(int __in_chrg);
MAreal maRand();
MAreal maATan(MAreal y);
MAreal maExp(MAreal x);
int initialisedProperLike(MAv3 rhs);
int initialisedProperLike(MAv4 rhs);
void void hamster::DeleteSingletonObjectVar<IState>(ESingletonType eSingletonType);
char* char * transform<char *, char *, RI_tolower>(char *__first, char *__last, char *__result, RI_tolower __opr);
bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > boost::_bi::bind_t<void, boost::_mfi::mf2<void, IUserCommand, char *, char *>, boost::_bi::list_av_3<boost::arg<1>, char *, char *>::type> boost::bind<void, IUserCommand, char *, char *, boost::arg<1>, char *, char *>(struct {
	short int __delta;
	short int __index;
	union {
		void (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} f, arg<1> a1, char *a2, char *a3);
bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > boost::_bi::bind_t<void, boost::_mfi::mf2<void, IUserCommand, char *, char *>, boost::_bi::list3<boost::arg<1>, boost::_bi::value<char *>, boost::_bi::value<char *> > > for_each<IUserCommand **, boost::_bi::bind_t<void, boost::_mfi::mf2<void, IUserCommand, char *, char *>, boost::_bi::list3<boost::arg<1>, boost::_bi::value<char *>, boost::_bi::value<char *> > > >(IUserCommand **__first, IUserCommand **__last, bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > __f);
void void hamster::SHamsterDelete::operator()<ITaskParam>(ITaskParam *pPointer);
void void hamster::SHamsterDelete::operator()<ITask>(ITask *pPointer);
void void hamster::DeleteSingletonObjectVar<IOSControl>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IStatusText>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IUserMenu>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IMouseControl>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IInterface>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IUserCommandProxy>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IRendererHandler>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ITaskManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IFileSystem>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IGame>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CUserCommandProxy, IUserCommandProxy>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CTaskManager, ITaskManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CLoop, CLoop>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CStatusText, IStatusText>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<mouse_control_detail::CMouseControl, IMouseControl>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CUserMenu_Main, IUserMenu>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CUserMenu_Sub, IUserMenu>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CFramework_PS2, IFramework>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CHamsterInitialisation, IInterface>::Create();
void mouse_control_detail::CMouseControl::~CMouseControl(int __in_chrg);
void CUserMenu_Sub::~CUserMenu_Sub(int __in_chrg);
void CUserMenu_Main::~CUserMenu_Main(int __in_chrg);
void CFramework_PS2::~CFramework_PS2(int __in_chrg);
void CHamsterInitialisation::~CHamsterInitialisation(int __in_chrg);
void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::insert<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &where, link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
void void hamster::SHamsterDelete::operator()<IUserMenu>(IUserMenu *pPointer);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Framework_Source_Framework.cppsnbaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_FRAMEWORK_SOURCE_FRAMEWORK_H
