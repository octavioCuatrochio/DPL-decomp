// STATUS: NOT STARTED

#include "PropData.h"

struct SHamsterObject_OnHeap<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule> {
	SHamsterObject_OnHeap<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule>,hamster::SHamsterObject_InCage<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule,ECageType_End> > : SHamsterObject_OnHeap<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule> {
};

struct CHamsterObject<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule>,hamster::SHamsterObject_InCage<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule,ECageType_End> > {
};

struct CFactory<PropDataModule,EFactoryType_PropDataModule,ECageType_End> : CHamsterObject<PropDataModule,hamster::EFactoryType,EFactoryType_PropDataModule,PropDataModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager> {
	SHamsterObject_OnHeap<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager>,hamster::SHamsterObject_InCage<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager,ECageType_End> > : SHamsterObject_OnHeap<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager> {
};

struct CHamsterObject<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager>,hamster::SHamsterObject_InCage<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager,ECageType_End> > {
};

struct CSingleton<PropDataManager,ESingletonType_PropDataManager,ECageType_End> : CHamsterObject<PropDataManager,hamster::ESingletonType,ESingletonType_PropDataManager,PropDataManager,ECageType_End> {
};

__vtbl_ptr_type PropDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PropDataModule::RegisterData,
		/* .__delta2 = */ -2400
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
		/* .__pfn = */ &PropDataModule::UnRegisterData,
		/* .__delta2 = */ -2152
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PropDataModule::AreYouDoneYet,
		/* .__delta2 = */ -23952
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PropDataModule::GetChunkID,
		/* .__delta2 = */ -23944
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PropDataModule::~PropDataModule,
		/* .__delta2 = */ -24000
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<PropDataModule,EFactoryType_PropDataModule,ECageType_End> factory_PropDataModule;
CSingleton<PropDataManager,ESingletonType_PropDataManager,ECageType_End> singleton_PropDataManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

void PropDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	PropDataModule *pToCopy;
	PropDataModule *from;
	PropDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void PropDataModule::UnRegisterData() {
	PropDataModule *pToCopy;
	PropDataModule *from;
	PropDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

SPropData* prop::SPropData * __lower_bound<prop::SPropData *, PI_MATERIAL_HANDLE, int>(SPropData *__first, SPropData *__last, PI_MATERIAL_HANDLE &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	PI_MODEL_HANDLE &rhs;
	unsigned int nContainerID;
	unsigned int nId;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void PropDataModule::~PropDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

PropDataModule* PropDataModule::PropDataModule() {
	IChunkDataModule *this;
}

bool PropDataModule::AreYouDoneYet() {}

uint32_t PropDataModule::GetChunkID() {}

bool PropDataModule::HasData() {}

uint32_t PropDataModule::GetContainerId() {}

bool PropDataModule::GetPropData(PI_MODEL_HANDLE model_handle, CPropData &prop_data) {
	SPropData *first;
	SPropData *last;
	SPropData *prop;
	SPropData *__last;
	unsigned int nContainerID;
	unsigned int nId;
}

creator_function_return_type hamster::CHamsterObjectCreator<PropDataModule, PropDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<PropDataManager, PropDataManager>::Create() {}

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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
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

void _GLOBAL_$I$z__Projects_Driver4_Data_Props_PropData.cppvzaaaa() {}
