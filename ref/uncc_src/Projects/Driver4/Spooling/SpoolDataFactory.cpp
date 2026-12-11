// STATUS: NOT STARTED

#include "SpoolDataFactory.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9746;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory> {
	SHamsterObject_OnHeap<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory>,hamster::SHamsterObject_InCage<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory,ECageType_End> > : SHamsterObject_OnHeap<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory> {
};

struct CHamsterObject<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory>,hamster::SHamsterObject_InCage<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory,ECageType_End> > {
};

struct CSingleton<SpoolDataFactory,ESingletonType_SpoolDataFactory,ECageType_End> : CHamsterObject<SpoolDataFactory,hamster::ESingletonType,ESingletonType_SpoolDataFactory,SpoolDataFactory,ECageType_End> {
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<IChunkDataModule,int>& operator*();
	CAutoPtr<IChunkDataModule,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

__vtbl_ptr_type PropDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PropDataManager::~PropDataManager,
		/* .__delta2 = */ -23184
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<PropDataModule, 6, 51>::CreateModule,
		/* .__delta2 = */ -23808
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<PropDataModule, 6, 51>::DeleteModule,
		/* .__delta2 = */ -23480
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

__vtbl_ptr_type AnimatedObjectDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AnimatedObjectDataManager::~AnimatedObjectDataManager,
		/* .__delta2 = */ -21104
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<AnimatedObjectDataModule, 5, 50>::CreateModule,
		/* .__delta2 = */ -21728
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<AnimatedObjectDataModule, 5, 50>::DeleteModule,
		/* .__delta2 = */ -21400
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

__vtbl_ptr_type TerrainDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &TerrainDataManager::~TerrainDataManager,
		/* .__delta2 = */ -24960
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<TerrainDataModule, 9, 48>::CreateModule,
		/* .__delta2 = */ -25584
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<TerrainDataModule, 9, 48>::DeleteModule,
		/* .__delta2 = */ -25256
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

__vtbl_ptr_type InstanceDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InstanceDataManager::~InstanceDataManager,
		/* .__delta2 = */ -25952
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<InstanceDataModule, 14, 47>::CreateModule,
		/* .__delta2 = */ -26576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DataManagerBase<InstanceDataModule, 14, 47>::DeleteModule,
		/* .__delta2 = */ -26248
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

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<SpoolDataFactory,ESingletonType_SpoolDataFactory,ECageType_End> singleton_spoolDataFactory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

void SpoolDataFactory::~SpoolDataFactory(int __in_chrg) {
	uint32 n;
	uint32 n;
	uint32 n;
}

CAutoPtr<SpoolDataFactory,int> SpoolDataFactory::Initialise() {
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	SpoolDataFactory *pToCopy;
	SpoolDataFactory *from;
	SpoolDataFactory *p;
	SpoolDataFactory *from;
}

CAutoPtr<IChunkBuffer,int> SpoolDataFactory::CreateChunkBuffer(ESpoolType eSpoolType, size_t buffer_size) {
	creator_function_return_type p;
}

CAutoPtr<IChunkBuffer,int> SpoolDataFactory::CreateChunkerSpoolBuffer(SpooledPackageType package, CAutoPtr<IChunkDataManager,int> spoolLoader, size_t buffer_size) {
	creator_function_return_type p;
	size_t numDataManagers;
	size_t numDataManagers;
	size_t numDataManagers;
	size_t numDataManagers;
	size_t numDataManagers;
}

void VehicleDataManagerBase<IChunkDataManager, 1, IChunkDataModule>::~VehicleDataManagerBase(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IChunkDataManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void VehicleDataManagerBase<IChunkDataManager, 12, IChunkDataModule>::~VehicleDataManagerBase(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IChunkDataModule,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IChunkDataManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::~fixed_map(int __in_chrg) {
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,void *>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,void *>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void TerrainDataManager::~TerrainDataManager(int __in_chrg) {
	size_t size;
	DataManagerBase<TerrainDataModule,9,EFactoryType_TerrainDataModule> *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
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

void InstanceDataManager::~InstanceDataManager(int __in_chrg) {
	size_t size;
	DataManagerBase<InstanceDataModule,14,EFactoryType_InstanceDataModule> *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void PropDataManager::~PropDataManager(int __in_chrg) {
	size_t size;
	DataManagerBase<PropDataModule,6,EFactoryType_PropDataModule> *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void AnimatedObjectDataManager::~AnimatedObjectDataManager(int __in_chrg) {
	size_t size;
	DataManagerBase<AnimatedObjectDataModule,5,EFactoryType_AnimatedObjectDataModule> *this;
	int __in_chrg;
	size_t size;
	int __in_chrg;
	IChunkDataManager *this;
	IInterface *this;
	int __in_chrg;
}

void void hamster::SHamsterDelete::operator()<SceneDataManager>(SceneDataManager *pPointer) {
	ECageType eCage;
	SceneDataManager *ptr;
	ECageType eCage;
	SceneDataManager *this;
	size_t size;
	DataObservee<1> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	size_t size;
	SceneDataManager *this;
	size_t size;
	DataObservee<1> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,1,ri::fuz_container_failure_policy> *this;
	size_t size;
}

CAutoPtr<IChunkDataModule,int> DataManagerBase<PropDataModule, 6, 51>::CreateModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy> *this;
	size_t index;
}

CAutoPtr<PropDataModule,int>* hamster::CAutoPtr<PropDataModule, int> * find<hamster::CAutoPtr<PropDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<PropDataModule,int> *__first, CAutoPtr<PropDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<PropDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<PropDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<PropDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<PropDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<PropDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<PropDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<PropDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void DataManagerBase<PropDataModule, 6, 51>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PropDataModule,int>,6,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<PropDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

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

CAutoPtr<IChunkDataModule,int> DataManagerBase<AnimatedObjectDataModule, 5, 50>::CreateModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
}

CAutoPtr<AnimatedObjectDataModule,int>* hamster::CAutoPtr<AnimatedObjectDataModule, int> * find<hamster::CAutoPtr<AnimatedObjectDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<AnimatedObjectDataModule,int> *__first, CAutoPtr<AnimatedObjectDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<AnimatedObjectDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AnimatedObjectDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AnimatedObjectDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AnimatedObjectDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AnimatedObjectDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AnimatedObjectDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AnimatedObjectDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void DataManagerBase<AnimatedObjectDataModule, 5, 50>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<AnimatedObjectDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<AnimatedObjectDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

CAutoPtr<IChunkDataModule,int> DataManagerBase<TerrainDataModule, 9, 48>::CreateModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	size_t index;
}

CAutoPtr<TerrainDataModule,int>* hamster::CAutoPtr<TerrainDataModule, int> * find<hamster::CAutoPtr<TerrainDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<TerrainDataModule,int> *__first, CAutoPtr<TerrainDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<TerrainDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<TerrainDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<TerrainDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<TerrainDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<TerrainDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<TerrainDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<TerrainDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void DataManagerBase<TerrainDataModule, 9, 48>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<TerrainDataModule,int>,9,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<TerrainDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

CAutoPtr<IChunkDataModule,int> DataManagerBase<InstanceDataModule, 14, 47>::CreateModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	size_t index;
}

CAutoPtr<InstanceDataModule,int>* hamster::CAutoPtr<InstanceDataModule, int> * find<hamster::CAutoPtr<InstanceDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<InstanceDataModule,int> *__first, CAutoPtr<InstanceDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<InstanceDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<InstanceDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<InstanceDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<InstanceDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<InstanceDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<InstanceDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<InstanceDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void DataManagerBase<InstanceDataModule, 14, 47>::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<InstanceDataModule,int>,14,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<InstanceDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	CAutoPtr<IChunkDataModule,int> &r;
	IChunkDataModule *pPointer;
	ECageType eCage;
	ECageType eCage;
	IChunkDataModule *ptr;
}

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

SpoolDataFactory* SpoolDataFactory::SpoolDataFactory() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void SpoolDataFactory::DeleteObject(CAutoPtr<const IChunkBuffer,int> &rpiChunkBuffer) {
	SHamsterDelete d;
}

void void hamster::DeleteSingletonObjectVar<SpooledSoundManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	SpooledSoundManager *p;
	SpooledSoundManager *pPointer;
	ECageType eCage;
	SpooledSoundManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IChunkDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IChunkDataManager *p;
	IChunkDataManager *pPointer;
	ECageType eCage;
	IChunkDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CVSCTManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CVSCTManager *p;
	CVSCTManager *pPointer;
	ECageType eCage;
	CVSCTManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CVO3Manager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CVO3Manager *p;
	CVO3Manager *pPointer;
	ECageType eCage;
	CVO3Manager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IVehicleSpecificationManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IVehicleSpecificationManager *p;
	IVehicleSpecificationManager *pPointer;
	ECageType eCage;
	IVehicleSpecificationManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<InteriorSceneDataReceiver>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	InteriorSceneDataReceiver *p;
	InteriorSceneDataReceiver *pPointer;
	ECageType eCage;
	InteriorSceneDataReceiver *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<TerrainDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	TerrainDataManager *p;
	TerrainDataManager *pPointer;
	ECageType eCage;
	TerrainDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<ICopRoutefindMap>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	ICopRoutefindMap *p;
	ICopRoutefindMap *pPointer;
	ECageType eCage;
	ICopRoutefindMap *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IOccluderManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IOccluderManager *p;
	IOccluderManager *pPointer;
	ECageType eCage;
	IOccluderManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<AttractorRegionDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	AttractorRegionDataManager *p;
	AttractorRegionDataManager *pPointer;
	ECageType eCage;
	AttractorRegionDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<ProjectedMeshDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	ProjectedMeshDataManager *p;
	ProjectedMeshDataManager *pPointer;
	ECageType eCage;
	ProjectedMeshDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IRoadData>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IRoadData *p;
	IRoadData *pPointer;
	ECageType eCage;
	IRoadData *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<AttractorSuperRegionDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	AttractorSuperRegionDataManager *p;
	AttractorSuperRegionDataManager *pPointer;
	ECageType eCage;
	AttractorSuperRegionDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<SuperRegionPhysicsDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	SuperRegionPhysicsDataManager *p;
	SuperRegionPhysicsDataManager *pPointer;
	ECageType eCage;
	SuperRegionPhysicsDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<RegionPhysicsDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	RegionPhysicsDataManager *p;
	RegionPhysicsDataManager *pPointer;
	ECageType eCage;
	RegionPhysicsDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<InstanceDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	InstanceDataManager *p;
	InstanceDataManager *pPointer;
	ECageType eCage;
	InstanceDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<PropDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	PropDataManager *p;
	PropDataManager *pPointer;
	ECageType eCage;
	PropDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<AnimatedObjectDataManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	AnimatedObjectDataManager *p;
	AnimatedObjectDataManager *pPointer;
	ECageType eCage;
	AnimatedObjectDataManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<SceneDataReceiver>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	SceneDataReceiver *p;
	SceneDataReceiver *pPointer;
	ECageType eCage;
	SceneDataReceiver *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CGadgetHandler>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CGadgetHandler *p;
	CGadgetHandler *pPointer;
	ECageType eCage;
	CGadgetHandler *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CWorldObjectReferencing>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CWorldObjectReferencing *p;
	CWorldObjectReferencing *pPointer;
	ECageType eCage;
	CWorldObjectReferencing *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<SceneDataManager>(ESingletonType eSingletonType) {
	void *&r;
	SceneDataManager *p;
	SHamsterDelete d;
}

creator_function_return_type hamster::CHamsterObjectCreator<SpoolDataFactory, SpoolDataFactory>::Create() {}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolDataFactory.cppkkbaaa() {}
