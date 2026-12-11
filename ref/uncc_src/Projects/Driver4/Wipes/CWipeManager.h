// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_WIPES_CWIPEMANAGER_H
#define PROJECTS_DRIVER4_WIPES_CWIPEMANAGER_H

struct wipe_pair {
	IWipe *piWipe;
	bool speed_independent;
};

struct fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	wipe_pair& front();
	wipe_pair& front();
	wipe_pair& back();
	wipe_pair& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct WipeDrawHelper {
private:
	Sprite m_sSprite;
	SSpriteInstance m_sSpriteInstance;
	CViewport *m_piViewport;
	bool m_draw_behind_menus;
	
public:
	WipeDrawHelper& operator=();
	WipeDrawHelper();
	void DrawColouredBlock(float x, float y, float width, float height, MAv4ref colour, bool additive);
private:
	WipeDrawHelper();
};

struct Allocator<64,4,16> {
private:
	MemoryBlocks<64,4,16> blocks_;
	
public:
	Allocator<64,4,16>& operator=();
	Allocator();
	Allocator();
	void* allocate();
	bool deallocate();
	void* operator()();
	bool operator()();
	bool belongs();
};

struct CWipeManager : IUserCommand, ITimeFrame {
private:
	Allocator<64,4,16> m_wipes;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> m_wipe_ptrs;
	BlockIndex m_block_index;
	int m_draw_behind_tally;
	WipeDrawHelper m_helper;
	
public:
	CWipeManager& operator=();
	CWipeManager();
	CWipeManager();
	/* vtable[1] */ virtual CWipeManager(CWipeManager*, int, void);
	CWipeManager* Initialise();
	void SpeedDependentStep();
	void ResetWipes();
	void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
	/* vtable[2] */ virtual void Step();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *data;
};

extern __vtbl_ptr_type CWipeManager::ITimeFrame virtual table[5];
extern __vtbl_ptr_type CWipeManager virtual table[4];
extern __vtbl_ptr_type ITimeFrame virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CWipeManager,ESingletonType_WipeManager,ECageType_End> g_cWipeManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CWipeManager::~CWipeManager(int __in_chrg);
void ITimeFrame::~ITimeFrame(int __in_chrg);
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end);
void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
creator_function_return_type hamster::CHamsterObjectCreator<CWipeManager, CWipeManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Wipes_CWipeManager.cppXRaaaa();

#endif // PROJECTS_DRIVER4_WIPES_CWIPEMANAGER_H
