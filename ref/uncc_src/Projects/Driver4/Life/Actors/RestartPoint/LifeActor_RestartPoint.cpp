// STATUS: NOT STARTED

#include "LifeActor_RestartPoint.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10062;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_RestartPoint : ILifeActor {
	CAutoPtr<CLifeEventData,int> m_pOwner;
	uint64 m_uid;
	
	CLifeActor_RestartPoint& operator=();
	CLifeActor_RestartPoint();
	CLifeActor_RestartPoint();
	/* vtable[1] */ virtual CLifeActor_RestartPoint(CLifeActor_RestartPoint*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
};

struct SHamsterObject_InCage<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_RestartPoint,EFactoryType_LifeActor_RestartPoint,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_RestartPoint,hamster::EFactoryType,EFactoryType_LifeActor_RestartPoint,ILifeActor,ECageType_LifeSystemActors_Small> {
};

__vtbl_ptr_type CLifeActor_RestartPoint virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::~CLifeActor_RestartPoint,
		/* .__delta2 = */ 9648
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::Initialise,
		/* .__delta2 = */ -27416
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::GetUID,
		/* .__delta2 = */ 9704
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::CreateInstance,
		/* .__delta2 = */ -27312
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::Create,
		/* .__delta2 = */ -27304
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::Delete,
		/* .__delta2 = */ -27248
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::hamsterFactoryType,
		/* .__delta2 = */ 9696
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::QueryInterface,
		/* .__delta2 = */ -27192
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_RestartPoint::QueryInterface,
		/* .__delta2 = */ -27184
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_RestartPoint,EFactoryType_LifeActor_RestartPoint,ECageType_LifeSystemActors_Small> factory_lifeActor_restartpoint;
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

void CLifeActor_RestartPoint::~CLifeActor_RestartPoint(int __in_chrg) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

EFactoryType CLifeActor_RestartPoint::hamsterFactoryType() {}

uint64 CLifeActor_RestartPoint::GetUID() {}

CAutoPtr<ILifeActor,int> CLifeActor_RestartPoint::Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	MAm4 matrix;
	CLifeActor_RestartPoint *pToCopy;
	CLifeActor_RestartPoint *from;
	CLifeActor_RestartPoint *p;
	ILifeActor *from;
}

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_RestartPoint::CreateInstance() {}

bool CLifeActor_RestartPoint::Create() {}

void CLifeActor_RestartPoint::Delete() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_RestartPoint::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_RestartPoint::QueryInterface() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_RestartPoint, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_RestartPoint_LifeActor_RestartPoint.cpp3Eaaaa() {}
