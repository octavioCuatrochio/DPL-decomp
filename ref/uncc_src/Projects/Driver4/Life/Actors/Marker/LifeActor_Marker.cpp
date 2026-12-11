// STATUS: NOT STARTED

#include "LifeActor_Marker.h"

struct SHamsterObject_InCage<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Marker,EFactoryType_LifeActor_Marker,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Marker,hamster::EFactoryType,EFactoryType_LifeActor_Marker,ILifeActor,ECageType_LifeSystemActors_Small> {
};

__vtbl_ptr_type CLifeActor_Marker virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Marker::~CLifeActor_Marker,
		/* .__delta2 = */ 7600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Marker::Initialise,
		/* .__delta2 = */ 25528
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Marker::GetUID,
		/* .__delta2 = */ 7648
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
		/* .__pfn = */ &CLifeActor_Marker::Create,
		/* .__delta2 = */ 25600
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Marker::Delete,
		/* .__delta2 = */ 25656
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Marker::hamsterFactoryType,
		/* .__delta2 = */ 7656
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Marker::QueryInterface,
		/* .__delta2 = */ 25712
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Marker::QueryInterface,
		/* .__delta2 = */ 25720
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_Marker,EFactoryType_LifeActor_Marker,ECageType_LifeSystemActors_Small> factory_lifeActor_marker;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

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

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

void CLifeActor_Marker::~CLifeActor_Marker(int __in_chrg) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

uint64 CLifeActor_Marker::GetUID() {}

EFactoryType CLifeActor_Marker::hamsterFactoryType() {}

CAutoPtr<ILifeActor,int> CLifeActor_Marker::Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects) {
	CLifeActor_Marker *pToCopy;
	CLifeActor_Marker *from;
	CLifeActor_Marker *p;
	ILifeActor *from;
}

bool CLifeActor_Marker::Create() {}

void CLifeActor_Marker::Delete() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Marker::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Marker::QueryInterface() {}

MAv4 CLifeActor_Marker::GetPosition() {}

MAreal CLifeActor_Marker::GetHeading() {}

MAm4 CLifeActor_Marker::GetMatrix() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Marker, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_Marker_LifeActor_Marker.cppTwaaaa() {}
