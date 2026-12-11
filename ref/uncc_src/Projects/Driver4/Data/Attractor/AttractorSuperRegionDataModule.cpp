// STATUS: NOT STARTED

#include "AttractorSuperRegionDataModule.h"

struct SHamsterObject_OnHeap<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule> {
	SHamsterObject_OnHeap<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule>,hamster::SHamsterObject_InCage<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule,ECageType_End> > : SHamsterObject_OnHeap<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule> {
};

struct CHamsterObject<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule>,hamster::SHamsterObject_InCage<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule,ECageType_End> > {
};

struct CFactory<AttractorSuperRegionDataModule,EFactoryType_AttractorSuperRegionDataModule,ECageType_End> : CHamsterObject<AttractorSuperRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorSuperRegionDataModule,AttractorSuperRegionDataModule,ECageType_End> {
};

__vtbl_ptr_type AttractorSuperRegionDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorSuperRegionDataModule::RegisterData,
		/* .__delta2 = */ 14088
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
		/* .__pfn = */ &AttractorSuperRegionDataModule::UnRegisterData,
		/* .__delta2 = */ -19704
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorSuperRegionDataModule::AreYouDoneYet,
		/* .__delta2 = */ -19696
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorSuperRegionDataModule::GetChunkID,
		/* .__delta2 = */ -19688
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorSuperRegionDataModule::~AttractorSuperRegionDataModule,
		/* .__delta2 = */ -19752
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<AttractorSuperRegionDataModule,EFactoryType_AttractorSuperRegionDataModule,ECageType_End> factory_AttractorSuperRegionDataModule;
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

ModelAttractor* attractor::ModelAttractor * __lower_bound<attractor::ModelAttractor *, PI_MATERIAL_HANDLE, int>(ModelAttractor *__first, ModelAttractor *__last, PI_MATERIAL_HANDLE &__val) {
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

void AttractorSuperRegionDataModule::~AttractorSuperRegionDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

AttractorSuperRegionDataModule* AttractorSuperRegionDataModule::AttractorSuperRegionDataModule() {
	IChunkDataModule *this;
}

void AttractorSuperRegionDataModule::UnRegisterData() {}

bool AttractorSuperRegionDataModule::AreYouDoneYet() {}

uint32 AttractorSuperRegionDataModule::GetChunkID() {}

bool AttractorSuperRegionDataModule::HasData() {}

uint AttractorSuperRegionDataModule::GetContainerId() {}

void AttractorSuperRegionDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	uint32_t i;
}

bool AttractorSuperRegionDataModule::GetModelAttractors(PI_MODEL_HANDLE model_handle, const_iterator_var &begin, const_iterator_var &end) {
	ModelAttractor *first;
	ModelAttractor *last;
	ModelAttractor *iter;
	ModelAttractor *__last;
	unsigned int nContainerID;
	unsigned int nId;
	Base *attr;
	Base *attr;
}

creator_function_return_type hamster::CHamsterObjectCreator<AttractorSuperRegionDataModule, AttractorSuperRegionDataModule>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

uint32_t unsigned int attractor::impl::GetCombinedVersion<void>() {}

void _GLOBAL_$I$__lower_bound__H3ZPQ29attractor14ModelAttractorZ18PI_MATERIAL_HANDLEZi_X01X01RCX11PX21_X01z__Projects_Driver4_Data_Attractor_AttractorSuperRegionDataModule.cppDyaaaa() {}
