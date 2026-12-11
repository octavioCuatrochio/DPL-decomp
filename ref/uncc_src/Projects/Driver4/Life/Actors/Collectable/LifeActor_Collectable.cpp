// STATUS: NOT STARTED

#include "LifeActor_Collectable.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10122;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_InCage<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Collectable,EFactoryType_LifeActor_Collectable,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Collectable,hamster::EFactoryType,EFactoryType_LifeActor_Collectable,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct helper<const CLifeActor_Collectable *> {
	helper<const CLifeActor_Collectable *>& operator=();
	helper();
	helper();
	static CLifeActor_Collectable* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

__vtbl_ptr_type CLifeActor_Collectable::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::~CLifeActor_Collectable,
		/* .__delta2 = */ 27600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Collectable::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::~CLifeActor_Collectable,
		/* .__delta2 = */ 27600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::GetPosition,
		/* .__delta2 = */ 28032
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Collectable virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::~CLifeActor_Collectable,
		/* .__delta2 = */ 27600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::Initialise,
		/* .__delta2 = */ 26632
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::GetUID,
		/* .__delta2 = */ 8064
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
		/* .__pfn = */ &CLifeActor_Collectable::Create,
		/* .__delta2 = */ 27720
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::Delete,
		/* .__delta2 = */ 27808
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::hamsterFactoryType,
		/* .__delta2 = */ 8072
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::QueryInterface,
		/* .__delta2 = */ 27936
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Collectable::QueryInterface,
		/* .__delta2 = */ 27976
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_Collectable,EFactoryType_LifeActor_Collectable,ECageType_LifeSystemActors_Small> factory_lifeActor_collectable;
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

CAutoPtr<ILifeActor,int> CLifeActor_Collectable::Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects) {
	int flags;
	CAutoPtr<ILifeActor,int> *this;
	CLifeActor_Collectable *pToCopy;
	CLifeActor_Collectable *from;
	CLifeActor_Collectable *p;
	ILifeActor *from;
}

bool CLifeActor_Collectable::CoreCreate() {
	CLifeActor_Collectable *pToCopy;
	CLifeActor_Collectable *from;
	CLifeActor_Collectable *p;
	CLifeActor_Collectable *from;
}

MAm4 CLifeActor_Collectable::GetAttachedMatrix() {
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piMovingObject;
	MAm4 matrix;
	QueryGameInterface<IGetPosition> *result;
	QueryGameInterface<IMovingObject> *result;
	MAm4 rotMatrix;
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

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Collectable, ILifeActor, 30>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAv4 IGetPosition::GetPosition() {}

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

uint64 CLifeActor_Collectable::GetUID() {}

EFactoryType CLifeActor_Collectable::hamsterFactoryType() {}

void CLifeActor_Collectable::~CLifeActor_Collectable(int __in_chrg) {
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

bool CLifeActor_Collectable::Create() {}

void CLifeActor_Collectable::Delete() {
	CLifeActor_Collectable *pToCopy;
	CLifeActor_Collectable *from;
	CLifeActor_Collectable *p;
	CLifeActor_Collectable *from;
}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Collectable::QueryInterface(EActorInterface eInterface) {
	CLifeActor_Collectable *pToCopy;
	CLifeActor_Collectable *from;
	CLifeActor_Collectable *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Collectable::QueryInterface(EActorInterface eInterface) {
	CLifeActor_Collectable *pToCopy;
	CLifeActor_Collectable *from;
	CLifeActor_Collectable *p;
}

void CLifeActor_Collectable::SetStatus(EStatus eStatus) {}

EStatus CLifeActor_Collectable::GetStatus() {}

MAv4 CLifeActor_Collectable::GetPosition() {
	CLifeActor_Collectable *pToCopy;
	CLifeActor_Collectable *from;
	CLifeActor_Collectable *p;
	CLifeActor_Collectable *from;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Collectable_LifeActor_Collectable.cppqyaaaa() {}
