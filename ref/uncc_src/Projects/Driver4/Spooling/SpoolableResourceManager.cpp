// STATUS: NOT STARTED

#include "SpoolableResourceManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19028;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager> {
	SHamsterObject_OnHeap<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager>,hamster::SHamsterObject_InCage<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager,ECageType_End> > : SHamsterObject_OnHeap<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager> {
};

struct CHamsterObject<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager>,hamster::SHamsterObject_InCage<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager,ECageType_End> > {
};

struct CSingleton<SpoolableResourceManager,ESingletonType_SpoolableResourceManager,ECageType_End> : CHamsterObject<SpoolableResourceManager,hamster::ESingletonType,ESingletonType_SpoolableResourceManager,SpoolableResourceManager,ECageType_End> {
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<unsigned short, unsigned short>, 256, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	bool second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct fixed_vector<SpoolableResourceManager::ReleaseInfo *,64,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SpoolableResourceManager::ReleaseInfo *,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	ReleaseInfo*& at();
	ReleaseInfo*& at();
	ReleaseInfo*& operator[]();
	ReleaseInfo*& operator[]();
	ReleaseInfo** begin();
	ReleaseInfo** begin();
	ReleaseInfo** end();
	ReleaseInfo** end();
	reverse_iterator<SpoolableResourceManager::ReleaseInfo **> rbegin();
	reverse_iterator<SpoolableResourceManager::ReleaseInfo *const *> rbegin();
	reverse_iterator<SpoolableResourceManager::ReleaseInfo **> rend();
	reverse_iterator<SpoolableResourceManager::ReleaseInfo *const *> rend();
	ReleaseInfo*& front();
	ReleaseInfo*& front();
	ReleaseInfo*& back();
	ReleaseInfo*& back();
	void push_back();
	void pop_back();
	fixed_vector<SpoolableResourceManager::ReleaseInfo *,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	ReleaseInfo** erase();
	ReleaseInfo** erase();
	void clear();
	ReleaseInfo** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	ReleaseInfo** typed_array();
	ReleaseInfo** typed_array();
	ReleaseInfo** indexed_pointer();
	ReleaseInfo** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct binary_function<SpoolableResourceManager::ReleaseInfo *,SpoolableResourceManager::ReleaseInfo *,bool> {
};

struct greater<SpoolableResourceManager::ReleaseInfo *> : binary_function<SpoolableResourceManager::ReleaseInfo *,SpoolableResourceManager::ReleaseInfo *,bool> {
	greater<SpoolableResourceManager::ReleaseInfo *>& operator=();
	greater();
	greater();
	bool operator()();
};

bool g_spool_debugging;
char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
__wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type SpoolableResourceManager::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolableResourceManager::RegisterData,
		/* .__delta2 = */ -2640
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolableResourceManager::UnRegisterData,
		/* .__delta2 = */ -2576
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolableResourceManager::~SpoolableResourceManager,
		/* .__delta2 = */ -13016
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type SpoolableResourceManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolableResourceManager::~SpoolableResourceManager,
		/* .__delta2 = */ -13016
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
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
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<SpoolableResourceManager,ESingletonType_SpoolableResourceManager,ECageType_End> singleton_SpoolableResourceManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

SpoolableResourceManager* SpoolableResourceManager::SpoolableResourceManager(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void SpoolableResourceManager::~SpoolableResourceManager(int __in_chrg) {
	size_t size;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void SpoolableResourceManager::Initialise() {
	creator_function_return_type p;
	creator_function_return_type p;
	CAutoPtr<SpoolManager,int> *this;
}

void SpoolableResourceManager::Step(bool reduced_step) {
	bool need_preferred_reset_check;
	size_t loader;
	bool all_ready;
	size_t loader;
	size_t loader;
	size_t loader;
	CAutoPtr<SpoolManager,int> *this;
	CAutoPtr<SpoolManager,int> *this;
	CAutoPtr<SpoolManager,int> *this;
	CAutoPtr<SpoolManager,int> *this;
	CAutoPtr<SpoolManager,int> *this;
	CAutoPtr<SpoolManager,int> *this;
	CAutoPtr<SpoolManager,int> *this;
	size_t slot_type;
}

void SpoolableResourceManager::RequestEntityInternal(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority, bool nomination_swap) {
	bool isLoadedEntryID;
	bool entity_being_released;
	bool schedule_resident_entity;
	bool isLoadingEntryID;
	SpoolableEntity *newEntity;
	uint8_t slotType;
	float ttl;
	float courtesy_zone;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	MAv2 pos;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	MAv2 pos;
	CAutoPtr<SpoolManager,int> *this;
	size_t i;
	SpooledEntryID *swapOutEntryID;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ref;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	size_t i;
	SpooledPackageType otherPackage;
	CAutoPtr<SpoolManager,int> *this;
	SpoolableResourceManager *this;
	size_t i;
	SpoolLoader *pToCopy;
	SpoolLoader *from;
	SpoolLoader *p;
	SpoolLoader *from;
	CAutoPtr<SpoolManager,int> *this;
}

int SpoolableResourceManager::UnScheduleEntity(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority) {
	int matchingEntryID;
	size_t i;
	SpooledPackageType otherPackageType;
	ESpoolPriority otherPriority;
	MAv2 *entityPosition;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	CAutoPtr<SpoolManager,int> *this;
}

float SpoolableResourceManager::GetMissionRequirementsTTL(SpooledEntryID entryID) {
	float TTL_Mission;
	float TTL_vehicles;
	float TTL_characters;
	float TTL_animations;
	float TTL_audio;
}

size_t SpoolableResourceManager::IsRequiredEntity(SpooledPackageType package, SpooledEntryID entryID) {
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
}

bool SpoolableResourceManager::CreatePreferredRequest(size_t picked_type, bool srm_populate) {
	bool no_rare_load;
	SpooledPackageType package;
	size_t num_mission_slots;
	size_t total_slots;
	fixed_list<int,20,ri::fuz_container_failure_policy> excluded;
	size_t max_range;
	size_t range;
	CAutoPtr<SpoolManager,int> *this;
	size_t i;
	bool already_loaded;
	bool already_loading;
	SpoolableResourceManager *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
	size_t i;
	size_t i;
	bool is_present_in_media;
	bool already_loaded;
	bool already_loading;
	bool already_scheduled;
	bool excluded_type;
	SpoolableResourceManager *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
	size_t i;
	unsigned char &__val;
	unsigned char &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	size_t i;
	bool already_loaded;
	bool already_loading;
	bool already_scheduled;
	bool excluded_type;
	SpoolableResourceManager *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
	size_t i;
	unsigned char &__val;
	unsigned char &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	size_t lower_range;
}

void SpoolableResourceManager::ReleaseEntityInternal(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority, bool delayed) {
	bool isEntityLoaded;
	bool isEntityLoading;
	bool requiredSwapInProgress;
	bool spoolLoaderReleaseInProgress;
	bool isBeingSwapped;
	bool isUnregisteringSwap;
	bool release_entity;
	CAutoPtr<SpoolManager,int> *this;
	size_t m_delayed_releases_size;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	size_t size;
	ReleaseInfo &val;
	size_t index;
	size_t size;
	size_t index;
	ReleaseInfo &from;
	ReleaseInfo &from;
	size_t size;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ref;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType package) {}

void SpoolableResourceManager::RequestPreferredReadyForLoad(SpooledPackageType package) {
	SpoolableResourceManager *this;
	size_t i;
	SpoolableResourceManager *this;
	size_t i;
}

void SpoolableResourceManager::ProcessDelayedReleases() {
	fixed_vector<SpoolableResourceManager::ReleaseInfo *,64,ri::fuz_container_failure_policy> pending_releases;
	size_t pending_releases_size;
	ReleaseInfo *delayed;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
	bool has_position;
	bool requiredSwapInProgress;
	bool spoolLoaderReleaseInProgress;
	bool is_loading;
	CAutoPtr<SpoolManager,int> *this;
	SpoolableResourceManager *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
	size_t i;
	SpooledEntryID *outgoingEntryID;
	bool is_loaded;
	SpoolableResourceManager *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
	size_t i;
	size_t index;
	ReleaseInfo **__first;
	int __n;
	int __k;
	size_t i;
	size_t index;
	size_t index;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	ReleaseInfo *remove;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	ReleaseInfo *from;
	size_t size;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> *this;
}

bool SpoolableResourceManager::IsScheduledAtPosition(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority) {
	size_t i;
	SpooledPackageType otherPackageType;
	ESpoolPriority otherPriority;
	MAv2 *entityPosition;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

void void __make_heap<SpoolableResourceManager::ReleaseInfo **, greater<SpoolableResourceManager::ReleaseInfo *>, SpoolableResourceManager::ReleaseInfo *, int>(ReleaseInfo **__first, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp) {
	ptrdiff_t __parent;
	ReleaseInfo **__first;
	int __holeIndex;
	ReleaseInfo *__value;
	int __secondChild;
	ReleaseInfo *&__x;
	int __holeIndex;
	ReleaseInfo **__first;
	int __parent;
	ReleaseInfo *&__x;
}

void void __pop_heap_aux<SpoolableResourceManager::ReleaseInfo **, SpoolableResourceManager::ReleaseInfo *, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp) {
	ReleaseInfo *__value;
	ReleaseInfo *__value;
	int __holeIndex;
	int __secondChild;
	ReleaseInfo *&__x;
	int __holeIndex;
	int __parent;
	ReleaseInfo *&__x;
}

void void __partial_sort<SpoolableResourceManager::ReleaseInfo **, SpoolableResourceManager::ReleaseInfo *, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__middle, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp) {
	ReleaseInfo **__last;
	ReleaseInfo **__i;
	ReleaseInfo *&__x;
	ReleaseInfo *&__y;
	ReleaseInfo **__last;
	ReleaseInfo **__result;
	int __holeIndex;
	int __secondChild;
	ReleaseInfo *&__x;
	int __holeIndex;
	int __parent;
	ReleaseInfo *&__x;
	ReleaseInfo **__last;
	ReleaseInfo **__last;
}

void void __introsort_loop<SpoolableResourceManager::ReleaseInfo **, SpoolableResourceManager::ReleaseInfo *, int, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__last, int __depth_limit, greater<SpoolableResourceManager::ReleaseInfo *> __comp) {
	ReleaseInfo **__middle;
	ReleaseInfo **__last;
	ReleaseInfo *&__a;
	ReleaseInfo *&__b;
	ReleaseInfo *&__c;
	ReleaseInfo *&__y;
	ReleaseInfo *&__x;
	ReleaseInfo *&__y;
	ReleaseInfo *&__x;
	ReleaseInfo *&__y;
	ReleaseInfo *&__x;
	ReleaseInfo *&__y;
	ReleaseInfo *&__x;
	ReleaseInfo *&__y;
	ReleaseInfo *&__x;
	ReleaseInfo **__first;
	ReleaseInfo **__last;
	ReleaseInfo *&__x;
	ReleaseInfo *&__y;
	ReleaseInfo **__b;
	ReleaseInfo **__b;
	ReleaseInfo *__tmp;
}

void void __final_insertion_sort<SpoolableResourceManager::ReleaseInfo **, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp) {
	ReleaseInfo **__last;
	ReleaseInfo **__i;
	ReleaseInfo **__last;
	ReleaseInfo *__val;
	ReleaseInfo **__last;
	ReleaseInfo **__result;
	ReleaseInfo **__result;
	ReleaseInfo **__last;
	ReleaseInfo **__last;
	ReleaseInfo **__next;
	ReleaseInfo *&__y;
	ReleaseInfo **__last;
	ReleaseInfo **__last;
	ReleaseInfo **__i;
	ReleaseInfo **__last;
	ReleaseInfo **__next;
	ReleaseInfo *&__y;
	ReleaseInfo **__last;
	ReleaseInfo **__i;
	ReleaseInfo **__last;
	ReleaseInfo *__val;
	ReleaseInfo **__last;
	ReleaseInfo **__result;
	ReleaseInfo **__result;
	ReleaseInfo **__last;
	ReleaseInfo **__last;
	ReleaseInfo **__next;
	ReleaseInfo *&__y;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void SpoolableResourceManager::Release() {
	CAutoPtr<SpoolManager,int> *this;
}

SpoolStatus SpoolableResourceManager::GetStatus() {}

void SpoolableResourceManager::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	uint8_t *data;
}

void SpoolableResourceManager::UnRegisterData() {}

SpoolableEntity* SpoolableResourceManager::GetNewEntity() {
	size_t i;
}

void SpoolableResourceManager::InitialiseSpooledPackage(SpooledPackageType package, char *filename) {}

void SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType package, CAutoPtr<IChunkDataCoordinator,int> coordinator) {}

void SpoolableResourceManager::RequestEntity(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority) {}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> *this;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_list_node_pointers *at_prev;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
}

bool SpoolableResourceManager::AreAnyRequestsInProgress(SpooledPackageType package, ESpoolPriority priority) {
	size_t i;
}

bool SpoolableResourceManager::IsAPreferredSwapInProgress(SpooledPackageType package) {
	size_t i;
}

bool SpoolableResourceManager::IsAScheduledRequest(SpooledPackageType package, SpooledEntryID entryID) {
	size_t i;
}

float SpoolableResourceManager::GetMissionRequiredRadius(SpooledEntryID entryID) {}

float SpoolableResourceManager::GetTTL(SpooledPackageType package, size_t slotType) {}

float SpoolableResourceManager::GetResidentEntityTTN(SpooledPackageType package, SpooledEntryID entryID) {
	CAutoPtr<SpoolManager,int> *this;
}

void SpoolableResourceManager::ResetPreferredCycleInternal(SpooledPackageType package) {}

fixed_list<int,20,ri::fuz_container_failure_policy>* fuz::fixed_list<int, 20, ri::fuz_container_failure_policy>::fixed_list(fixed_list<int,20,ri::fuz_container_failure_policy> &rhs) {
	fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<int,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<int,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<int,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
	fixed_list<int,20,ri::fuz_container_failure_policy> *this;
}

void SpoolableResourceManager::ReleaseEntity(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority) {}

void SpoolableResourceManager::SetEntityPriority(SpooledPackageType package, SpooledEntryID entryID, ESpoolPriority priority) {
	SpoolableResourceManager *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
	SpoolableResourceManager *this;
	SpooledPackageType package;
	SpooledEntryID entryID;
}

bool SpoolableResourceManager::IsEntityLoaded(SpooledPackageType package, SpooledEntryID entryID) {
	bool is_loaded;
	CAutoPtr<SpoolManager,int> *this;
}

bool SpoolableResourceManager::IsEntityUnLoading(SpooledPackageType package, SpooledEntryID entryID) {}

bool SpoolableResourceManager::IsEntityLoading(SpooledPackageType package, SpooledEntryID entryID) {}

bool SpoolableResourceManager::IsPackageReadyForRequests(SpooledPackageType package) {}

bool SpoolableResourceManager::GetEntityPosition(SpooledPackageType package, SpooledEntryID entryID, MAv2 &position) {
	size_t i;
	SpooledPackageType otherPackage;
	MAv2 *pos;
}

SpooledEntryID* SpoolableResourceManager::GetPreferredEntities(SpooledPackageType package, uint8_t &numEntries) {
	size_t index;
}

uint8_t* SpoolableResourceManager::GetPreferredDensities(SpooledPackageType package) {
	size_t index;
}

void SpoolableResourceManager::NewPreferedEntities(SpooledPackageType package, SpooledEntryID *entryIDs, uint8_t *densityPerCents, uint8_t numEntries) {
	uint8_t index;
	uint8_t i;
}

size_t SpoolableResourceManager::GetNumSlots(SpooledPackageType package, size_t slotType) {}

size_t SpoolableResourceManager::GetNumAvailableSlots(SpooledPackageType package, size_t slotType) {}

bool SpoolableResourceManager::IsEntityPresent(SpooledPackageType package, SpooledEntryID entryID) {}

bool SpoolableResourceManager::IsBeingSwapped(SpooledPackageType package, SpooledEntryID entryID) {
	size_t i;
	SpooledEntryID *outgoingEntryID;
}

void void hamster::DeleteSingletonObjectVar<SpoolManager>(ESingletonType eSingletonType) {
	void *&r;
	SpoolManager *p;
	SpoolManager *pPointer;
	ECageType eCage;
	SpoolManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<SpoolDataFactory>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	SpoolDataFactory *p;
	SpoolDataFactory *pPointer;
	ECageType eCage;
	SpoolDataFactory *ptr;
	ECageType eCage;
}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<SpoolableResourceManager, SpoolableResourceManager>::Create() {}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolableResourceManager.cppakbaaa() {}
