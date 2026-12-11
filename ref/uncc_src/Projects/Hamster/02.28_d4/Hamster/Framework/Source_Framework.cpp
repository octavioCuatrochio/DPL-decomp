// STATUS: NOT STARTED

#include "Source_Framework.h"

struct SemaParam {
	int currentCount;
	int maxCount;
	int initCount;
	int numWaitThreads;
	u_int attr;
	u_int option;
};

struct ITaskManager : IInterface {
	ITaskManager& operator=();
	ITaskManager();
	ITaskManager();
	/* vtable[1] */ virtual ITaskManager(ITaskManager*, int, void);
	/* vtable[2] */ virtual void AddTask();
	/* vtable[3] */ virtual void AddTask();
	/* vtable[4] */ virtual void AddTask_Adopt();
	/* vtable[5] */ virtual void Step();
	/* vtable[6] */ virtual bool AreYouDoneYet();
};

struct CAutoPtr<ITask,int> {
	ITask *m_pPointer;
	
	CAutoPtr<ITask,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ITask,int>& operator=();
	ITask* operator->();
	ITask* operator ITask *();
	bool operator<();
};

struct IUserCommandProxy : IInterface {
	IUserCommandProxy& operator=();
	IUserCommandProxy();
	IUserCommandProxy();
	/* vtable[1] */ virtual IUserCommandProxy(IUserCommandProxy*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void RegisterCommand();
	/* vtable[4] */ virtual void UnregisterCommand();
	/* vtable[5] */ virtual void IssueCommand();
};

struct CAutoPtr<IUserCommand,int> {
	IUserCommand *m_pPointer;
	
	CAutoPtr<IUserCommand,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IUserCommand,int>& operator=();
	IUserCommand* operator->();
	IUserCommand* operator IUserCommand *();
	bool operator<();
};

struct fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	IUserCommand*& at();
	IUserCommand*& at();
	IUserCommand*& operator[]();
	IUserCommand*& operator[]();
	IUserCommand** begin();
	IUserCommand** begin();
	IUserCommand** end();
	IUserCommand** end();
	reverse_iterator<IUserCommand **> rbegin();
	reverse_iterator<IUserCommand *const *> rbegin();
	reverse_iterator<IUserCommand **> rend();
	reverse_iterator<IUserCommand *const *> rend();
	IUserCommand*& front();
	IUserCommand*& front();
	IUserCommand*& back();
	IUserCommand*& back();
	void push_back();
	void pop_back();
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	IUserCommand** erase();
	IUserCommand** erase();
	void clear();
	IUserCommand** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	IUserCommand** typed_array();
	IUserCommand** typed_array();
	IUserCommand** indexed_pointer();
	IUserCommand** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CUserCommandProxy : IUserCommandProxy {
private:
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> m_contTargets;
	
public:
	CUserCommandProxy& operator=();
	CUserCommandProxy();
	CUserCommandProxy();
	/* vtable[1] */ virtual CUserCommandProxy(CUserCommandProxy*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void RegisterCommand(CAutoPtr<IUserCommand,int> piCommand);
	/* vtable[4] */ virtual void UnregisterCommand(CAutoPtr<IUserCommand,int> piCommand);
	/* vtable[5] */ virtual void IssueCommand(char *szCommand);
	void IssueCommand();
};

struct SHamsterObject_OnHeap<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy> {
	SHamsterObject_OnHeap<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy>,hamster::SHamsterObject_InCage<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy,ECageType_End> > : SHamsterObject_OnHeap<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy> {
};

struct CHamsterObject<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy>,hamster::SHamsterObject_InCage<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy,ECageType_End> > {
};

struct CSingleton<CUserCommandProxy,EObjectType_UserCommandProxy,ECageType_End> : CHamsterObject<CUserCommandProxy,hamster::ESingletonType,EObjectType_UserCommandProxy,IUserCommandProxy,ECageType_End> {
};

struct RI_tolower {
	RI_tolower& operator=();
	RI_tolower();
	RI_tolower();
	char operator()();
};

struct quick_fixed_string<255> {
	char m_str[256];
	
	quick_fixed_string<255>& operator=();
	quick_fixed_string();
	quick_fixed_string();
	quick_fixed_string();
	size_t length();
	size_t size();
	char* c_str();
	char* data();
	quick_fixed_string<255> substr();
	quick_fixed_string<255>& erase();
	quick_fixed_string<255>& insert();
	size_t find();
	size_t find_first_of();
	size_t find_first_not_of();
	char* begin();
	char* end();
};

struct value<const char *> {
private:
	char *t_;
	
public:
	value<const char *>& operator=();
	value();
	value();
	char*& get();
	char*& get();
};

struct list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > {
private:
	arg<1> a1_;
	value<const char *> a2_;
	value<const char *> a3_;
	
public:
	list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> >& operator=();
	list3();
	list3();
	arg<1> operator[]();
	value<const char *> operator[]();
	value<const char *> operator[]();
	arg<1> operator[]();
	value<const char *> operator[]();
	value<const char *> operator[]();
};

struct mf2<void,IUserCommand,const char *,const char *> {
private:
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} f_;
	
public:
	mf2<void,IUserCommand,const char *,const char *>& operator=();
	mf2();
	mf2();
	void operator()();
	void operator()();
};

struct bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > {
private:
	mf2<void,IUserCommand,const char *,const char *> f_;
	list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > l_;
	
public:
	bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > >& operator=();
	bind_t();
	bind_t();
	void operator()();
	void operator()();
};

struct CAutoPtr<ITaskParam,int> {
	ITaskParam *m_pPointer;
	
	CAutoPtr<ITaskParam,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ITaskParam,int>& operator=();
	ITaskParam* operator->();
	ITaskParam* operator ITaskParam *();
	bool operator<();
};

struct fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	STask value;
};

struct fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[600];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static STask& get_node_value(/* parameters unknown */);
	static STask& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	STask& front();
	STask& front();
	STask& back();
	STask& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> > {
protected:
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> _M_c;
	
public:
	queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> >& operator=();
	queue();
	queue(queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> >*, int, void);
	queue();
	queue();
	bool empty();
	size_t size();
	STask& front();
	STask& front();
	STask& back();
	STask& back();
	void push();
	void pop();
};

struct CTaskManager : ITaskManager {
private:
	queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> > m_tasks;
	
public:
	CTaskManager& operator=();
	CTaskManager();
	CTaskManager();
	/* vtable[1] */ virtual CTaskManager(CTaskManager*, int, void);
	/* vtable[2] */ virtual void AddTask(CAutoPtr<ITaskParam,int> piTask, int uParam);
	/* vtable[3] */ virtual void AddTask();
	/* vtable[4] */ virtual void AddTask_Adopt(CAutoPtr<ITask,int> piTask);
	/* vtable[5] */ virtual void Step();
	/* vtable[6] */ virtual bool AreYouDoneYet();
};

struct SHamsterObject_OnHeap<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager> {
	SHamsterObject_OnHeap<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager>,hamster::SHamsterObject_InCage<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager,ECageType_End> > : SHamsterObject_OnHeap<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager> {
};

struct CHamsterObject<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager>,hamster::SHamsterObject_InCage<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager,ECageType_End> > {
};

struct CSingleton<CTaskManager,ESingletonType_TaskManager,ECageType_End> : CHamsterObject<CTaskManager,hamster::ESingletonType,ESingletonType_TaskManager,ITaskManager,ECageType_End> {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	STask& operator*();
	STask* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CTaskManager::STask, 100, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct IMouseControl : IInterface {
	IMouseControl& operator=();
	IMouseControl();
	IMouseControl();
	/* vtable[1] */ virtual IMouseControl(IMouseControl*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void RegisterViewport();
	/* vtable[4] */ virtual void UnregisterViewport();
	/* vtable[5] */ virtual void RegisterObserver();
	/* vtable[6] */ virtual void UnregisterObserver();
	/* vtable[7] */ virtual void ShowSystemCursor();
};

struct IMouseNotify : IMouseControl {
	IMouseNotify& operator=();
	IMouseNotify();
	IMouseNotify();
	/* vtable[1] */ virtual IMouseNotify(IMouseNotify*, int, void);
	/* vtable[8] */ virtual void SetOSControlInterface();
	/* vtable[9] */ virtual void OnLButtonDown();
	/* vtable[10] */ virtual void OnLButtonUp();
	/* vtable[11] */ virtual void OnLButtonDblClk();
	/* vtable[12] */ virtual void OnMButtonDown();
	/* vtable[13] */ virtual void OnMButtonUp();
	/* vtable[14] */ virtual void OnMButtonDblClk();
	/* vtable[15] */ virtual void OnRButtonDown();
	/* vtable[16] */ virtual void OnRButtonUp();
	/* vtable[17] */ virtual void OnRButtonDblClk();
	/* vtable[18] */ virtual void OnMouseMove();
	/* vtable[19] */ virtual void OnWheelScrollUp();
	/* vtable[20] */ virtual void OnWheelScrollDown();
};

struct IStatusText : IInterface {
	IStatusText& operator=();
	IStatusText();
	IStatusText();
	/* vtable[1] */ virtual IStatusText(IStatusText*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void SetOSControlInterface();
	/* vtable[4] */ virtual void SetStatusText();
};

struct IUserMenu : IInterface {
	IUserMenu& operator=();
	IUserMenu();
	IUserMenu();
	/* vtable[1] */ virtual IUserMenu(IUserMenu*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IUserMenu,int> CreateSubMenu();
	/* vtable[3] */ virtual void DeleteSubMenu();
	/* vtable[4] */ virtual void CreateMenuItem();
	/* vtable[5] */ virtual void DeleteMenuItem();
};

struct IUserMainMenu : IUserMenu {
	IUserMainMenu& operator=();
	IUserMainMenu();
	IUserMainMenu();
	/* vtable[1] */ virtual IUserMainMenu(IUserMainMenu*, int, void);
	/* vtable[6] */ virtual void Initialise();
	/* vtable[7] */ virtual void SetOSControlInterface();
};

struct SHamsterObject_OnHeap<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop> {
	SHamsterObject_OnHeap<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop>,hamster::SHamsterObject_InCage<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop,ECageType_End> > : SHamsterObject_OnHeap<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop> {
};

struct CHamsterObject<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop>,hamster::SHamsterObject_InCage<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop,ECageType_End> > {
};

struct CSingleton<CLoop,EObjectType_Loop,ECageType_End> : CHamsterObject<CLoop,hamster::ESingletonType,EObjectType_Loop,CLoop,ECageType_End> {
};

struct SHamsterObject_OnHeap<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop> {
	SHamsterObject_OnHeap<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop>,hamster::SHamsterObject_InCage<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop,ECageType_End> > : SHamsterObject_OnHeap<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop> {
};

struct CHamsterObject<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop>,hamster::SHamsterObject_InCage<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop,ECageType_End> > {
};

struct CFactory<CLoop,EFactoryType_BackupLoop,ECageType_End> : CHamsterObject<CLoop,hamster::EFactoryType,EFactoryType_BackupLoop,CLoop,ECageType_End> {
};

struct FStepOccursBefore {
	FStepOccursBefore& operator=();
	FStepOccursBefore();
	FStepOccursBefore();
	bool operator()();
};

struct iterator_common<ITimeFrame,ITimeFrame,ri::chain::link<ITimeFrame,ri::chain::impl::DefaultGroupId> > {
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<ITimeFrame,ITimeFrame,ri::chain::link<ITimeFrame,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	ITimeFrame* operator->();
	ITimeFrame& operator*();
	iterator_common<ITimeFrame,ITimeFrame,ri::chain::link<ITimeFrame,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<ITimeFrame,ITimeFrame,ri::chain::link<ITimeFrame,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<ITimeFrame,ITimeFrame,ri::chain::link<ITimeFrame,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<ITimeFrame,ITimeFrame,ri::chain::link<ITimeFrame,ri::chain::impl::DefaultGroupId> > operator--();
};

struct iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> : iterator_common<ITimeFrame,ITimeFrame,ri::chain::link<ITimeFrame,ri::chain::impl::DefaultGroupId> > {
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId>& operator=();
	iterator();
	iterator();
	iterator();
	const_iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> operator ri::chain::impl::const_iterator<ITimeFrame, ri::chain::impl::DefaultGroupId>();
};

struct IStatusText_OSControl : IInterface {
	IStatusText_OSControl& operator=();
	IStatusText_OSControl();
	IStatusText_OSControl();
	/* vtable[1] */ virtual IStatusText_OSControl(IStatusText_OSControl*, int, void);
	/* vtable[2] */ virtual void SetStatusText();
};

struct CAutoPtr<IStatusText_OSControl,int> {
	IStatusText_OSControl *m_pPointer;
	
	CAutoPtr<IStatusText_OSControl,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IStatusText_OSControl,int>& operator=();
	IStatusText_OSControl* operator->();
	IStatusText_OSControl* operator IStatusText_OSControl *();
	bool operator<();
};

struct CStatusText : IStatusText {
private:
	CAutoPtr<IStatusText_OSControl,int> m_piStatusText;
	
public:
	CStatusText& operator=();
	CStatusText();
	CStatusText();
	/* vtable[1] */ virtual CStatusText(CStatusText*, int, void);
private:
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void SetOSControlInterface(CAutoPtr<IStatusText_OSControl,int> piOSControl);
	/* vtable[4] */ virtual void SetStatusText(char *text);
};

struct SHamsterObject_OnHeap<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText> {
	SHamsterObject_OnHeap<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText>,hamster::SHamsterObject_InCage<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText,ECageType_End> > : SHamsterObject_OnHeap<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText> {
};

struct CHamsterObject<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText>,hamster::SHamsterObject_InCage<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText,ECageType_End> > {
};

struct CSingleton<CStatusText,ESingletonType_StatusText,ECageType_End> : CHamsterObject<CStatusText,hamster::ESingletonType,ESingletonType_StatusText,IStatusText,ECageType_End> {
};

struct CMouseControl : IMouseNotify {
	CMouseControl& operator=();
	CMouseControl();
	CMouseControl();
	/* vtable[1] */ virtual CMouseControl(CMouseControl*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void RegisterViewport();
	/* vtable[4] */ virtual void UnregisterViewport();
	/* vtable[5] */ virtual void RegisterObserver();
	/* vtable[6] */ virtual void UnregisterObserver();
	/* vtable[7] */ virtual void ShowSystemCursor();
	/* vtable[8] */ virtual void SetOSControlInterface();
	/* vtable[9] */ virtual void OnLButtonDown();
	/* vtable[10] */ virtual void OnLButtonUp();
	/* vtable[11] */ virtual void OnLButtonDblClk();
	/* vtable[12] */ virtual void OnMButtonDown();
	/* vtable[13] */ virtual void OnMButtonUp();
	/* vtable[14] */ virtual void OnMButtonDblClk();
	/* vtable[15] */ virtual void OnRButtonDown();
	/* vtable[16] */ virtual void OnRButtonUp();
	/* vtable[17] */ virtual void OnRButtonDblClk();
	/* vtable[18] */ virtual void OnMouseMove();
	/* vtable[19] */ virtual void OnWheelScrollUp();
	/* vtable[20] */ virtual void OnWheelScrollDown();
};

struct SHamsterObject_OnHeap<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl> {
	SHamsterObject_OnHeap<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl>,hamster::SHamsterObject_InCage<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl,ECageType_End> > : SHamsterObject_OnHeap<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl> {
};

struct CHamsterObject<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl>,hamster::SHamsterObject_InCage<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl,ECageType_End> > {
};

struct CSingleton<mouse_control_detail::CMouseControl,EObjectType_MouseControl,ECageType_End> : CHamsterObject<mouse_control_detail::CMouseControl,hamster::ESingletonType,EObjectType_MouseControl,IMouseControl,ECageType_End> {
};

struct CUserMenu_Sub : IUserMenu {
	CUserMenu_Sub& operator=();
	CUserMenu_Sub();
	CUserMenu_Sub();
	/* vtable[1] */ virtual CUserMenu_Sub(CUserMenu_Sub*, int, void);
private:
	/* vtable[2] */ virtual CAutoPtr<IUserMenu,int> CreateSubMenu();
	/* vtable[3] */ virtual void DeleteSubMenu(CAutoPtr<IUserMenu,int> &menu);
	/* vtable[4] */ virtual void CreateMenuItem();
	/* vtable[5] */ virtual void DeleteMenuItem();
};

struct CAutoPtr<IUserMenu,int> {
	IUserMenu *m_pPointer;
	
	CAutoPtr<IUserMenu,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IUserMenu,int>& operator=();
	IUserMenu* operator->();
	IUserMenu* operator IUserMenu *();
	bool operator<();
};

struct CUserMenu_Main : IUserMainMenu {
	CUserMenu_Main& operator=();
	CUserMenu_Main();
	CUserMenu_Main();
	/* vtable[1] */ virtual CUserMenu_Main(CUserMenu_Main*, int, void);
private:
	/* vtable[6] */ virtual void Initialise();
	/* vtable[7] */ virtual void SetOSControlInterface();
	/* vtable[2] */ virtual CAutoPtr<IUserMenu,int> CreateSubMenu();
	/* vtable[3] */ virtual void DeleteSubMenu(CAutoPtr<IUserMenu,int> &menu);
	/* vtable[4] */ virtual void CreateMenuItem();
	/* vtable[5] */ virtual void DeleteMenuItem();
};

struct SHamsterObject_OnHeap<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu> {
	SHamsterObject_OnHeap<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu>,hamster::SHamsterObject_InCage<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu,ECageType_End> > : SHamsterObject_OnHeap<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu> {
};

struct CHamsterObject<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu>,hamster::SHamsterObject_InCage<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu,ECageType_End> > {
};

struct CSingleton<CUserMenu_Main,EObjectType_UserMainMenu,ECageType_End> : CHamsterObject<CUserMenu_Main,hamster::ESingletonType,EObjectType_UserMainMenu,IUserMenu,ECageType_End> {
};

struct SHamsterObject_OnHeap<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu> {
	SHamsterObject_OnHeap<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu>,hamster::SHamsterObject_InCage<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu,ECageType_End> > : SHamsterObject_OnHeap<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu> {
};

struct CHamsterObject<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu>,hamster::SHamsterObject_InCage<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu,ECageType_End> > {
};

struct CFactory<CUserMenu_Sub,EObjectType_UserSubmenu,ECageType_End> : CHamsterObject<CUserMenu_Sub,hamster::EFactoryType,EObjectType_UserSubmenu,IUserMenu,ECageType_End> {
};

// warning: multiple differing types with the same name (type name not equal)
typedef struct {
	uint16_t qwc;
	uint8_t mark;
	uint8_t id;
	uint128_t *next;
	unsigned int p[2];
} DmaTag;

struct IFramework_Quit : IFramework {
	IFramework_Quit& operator=();
	IFramework_Quit();
	IFramework_Quit();
	/* vtable[1] */ virtual IFramework_Quit(IFramework_Quit*, int, void);
	/* vtable[5] */ virtual void ForceQuit();
};

struct CFramework_PS2 : IFramework_Quit {
private:
	bool m_bForceQuit;
	
public:
	CFramework_PS2& operator=();
	CFramework_PS2();
	/* vtable[1] */ virtual CFramework_PS2(CFramework_PS2*, int, void);
	CFramework_PS2();
private:
	/* vtable[4] */ virtual bool SystemProcessing(bool &rbQuit);
	/* vtable[5] */ virtual void ForceQuit();
};

struct SHamsterObject_OnHeap<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework> {
	SHamsterObject_OnHeap<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework>,hamster::SHamsterObject_InCage<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework,ECageType_End> > : SHamsterObject_OnHeap<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework> {
};

struct CHamsterObject<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework>,hamster::SHamsterObject_InCage<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework,ECageType_End> > {
};

struct CSingleton<CFramework_PS2,EObjectType_Framework,ECageType_End> : CHamsterObject<CFramework_PS2,hamster::ESingletonType,EObjectType_Framework,IFramework,ECageType_End> {
};

struct CHamsterInitialisation : IInterface {
};

struct SHamsterObject_OnHeap<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface> {
	SHamsterObject_OnHeap<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface>,hamster::SHamsterObject_InCage<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface,ECageType_End> > : SHamsterObject_OnHeap<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface> {
};

struct CHamsterObject<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface>,hamster::SHamsterObject_InCage<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface,ECageType_End> > {
};

struct CSingleton<CHamsterInitialisation,EObjectType_HamsterInitialisation,ECageType_End> : CHamsterObject<CHamsterInitialisation,hamster::ESingletonType,EObjectType_HamsterInitialisation,IInterface,ECageType_End> {
};

__vtbl_ptr_type CStatusText virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStatusText::~CStatusText,
		/* .__delta2 = */ -30280
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStatusText::Initialise,
		/* .__delta2 = */ -10384
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStatusText::SetOSControlInterface,
		/* .__delta2 = */ -10376
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStatusText::SetStatusText,
		/* .__delta2 = */ -10368
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IFramework virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IFramework::~IFramework,
		/* .__delta2 = */ -14520
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IFramework::Draw,
		/* .__delta2 = */ -13608
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IFramework::Initialise,
		/* .__delta2 = */ -14272
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTaskManager virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTaskManager::~CTaskManager,
		/* .__delta2 = */ -15448
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTaskManager::AddTask,
		/* .__delta2 = */ -15344
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTaskManager::AddTask,
		/* .__delta2 = */ -15160
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTaskManager::AddTask_Adopt,
		/* .__delta2 = */ -14976
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTaskManager::Step,
		/* .__delta2 = */ -14784
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTaskManager::AreYouDoneYet,
		/* .__delta2 = */ -10616
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CUserCommandProxy virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserCommandProxy::~CUserCommandProxy,
		/* .__delta2 = */ -30328
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserCommandProxy::Initialise,
		/* .__delta2 = */ -10664
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserCommandProxy::RegisterCommand,
		/* .__delta2 = */ -10656
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserCommandProxy::UnregisterCommand,
		/* .__delta2 = */ -16040
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserCommandProxy::IssueCommand,
		/* .__delta2 = */ -15848
	},
	/* [6] = */ {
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

CSingleton<CUserCommandProxy,EObjectType_UserCommandProxy,ECageType_End> g_cUserCommandProxy;
CSingleton<CTaskManager,ESingletonType_TaskManager,ECageType_End> singleton_HamsterTaskManager;
CSingleton<CLoop,EObjectType_Loop,ECageType_End> m_cLoop;
CFactory<CLoop,EFactoryType_BackupLoop,ECageType_End> m_cBackupLoop;
CSingleton<CStatusText,ESingletonType_StatusText,ECageType_End> g_cStatusText;
CSingleton<mouse_control_detail::CMouseControl,EObjectType_MouseControl,ECageType_End> g_cMouseControl;
CSingleton<CUserMenu_Main,EObjectType_UserMainMenu,ECageType_End> g_cMainMenu;
CFactory<CUserMenu_Sub,EObjectType_UserSubmenu,ECageType_End> g_cSubmenu;
CSingleton<CFramework_PS2,EObjectType_Framework,ECageType_End> g_cFrameworkPS2;
CSingleton<CHamsterInitialisation,EObjectType_HamsterInitialisation,ECageType_End> singleton_HamsterInitialisation;
static float mathsTable[512];
static DmaTag vuGlobalsLoader_g;
UTF16 *framework_abort_detail::string;
arg<1> {anonymous}::_1;
arg<2> {anonymous}::_2;
arg<3> {anonymous}::_3;
arg<4> {anonymous}::_4;
arg<5> {anonymous}::_5;
arg<6> {anonymous}::_6;
arg<7> {anonymous}::_7;
arg<8> {anonymous}::_8;
arg<9> {anonymous}::_9;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CHamsterInitialisation virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CHamsterInitialisation::~CHamsterInitialisation,
		/* .__delta2 = */ -26480
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CFramework_PS2 virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFramework_PS2::~CFramework_PS2,
		/* .__delta2 = */ -26544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IFramework::Draw,
		/* .__delta2 = */ -13608
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IFramework::Initialise,
		/* .__delta2 = */ -14272
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFramework_PS2::SystemProcessing,
		/* .__delta2 = */ -26512
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFramework_PS2::ForceQuit,
		/* .__delta2 = */ -26496
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CUserMenu_Main virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Main::~CUserMenu_Main,
		/* .__delta2 = */ -26720
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Main::CreateSubMenu,
		/* .__delta2 = */ -26656
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Main::DeleteSubMenu,
		/* .__delta2 = */ -26600
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Main::CreateMenuItem,
		/* .__delta2 = */ -26560
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Main::DeleteMenuItem,
		/* .__delta2 = */ -26552
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Main::Initialise,
		/* .__delta2 = */ -26672
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Main::SetOSControlInterface,
		/* .__delta2 = */ -26664
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CUserMenu_Sub virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Sub::~CUserMenu_Sub,
		/* .__delta2 = */ -26880
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Sub::CreateSubMenu,
		/* .__delta2 = */ -26832
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Sub::DeleteSubMenu,
		/* .__delta2 = */ -26776
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Sub::CreateMenuItem,
		/* .__delta2 = */ -26736
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CUserMenu_Sub::DeleteMenuItem,
		/* .__delta2 = */ -26728
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type mouse_control_detail::CMouseControl virtual table[22] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::~CMouseControl,
		/* .__delta2 = */ -27080
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::Initialise,
		/* .__delta2 = */ -27032
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::RegisterViewport,
		/* .__delta2 = */ -27024
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::UnregisterViewport,
		/* .__delta2 = */ -27016
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::RegisterObserver,
		/* .__delta2 = */ -27008
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::UnregisterObserver,
		/* .__delta2 = */ -27000
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::ShowSystemCursor,
		/* .__delta2 = */ -26992
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::SetOSControlInterface,
		/* .__delta2 = */ -26984
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnLButtonDown,
		/* .__delta2 = */ -26976
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnLButtonUp,
		/* .__delta2 = */ -26968
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnLButtonDblClk,
		/* .__delta2 = */ -26960
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnMButtonDown,
		/* .__delta2 = */ -26952
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnMButtonUp,
		/* .__delta2 = */ -26944
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnMButtonDblClk,
		/* .__delta2 = */ -26936
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnRButtonDown,
		/* .__delta2 = */ -26928
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnRButtonUp,
		/* .__delta2 = */ -26920
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnRButtonDblClk,
		/* .__delta2 = */ -26912
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnMouseMove,
		/* .__delta2 = */ -26904
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnWheelScrollUp,
		/* .__delta2 = */ -26896
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &mouse_control_detail::CMouseControl::OnWheelScrollDown,
		/* .__delta2 = */ -26888
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void CStateHandlerImpl_detail::impl::SetNextState(EStateType eState) {
	EStateType &__val;
	ESingletonType &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	ESingletonType &__y;
}

void CStateHandlerImpl_detail::impl::SetWrapState(EStateType eState) {
	EStateType &__val;
	ESingletonType &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	ESingletonType &__y;
}

IState* CStateHandlerImpl_detail::impl::AddState(EStateType eState, IStateHandler *piParent) {
	IState *piResult;
	ESingletonType eSingletonType;
	creator_function_return_type p;
	IStateHandler *pToCopy;
	IStateHandler *from;
	IStateHandler *p;
	IStateHandler *from;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::ESingletonType,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::ESingletonType,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::ESingletonType,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::ESingletonType,12,ri::fuz_container_failure_policy> *this;
}

void CStateHandlerImpl_detail::impl::RemoveState(EStateType eState) {
	EStateType &__val;
	ESingletonType &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::ESingletonType,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	ESingletonType &__y;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

void CUserCommandProxy::UnregisterCommand(CAutoPtr<IUserCommand,int> piCommand) {
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	IUserCommand **from;
	size_t size;
}

void CUserCommandProxy::IssueCommand(char *szCommand) {
	quick_fixed_string<255> strParameters;
	size_t nFirstWhitespace;
	quick_fixed_string<255> strCommand;
	size_t result;
	size_t size;
	quick_fixed_string<255> result;
	size_t index;
	size_t result;
	size_t size;
	size_t extra;
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CTaskManager::~CTaskManager(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ITaskManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CTaskManager::AddTask(CAutoPtr<ITask,int> piTask) {
	STask task;
	queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> > *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
}

void CTaskManager::AddTask(CAutoPtr<ITaskParam,int> piTask, int uParam) {
	STask task;
	queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> > *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
}

void CTaskManager::AddTask_Adopt(CAutoPtr<ITask,int> piTask) {
	STask task;
	queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> > *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CTaskManager::STask,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
}

void CTaskManager::Step() {
	SHamsterDelete d;
	SHamsterDelete d;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
}

void IFramework::~IFramework(int __in_chrg) {
	CAutoPtr<IRenderer,int> *this;
	IDrawToViewport *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool IFramework::Initialise() {
	bool result;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
}

void IFramework::Run() {
	creator_function_return_type p;
}

void framework_abort_detail::set_up(IFramework *pFramework) {
	CAutoPtr<IViewport,int> piViewport;
	IFramework *pToCopy;
	IFramework *from;
	IFramework *p;
	IDrawToViewport *from;
	IFramework *pToCopy;
	IFramework *from;
	IFramework *p;
	IDrawToViewport *from;
}

void IFramework::Draw(CAutoPtr<IViewport,int> piViewport) {
	FontSpecs fs;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void IFramework::Run_impl() {
	time previous;
	bool bQuit;
	bool bPause;
	bool bWasPaused;
	difference diff;
	time result;
}

void CLoop::DoLoopIteration(difference diff) {
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *elem;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *elem;
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> frame;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *elem;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *elem;
}

void maLoadVu0MicroCode() {
	SemaParam sema;
	unsigned int i;
	unsigned int i;
}

MAreal maATan2(MAreal y, MAreal x) {
	float ret;
	MAreal x;
	MAreal y;
	float yuse;
	float result;
	MAreal x;
	MAreal y;
	float yuse;
	float result;
	MAreal x;
}

int initialisedProperLike(MAm3 &rhs) {
	MAm3 *this;
	MAv3 rhs;
	MAm3 *this;
	MAv3 rhs;
	MAv3 *this;
	MAm3 *this;
	MAv3 rhs;
	MAv3 *this;
}

int initialisedProperLike(MAm4 &rhs) {
	MAm4 *this;
	MAv4 rhs;
	MAm4 *this;
	MAv4 rhs;
	MAv4 *this;
	MAm4 *this;
	MAv4 rhs;
	MAv4 *this;
	MAm4 *this;
	MAv4 rhs;
	MAv4 *this;
}

IUserCommand** IUserCommand ** find<IUserCommand **, hamster::CAutoPtr<IUserCommand, int> >(IUserCommand **__first, IUserCommand **__last, CAutoPtr<IUserCommand,int> &__val) {
	ptrdiff_t __trip_count;
	IUserCommand *p;
	CAutoPtr<IUserCommand,int> &r;
	IUserCommand *p;
	CAutoPtr<IUserCommand,int> &r;
	IUserCommand *p;
	CAutoPtr<IUserCommand,int> &r;
	IUserCommand *p;
	CAutoPtr<IUserCommand,int> &r;
	IUserCommand *p;
	CAutoPtr<IUserCommand,int> &r;
	IUserCommand *p;
	CAutoPtr<IUserCommand,int> &r;
	IUserCommand *p;
	CAutoPtr<IUserCommand,int> &r;
}

void void hamster::DeleteSingletonObjectVar<CLoop>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CLoop *p;
	CLoop *pPointer;
	ECageType eCage;
	CLoop *ptr;
	ECageType eCage;
	CLoop *this;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what;
	CLoop *this;
	head<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what;
}

iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> ri::chain::impl::iterator<ITimeFrame, ri::chain::impl::DefaultGroupId> min_element<ri::chain::impl::iterator<ITimeFrame, ri::chain::impl::DefaultGroupId>, FStepOccursBefore>(iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> __first, iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> __last, FStepOccursBefore __comp) {
	iterator<ITimeFrame,ri::chain::impl::DefaultGroupId> __result;
}

CFramework_PS2* hamster::SHamsterNew<CFramework_PS2>::New() {
	creator_function_return_type p;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

EStateType CStateHandlerImpl_detail::impl::GetCurrentState() {
	fixed_list_node_pointers *ptrs;
}

void CStateHandlerImpl_detail::impl::AdvanceToNextState() {}

void CStateHandlerImpl_detail::impl::GoToPreviouslySetState() {}

void CStateHandlerImpl_detail::impl::OnEnterState() {}

void CStateHandlerImpl_detail::impl::OnLeaveState() {
	CAutoPtr<IState,int> *this;
	CAutoPtr<IState,int> *this;
}

bool CStateHandlerImpl_detail::impl::CheckForStateChange() {
	bool bStateChange;
	CAutoPtr<IState,int> *this;
	CAutoPtr<IState,int> *this;
}

void CStateHandlerImpl_detail::impl::Step() {}

void CStateHandlerImpl_detail::impl::SetCurrentState() {
	ESingletonType eSingletonType;
	creator_function_return_type &r;
	CAutoPtr<IState,int> *this;
}

void CUserCommandProxy::~CUserCommandProxy(int __in_chrg) {
	IUserCommandProxy *this;
	IInterface *this;
}

void CUserCommandProxy::Initialise() {}

void CUserCommandProxy::RegisterCommand(CAutoPtr<IUserCommand,int> piCommand) {
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<IUserCommand *,64,ri::fuz_container_failure_policy> *this;
}

bool CTaskManager::AreYouDoneYet() {}

IFramework* IFramework::IFramework() {
	IDrawToViewport *this;
	IInterface *this;
	creator_function_return_type p;
}

void IFramework::EnableLoopPause() {}

void IFramework::DisableLoopPause() {}

void IFramework::Abort(UTF16 *epitaph) {}

void CLoop::AddTimeFrame(ITimeFrame *piTimeFrame, float fHertz) {}

void CLoop::RemoveTimeFrame(ITimeFrame *piTimeFrame) {}

void CStatusText::~CStatusText(int __in_chrg) {
	IStatusText *this;
	IInterface *this;
}

void CStatusText::Initialise() {}

void CStatusText::SetOSControlInterface(CAutoPtr<IStatusText_OSControl,int> piOSControl) {}

void CStatusText::SetStatusText(char *text) {}

MAreal maRand() {
	static uint32_t idum = 0;
	static uint32_t jflone = 1065353216;
	static uint32_t jflmsk = 8388607;
	MAreal resultReal;
}

MAreal maATan(MAreal y) {
	float result;
	float yuse;
	MAreal x;
}

MAreal maExp(MAreal x) {
	int128_t vec1;
	unsigned int addr;
}

int initialisedProperLike(MAv3 rhs) {}

int initialisedProperLike(MAv4 rhs) {}

void void hamster::DeleteSingletonObjectVar<IState>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IState *p;
	IState *pPointer;
	ECageType eCage;
	IState *ptr;
	ECageType eCage;
}

char* char * transform<char *, char *, RI_tolower>(char *__first, char *__last, char *__result, RI_tolower __opr) {
	int __x;
}

bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > boost::_bi::bind_t<void, boost::_mfi::mf2<void, IUserCommand, char *, char *>, boost::_bi::list_av_3<boost::arg<1>, char *, char *>::type> boost::bind<void, IUserCommand, char *, char *, boost::arg<1>, char *, char *>(struct {
	short int __delta;
	short int __index;
	union {
		void (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} f, arg<1> a1, char *a2, char *a3) {
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} f;
	bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > *this;
	mf2<void,IUserCommand,const char *,const char *> f;
}

bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > boost::_bi::bind_t<void, boost::_mfi::mf2<void, IUserCommand, char *, char *>, boost::_bi::list3<boost::arg<1>, boost::_bi::value<char *>, boost::_bi::value<char *> > > for_each<IUserCommand **, boost::_bi::bind_t<void, boost::_mfi::mf2<void, IUserCommand, char *, char *>, boost::_bi::list3<boost::arg<1>, boost::_bi::value<char *>, boost::_bi::value<char *> > > >(IUserCommand **__first, IUserCommand **__last, bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > __f) {
	bind_t<void,boost::_mfi::mf2<void,IUserCommand,const char *,const char *>,boost::_bi::list3<boost::arg<1>,boost::_bi::value<const char *>,boost::_bi::value<const char *> > > *this;
	IUserCommand *&a1;
	IUserCommand *&a1;
	mf2<void,IUserCommand,const char *,const char *> f;
	IUserCommand *p;
	char *a1;
	char *a2;
}

void void hamster::SHamsterDelete::operator()<ITaskParam>(ITaskParam *pPointer) {
	ECageType eCage;
	ITaskParam *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<ITask>(ITask *pPointer) {
	ECageType eCage;
	ITask *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IOSControl>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IOSControl *p;
	IOSControl *pPointer;
	ECageType eCage;
	IOSControl *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IStatusText>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IStatusText *p;
	IStatusText *pPointer;
	ECageType eCage;
	IStatusText *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IUserMenu>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IUserMenu *p;
	IUserMenu *pPointer;
	ECageType eCage;
	IUserMenu *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IMouseControl>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMouseControl *p;
	IMouseControl *pPointer;
	ECageType eCage;
	IMouseControl *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IInterface>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IInterface *p;
	IInterface *pPointer;
	ECageType eCage;
	IInterface *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IUserCommandProxy>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IUserCommandProxy *p;
	IUserCommandProxy *pPointer;
	ECageType eCage;
	IUserCommandProxy *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IRendererHandler>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IRendererHandler *p;
	IRendererHandler *pPointer;
	ECageType eCage;
	IRendererHandler *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<ITaskManager>(ESingletonType eSingletonType) {
	void *&r;
	ITaskManager *p;
	ITaskManager *pPointer;
	ECageType eCage;
	ITaskManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IFileSystem>(ESingletonType eSingletonType) {
	void *&r;
	IFileSystem *p;
	IFileSystem *pPointer;
	ECageType eCage;
	IFileSystem *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IGame>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IGame *p;
	IGame *pPointer;
	ECageType eCage;
	IGame *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CUserCommandProxy, IUserCommandProxy>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CTaskManager, ITaskManager>::Create() {
	queue<CTaskManager::STask,fuz::fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> > *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CTaskManager::STask,100,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
	fixed_list<CTaskManager::STask,100,ri::fuz_container_failure_policy> *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLoop, CLoop>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CStatusText, IStatusText>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<mouse_control_detail::CMouseControl, IMouseControl>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CUserMenu_Main, IUserMenu>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CUserMenu_Sub, IUserMenu>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CFramework_PS2, IFramework>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CHamsterInitialisation, IInterface>::Create() {}

void mouse_control_detail::CMouseControl::~CMouseControl(int __in_chrg) {
	IMouseNotify *this;
	IMouseControl *this;
	IInterface *this;
}

void mouse_control_detail::CMouseControl::Initialise() {}

void mouse_control_detail::CMouseControl::RegisterViewport() {}

void mouse_control_detail::CMouseControl::UnregisterViewport() {}

void mouse_control_detail::CMouseControl::RegisterObserver() {}

void mouse_control_detail::CMouseControl::UnregisterObserver() {}

void mouse_control_detail::CMouseControl::ShowSystemCursor() {}

void mouse_control_detail::CMouseControl::SetOSControlInterface() {}

void mouse_control_detail::CMouseControl::OnLButtonDown() {}

void mouse_control_detail::CMouseControl::OnLButtonUp() {}

void mouse_control_detail::CMouseControl::OnLButtonDblClk() {}

void mouse_control_detail::CMouseControl::OnMButtonDown() {}

void mouse_control_detail::CMouseControl::OnMButtonUp() {}

void mouse_control_detail::CMouseControl::OnMButtonDblClk() {}

void mouse_control_detail::CMouseControl::OnRButtonDown() {}

void mouse_control_detail::CMouseControl::OnRButtonUp() {}

void mouse_control_detail::CMouseControl::OnRButtonDblClk() {}

void mouse_control_detail::CMouseControl::OnMouseMove() {}

void mouse_control_detail::CMouseControl::OnWheelScrollUp() {}

void mouse_control_detail::CMouseControl::OnWheelScrollDown() {}

void CUserMenu_Sub::~CUserMenu_Sub(int __in_chrg) {
	IUserMenu *this;
	IInterface *this;
}

CAutoPtr<IUserMenu,int> CUserMenu_Sub::CreateSubMenu() {
	creator_function_return_type p;
}

void CUserMenu_Sub::DeleteSubMenu(CAutoPtr<IUserMenu,int> &menu) {
	SHamsterDelete d;
}

void CUserMenu_Sub::CreateMenuItem() {}

void CUserMenu_Sub::DeleteMenuItem() {}

void CUserMenu_Main::~CUserMenu_Main(int __in_chrg) {
	IUserMainMenu *this;
	IUserMenu *this;
	IInterface *this;
}

void CUserMenu_Main::Initialise() {}

void CUserMenu_Main::SetOSControlInterface() {}

CAutoPtr<IUserMenu,int> CUserMenu_Main::CreateSubMenu() {
	creator_function_return_type p;
}

void CUserMenu_Main::DeleteSubMenu(CAutoPtr<IUserMenu,int> &menu) {
	SHamsterDelete d;
}

void CUserMenu_Main::CreateMenuItem() {}

void CUserMenu_Main::DeleteMenuItem() {}

void CFramework_PS2::~CFramework_PS2(int __in_chrg) {}

bool CFramework_PS2::SystemProcessing(bool &rbQuit) {}

void CFramework_PS2::ForceQuit() {}

void CHamsterInitialisation::~CHamsterInitialisation(int __in_chrg) {
	IInterface *this;
}

void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

void void ri::chain::insert<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &where, link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

void void hamster::SHamsterDelete::operator()<IUserMenu>(IUserMenu *pPointer) {
	ECageType eCage;
	IUserMenu *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Framework_Source_Framework.cppsnbaaa() {}
