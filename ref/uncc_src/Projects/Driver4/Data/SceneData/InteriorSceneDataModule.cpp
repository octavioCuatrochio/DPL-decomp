// STATUS: NOT STARTED

#include "InteriorSceneDataModule.h"

struct SHamsterObject_OnHeap<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule> {
	SHamsterObject_OnHeap<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule>,hamster::SHamsterObject_InCage<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule,ECageType_End> > : SHamsterObject_OnHeap<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule> {
};

struct CHamsterObject<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule>,hamster::SHamsterObject_InCage<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule,ECageType_End> > {
};

struct CFactory<InteriorSceneDataModule,EFactoryType_InteriorSceneDataModule,ECageType_End> : CHamsterObject<InteriorSceneDataModule,hamster::EFactoryType,EFactoryType_InteriorSceneDataModule,InteriorSceneDataModule,ECageType_End> {
};

__vtbl_ptr_type InteriorSceneDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InteriorSceneDataModule::RegisterData,
		/* .__delta2 = */ 14472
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
		/* .__pfn = */ &InteriorSceneDataModule::UnRegisterData,
		/* .__delta2 = */ 14736
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InteriorSceneDataModule::AreYouDoneYet,
		/* .__delta2 = */ -18888
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InteriorSceneDataModule::GetChunkID,
		/* .__delta2 = */ -18880
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &InteriorSceneDataModule::~InteriorSceneDataModule,
		/* .__delta2 = */ -18952
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<InteriorSceneDataModule,EFactoryType_InteriorSceneDataModule,ECageType_End> factory_InteriorSceneDataModule;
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

void InteriorSceneDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	InteriorSceneDataModule *pToCopy;
	InteriorSceneDataModule *from;
	InteriorSceneDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

void InteriorSceneDataModule::UnRegisterData() {
	InteriorSceneDataModule *pToCopy;
	InteriorSceneDataModule *from;
	InteriorSceneDataModule *p;
	IChunkDataModule *from;
	SpoolEvent event;
	void *event;
	SObserverData *iter;
	size_t index;
	CAutoPtr<IDataObserver,int> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void SInteriorHeader::ConvertCameraBoxen() {
	int room_index;
	int c;
	MAm4 oldm;
	MAm4 transpose;
	MAv4 radii;
	MAm4 newm;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
}

void InteriorSceneDataModule::~InteriorSceneDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

InteriorSceneDataModule* InteriorSceneDataModule::InteriorSceneDataModule() {
	IChunkDataModule *this;
}

bool InteriorSceneDataModule::HasData() {}

RegionId InteriorSceneDataModule::GetRegionId() {}

SInteriorHeader* InteriorSceneDataModule::GetSceneData() {}

bool InteriorSceneDataModule::AreYouDoneYet() {}

uint32_t InteriorSceneDataModule::GetChunkID() {}

creator_function_return_type hamster::CHamsterObjectCreator<InteriorSceneDataModule, InteriorSceneDataModule>::Create() {}

void MAm4::getTranspose(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_InteriorSceneDataModule.cppOKaaaa() {}
