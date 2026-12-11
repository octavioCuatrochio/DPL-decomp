// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_SPOOLMANAGER_H
#define PROJECTS_DRIVER4_SPOOLING_SPOOLMANAGER_H

struct fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> {
private:
	a4 m_array[256];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SpoolableEntity*& at();
	SpoolableEntity*& at();
	SpoolableEntity*& operator[]();
	SpoolableEntity*& operator[]();
	SpoolableEntity** begin();
	SpoolableEntity** begin();
	SpoolableEntity** end();
	SpoolableEntity** end();
	reverse_iterator<SpoolableEntity **> rbegin();
	reverse_iterator<SpoolableEntity *const *> rbegin();
	reverse_iterator<SpoolableEntity **> rend();
	reverse_iterator<SpoolableEntity *const *> rend();
	SpoolableEntity*& front();
	SpoolableEntity*& front();
	SpoolableEntity*& back();
	SpoolableEntity*& back();
	void push_back();
	void pop_back();
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SpoolableEntity** erase();
	SpoolableEntity** erase();
	void clear();
	SpoolableEntity** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SpoolableEntity** typed_array();
	SpoolableEntity** typed_array();
	SpoolableEntity** indexed_pointer();
	SpoolableEntity** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

enum EInterior {
	EInterior_None = 0,
	EInterior_Nice_Mission19Boathouse = 1,
	EInterior_Nice_CalitasLockup = 2,
	EInterior_Nice_Mission16Interior = 3,
	EInterior_Nice_Restaurant = 4,
	EInterior_Nice_Armoury = 5,
	EInterior_Nice_CarShowroom = 6,
	EInterior_Nice_TannersApartment = 7,
	EInterior_Nice_BasementLockup = 8,
	EInterior_Nice_Office = 9,
	EInterior_Miami_GatorsYacht = 10,
	EInterior_Miami_Bunker = 11,
	EInterior_Miami_CalitasPad = 12,
	EInterior_Miami_RedRiverBar = 13,
	EInterior_Miami_USMall = 14,
	EInterior_Miami_RetributionBoatHouse = 15,
	EInterior_Miami_Stiltsville = 16,
	EInterior_Miami_DodgeIslandWarehouse = 17,
	EInterior_Miami_TannersPad = 18,
	EInterior_Miami_PoliceStation = 19,
	EInterior_Miami_HotelRooftops = 20,
	EInterior_Istanbul_SlumOffice = 21,
	EInterior_Istanbul_WarehouseWest = 22,
	EInterior_Istanbul_Nightclub = 23,
	EInterior_Istanbul_Safehouse = 24,
	EInterior_Istanbul_TurkishBath = 25,
	EInterior_Istanbul_TopkapiPalace = 26,
	EInterior_Istanbul_BasilicaCistern = 27,
	EInterior_Istanbul_StationEntrance = 28,
	EInterior_Istanbul_GrandBazaar = 29,
	EInterior_Istanbul_BombTruck = 30,
	EInterior_Istanbul_TannersApartment = 31,
	EInterior_Istanbul_Armoury = 32,
	EInterior_NumberOf = 33
};

enum SpoolStatus {
	SpoolStatus_RequiredDataNotPresent = 0,
	SpoolStatus_LoadsPending = 1,
	SpoolStatus_Idle = 2,
	SpoolStatus_ShuttingDown = 3,
	SpoolStatus_OKToRelease = 4,
	SpoolStatus_Uninitialised = 5
};

enum SpoolAllocationModule {
	SpoolAllocationModule_None = 0,
	SpoolAllocationModule_VEdit = 1,
	SpoolAllocationModule_Network = 2
};

struct fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> {
private:
	a4 m_array[20];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SpoolableEntity*& at();
	SpoolableEntity*& at();
	SpoolableEntity*& operator[]();
	SpoolableEntity*& operator[]();
	SpoolableEntity** begin();
	SpoolableEntity** begin();
	SpoolableEntity** end();
	SpoolableEntity** end();
	reverse_iterator<SpoolableEntity **> rbegin();
	reverse_iterator<SpoolableEntity *const *> rbegin();
	reverse_iterator<SpoolableEntity **> rend();
	reverse_iterator<SpoolableEntity *const *> rend();
	SpoolableEntity*& front();
	SpoolableEntity*& front();
	SpoolableEntity*& back();
	SpoolableEntity*& back();
	void push_back();
	void pop_back();
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SpoolableEntity** erase();
	SpoolableEntity** erase();
	void clear();
	SpoolableEntity** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SpoolableEntity** typed_array();
	SpoolableEntity** typed_array();
	SpoolableEntity** indexed_pointer();
	SpoolableEntity** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct pair<const short unsigned int,short unsigned int> {
	SpooledEntryID first;
	SpooledEntryID second;
};

struct fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const short unsigned int,short unsigned int> value;
};

struct fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& back();
	pair<const short unsigned int,short unsigned int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> m_list;
	less<short unsigned int> m_compare;
	
public:
	fixed_map(fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	uint16_t& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<short unsigned int> key_comp();
	value_compare value_comp();
};

struct fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SpoolableEntity*& at();
	SpoolableEntity*& at();
	SpoolableEntity*& operator[]();
	SpoolableEntity*& operator[]();
	SpoolableEntity** begin();
	SpoolableEntity** begin();
	SpoolableEntity** end();
	SpoolableEntity** end();
	reverse_iterator<SpoolableEntity **> rbegin();
	reverse_iterator<SpoolableEntity *const *> rbegin();
	reverse_iterator<SpoolableEntity **> rend();
	reverse_iterator<SpoolableEntity *const *> rend();
	SpoolableEntity*& front();
	SpoolableEntity*& front();
	SpoolableEntity*& back();
	SpoolableEntity*& back();
	void push_back();
	void pop_back();
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SpoolableEntity** erase();
	SpoolableEntity** erase();
	void clear();
	SpoolableEntity** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SpoolableEntity** typed_array();
	SpoolableEntity** typed_array();
	SpoolableEntity** indexed_pointer();
	SpoolableEntity** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CMSimpleList<SpoolCentre *> {
private:
	size_t m_length;
	SpoolCentre *m_contents[20];
	
public:
	CMSimpleList<SpoolCentre *>& operator=();
	CMSimpleList();
	CMSimpleList();
	size_t length();
	bool empty();
	void pushBack();
	void removeItemNumber();
	SpoolCentre* operator[]();
};

enum SRLock {
	SRLock_Uninitialised = 0,
	SRLock_PreparingBuffer = 1,
	SRLock_Locked = 2,
	SRLock_Unlocked = 3,
	SRLock_ShuttingDown = 4,
	SRLock_Num = 5
};

enum SpoolState {
	SpoolState_Uninitialised = 0,
	SpoolState_PendingCityLoad = 1,
	SpoolState_CityLoadInProgress = 2,
	SpoolState_StandardLoadInProgress = 3,
	SpoolState_Idle = 4,
	SpoolState_Num = 5
};

struct SpoolManager {
private:
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> m_scheduled;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> m_scheduled_preferred;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> m_resident;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> m_resident_nominations[6];
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> m_city_schedule;
	SpoolableEntity *m_newSpoolingEntity;
public:
	SpoolableEntity m_regionSEmap[15][15];
	signed char m_superRegionIndex[15][15];
	SpoolableEntity m_permanentRegionSE;
	SpoolableEntity m_superRegionSE[19];
	SpoolableEntity m_interiorExtSE[16];
	SpoolableEntity m_interiorIntSE[16];
	EInterior m_interiorID[16];
	CMSimpleList<SpoolCentre *> m_spoolCentreList;
	SpoolCentre *m_primarySpoolCentrePtr;
	CAutoPtr<CitySpoolLoader,int> m_citySpoolLoader;
private:
	SpoolState m_state;
	size_t m_nPermanentRegionBufferSize;
	size_t m_nSuperRegionBufferSize;
	size_t m_nExtInteriorBufferSize;
	size_t m_nRegionBufferSize;
	bool m_bShuttingDown;
	SpoolManagerBufferHandler *m_pCityBufferForRequestedLoad;
	SpoolableEntity *m_pCityThingToLoadNext;
	SpoolManagerBufferHandler m_PermanentRegionBuffer;
	SpoolManagerBufferHandler m_InteriorBuffer;
	SpoolManagerBufferHandler m_SRBuffers[3];
	SpoolManagerBufferHandler m_RegionBuffers[6];
	SSpoolDataHeader *m_pSuperRegionIndexData;
	bool m_bInteriorInnerPresent;
	bool m_bInteriorOuterPresent;
	int m_nCurrentInteriorIndex;
	EInterior m_eCurrentInterior;
	MAv2 m_mapCorner;
	ResidentAreaAutoPtrClass m_residentAreaAutoPtr;
	SpoolAllocationModule m_spoolAllocationModule;
	int m_heapSuperRegion;
	void *m_heapBufferBase;
	int m_heapAllocCount;
	SRLock m_heapSuperRegionStatus;
	bool m_rule_n_activated;
	int m_rule_n_index;
	float m_current_load_time;
	
public:
	SpoolManager& operator=();
	SpoolManager();
	void Initialise(char *city_filename);
	SpoolStatus Step(float step_gap, bool full_step);
	bool AreAllNewSpoolingLoadsResident();
	void StartNewSpoolingLoad(SpoolableEntity *e);
	void DiscardAllBuffers();
	void Release();
	void GetInteriorPresentness(bool &outer_present, bool &inner_present);
	EInterior GetCurrentlyLoadedInterior();
	void GetCurrentlyLoadedInteriorBounds(float &radius, MAv2 &centre);
	int GetIndexOfThingCurrentlyBeingLoaded();
	EInterior GetCurrentlyLoadingInterior();
	bool SuperRegionIsResidentForRegion();
	void ScheduleEntity(SpoolableEntity *entity);
	void UnScheduleEntity(SpoolableEntity *entity);
	SpooledEntryID SelectRequiredSwap(SpooledPackageType package, SpooledEntryID pendingLoadEntryID, float pendingLoadTTN);
	void SetRequiredNonResident(SpooledPackageType package, SpooledEntryID pendingReleaseEntryID);
	void CancelSelectedRequiredSwap(SpooledPackageType package, SpooledEntryID pendingReleaseEntryID);
	bool IsNominatedRequiredSwap(SpooledPackageType package, SpooledEntryID entryID);
	bool IsLoadInProgress();
	void CancelAnyPreferredSwaps(SpooledPackageType package);
	float GetResidentEntityTTN(SpooledPackageType package, SpooledEntryID entryID);
	size_t GetNumResidentEntities(SpooledPackageType package);
	int SuperRegionBufferLock(SpoolAllocationModule mode);
	void* SuperRegionBufferAlloc(size_t allocation_size);
	void SuperRegionBufferFree(void *mem);
	void* SuperRegionBufferAlignedAlloc(size_t alignment, size_t allocation_size);
	void SuperRegionBufferAlignedFree(void *mem);
	int SuperRegionBufferUnLockWhenFree();
	bool SuperRegionBufferIsLocked();
	void ShutdownSubHeap();
	void UpdateTime();
	SpoolManager();
	SpoolManager(SpoolManager*, int, void);
	void ScheduleCityEntity(SpoolableEntity *pSE);
	void CalcScheduledEntityTTNs();
	size_t GetNumOverstretchedSlotsRequired(SpooledPackageType package);
	void AddSpoolCentre(SpoolCentre *pSC, bool primary);
	void RemoveSpoolCentre(SpoolCentre *pSC);
	bool TryStartCityLoad(SpoolableEntity *pMostUrgent);
	int GetNumSuperRegions();
	size_t GetNumInteriors();
	float* GetInteriorMap(int i);
	EInterior GetInteriorID();
private:
	void InsertEntitiesIntoCombined(fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> &combined_schedule);
	void BuildCitySchedule();
	void AdjustEntitiesRuleN(fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> &combined_schedule, float cumulativeLoadTime, size_t rule_n_index);
	void PreferredEntitiesStep();
	bool CheckRequiredDataNotPresent();
	void CalcTTN(SpoolableEntity *e);
public:
	MAv2 worldCoordinatesToMapCoordinates();
	unsigned int spoolManagerNumberOfSpoolCentres();
	CAutoPtr<SpoolCentre,int> spoolManagerSpoolCentre(unsigned int index);
	CAutoPtr<SpoolCentre,int> spoolManagerPrimarySpoolCentre();
	unsigned int spoolManagerPrimarySpoolCentreIndex();
	void ResidentAreaStep();
private:
	char* getSpoolState();
	void UpdateInteriorStatus();
	void VisitNearbySpoolableEntitiesCalling(TSpoolableEntityVisitor visit, bool computeDistance);
	SpoolManagerBufferHandler* GetFreeBuffer(CityEntityType entity, float minTTN, bool bNeedToDoTheInteriorCheck, float &otherBufferTTN);
	void ManageInProgressLoad();
	SpoolStatus ShutdownStatus();
};

struct CAutoPtr<SpoolCentre,int> {
	SpoolCentre *m_pPointer;
	
	CAutoPtr<SpoolCentre,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<SpoolCentre,int>& operator=();
	SpoolCentre* operator->();
	SpoolCentre* operator SpoolCentre *();
	bool operator<();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *data;
};

extern bool g_bDebugSpoolSystem;
extern char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
extern __wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CSingleton<SpoolManager,ESingletonType_SpoolManager,ECageType_End> singleton_SpoolManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void SpoolManager::~SpoolManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void __make_heap<SpoolableEntity **, bool (*), SpoolableEntity *, int>(SpoolableEntity **__first, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */));
void void pop_heap<SpoolableEntity **, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */));
void void __partial_sort<SpoolableEntity **, SpoolableEntity *, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__middle, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */));
void void __introsort_loop<SpoolableEntity **, SpoolableEntity *, int, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__last, int __depth_limit, bool (*__comp)(/* parameters unknown */));
void void __final_insertion_sort<SpoolableEntity **, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */));
void CitySpoolLoader::~CitySpoolLoader(int __in_chrg);
SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 256, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val);
void {anonymous}::DitchIfNecessary(SpoolManagerBufferHandler &handler);
SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 20, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val);
bool sort_by_SE_TTN(SpoolableEntity *lhs, SpoolableEntity *rhs);
SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 352, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val);
void fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::~fixed_map(int __in_chrg);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val);
SpoolableEntity** SpoolableEntity ** __lower_bound<SpoolableEntity **, SpoolableEntity *, bool (*), int>(SpoolableEntity **__first, SpoolableEntity **__last, SpoolableEntity *&__val, bool (*__comp)(/* parameters unknown */));
SpoolableEntity** SpoolableEntity ** find<SpoolableEntity **, SpoolableEntity *>(SpoolableEntity **__first, SpoolableEntity **__last, SpoolableEntity *&__val);
mf0<void,SpoolManagerBufferHandler> boost::_mfi::mf0<void, SpoolManagerBufferHandler> boost::mem_fn<void, SpoolManagerBufferHandler>(struct {
	short int __delta;
	short int __index;
	union {
		void (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} f);
mf0<void,SpoolManagerBufferHandler> boost::_mfi::mf0<void, SpoolManagerBufferHandler> for_each<SpoolManagerBufferHandler *, boost::_mfi::mf0<void, SpoolManagerBufferHandler> >(SpoolManagerBufferHandler *__first, SpoolManagerBufferHandler *__last, mf0<void,SpoolManagerBufferHandler> __f);
ptrdiff_t iterator_traits<SpoolableEntity **>::difference_type count<SpoolableEntity **, SpoolableEntity *>(SpoolableEntity **__first, SpoolableEntity **__last, SpoolableEntity *&__value);
creator_function_return_type hamster::CHamsterObjectCreator<SpoolManager, SpoolManager>::Create();
SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 96, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
void (*)(/* parameters unknown */) void (*) for_each<SpoolManagerBufferHandler *, void (*)>(SpoolManagerBufferHandler *__first, SpoolManagerBufferHandler *__last, void (*__f)(/* parameters unknown */));
void void hamster::DeleteSingletonObjectVar<CitySpoolLoader>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolManager.cppL8aaaa();

#endif // PROJECTS_DRIVER4_SPOOLING_SPOOLMANAGER_H
