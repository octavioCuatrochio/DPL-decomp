// STATUS: NOT STARTED

#include "LifeActor_Cop.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10499;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_Cop : ILifeActor {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	int m_copType;
	uint64 m_uid;
	
public:
	CLifeActor_Cop& operator=();
	CLifeActor_Cop();
	CLifeActor_Cop();
	/* vtable[1] */ virtual CLifeActor_Cop(CLifeActor_Cop*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
};

struct SHamsterObject_InCage<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Cop,EFactoryType_LifeActor_Cop,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Cop,hamster::EFactoryType,EFactoryType_LifeActor_Cop,ILifeActor,ECageType_LifeSystemActors_Small> {
};

__vtbl_ptr_type CLifeActor_Cop virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::~CLifeActor_Cop,
		/* .__delta2 = */ 10432
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::Initialise,
		/* .__delta2 = */ -18064
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::GetUID,
		/* .__delta2 = */ 10488
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::CreateInstance,
		/* .__delta2 = */ 10480
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::Create,
		/* .__delta2 = */ -18368
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::Delete,
		/* .__delta2 = */ -17904
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::hamsterFactoryType,
		/* .__delta2 = */ 10496
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::QueryInterface,
		/* .__delta2 = */ -17848
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Cop::QueryInterface,
		/* .__delta2 = */ -17840
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_Cop,EFactoryType_LifeActor_Cop,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Cop;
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

bool CLifeActor_Cop::Create() {
	bool created;
	MAreal heading;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeActor_Cop::~CLifeActor_Cop(int __in_chrg) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_Cop::CreateInstance() {}

uint64 CLifeActor_Cop::GetUID() {}

EFactoryType CLifeActor_Cop::hamsterFactoryType() {}

CAutoPtr<ILifeActor,int> CLifeActor_Cop::Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	int flags;
	CLifeActor_Cop *pToCopy;
	CLifeActor_Cop *from;
	CLifeActor_Cop *p;
	ILifeActor *from;
}

void CLifeActor_Cop::Delete() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Cop::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Cop::QueryInterface() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Cop, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Cop_LifeActor_Cop.cpp1Faaaa() {}
