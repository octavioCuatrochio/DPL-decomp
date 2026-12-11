// STATUS: NOT STARTED

#include "AttractorManager.h"

struct SHamsterObject_OnHeap<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager> {
	SHamsterObject_OnHeap<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager>,hamster::SHamsterObject_InCage<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager,ECageType_End> > : SHamsterObject_OnHeap<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager> {
};

struct CHamsterObject<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager>,hamster::SHamsterObject_InCage<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager,ECageType_End> > {
};

struct CSingleton<AttractorManager,ESingletonType_AttractorManager,ECageType_End> : CHamsterObject<AttractorManager,hamster::ESingletonType,ESingletonType_AttractorManager,AttractorManager,ECageType_End> {
};

struct SHamsterObject_OnHeap<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager> {
	SHamsterObject_OnHeap<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager>,hamster::SHamsterObject_InCage<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager,ECageType_End> > : SHamsterObject_OnHeap<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager> {
};

struct CHamsterObject<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager>,hamster::SHamsterObject_InCage<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager,ECageType_End> > {
};

struct CSingleton<AttractorSuperRegionDataManager,ESingletonType_AttractorSuperRegionDataManager,ECageType_End> : CHamsterObject<AttractorSuperRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorSuperRegionDataManager,AttractorSuperRegionDataManager,ECageType_End> {
};

struct SHamsterObject_OnHeap<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager> {
	SHamsterObject_OnHeap<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager>,hamster::SHamsterObject_InCage<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager,ECageType_End> > : SHamsterObject_OnHeap<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager> {
};

struct CHamsterObject<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager>,hamster::SHamsterObject_InCage<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager,ECageType_End> > {
};

struct CSingleton<AttractorRegionDataManager,ESingletonType_AttractorRegionDataManager,ECageType_End> : CHamsterObject<AttractorRegionDataManager,hamster::ESingletonType,ESingletonType_AttractorRegionDataManager,AttractorRegionDataManager,ECageType_End> {
};

CSingleton<AttractorManager,ESingletonType_AttractorManager,ECageType_End> singleton_AttractorManager;
CSingleton<AttractorSuperRegionDataManager,ESingletonType_AttractorSuperRegionDataManager,ECageType_End> singleton_AttractorSuperRegionDataManager;
CSingleton<AttractorRegionDataManager,ESingletonType_AttractorRegionDataManager,ECageType_End> singleton_AttractorRegionDataManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type AttractorRegionDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorRegionDataManager::~AttractorRegionDataManager,
		/* .__delta2 = */ -30880
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorRegionDataManager::CreateModule,
		/* .__delta2 = */ -30832
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorRegionDataManager::DeleteModule,
		/* .__delta2 = */ -30792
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

__vtbl_ptr_type AttractorSuperRegionDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorSuperRegionDataManager::~AttractorSuperRegionDataManager,
		/* .__delta2 = */ -31008
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorSuperRegionDataManager::CreateModule,
		/* .__delta2 = */ -30960
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorSuperRegionDataManager::DeleteModule,
		/* .__delta2 = */ -30920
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

CAutoPtr<IChunkDataModule,int> AttractorManager::CreateSuperRegionModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
}

void AttractorManager::DeleteSuperRegionModule(CAutoPtr<IChunkDataModule,int> &piModule) {
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<AttractorSuperRegionDataModule,int> *from;
	size_t size;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IChunkDataModule,int> &r;
}

CAutoPtr<IChunkDataModule,int> AttractorManager::CreateRegionModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void AttractorManager::DeleteRegionModule(CAutoPtr<IChunkDataModule,int> &piModule) {
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<AttractorRegionDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IChunkDataModule,int> &r;
}

void AttractorManager::FindAttractors(Search &search, AccessorObjectBase &access) {
	CAutoPtr<AttractorRegionDataModule,int> *region;
	size_t index;
	CAutoPtr<AttractorRegionDataModule,int> *this;
	CAutoPtr<AttractorRegionDataModule,int> *this;
	float radius;
	MAreal result;
	MAreal result;
	CAutoPtr<AttractorRegionDataModule,int> *this;
}

CAutoPtr<AttractorSuperRegionDataModule,int>* hamster::CAutoPtr<AttractorSuperRegionDataModule, int> * find<hamster::CAutoPtr<AttractorSuperRegionDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<AttractorSuperRegionDataModule,int> *__first, CAutoPtr<AttractorSuperRegionDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<AttractorSuperRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorSuperRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorSuperRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorSuperRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorSuperRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorSuperRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorSuperRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

CAutoPtr<AttractorRegionDataModule,int>* hamster::CAutoPtr<AttractorRegionDataModule, int> * find<hamster::CAutoPtr<AttractorRegionDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<AttractorRegionDataModule,int> *__first, CAutoPtr<AttractorRegionDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<AttractorRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<AttractorRegionDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

void attractor::DynamicMap::~DynamicMap(int __in_chrg) {
	Store<SAttractorParkedPed,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorEnvironmentLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorSoundVolume,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorGarageDisplayPosition,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorGunEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorCharacterSnapToLocation,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorCollectable,200> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IStore *this;
	IInterface *this;
	Store<SAttractorVolumeParticleEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorParticleEffect,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorSound,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorTrafficLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorStreetLight,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorTree,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorAntiParking,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorParkedVehicle,0> *this;
	IStore *this;
	IInterface *this;
	Store<SAttractorNone,0> *this;
	IStore *this;
	IInterface *this;
	segmented_list<256,fuz::fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> > *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list<attractor::dynamic_map::Element,1000,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void AttractorManager::Initialise() {
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool AttractorManager::GetModelAttractors(PI_MODEL_HANDLE model_handle, const_iterator_var &begin, const_iterator_var &end) {
	CAutoPtr<AttractorSuperRegionDataModule,int> *sr;
	size_t index;
	CAutoPtr<AttractorSuperRegionDataModule,int> *this;
	CAutoPtr<AttractorSuperRegionDataModule,int> *this;
	unsigned int nContainerID;
	CAutoPtr<AttractorSuperRegionDataModule,int> *this;
}

void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer) {
	ECageType eCage;
	IChunkDataModule *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<AttractorManager, AttractorManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<AttractorSuperRegionDataManager, AttractorSuperRegionDataManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<AttractorRegionDataManager, AttractorRegionDataManager>::Create() {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void AttractorSuperRegionDataManager::~AttractorSuperRegionDataManager(int __in_chrg) {
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> AttractorSuperRegionDataManager::CreateModule() {}

void AttractorSuperRegionDataManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule) {}

void AttractorRegionDataManager::~AttractorRegionDataManager(int __in_chrg) {
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> AttractorRegionDataManager::CreateModule() {}

void AttractorRegionDataManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule) {}

void _GLOBAL_$I$z__Projects_Driver4_Attractor_AttractorManager.cppaJaaaa() {}
