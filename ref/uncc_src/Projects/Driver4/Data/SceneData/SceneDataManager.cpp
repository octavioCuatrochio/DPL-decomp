// STATUS: NOT STARTED

#include "SceneDataManager.h"

struct SHamsterObject_OnHeap<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager> {
	SHamsterObject_OnHeap<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager>,hamster::SHamsterObject_InCage<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager,ECageType_End> > : SHamsterObject_OnHeap<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager> {
};

struct CHamsterObject<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager>,hamster::SHamsterObject_InCage<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager,ECageType_End> > {
};

struct CSingleton<SceneDataManager,ESingletonType_SceneDataManager,ECageType_End> : CHamsterObject<SceneDataManager,hamster::ESingletonType,ESingletonType_SceneDataManager,SceneDataManager,ECageType_End> {
};

struct SHamsterObject_OnHeap<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver> {
	SHamsterObject_OnHeap<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver>,hamster::SHamsterObject_InCage<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver,ECageType_End> > : SHamsterObject_OnHeap<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver> {
};

struct CHamsterObject<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver>,hamster::SHamsterObject_InCage<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver,ECageType_End> > {
};

struct CSingleton<SceneDataReceiver,ESingletonType_SceneDataReceiver,ECageType_End> : CHamsterObject<SceneDataReceiver,hamster::ESingletonType,ESingletonType_SceneDataReceiver,SceneDataReceiver,ECageType_End> {
};

struct SHamsterObject_OnHeap<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver> {
	SHamsterObject_OnHeap<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver>,hamster::SHamsterObject_InCage<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver,ECageType_End> > : SHamsterObject_OnHeap<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver> {
};

struct CHamsterObject<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver>,hamster::SHamsterObject_InCage<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver,ECageType_End> > {
};

struct CSingleton<InteriorSceneDataReceiver,ESingletonType_InteriorSceneDataReceiver,ECageType_End> : CHamsterObject<InteriorSceneDataReceiver,hamster::ESingletonType,ESingletonType_InteriorSceneDataReceiver,InteriorSceneDataReceiver,ECageType_End> {
};

CSingleton<SceneDataManager,ESingletonType_SceneDataManager,ECageType_End> singleton_SceneDataManager;
CSingleton<SceneDataReceiver,ESingletonType_SceneDataReceiver,ECageType_End> singleton_SceneDataReceiver;
CSingleton<InteriorSceneDataReceiver,ESingletonType_InteriorSceneDataReceiver,ECageType_End> singleton_InteriorSceneDataReceiver;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type InteriorSceneDataReceiver virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InteriorSceneDataReceiver::~InteriorSceneDataReceiver,
		/* .__delta2 = */ -18328
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InteriorSceneDataReceiver::CreateModule,
		/* .__delta2 = */ -18280
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InteriorSceneDataReceiver::DeleteModule,
		/* .__delta2 = */ -18240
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

__vtbl_ptr_type SceneDataReceiver virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SceneDataReceiver::~SceneDataReceiver,
		/* .__delta2 = */ -18456
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SceneDataReceiver::CreateModule,
		/* .__delta2 = */ -18408
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SceneDataReceiver::DeleteModule,
		/* .__delta2 = */ -18368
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

CAutoPtr<IChunkDataModule,int> SceneDataManager::CreateSceneDataModule() {
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void SceneDataManager::DeleteSceneDataModule(CAutoPtr<IChunkDataModule,int> &module) {
	fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> &__val;
	size_t index;
	CAutoPtr<SceneDataModule,int> *from;
	size_t size;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IChunkDataModule,int> &r;
}

CAutoPtr<SceneDataModule,int>* hamster::CAutoPtr<SceneDataModule, int> * find<hamster::CAutoPtr<SceneDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<SceneDataModule,int> *__first, CAutoPtr<SceneDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<SceneDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SceneDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SceneDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SceneDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SceneDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SceneDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<SceneDataModule,int> &lhs;
	CAutoPtr<IChunkDataModule,int> &rhs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CAutoPtr<IChunkDataModule,int> SceneDataManager::CreateInteriorSceneDataModule() {
	creator_function_return_type p;
}

void SceneDataManager::DeleteInteriorSceneDataModule(CAutoPtr<IChunkDataModule,int> &module) {
	SHamsterDelete d;
}

void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer) {
	ECageType eCage;
	IChunkDataModule *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<SceneDataManager, SceneDataManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<SceneDataReceiver, SceneDataReceiver>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<InteriorSceneDataReceiver, InteriorSceneDataReceiver>::Create() {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void SceneDataReceiver::~SceneDataReceiver(int __in_chrg) {
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> SceneDataReceiver::CreateModule() {}

void SceneDataReceiver::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {}

void InteriorSceneDataReceiver::~InteriorSceneDataReceiver(int __in_chrg) {
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> InteriorSceneDataReceiver::CreateModule() {}

void InteriorSceneDataReceiver::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {}

void _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_SceneDataManager.cppGIaaaa() {}
