// STATUS: NOT STARTED

#include "SuperRegionPhysicsData.h"

struct SHamsterObject_OnHeap<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule> {
	SHamsterObject_OnHeap<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule>,hamster::SHamsterObject_InCage<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule,ECageType_End> > : SHamsterObject_OnHeap<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule> {
};

struct CHamsterObject<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule>,hamster::SHamsterObject_InCage<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule,ECageType_End> > {
};

struct CFactory<SuperRegionPhysicsDataModule,EFactoryType_SuperRegionPhysicsDataModule,ECageType_End> : CHamsterObject<SuperRegionPhysicsDataModule,hamster::EFactoryType,EFactoryType_SuperRegionPhysicsDataModule,SuperRegionPhysicsDataModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager> {
	SHamsterObject_OnHeap<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager>,hamster::SHamsterObject_InCage<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager,ECageType_End> > : SHamsterObject_OnHeap<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager> {
};

struct CHamsterObject<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager>,hamster::SHamsterObject_InCage<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager,ECageType_End> > {
};

struct CSingleton<SuperRegionPhysicsDataManager,ESingletonType_SuperRegionPhysicsDataManager,ECageType_End> : CHamsterObject<SuperRegionPhysicsDataManager,hamster::ESingletonType,ESingletonType_SuperRegionPhysicsDataManager,SuperRegionPhysicsDataManager,ECageType_End> {
};

__vtbl_ptr_type SuperRegionPhysicsDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SuperRegionPhysicsDataModule::RegisterData,
		/* .__delta2 = */ -4872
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
		/* .__pfn = */ &SuperRegionPhysicsDataModule::UnRegisterData,
		/* .__delta2 = */ -4624
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SuperRegionPhysicsDataModule::AreYouDoneYet,
		/* .__delta2 = */ -27704
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SuperRegionPhysicsDataModule::GetChunkID,
		/* .__delta2 = */ -27696
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SuperRegionPhysicsDataModule::~SuperRegionPhysicsDataModule,
		/* .__delta2 = */ -27776
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<SuperRegionPhysicsDataModule,EFactoryType_SuperRegionPhysicsDataModule,ECageType_End> factory_SuperRegionPhysicsDataModule;
CSingleton<SuperRegionPhysicsDataManager,ESingletonType_SuperRegionPhysicsDataManager,ECageType_End> singleton_SuperRegionPhysicsDataManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type SuperRegionPhysicsDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SuperRegionPhysicsDataManager::~SuperRegionPhysicsDataManager,
		/* .__delta2 = */ -26952
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::CreateModule,
		/* .__delta2 = */ -27576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::DeleteModule,
		/* .__delta2 = */ -27248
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

void SuperRegionPhysicsDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	SuperRegionPhysicsDataModule *pToCopy;
	SuperRegionPhysicsDataModule *from;
	SuperRegionPhysicsDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void SuperRegionPhysicsDataModule::UnRegisterData() {
	SuperRegionPhysicsDataModule *pToCopy;
	SuperRegionPhysicsDataModule *from;
	SuperRegionPhysicsDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void SuperRegionPhysicsDataModule::~SuperRegionPhysicsDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

SuperRegionPhysicsDataModule* SuperRegionPhysicsDataModule::SuperRegionPhysicsDataModule() {
	IChunkDataModule *this;
}

bool SuperRegionPhysicsDataModule::HasData() {}

uint32_t SuperRegionPhysicsDataModule::GetContainerId() {}

MMmodelList* SuperRegionPhysicsDataModule::GetModelList() {}

bool SuperRegionPhysicsDataModule::AreYouDoneYet() {}

uint32_t SuperRegionPhysicsDataModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<SuperRegionPhysicsDataModule, SuperRegionPhysicsDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<SuperRegionPhysicsDataManager, SuperRegionPhysicsDataManager>::Create() {}

CAutoPtr<IChunkDataModule,int> DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::CreateModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
}

CAutoPtr<SuperRegionPhysicsDataModule,int>* hamster::CAutoPtr<SuperRegionPhysicsDataModule, int> * find<hamster::CAutoPtr<SuperRegionPhysicsDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<SuperRegionPhysicsDataModule,int> *__first, CAutoPtr<SuperRegionPhysicsDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<SuperRegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SuperRegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SuperRegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SuperRegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SuperRegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SuperRegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SuperRegionPhysicsDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void DataManagerBase<SuperRegionPhysicsDataModule, 5, 45>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<SuperRegionPhysicsDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<SuperRegionPhysicsDataModule,int> *from;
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

void SuperRegionPhysicsDataManager::~SuperRegionPhysicsDataManager(int __in_chrg) {
	size_t size;
	DataManagerBase<SuperRegionPhysicsDataModule,5,EFactoryType_SuperRegionPhysicsDataModule> *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Physics_SuperRegionPhysicsData.cppeMaaaa() {}
