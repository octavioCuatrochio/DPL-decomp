// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_SPOOLABLERESOURCEMANAGER_H
#define PROJECTS_DRIVER4_SPOOLING_SPOOLABLERESOURCEMANAGER_H

struct fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[60];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static int& get_node_value(/* parameters unknown */);
	static int& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<int,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<int,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

enum SpooledPackageType {
	SpooledPackageType_Vehicles = 0,
	SpooledPackageType_Missions = 1,
	SpooledPackageType_CharacterSkins = 2,
	SpooledPackageType_CharacterAnimations = 3,
	SpooledPackageType_Audio = 4,
	SpooledPackageType_Localisation = 5,
	SpooledPackageType_numSpooledPackageTypes = 6,
	SpooledPackageType_Uninitialised = 7
};

struct CAutoPtr<SpoolManager,int> {
	SpoolManager *m_pPointer;
	
	CAutoPtr<SpoolManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<SpoolManager,int>& operator=();
	SpoolManager* operator->();
	SpoolManager* operator SpoolManager *();
	bool operator<();
};

struct fixed_list<int,20,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<int,20,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	int& front();
	int& front();
	int& back();
	int& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<int,20,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

typedef struct {
	uint8_t m_numVehicleSlots;
	uint8_t m_numCharacterSlots;
	uint8_t m_numAnimSlots;
	uint8_t m_numAudioSlots;
} MMRD_Entry;

typedef struct {
	uint16_t m_numMissions;
	uint16_t m_pad;
} MMRD_Header;

enum SRM_State {
	State_Uninitialised = 0,
	State_InProcessOfPackagesLoading = 1,
	State_ReadyForSpoolRequests = 2,
	State_ShuttingDown = 3,
	State_ShuttingDownSpoolLoaders = 4,
	State_ReadyForDestruction = 5,
	State_NumSpoolStates = 6
};

struct fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& back();
	pair<const short unsigned int,short unsigned int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const short unsigned int,short unsigned int>,256,ri::fuz_container_failure_policy> m_list;
	less<short unsigned int> m_compare;
	
public:
	fixed_map(fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	uint16_t& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<short unsigned int> key_comp();
	value_compare value_comp();
};

struct fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> {
private:
	a8 m_array[192];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	ReleaseInfo& at();
	ReleaseInfo& at();
	ReleaseInfo& operator[]();
	ReleaseInfo& operator[]();
	ReleaseInfo* begin();
	ReleaseInfo* begin();
	ReleaseInfo* end();
	ReleaseInfo* end();
	reverse_iterator<SpoolableResourceManager::ReleaseInfo *> rbegin();
	reverse_iterator<const SpoolableResourceManager::ReleaseInfo *> rbegin();
	reverse_iterator<SpoolableResourceManager::ReleaseInfo *> rend();
	reverse_iterator<const SpoolableResourceManager::ReleaseInfo *> rend();
	ReleaseInfo& front();
	ReleaseInfo& front();
	ReleaseInfo& back();
	ReleaseInfo& back();
	void push_back();
	void pop_back();
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	ReleaseInfo* erase();
	ReleaseInfo* erase();
	void clear();
	ReleaseInfo* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	ReleaseInfo* typed_array();
	ReleaseInfo* typed_array();
	ReleaseInfo* indexed_pointer();
	ReleaseInfo* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct SpoolableResourceManager : IChunkDataReceiverTemplate<IChunkDataModule> {
private:
	bool m_ready_for_preferred[2];
	bool m_canceled_preferred[2];
	short unsigned int m_preferred[2][20];
	unsigned char m_preferred_priorities[2][20];
	unsigned char m_num_priorities[2];
	bool m_preferred_populated[2];
	bool m_preferred_populate_delay[2];
	unsigned int m_preferred_wait_count[2];
	fixed_map<short unsigned int,short unsigned int,256,less<short unsigned int>,ri::fuz_container_failure_policy> m_entity_requests[6];
	fixed_vector<SpoolableResourceManager::ReleaseInfo,64,ri::fuz_container_failure_policy> m_delayed_releases;
	SpoolLoader m_spoolLoaders[6];
	SRM_State m_state;
	HamsterRandomClass m_rRandom;
	CAutoPtr<SpoolManager,int> m_spoolManager;
	CAutoPtr<SpoolDataFactory,int> m_spoolDataFactory;
	SpoolableEntity m_entities[256];
	SpoolStatus m_spool_schedule_status;
	size_t m_step_count;
	MMRD_Header *m_mission_header;
	MMRD_Entry *m_mission_entries;
	
public:
	SpoolableResourceManager& operator=();
	SpoolableResourceManager(int __in_chrg);
	SpoolableResourceManager();
	/* vtable[1] */ virtual SpoolableResourceManager(SpoolableResourceManager*, int, void);
	void Initialise();
	void Release();
	SpoolStatus GetStatus();
	void Step(bool reduced_step);
	void InitialiseSpooledPackage(SpooledPackageType package, char *filename);
	void SetChunkDataCoordinator(SpooledPackageType package, CAutoPtr<IChunkDataCoordinator,int> coordinator);
	void RequestEntity(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority);
	void ReleaseEntity(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority);
	void ReleaseAllEntities(SpooledPackageType package);
	void SetEntityPriority(SpooledPackageType package, SpooledEntryID entryID, ESpoolPriority priority);
	void NewPreferedEntities(SpooledPackageType package, SpooledEntryID *entryIDs, uint8_t *densityPerCents, uint8_t numEntries);
	void RequestPreferredReadyForLoad(SpooledPackageType package);
	size_t GetNumSlots(SpooledPackageType package, size_t slotType);
	size_t GetNumAvailableSlots(SpooledPackageType package, size_t slotType);
	bool IsEntityPresent(SpooledPackageType package, SpooledEntryID entryID);
	bool IsEntityLoaded(SpooledPackageType package, SpooledEntryID entryID);
	bool IsEntityUnLoading(SpooledPackageType package, SpooledEntryID entryID);
	bool IsEntityLoading(SpooledPackageType package, SpooledEntryID entryID);
	bool IsPackageReadyForRequests(SpooledPackageType package);
	bool GetEntityPosition(SpooledPackageType package, SpooledEntryID entryID, MAv2 &position);
	SpooledEntryID* GetPreferredEntities(SpooledPackageType package, uint8_t &numEntries);
	uint8_t* GetPreferredDensities(SpooledPackageType package);
	float GetMissionRequirementsTTL(SpooledEntryID entryID);
	float GetMissionRequiredRadius(SpooledEntryID entryID);
	float GetTTL(SpooledPackageType package, size_t slotType);
	size_t IsRequiredEntity(SpooledPackageType package, SpooledEntryID entryID);
	float GetResidentEntityTTN(SpooledPackageType package, SpooledEntryID entryID);
	void ResetPreferredCycleInternal(SpooledPackageType package);
	void CancelAnyPreferredSwaps();
	bool IsAScheduledRequest(SpooledPackageType package, SpooledEntryID entryID);
	bool IsAPreferredSwapInProgress(SpooledPackageType package);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
private:
	SpoolableEntity* GetNewEntity();
	int UnScheduleEntity(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority);
	bool CreatePreferredRequest(size_t picked_type, bool srm_populate);
	void RequestEntityInternal(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority, bool nomination_swap);
	void ReleaseEntityInternal(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority, bool delayed);
	bool AreAnyRequestsInProgress(SpooledPackageType package, ESpoolPriority priority);
	bool IsBeingSwapped(SpooledPackageType package, SpooledEntryID entryID);
	void ProcessDelayedReleases();
	bool IsScheduledAtPosition(SpooledPackageType package, SpooledEntryID entryID, MAv2 *position, ESpoolPriority priority);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	int& operator*();
	int* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	int& operator*();
	int* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern bool g_spool_debugging;
extern char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
extern __wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type SpoolableResourceManager::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type SpoolableResourceManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<SpoolableResourceManager,ESingletonType_SpoolableResourceManager,ECageType_End> singleton_SpoolableResourceManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void SpoolableResourceManager::~SpoolableResourceManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void __make_heap<SpoolableResourceManager::ReleaseInfo **, greater<SpoolableResourceManager::ReleaseInfo *>, SpoolableResourceManager::ReleaseInfo *, int>(ReleaseInfo **__first, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp);
void void __pop_heap_aux<SpoolableResourceManager::ReleaseInfo **, SpoolableResourceManager::ReleaseInfo *, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp);
void void __partial_sort<SpoolableResourceManager::ReleaseInfo **, SpoolableResourceManager::ReleaseInfo *, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__middle, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp);
void void __introsort_loop<SpoolableResourceManager::ReleaseInfo **, SpoolableResourceManager::ReleaseInfo *, int, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__last, int __depth_limit, greater<SpoolableResourceManager::ReleaseInfo *> __comp);
void void __final_insertion_sort<SpoolableResourceManager::ReleaseInfo **, greater<SpoolableResourceManager::ReleaseInfo *> >(ReleaseInfo **__first, ReleaseInfo **__last, greater<SpoolableResourceManager::ReleaseInfo *> __comp);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val);
fixed_list<int,20,ri::fuz_container_failure_policy>* fuz::fixed_list<int, 20, ri::fuz_container_failure_policy>::fixed_list(fixed_list<int,20,ri::fuz_container_failure_policy> &rhs);
void void hamster::DeleteSingletonObjectVar<SpoolManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<SpoolDataFactory>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<SpoolableResourceManager, SpoolableResourceManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolableResourceManager.cppakbaaa();

#endif // PROJECTS_DRIVER4_SPOOLING_SPOOLABLERESOURCEMANAGER_H
