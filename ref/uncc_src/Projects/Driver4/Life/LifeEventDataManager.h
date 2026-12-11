// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFEEVENTDATAMANAGER_H
#define PROJECTS_DRIVER4_LIFE_LIFEEVENTDATAMANAGER_H

struct fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy> {
private:
	a2 m_array[4];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SpooledEntryID& at();
	SpooledEntryID& at();
	SpooledEntryID& operator[]();
	SpooledEntryID& operator[]();
	SpooledEntryID* begin();
	SpooledEntryID* begin();
	SpooledEntryID* end();
	SpooledEntryID* end();
	reverse_iterator<short unsigned int *> rbegin();
	reverse_iterator<const short unsigned int *> rbegin();
	reverse_iterator<short unsigned int *> rend();
	reverse_iterator<const short unsigned int *> rend();
	SpooledEntryID& front();
	SpooledEntryID& front();
	SpooledEntryID& back();
	SpooledEntryID& back();
	void push_back();
	void pop_back();
	fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SpooledEntryID* erase();
	SpooledEntryID* erase();
	void clear();
	SpooledEntryID* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SpooledEntryID* typed_array();
	SpooledEntryID* typed_array();
	SpooledEntryID* indexed_pointer();
	SpooledEntryID* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAutoPtr<CLifeEventData,int> {
	CLifeEventData *m_pPointer;
	
	CAutoPtr<CLifeEventData,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeEventData,int>& operator=();
	CLifeEventData* operator->();
	CLifeEventData* operator CLifeEventData *();
	bool operator<();
};

struct fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> {
private:
	a4 m_array[12];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SChunkEvent& at();
	SChunkEvent& at();
	SChunkEvent& operator[]();
	SChunkEvent& operator[]();
	SChunkEvent* begin();
	SChunkEvent* begin();
	SChunkEvent* end();
	SChunkEvent* end();
	reverse_iterator<CLifeEventDataManager::SChunkEvent *> rbegin();
	reverse_iterator<const CLifeEventDataManager::SChunkEvent *> rbegin();
	reverse_iterator<CLifeEventDataManager::SChunkEvent *> rend();
	reverse_iterator<const CLifeEventDataManager::SChunkEvent *> rend();
	SChunkEvent& front();
	SChunkEvent& front();
	SChunkEvent& back();
	SChunkEvent& back();
	void push_back();
	void pop_back();
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SChunkEvent* erase();
	SChunkEvent* erase();
	void clear();
	SChunkEvent* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SChunkEvent* typed_array();
	SChunkEvent* typed_array();
	SChunkEvent* indexed_pointer();
	SChunkEvent* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CLifeEventDataManager : IChunkDataManager, IChunkDataCoordinator {
private:
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> m_lifeEventData;
	EMS_MissionID m_loadingLifeEvent;
	EMS_MissionID m_eUnloadingLifeEvent;
	bool m_bInitialised;
	fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy> m_resident;
	time m_base_time;
	HamsterRandomClass m_rRandom;
	bool m_floatingResident;
	SpooledEntryID m_floatingID;
	bool m_floatingRequested;
	
public:
	CLifeEventDataManager& operator=();
	CLifeEventDataManager();
	CLifeEventDataManager();
	/* vtable[1] */ virtual CLifeEventDataManager(CLifeEventDataManager*, int, void);
	void EndAllLifeEvents();
	void EndLifeEvent(EMS_MissionID eID, bool restarting);
	bool ReLoadLifeEvent(EMS_MissionID eID, bool bRemoveInstances, bool endLifeEvent);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
	void Step();
	void Draw(CAutoPtr<IViewport_Draw,int> pViewport);
	void Initialise();
	bool InitialiseEvent(EMS_MissionID eID);
	bool EventInitialised(EMS_MissionID eID);
	bool Initialised();
	uint32 GetNumLifeEvents();
	CAutoPtr<CLifeEventData,int> GetLifeEventData(uint index);
	CAutoPtr<CLifeEventData,int> GetLifeEvent(EMS_MissionID ID);
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID(uint16_t pendingLoadEntryID);
	/* vtable[2] */ virtual void CancelNominatedRelease(uint16_t pendingLoadEntryID, uint16_t nominatedEntryID);
	/* vtable[3] */ virtual void NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID);
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t entryID, ESpoolPriority priority);
	/* vtable[6] */ virtual void SetEntityPriority(uint16_t entryID, ESpoolPriority priority);
	/* vtable[7] */ virtual void ResetPreferredCycle();
};

extern int LIFE_SYSTEM_SMALL_CAGE_SIZE;
extern int LIFE_SYSTEM_MEDIUM_CAGE_SIZE;
extern int LIFE_SYSTEM_LARGE_CAGE_SIZE;
extern int LIFE_SYSTEM_SMALL_ACTOR_CAGE_SIZE;
extern int LIFE_SYSTEM_MEDIUM_ACTOR_CAGE_SIZE;
extern int LIFE_SYSTEM_LARGE_ACTOR_CAGE_SIZE;
extern int LIFE_SYSTEM_CHARACTER_INSTANCE_CAGE_SIZE;
extern int LIFE_SYSTEM_VEHICLE_INSTANCE_CAGE_SIZE;
extern int LIFE_SYSTEM_SMALL_INSTANCE_CAGE_SIZE;
extern int MAX_PLAYERS;
extern __vtbl_ptr_type CLifeEventDataManager::IChunkDataCoordinator virtual table[9];
extern __vtbl_ptr_type CLifeEventDataManager virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CLifeEventDataManager,ESingletonType_LifeEventDataManager,ECageType_End> singleton_lifeEventDataManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

void CLifeEventDataManager::~CLifeEventDataManager(int __in_chrg);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void void hamster::DeleteSingletonObjectVar<CLifeEntityManager>(ESingletonType eSingletonType);
void void hamster::SHamsterDelete::operator()<CLifeEventData>(CLifeEventData *pPointer);
SpooledEntryID* unsigned short * find<unsigned short *, unsigned short>(SpooledEntryID *__first, SpooledEntryID *__last, short unsigned int &__val);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeEventDataManager, CLifeEventDataManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventDataManager.cppxyaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFEEVENTDATAMANAGER_H
