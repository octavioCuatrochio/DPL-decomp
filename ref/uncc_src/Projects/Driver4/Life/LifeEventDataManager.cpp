// STATUS: NOT STARTED

#include "LifeEventDataManager.h"

struct SHamsterObject_OnHeap<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager> {
	SHamsterObject_OnHeap<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager>,hamster::SHamsterObject_InCage<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager,ECageType_End> > : SHamsterObject_OnHeap<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager> {
};

struct CHamsterObject<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager>,hamster::SHamsterObject_InCage<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager,ECageType_End> > {
};

struct CSingleton<CLifeEventDataManager,ESingletonType_LifeEventDataManager,ECageType_End> : CHamsterObject<CLifeEventDataManager,hamster::ESingletonType,ESingletonType_LifeEventDataManager,CLifeEventDataManager,ECageType_End> {
};

int LIFE_SYSTEM_SMALL_CAGE_SIZE = 1816;
int LIFE_SYSTEM_MEDIUM_CAGE_SIZE = 389;
int LIFE_SYSTEM_LARGE_CAGE_SIZE = 9;
int LIFE_SYSTEM_SMALL_ACTOR_CAGE_SIZE = 506;
int LIFE_SYSTEM_MEDIUM_ACTOR_CAGE_SIZE = 102;
int LIFE_SYSTEM_LARGE_ACTOR_CAGE_SIZE = 64;
int LIFE_SYSTEM_CHARACTER_INSTANCE_CAGE_SIZE = 64;
int LIFE_SYSTEM_VEHICLE_INSTANCE_CAGE_SIZE = 64;
int LIFE_SYSTEM_SMALL_INSTANCE_CAGE_SIZE = 196;
int MAX_PLAYERS = 1;

__vtbl_ptr_type CLifeEventDataManager::IChunkDataCoordinator virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::NominateReleaseEntryID,
		/* .__delta2 = */ 27264
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::CancelNominatedRelease,
		/* .__delta2 = */ 27272
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::NowUnregisteringData,
		/* .__delta2 = */ 27280
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::NowUnregisteringData,
		/* .__delta2 = */ 25528
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::RegistrationCompleted,
		/* .__delta2 = */ 27328
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::SetEntityPriority,
		/* .__delta2 = */ 27408
	},
	/* [7] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::ResetPreferredCycle,
		/* .__delta2 = */ 27416
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeEventDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::~CLifeEventDataManager,
		/* .__delta2 = */ 24552
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::CreateModule,
		/* .__delta2 = */ 24912
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeEventDataManager::DeleteModule,
		/* .__delta2 = */ 26768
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

CSingleton<CLifeEventDataManager,ESingletonType_LifeEventDataManager,ECageType_End> singleton_lifeEventDataManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

CLifeEventDataManager* CLifeEventDataManager::CLifeEventDataManager() {
	IChunkDataManager *this;
	IInterface *this;
}

void CLifeEventDataManager::~CLifeEventDataManager(int __in_chrg) {
	SChunkEvent *iterCurrent;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	SHamsterDelete d;
	size_t size;
	IChunkDataManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> CLifeEventDataManager::CreateModule() {
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	creator_function_return_type p;
}

void CLifeEventDataManager::Step() {
	SChunkEvent *iter_current;
	size_t index;
	SHamsterDelete d;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
}

void CLifeEventDataManager::NowUnregisteringData(uint16_t entryID) {
	fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	SpooledEntryID *from;
	size_t size;
}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

void CLifeEventDataManager::Initialise() {
	size_t size;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t i;
	uint32 t;
}

bool CLifeEventDataManager::InitialiseEvent(EMS_MissionID eID) {
	bool initialised;
	size_t size;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t i;
}

bool CLifeEventDataManager::EventInitialised(EMS_MissionID eID) {
	bool initialised;
	size_t size;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t i;
}

void CLifeEventDataManager::EndAllLifeEvents() {
	size_t size;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t i;
}

void CLifeEventDataManager::EndLifeEvent(EMS_MissionID eID, bool restarting) {
	size_t size;
	bool done;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t i;
}

bool CLifeEventDataManager::ReLoadLifeEvent(EMS_MissionID eID, bool bRemoveInstances, bool endLifeEvent) {
	bool reloaded;
	size_t size;
	bool done;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t i;
}

void CLifeEventDataManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	CAutoPtr<CLifeEventData,int> dataModule;
	SChunkEvent *iterCurrent;
	CAutoPtr<CLifeEventData,int> *this;
	IChunkDataModule *p;
	IChunkDataModule *p;
	CLifeEventData *result;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
}

void CLifeEventDataManager::Draw(CAutoPtr<IViewport_Draw,int> pViewport) {
	SChunkEvent *iter_current;
	size_t index;
}

uint32 CLifeEventDataManager::GetNumLifeEvents() {}

CAutoPtr<CLifeEventData,int> CLifeEventDataManager::GetLifeEventData(uint index) {
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeEventDataManager::SChunkEvent,4,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<CLifeEventData,int> CLifeEventDataManager::GetLifeEvent(EMS_MissionID ID) {
	uint i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

uint16_t CLifeEventDataManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID) {}

void CLifeEventDataManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, uint16_t nominatedEntryID) {}

void CLifeEventDataManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {}

void CLifeEventDataManager::RegistrationCompleted(uint16_t entryID, ESpoolPriority priority) {
	fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<short unsigned int,4,ri::fuz_container_failure_policy> *this;
}

void CLifeEventDataManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {}

void CLifeEventDataManager::ResetPreferredCycle() {}

bool CLifeEventDataManager::Initialised() {}

void void hamster::DeleteSingletonObjectVar<CLifeEntityManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CLifeEntityManager *p;
	CLifeEntityManager *pPointer;
	ECageType eCage;
	CLifeEntityManager *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CLifeEventData>(CLifeEventData *pPointer) {
	ECageType eCage;
	CLifeEventData *ptr;
	ECageType eCage;
}

SpooledEntryID* unsigned short * find<unsigned short *, unsigned short>(SpooledEntryID *__first, SpooledEntryID *__last, short unsigned int &__val) {
	ptrdiff_t __trip_count;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeEventDataManager, CLifeEventDataManager>::Create() {}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeEventDataManager.cppxyaaaa() {}
