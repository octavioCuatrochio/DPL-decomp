// STATUS: NOT STARTED

#include "AttractorRegionDataModule.h"

// warning: multiple differing types with the same name (size not equal)
struct Search<2> {
	float m_where[2];
	float m_radius;
};

struct SHamsterObject_OnHeap<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule> {
	SHamsterObject_OnHeap<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule>,hamster::SHamsterObject_InCage<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule,ECageType_End> > : SHamsterObject_OnHeap<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule> {
};

struct CHamsterObject<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule>,hamster::SHamsterObject_InCage<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule,ECageType_End> > {
};

struct CFactory<AttractorRegionDataModule,EFactoryType_AttractorRegionDataModule,ECageType_End> : CHamsterObject<AttractorRegionDataModule,hamster::EFactoryType,EFactoryType_AttractorRegionDataModule,AttractorRegionDataModule,ECageType_End> {
};

// warning: multiple differing types with the same name (size not equal)
struct Search<2> {
	float m_where[2];
	float m_radius;
	float m_radiusSq;
};

__vtbl_ptr_type AttractorRegionDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorRegionDataModule::RegisterData,
		/* .__delta2 = */ 13544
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
		/* .__pfn = */ &AttractorRegionDataModule::UnRegisterData,
		/* .__delta2 = */ -20120
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorRegionDataModule::AreYouDoneYet,
		/* .__delta2 = */ -20112
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorRegionDataModule::GetChunkID,
		/* .__delta2 = */ -20104
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AttractorRegionDataModule::~AttractorRegionDataModule,
		/* .__delta2 = */ -20168
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<AttractorRegionDataModule,EFactoryType_AttractorRegionDataModule,ECageType_End> factory_AttractorRegionDataModule;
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

void void kdtree::impl::Find<2, attractor::const_iterator, attractor::AccessorObjectBase>(const_iterator first, const_iterator last, Search<2> &search, AccessorObjectBase &func) {
	const_iterator split_point;
	const_iterator &lhs;
	const_iterator &rhs;
	const_iterator &lhs;
	const_iterator temp;
	const_iterator elem_iter;
	Search<2> &search;
	AccessorObjectBase &func;
	float distSq;
	AxisType a;
	float dist;
	AxisType axis;
	AccessorObjectBase *this;
	AxisType axis;
	const_iterator &rhs;
	AccessorObjectBase *this;
	AccessorObjectBase *this;
	MAv4 *this;
	const_iterator right;
	float distance;
	float distance;
	const_iterator right;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataModule::RegisterData() {}

void AttractorRegionDataModule::~AttractorRegionDataModule(int __in_chrg) {
	IChunkDataModule *this;
	SDataModule *this;
}

AttractorRegionDataModule* AttractorRegionDataModule::AttractorRegionDataModule() {
	IChunkDataModule *this;
}

void AttractorRegionDataModule::UnRegisterData() {}

bool AttractorRegionDataModule::AreYouDoneYet() {}

uint32 AttractorRegionDataModule::GetChunkID() {}

bool AttractorRegionDataModule::HasData() {}

MAv4 AttractorRegionDataModule::GetOrigin() {
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

bool AttractorRegionDataModule::IsOverlap(MAv4ref point, float radius) {
	MAreal result;
	MAreal result;
}

void AttractorRegionDataModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	uint32_t i;
}

void AttractorRegionDataModule::FindAttractors(Search &search, AccessorObjectBase &accessor) {
	const_iterator first;
	const_iterator last;
	Base *attr;
	Base *attr;
	const_iterator first;
	const_iterator last;
	float radius;
	AccessorObjectBase &results;
	Search<2> search;
	MAreal result;
	MAreal result;
}

creator_function_return_type hamster::CHamsterObjectCreator<AttractorRegionDataModule, AttractorRegionDataModule>::Create() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

uint32_t unsigned int attractor::impl::GetCombinedVersion<void>() {}

uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type) {}

void void kdtree::Find<2, attractor::const_iterator, attractor::AccessorObjectBase>(const_iterator first, const_iterator last, Search<2> &search, AccessorObjectBase &func) {
	Search<2> impl_search;
}

void _GLOBAL_$I$Find__H3Ui2ZQ29attractor14const_iteratorZQ29attractor18AccessorObjectBase_Q26kdtree4implX11X11RCQ36kdtree4implt6Search1UiY01RX21_vz__Projects_Driver4_Data_Attractor_AttractorRegionDataModule.cppJMaaaa() {}
