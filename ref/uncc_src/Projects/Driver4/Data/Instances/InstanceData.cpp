// STATUS: NOT STARTED

#include "InstanceData.h"

struct SHamsterObject_OnHeap<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule> {
	SHamsterObject_OnHeap<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule>,hamster::SHamsterObject_InCage<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule,ECageType_End> > : SHamsterObject_OnHeap<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule> {
};

struct CHamsterObject<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule>,hamster::SHamsterObject_InCage<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule,ECageType_End> > {
};

struct CFactory<InstanceDataModule,EFactoryType_InstanceDataModule,ECageType_End> : CHamsterObject<InstanceDataModule,hamster::EFactoryType,EFactoryType_InstanceDataModule,InstanceDataModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager> {
	SHamsterObject_OnHeap<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager>,hamster::SHamsterObject_InCage<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager,ECageType_End> > : SHamsterObject_OnHeap<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager> {
};

struct CHamsterObject<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager>,hamster::SHamsterObject_InCage<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager,ECageType_End> > {
};

struct CSingleton<InstanceDataManager,ESingletonType_InstanceDataManager,ECageType_End> : CHamsterObject<InstanceDataManager,hamster::ESingletonType,ESingletonType_InstanceDataManager,InstanceDataManager,ECageType_End> {
};

__vtbl_ptr_type InstanceDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InstanceDataModule::RegisterData,
		/* .__delta2 = */ -4328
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
		/* .__pfn = */ &InstanceDataModule::UnRegisterData,
		/* .__delta2 = */ -4104
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InstanceDataModule::AreYouDoneYet,
		/* .__delta2 = */ -26704
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InstanceDataModule::GetChunkID,
		/* .__delta2 = */ -26696
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InstanceDataModule::~InstanceDataModule,
		/* .__delta2 = */ -26768
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<InstanceDataModule,EFactoryType_InstanceDataModule,ECageType_End> factory_InstanceDataModule;
CSingleton<InstanceDataManager,ESingletonType_InstanceDataManager,ECageType_End> singleton_InstanceDataManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

void InstanceDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	void *data;
	InstanceDataModule *pToCopy;
	InstanceDataModule *from;
	InstanceDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void InstanceDataModule::UnRegisterData() {
	InstanceDataModule *pToCopy;
	InstanceDataModule *from;
	InstanceDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void InstanceDataModule::~InstanceDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

InstanceDataModule* InstanceDataModule::InstanceDataModule() {
	IChunkDataModule *this;
}

bool InstanceDataModule::HasData() {}

RegionId InstanceDataModule::GetRegionId() {}

InstanceDataHeader* InstanceDataModule::GetInstanceData() {}

bool InstanceDataModule::AreYouDoneYet() {}

uint32_t InstanceDataModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<InstanceDataModule, InstanceDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<InstanceDataManager, InstanceDataManager>::Create() {}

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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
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

void _GLOBAL_$I$z__Projects_Driver4_Data_Instances_InstanceData.cppuDaaaa() {}
