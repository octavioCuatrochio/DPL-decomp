// STATUS: NOT STARTED

#include "RegionPhysicsData.h"

struct SHamsterObject_OnHeap<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule> {
	SHamsterObject_OnHeap<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule>,hamster::SHamsterObject_InCage<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule,ECageType_End> > : SHamsterObject_OnHeap<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule> {
};

struct CHamsterObject<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule>,hamster::SHamsterObject_InCage<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule,ECageType_End> > {
};

struct CFactory<RegionPhysicsDataModule,EFactoryType_RegionPhysicsDataModule,ECageType_End> : CHamsterObject<RegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_RegionPhysicsDataModule,RegionPhysicsDataModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager> {
	SHamsterObject_OnHeap<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager>,hamster::SHamsterObject_InCage<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager,ECageType_End> > : SHamsterObject_OnHeap<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager> {
};

struct CHamsterObject<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager>,hamster::SHamsterObject_InCage<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager,ECageType_End> > {
};

struct CSingleton<RegionPhysicsDataManager,ESingletonType_RegionPhysicsDataManager,ECageType_End> : CHamsterObject<RegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_RegionPhysicsDataManager,RegionPhysicsDataManager,ECageType_End> {
};

__vtbl_ptr_type RegionPhysicsDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &RegionPhysicsDataModule::RegisterData,
		/* .__delta2 = */ -5440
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
		/* .__pfn = */ &RegionPhysicsDataModule::UnRegisterData,
		/* .__delta2 = */ -5136
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &RegionPhysicsDataModule::AreYouDoneYet,
		/* .__delta2 = */ -28760
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &RegionPhysicsDataModule::GetChunkID,
		/* .__delta2 = */ -28752
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &RegionPhysicsDataModule::~RegionPhysicsDataModule,
		/* .__delta2 = */ -28832
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<RegionPhysicsDataModule,EFactoryType_RegionPhysicsDataModule,ECageType_End> factory_RegionPhysicsDataModule;
CSingleton<RegionPhysicsDataManager,ESingletonType_RegionPhysicsDataManager,ECageType_End> singleton_RegionPhysicsDataManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type RegionPhysicsDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &RegionPhysicsDataManager::~RegionPhysicsDataManager,
		/* .__delta2 = */ -27960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<RegionPhysicsDataModule, 14, 46>::CreateModule,
		/* .__delta2 = */ -28632
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<RegionPhysicsDataModule, 14, 46>::DeleteModule,
		/* .__delta2 = */ -28304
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

void RegionPhysicsDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	RegionPhysicsDataModule *pToCopy;
	RegionPhysicsDataModule *from;
	RegionPhysicsDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void RegionPhysicsDataModule::UnRegisterData() {
	RegionPhysicsDataModule *pToCopy;
	RegionPhysicsDataModule *from;
	RegionPhysicsDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void RegionPhysicsDataModule::~RegionPhysicsDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

RegionPhysicsDataModule* RegionPhysicsDataModule::RegionPhysicsDataModule() {
	IChunkDataModule *this;
}

bool RegionPhysicsDataModule::HasData() {}

RegionId RegionPhysicsDataModule::GetRegionId() {}

BPstatics* RegionPhysicsDataModule::GetBroadphaseData() {}

bool RegionPhysicsDataModule::AreYouDoneYet() {}

uint32_t RegionPhysicsDataModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<RegionPhysicsDataModule, RegionPhysicsDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<RegionPhysicsDataManager, RegionPhysicsDataManager>::Create() {}

CAutoPtr<IChunkDataModule,int> DataManagerBase<RegionPhysicsDataModule, 14, 46>::CreateModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	size_t index;
}

CAutoPtr<RegionPhysicsDataModule,int>* hamster::CAutoPtr<RegionPhysicsDataModule, int> * find<hamster::CAutoPtr<RegionPhysicsDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<RegionPhysicsDataModule,int> *__first, CAutoPtr<RegionPhysicsDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<RegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<RegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<RegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<RegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<RegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<RegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<RegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void DataManagerBase<RegionPhysicsDataModule, 14, 46>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<RegionPhysicsDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<RegionPhysicsDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void RegionPhysicsDataManager::~RegionPhysicsDataManager(int __in_chrg) {
	size_t size;
	DataManagerBase<RegionPhysicsDataModule,14,EFactoryType_RegionPhysicsDataModule> *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Physics_RegionPhysicsData.cppfMaaaa() {}
