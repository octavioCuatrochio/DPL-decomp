// STATUS: NOT STARTED

#include "AnimatedObjectData.h"

struct SHamsterObject_OnHeap<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule> {
	SHamsterObject_OnHeap<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule>,hamster::SHamsterObject_InCage<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule,ECageType_End> > : SHamsterObject_OnHeap<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule> {
};

struct CHamsterObject<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule>,hamster::SHamsterObject_InCage<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule,ECageType_End> > {
};

struct CFactory<AnimatedObjectDataModule,EFactoryType_AnimatedObjectDataModule,ECageType_End> : CHamsterObject<AnimatedObjectDataModule,hamster::EFactoryType,EFactoryType_AnimatedObjectDataModule,AnimatedObjectDataModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager> {
	SHamsterObject_OnHeap<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager>,hamster::SHamsterObject_InCage<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager,ECageType_End> > : SHamsterObject_OnHeap<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager> {
};

struct CHamsterObject<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager>,hamster::SHamsterObject_InCage<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager,ECageType_End> > {
};

struct CSingleton<AnimatedObjectDataManager,ESingletonType_AnimatedObjectDataManager,ECageType_End> : CHamsterObject<AnimatedObjectDataManager,hamster::ESingletonType,ESingletonType_AnimatedObjectDataManager,AnimatedObjectDataManager,ECageType_End> {
};

__vtbl_ptr_type AnimatedObjectDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AnimatedObjectDataModule::RegisterData,
		/* .__delta2 = */ 12912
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
		/* .__pfn = */ &AnimatedObjectDataModule::UnRegisterData,
		/* .__delta2 = */ 13120
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AnimatedObjectDataModule::AreYouDoneYet,
		/* .__delta2 = */ -21872
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AnimatedObjectDataModule::GetChunkID,
		/* .__delta2 = */ -21864
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AnimatedObjectDataModule::~AnimatedObjectDataModule,
		/* .__delta2 = */ -21920
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<AnimatedObjectDataModule,EFactoryType_AnimatedObjectDataModule,ECageType_End> factory_AnimatedObjectDataModule;
CSingleton<AnimatedObjectDataManager,ESingletonType_AnimatedObjectDataManager,ECageType_End> singleton_AnimatedObjectDataManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

void AnimatedObjectDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	AnimatedObjectDataModule *pToCopy;
	AnimatedObjectDataModule *from;
	AnimatedObjectDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void AnimatedObjectDataModule::UnRegisterData() {
	AnimatedObjectDataModule *pToCopy;
	AnimatedObjectDataModule *from;
	AnimatedObjectDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

AnimData* anim_obj::AnimData * __lower_bound<anim_obj::AnimData *, PI_MATERIAL_HANDLE, int>(AnimData *__first, AnimData *__last, PI_MATERIAL_HANDLE &__val) {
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

void AnimatedObjectDataModule::~AnimatedObjectDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

AnimatedObjectDataModule* AnimatedObjectDataModule::AnimatedObjectDataModule() {
	IChunkDataModule *this;
}

bool AnimatedObjectDataModule::AreYouDoneYet() {}

uint32_t AnimatedObjectDataModule::GetChunkID() {}

bool AnimatedObjectDataModule::HasData() {}

uint32_t AnimatedObjectDataModule::GetContainerId() {}

AnimData* AnimatedObjectDataModule::GetAnimatedObjectData(PI_MODEL_HANDLE model_handle) {
	AnimData *first;
	AnimData *last;
	AnimData *animated_object;
	AnimData *__last;
	unsigned int nContainerID;
	unsigned int nId;
}

creator_function_return_type hamster::CHamsterObjectCreator<AnimatedObjectDataModule, AnimatedObjectDataModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<AnimatedObjectDataManager, AnimatedObjectDataManager>::Create() {}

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

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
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

void _GLOBAL_$I$z__Projects_Driver4_Data_AnimatedObjects_AnimatedObjectData.cpprEaaaa() {}
