// STATUS: NOT STARTED

#include "SceneDataModule.h"

struct SHamsterObject_OnHeap<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule> {
	SHamsterObject_OnHeap<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule>,hamster::SHamsterObject_InCage<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule,ECageType_End> > : SHamsterObject_OnHeap<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule> {
};

struct CHamsterObject<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule>,hamster::SHamsterObject_InCage<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule,ECageType_End> > {
};

struct CFactory<SceneDataModule,EFactoryType_SceneDataModule,ECageType_End> : CHamsterObject<SceneDataModule,hamster::EFactoryType,EFactoryType_SceneDataModule,SceneDataModule,ECageType_End> {
};

__vtbl_ptr_type SceneDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SceneDataModule::RegisterData,
		/* .__delta2 = */ 15544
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
		/* .__pfn = */ &SceneDataModule::UnRegisterData,
		/* .__delta2 = */ 15800
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SceneDataModule::AreYouDoneYet,
		/* .__delta2 = */ -18144
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SceneDataModule::GetChunkID,
		/* .__delta2 = */ -18136
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SceneDataModule::~SceneDataModule,
		/* .__delta2 = */ -18200
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<SceneDataModule,EFactoryType_SceneDataModule,ECageType_End> factory_SceneDataModule;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

void SceneDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	SceneDataModule *pToCopy;
	SceneDataModule *from;
	SceneDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void SceneDataModule::UnRegisterData() {
	SceneDataModule *pToCopy;
	SceneDataModule *from;
	SceneDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void SceneDataModule::~SceneDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

SceneDataModule* SceneDataModule::SceneDataModule() {
	IChunkDataModule *this;
}

bool SceneDataModule::HasData() {}

RegionId SceneDataModule::GetRegionId() {}

QuadTree* SceneDataModule::GetSceneData() {}

bool SceneDataModule::AreYouDoneYet() {}

uint32_t SceneDataModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<SceneDataModule, SceneDataModule>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_SceneDataModule.cpp2Maaaa() {}
