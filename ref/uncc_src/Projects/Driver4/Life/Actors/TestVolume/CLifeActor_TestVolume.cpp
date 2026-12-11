// STATUS: NOT STARTED

#include "CLifeActor_TestVolume.h"

struct SHamsterObject_InCage<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_TestVolume,EFactoryType_LifeActor_TestVolume,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_TestVolume,hamster::EFactoryType,EFactoryType_LifeActor_TestVolume,ILifeActor,ECageType_LifeSystemActors_Small> {
};

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

__vtbl_ptr_type CLifeActor_TestVolume virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::~CLifeActor_TestVolume,
		/* .__delta2 = */ 26312
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::Initialise,
		/* .__delta2 = */ 25816
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::GetUID,
		/* .__delta2 = */ 7792
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeActor::CreateInstance,
		/* .__delta2 = */ 7160
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::Create,
		/* .__delta2 = */ 26416
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::Delete,
		/* .__delta2 = */ 26512
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::hamsterFactoryType,
		/* .__delta2 = */ 7784
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::QueryInterface,
		/* .__delta2 = */ 26040
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_TestVolume::QueryInterface,
		/* .__delta2 = */ 26144
	},
	/* [10] = */ {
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

CFactory<CLifeActor_TestVolume,EFactoryType_LifeActor_TestVolume,ECageType_LifeSystemActors_Small> factory_lifeActor_testVolume;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CAutoPtr<ILifeActor,int> CLifeActor_TestVolume::Initialise(CAutoPtr<CLifePropertyStream,int> piProperties, uint64 uid, SLifeDataObjects *pDataObjects) {
	SPrimitiveData primData;
	MAm4 matrix;
	creator_function_return_type p;
	CLifeActor_TestVolume *pToCopy;
	CLifeActor_TestVolume *from;
	CLifeActor_TestVolume *p;
	ILifeActor *from;
}

CAutoPtr<IQueryActorInterface,int> CLifeActor_TestVolume::QueryInterface(EActorInterface eInterface) {
	IZoneInstance *p;
	IZoneInstance *p;
	IZoneInstance *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_TestVolume::QueryInterface(EActorInterface eInterface) {
	IZoneInstance *p;
	IZoneInstance *p;
	IZoneInstance *p;
}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

void IZoneInstance::~IZoneInstance(int __in_chrg) {
	ILifeInstance *this;
	IQueryActorInterface *this;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

EFactoryType CLifeActor_TestVolume::hamsterFactoryType() {}

uint64 CLifeActor_TestVolume::GetUID() {}

void SLifeEventDebugging::Reset() {}

void CLifeActor_TestVolume::~CLifeActor_TestVolume(int __in_chrg) {
	SHamsterDelete d;
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

bool CLifeActor_TestVolume::Create() {}

void CLifeActor_TestVolume::Delete() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_TestVolume, ILifeActor, 30>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void void hamster::SHamsterDelete::operator()<IZoneInstance>(IZoneInstance *pPointer) {
	ECageType eCage;
	IZoneInstance *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_TestVolume_CLifeActor_TestVolume.cppbCaaaa() {}
