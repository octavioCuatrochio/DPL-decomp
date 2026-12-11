// STATUS: NOT STARTED

#include "TerrainData.h"

struct SHamsterObject_OnHeap<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule> {
	SHamsterObject_OnHeap<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule>,hamster::SHamsterObject_InCage<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule,ECageType_End> > : SHamsterObject_OnHeap<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule> {
};

struct CHamsterObject<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule>,hamster::SHamsterObject_InCage<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule,ECageType_End> > {
};

struct CFactory<TerrainDataModule,EFactoryType_TerrainDataModule,ECageType_End> : CHamsterObject<TerrainDataModule,hamster::EFactoryType,EFactoryType_TerrainDataModule,TerrainDataModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager> {
	SHamsterObject_OnHeap<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager>,hamster::SHamsterObject_InCage<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager,ECageType_End> > : SHamsterObject_OnHeap<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager> {
};

struct CHamsterObject<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager>,hamster::SHamsterObject_InCage<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager,ECageType_End> > {
};

struct CSingleton<TerrainDataManager,ESingletonType_TerrainDataManager,ECageType_End> : CHamsterObject<TerrainDataManager,hamster::ESingletonType,ESingletonType_TerrainDataManager,TerrainDataManager,ECageType_End> {
};

__vtbl_ptr_type TerrainDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &TerrainDataModule::RegisterData,
		/* .__delta2 = */ -3840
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
		/* .__pfn = */ &TerrainDataModule::UnRegisterData,
		/* .__delta2 = */ -3624
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &TerrainDataModule::AreYouDoneYet,
		/* .__delta2 = */ -25712
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &TerrainDataModule::GetChunkID,
		/* .__delta2 = */ -25704
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &TerrainDataModule::~TerrainDataModule,
		/* .__delta2 = */ -25768
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<TerrainDataModule,EFactoryType_TerrainDataModule,ECageType_End> factory_TerrainDataModule;
CSingleton<TerrainDataManager,ESingletonType_TerrainDataManager,ECageType_End> singleton_TerrainDataManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

void TerrainDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	void *data;
	TerrainDataModule *pToCopy;
	TerrainDataModule *from;
	TerrainDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void TerrainDataModule::UnRegisterData() {
	TerrainDataModule *pToCopy;
	TerrainDataModule *from;
	TerrainDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void TerrainDataModule::~TerrainDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

bool TerrainDataModule::HasData() {}

CTerrainHeightData& TerrainDataModule::GetTerrainData() {}

bool TerrainDataModule::AreYouDoneYet() {}

uint32_t TerrainDataModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<TerrainDataModule, TerrainDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<TerrainDataManager, TerrainDataManager>::Create() {}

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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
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

void _GLOBAL_$I$z__Projects_Driver4_Data_Terrain_TerrainData.cppOCaaaa() {}
