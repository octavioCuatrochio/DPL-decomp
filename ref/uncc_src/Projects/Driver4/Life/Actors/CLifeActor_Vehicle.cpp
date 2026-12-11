// STATUS: NOT STARTED

#include "CLifeActor_Vehicle.h"

struct SHamsterObject_InCage<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor,ECageType_LifeSystemActors_Medium> {
	SHamsterObject_InCage<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor,ECageType_LifeSystemActors_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor,ECageType_LifeSystemActors_Medium> > : SHamsterObject_InCage<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor,ECageType_LifeSystemActors_Medium> {
};

struct CHamsterObject<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor,ECageType_LifeSystemActors_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor,ECageType_LifeSystemActors_Medium> > {
};

struct CFactory<CLifeActor_Vehicle,EFactoryType_LifeActor_Vehicle,ECageType_LifeSystemActors_Medium> : CHamsterObject<CLifeActor_Vehicle,hamster::EFactoryType,EFactoryType_LifeActor_Vehicle,ILifeActor,ECageType_LifeSystemActors_Medium> {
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

__vtbl_ptr_type CLifeActor_Vehicle virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::~CLifeActor_Vehicle,
		/* .__delta2 = */ 17088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::Initialise,
		/* .__delta2 = */ 17264
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::GetUID,
		/* .__delta2 = */ 7016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::CreateInstance,
		/* .__delta2 = */ 18376
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::Create,
		/* .__delta2 = */ 19120
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::Delete,
		/* .__delta2 = */ 19704
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::hamsterFactoryType,
		/* .__delta2 = */ 7008
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::QueryInterface,
		/* .__delta2 = */ 19896
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Vehicle::QueryInterface,
		/* .__delta2 = */ 20088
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

CFactory<CLifeActor_Vehicle,EFactoryType_LifeActor_Vehicle,ECageType_LifeSystemActors_Medium> factory_lifeActor_vehicle;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CLifeActor_Vehicle* CLifeActor_Vehicle::CLifeActor_Vehicle() {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
	long int dummy;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

void CLifeActor_Vehicle::~CLifeActor_Vehicle(int __in_chrg) {
	CLifeActor_Vehicle *pToCopy;
	CLifeActor_Vehicle *from;
	CLifeActor_Vehicle *p;
	ILifeActor *from;
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

CAutoPtr<ILifeActor,int> CLifeActor_Vehicle::Initialise(CAutoPtr<CLifePropertyStream,int> piProperties, uint64 uid, SLifeDataObjects *pDataObjects) {
	CLifeActor_Vehicle *pToCopy;
	CLifeActor_Vehicle *from;
	CLifeActor_Vehicle *p;
	ILifeActor *from;
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
	CLifeActor_Vehicle *pToCopy;
	CLifeActor_Vehicle *from;
	CLifeActor_Vehicle *p;
	ILifeActor *from;
}

void CLifeActor_Vehicle::OverrideVehicleStartPoint(MAv4ref position) {
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
}

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_Vehicle::CreateInstance() {
	creator_function_return_type p;
	ILifeInstance_Vehicle *result;
}

bool CLifeActor_Vehicle::Create() {}

bool CLifeActor_Vehicle::CreateAtSafePositionNearPoint(MAv4 point, float heading) {
	MAv2 tempForReferenceIntoSpoolHandler;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

void CLifeActor_Vehicle::Delete() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Vehicle::QueryInterface(EActorInterface eInterface) {
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Vehicle::QueryInterface(EActorInterface eInterface) {
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
	ILifeInstance_Vehicle *p;
}

MAm4 CLifeActor_Vehicle::matrix(unsigned int gameStepIndex) {
	MAq theOrientation;
	CLifeActor_Vehicle *this;
	unsigned int gameStepIndex;
	CLifeActor_Vehicle *this;
	unsigned int gameStepIndex;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 result;
}

MAv4 CLifeActor_Vehicle::doorAnimStartVehicleSpacePosition(EVehicleDoor vehicleDoor) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

float CLifeActor_Vehicle::doorAnimStartWorldSpaceHeading(unsigned int gameStepIndex, EVehicleDoor vehicleDoor) {
	MAq theOrientation;
	float heading;
	CLifeActor_Vehicle *this;
	unsigned int gameStepIndex;
	CLifeActor_Vehicle *this;
	EVehicleDoor vehicleDoor;
}

bool CLifeActor_Vehicle::RequestSpooledCharacterAtNewLocation(MAv4 position, float heading) {
	MAv2 twoDimensionalPositionNew;
	MAv2 twoDimensionalPositionOld;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void SLifeEventDebugging::Reset() {}

EFactoryType CLifeActor_Vehicle::hamsterFactoryType() {}

uint64 CLifeActor_Vehicle::GetUID() {}

CAutoPtr<ILifeInstance_Vehicle,int> CLifeActor_Vehicle::instanceVehiclePtr() {}

unsigned int CLifeActor_Vehicle::initialGameStepIndex() {}

MAv4& CLifeActor_Vehicle::initialPosition() {}

MAv4 CLifeActor_Vehicle::positionChangePerGameStep() {}

void CLifeActor_Vehicle::OverrideVehicleType(int type) {}

PHobject* CLifeActor_Vehicle::PHobjectPtr() {}

CAutoPtr<IVehicle,int> CLifeActor_Vehicle::IVehiclePtr() {}

MAv4 CLifeActor_Vehicle::GetPosition() {}

MAv4 CLifeActor_Vehicle::position(unsigned int gameStepIndex) {}

MAq CLifeActor_Vehicle::orientation(unsigned int gameStepIndex) {}

MAv4 CLifeActor_Vehicle::doorAnimStartWorldSpacePosition(unsigned int gameStepIndex, EVehicleDoor vehicleDoor) {
	MAm4 theMatrix;
}

float CLifeActor_Vehicle::doorAnimStartVehicleSpaceHeading(EVehicleDoor vehicleDoor) {}

CAutoPtr<const IVehicleSpecification,int> CLifeActor_Vehicle::vehicleSpecificationPtr() {}

CAutoPtr<const IHandlingInternal,int> CLifeActor_Vehicle::handlingInternalPtr() {}

float CLifeActor_Vehicle::width() {}

float CLifeActor_Vehicle::height() {}

float CLifeActor_Vehicle::length() {}

float CLifeActor_Vehicle::damage() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Vehicle, ILifeActor, 31>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_CLifeActor_Vehicle.cppKEaaaa() {}
