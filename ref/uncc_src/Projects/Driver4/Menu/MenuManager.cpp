// STATUS: NOT STARTED

#include "MenuManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9776;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CAutoPtr<IMenuViewer,int> {
	IMenuViewer *m_pPointer;
	
	CAutoPtr<IMenuViewer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMenuViewer,int>& operator=();
	IMenuViewer* operator->();
	IMenuViewer* operator IMenuViewer *();
	bool operator<();
};

struct SMenuHelper {
	CFileChunker m_fileChunker;
	CAutoPtr<IChunkBuffer,int> m_piChunkBuffer;
	CAutoPtr<IMenuGUI,int> m_piMenuGui;
	CAutoPtr<IMenuViewer,int> m_piViewer;
	uint32 m_textID;
	bool m_bLoading;
	char m_szMenuFilename[64];
};

struct pair<const EMenu,CMenuManager::SMenuHelper> {
	EMenu first;
	SMenuHelper second;
};

struct fixed_node<pair<const EMenu,CMenuManager::SMenuHelper>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const EMenu,CMenuManager::SMenuHelper> value;
};

struct fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[11598];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const EMenu,CMenuManager::SMenuHelper>& get_node_value(/* parameters unknown */);
	static pair<const EMenu,CMenuManager::SMenuHelper>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const EMenu,CMenuManager::SMenuHelper>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const EMenu,CMenuManager::SMenuHelper>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const EMenu,CMenuManager::SMenuHelper>& front();
	pair<const EMenu,CMenuManager::SMenuHelper>& front();
	pair<const EMenu,CMenuManager::SMenuHelper>& back();
	pair<const EMenu,CMenuManager::SMenuHelper>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct binary_function<EMenu,EMenu,bool> {
};

struct less<EMenu> : binary_function<EMenu,EMenu,bool> {
	less<EMenu>& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> m_list;
	less<EMenu> m_compare;
	
public:
	fixed_map(fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	SMenuHelper& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<EMenu> key_comp();
	value_compare value_comp();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const EMenu,CMenuManager::SMenuHelper>& operator*();
	pair<const EMenu,CMenuManager::SMenuHelper>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<EMenu, CMenuManager::SMenuHelper>, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > value;
};

struct fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[18];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& get_node_value(/* parameters unknown */);
	static fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& front();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& front();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& back();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CMenuManager : IMenuManager, ITask {
private:
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> m_menuMap;
	ELanguage m_menuLocale;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itLoadingOrUnloading;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> m_loadingMenuIterators;
	CAutoPtr<IMenuViewer,int> m_piMenuViewer;
	uint32 m_nActiveTextId;
	EMenu m_eActiveMenuId;
	int32 m_nDelayCount;
	EMenu m_eDelayMenu;
	char *m_szDelayTag;
	bool m_bUserInput;
	bool m_bDeactivating;
	
public:
	CMenuManager& operator=();
	CMenuManager();
	CMenuManager();
	/* vtable[1] */ virtual CMenuManager(CMenuManager*, int, void);
	/* vtable[2] */ virtual void EnableInput(bool bEnable);
	/* vtable[3] */ virtual void Step(EMenu eMenuID);
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual void ChangeMenuLanguage();
	/* vtable[6] */ virtual bool IsMenuExisted(char *szMenuFilename);
	/* vtable[7] */ virtual bool IsLoaded(EMenu eMenuID);
	/* vtable[8] */ virtual void LoadMenu(char *szMenuFilename, EMenu eMenuID, bool bLoadToSuperregion);
	/* vtable[9] */ virtual void UnLoadMenu(EMenu eMenuID);
	/* vtable[10] */ virtual void ActivateMenu(EMenu eMenuID);
	/* vtable[11] */ virtual void DeActivateMenu(EMenu eMenuID);
	/* vtable[12] */ virtual bool IsScreenDeactivating();
	/* vtable[13] */ virtual void SetScreenDeactivating(bool bDeactivatingState);
	/* vtable[14] */ virtual EMenu GetActiveMenuID();
	/* vtable[15] */ virtual uint32 GetTextFileID();
	/* vtable[16] */ virtual char* GetScreenTag(EMenu eMenuID);
	/* vtable[17] */ virtual char* GetActiveMenuFilename();
	/* vtable[18] */ virtual uint32 GetScreenStackDepth(EMenu eMenuID);
	/* vtable[19] */ virtual bool GetInputState();
	/* vtable[20] */ virtual void SetActiveButton(EMenu eMenuID, uint32 nIndex);
	/* vtable[21] */ virtual uint32 GetActiveButton(EMenu eMenuID);
	/* vtable[22] */ virtual void ResetScreen(EMenu eMenuID);
	/* vtable[23] */ virtual void DropBack(EMenu eMenuID, bool bSkipDeactivateEffects);
	/* vtable[24] */ virtual bool SetScreen(EMenu eMenuID, char *strName, int32 nFrameDelay);
	/* vtable[25] */ virtual bool AddScreen(EMenu eMenuID, char *scrName, bool bSkipDeactivateEffects);
	/* vtable[26] */ virtual CAutoPtr<IMenuGUI,int> GetGUIPointer(EMenu eMenuID);
private:
	EMenu ManipulateEnum(EMenu eMenuID);
};

struct SHamsterObject_OnHeap<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager> {
	SHamsterObject_OnHeap<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager>,hamster::SHamsterObject_InCage<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager,ECageType_End> > : SHamsterObject_OnHeap<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager> {
};

struct CHamsterObject<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager>,hamster::SHamsterObject_InCage<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager,ECageType_End> > {
};

struct CSingleton<CMenuManager,ESingletonType_MenuManager,ECageType_End> : CHamsterObject<CMenuManager,hamster::ESingletonType,ESingletonType_MenuManager,IMenuManager,ECageType_End> {
};

struct LoadSR : IChunkMemoryPool {
	LoadSR& operator=();
	LoadSR();
	LoadSR();
	/* vtable[1] */ virtual LoadSR(LoadSR*, int, void);
	/* vtable[2] */ virtual void* mymalloc(size_t nAlloc, size_t align);
	/* vtable[3] */ virtual void myfree(void *pData);
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const EMenu,CMenuManager::SMenuHelper>& operator*();
	pair<const EMenu,CMenuManager::SMenuHelper>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator*();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<EMenu, CMenuManager::SMenuHelper>, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator*();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	bool second;
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

__vtbl_ptr_type CMenuManager::ITask virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::~CMenuManager,
		/* .__delta2 = */ 18352
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::AreYouDoneYet,
		/* .__delta2 = */ 18768
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMenuManager virtual table[28] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::~CMenuManager,
		/* .__delta2 = */ 18352
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::EnableInput,
		/* .__delta2 = */ 22208
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::Step,
		/* .__delta2 = */ 18544
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::AreYouDoneYet,
		/* .__delta2 = */ 18768
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::ChangeMenuLanguage,
		/* .__delta2 = */ 20616
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::IsMenuExisted,
		/* .__delta2 = */ 22224
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::IsLoaded,
		/* .__delta2 = */ 19144
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::LoadMenu,
		/* .__delta2 = */ 19264
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::UnLoadMenu,
		/* .__delta2 = */ 20216
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::ActivateMenu,
		/* .__delta2 = */ 20888
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::DeActivateMenu,
		/* .__delta2 = */ 21144
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::IsScreenDeactivating,
		/* .__delta2 = */ 22968
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::SetScreenDeactivating,
		/* .__delta2 = */ 22984
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetActiveMenuID,
		/* .__delta2 = */ -17040
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetTextFileID,
		/* .__delta2 = */ -17024
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetScreenTag,
		/* .__delta2 = */ 21424
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetActiveMenuFilename,
		/* .__delta2 = */ 22416
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetScreenStackDepth,
		/* .__delta2 = */ 21872
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetInputState,
		/* .__delta2 = */ -17008
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::SetActiveButton,
		/* .__delta2 = */ 22816
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetActiveButton,
		/* .__delta2 = */ 21736
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::ResetScreen,
		/* .__delta2 = */ 22008
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::DropBack,
		/* .__delta2 = */ 22496
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::SetScreen,
		/* .__delta2 = */ 21560
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::AddScreen,
		/* .__delta2 = */ 22648
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuManager::GetGUIPointer,
		/* .__delta2 = */ 22304
	},
	/* [27] = */ {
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

CSingleton<CMenuManager,ESingletonType_MenuManager,ECageType_End> singlerton_menuManager;
LoadSR gLoadToSR;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type LoadSR virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LoadSR::~LoadSR,
		/* .__delta2 = */ -15800
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LoadSR::mymalloc,
		/* .__delta2 = */ -15752
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &LoadSR::myfree,
		/* .__delta2 = */ -15704
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CMenuManager* CMenuManager::CMenuManager() {
	IMenuManager *this;
	IInterface *this;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
	CAutoPtr<IMenuViewer,int> *this;
}

void CMenuManager::~CMenuManager(int __in_chrg) {
	CAutoPtr<IMenuViewer,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IMenuViewer,int> &r;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IMenuManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CMenuManager::Step(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

bool CMenuManager::AreYouDoneYet() {
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itMenus;
	bool bAllDone;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_node_pointers *ptrs;
	SHamsterDelete d;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	SHamsterDelete d;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

bool CMenuManager::IsLoaded(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

void CMenuManager::LoadMenu(char *szMenuFilename, EMenu eMenuID, bool bLoadToSuperregion) {
	char szFilename[128];
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insertionResult;
	SMenuHelper &rMenuHelper;
	CAutoPtr<IChunkDataManager,int> aManagers[2];
	uint8 cid;
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	IMenuGUI *p;
	IChunkDataManager *from;
	creator_function_return_type p;
	CMenuManager *pToCopy;
	CMenuManager *from;
	CMenuManager *p;
}

void CMenuManager::UnLoadMenu(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &val;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &val;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> *to;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &from;
	void *place;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &val;
	fixed_node<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_node_pointers> *to;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &from;
	void *place;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &val;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	CMenuManager *pToCopy;
	CMenuManager *from;
	CMenuManager *p;
}

void CMenuManager::ChangeMenuLanguage() {
	ELanguage &__y;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itMenu;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	char szFilename[64];
	RI_HTEXT hText;
}

void CMenuManager::ActivateMenu(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	IMenuGUI *p;
	CAutoPtr<IMenuViewer,int> *this;
}

void CMenuManager::DeActivateMenu(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	IMenuGUI *p;
}

char* CMenuManager::GetScreenTag(EMenu eMenuID) {
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

bool CMenuManager::SetScreen(EMenu eMenuID, char *strName, int32 nFrameDelay) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

uint32 CMenuManager::GetActiveButton(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

uint32 CMenuManager::GetScreenStackDepth(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

void CMenuManager::ResetScreen(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CFileChunker* CFileChunker::CFileChunker(CFileChunker &_ctor_arg) {
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::~fixed_map(int __in_chrg) {
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

EMenu CMenuManager::GetActiveMenuID() {}

uint32 CMenuManager::GetTextFileID() {}

bool CMenuManager::GetInputState() {}

EMenu CMenuManager::ManipulateEnum(EMenu eMenuID) {}

void CMenuManager::EnableInput(bool bEnable) {}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::equal_range(EMenu &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	EMenu &__y;
	EMenu &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

bool CMenuManager::IsMenuExisted(char *szMenuFilename) {
	char szFilename[128];
	RI_HFILE cfile;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::insert(pair<const EMenu,CMenuManager::SMenuHelper> &val) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	pair<const EMenu,CMenuManager::SMenuHelper> &val;
	fixed_list_node_pointers *at_prev;
	fixed_list_node_pointers *new_node;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
}

CAutoPtr<IMenuGUI,int> CMenuManager::GetGUIPointer(EMenu eMenuID) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::equal_range(EMenu &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	EMenu &__y;
	EMenu &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

char* CMenuManager::GetActiveMenuFilename() {
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

void CMenuManager::DropBack(EMenu eMenuID, bool bSkipDeactivateEffects) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

bool CMenuManager::AddScreen(EMenu eMenuID, char *scrName, bool bSkipDeactivateEffects) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

void CMenuManager::SetActiveButton(EMenu eMenuID, uint32 nIndex) {
	CMenuManager *this;
	EMenu eMenuID;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<EMenu,CMenuManager::SMenuHelper,6,less<EMenu>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EMenu,CMenuManager::SMenuHelper>,6,ri::fuz_container_failure_policy> *this;
}

bool CMenuManager::IsScreenDeactivating() {}

void CMenuManager::SetScreenDeactivating(bool bDeactivatingState) {}

void void hamster::SHamsterDelete::operator()<IMenuViewer>(IMenuViewer *pPointer) {
	ECageType eCage;
	IMenuViewer *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<IMenuGUI>(IMenuGUI *pPointer) {
	ECageType eCage;
	IMenuGUI *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CMenuManager, IMenuManager>::Create() {}

CFileChunker& CFileChunker::operator=(CFileChunker &_ctor_arg) {
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
}

void LoadSR::~LoadSR(int __in_chrg) {
	IChunkMemoryPool *this;
	IInterface *this;
}

void* LoadSR::mymalloc(size_t nAlloc, size_t align) {}

void LoadSR::myfree(void *pData) {}

fixed_list_node_pointers* fuz::fixed_node_allocator<pair<EMenu, CMenuManager::SMenuHelper>, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(pair<const EMenu,CMenuManager::SMenuHelper> &val) {
	fixed_node<pair<const EMenu,CMenuManager::SMenuHelper>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const EMenu,CMenuManager::SMenuHelper>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EMenu,CMenuManager::SMenuHelper>,fuz::fixed_list_node_pointers> *to;
	pair<const EMenu,CMenuManager::SMenuHelper> &from;
	void *place;
	pair<const EMenu,CMenuManager::SMenuHelper> &val;
	pair<const EMenu,CMenuManager::SMenuHelper> &_ctor_arg;
	fixed_node<pair<const EMenu,CMenuManager::SMenuHelper>,fuz::fixed_list_node_pointers> *to;
	pair<const EMenu,CMenuManager::SMenuHelper> &from;
	void *place;
	pair<const EMenu,CMenuManager::SMenuHelper> &val;
	pair<const EMenu,CMenuManager::SMenuHelper> &_ctor_arg;
}

void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuManager.cppzHaaaa() {}
