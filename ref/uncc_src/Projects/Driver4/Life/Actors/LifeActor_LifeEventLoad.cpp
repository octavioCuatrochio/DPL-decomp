// STATUS: NOT STARTED

#include "LifeActor_LifeEventLoad.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9616;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_LifeEventLoad : ILifeActor, ILifeEntity, QueryGameInterface<IGetPosition> {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAv4 m_position;
	LocalisedString m_localisedString;
	int m_lifeEventID;
	uint64 m_uID;
	bool m_bEnabled;
	
public:
	CLifeActor_LifeEventLoad& operator=();
	CLifeActor_LifeEventLoad();
	CLifeActor_LifeEventLoad();
	/* vtable[1] */ virtual CLifeActor_LifeEventLoad(CLifeActor_LifeEventLoad*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> properties, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
	/* vtable[3] */ virtual MAv4 GetPosition();
};

struct SHamsterObject_InCage<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_LifeEventLoad,EFactoryType_LifeActor_LifeEventLoad,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_LifeEventLoad,hamster::EFactoryType,EFactoryType_LifeActor_LifeEventLoad,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct helper<const CLifeActor_LifeEventLoad *> {
	helper<const CLifeActor_LifeEventLoad *>& operator=();
	helper();
	helper();
	static CLifeActor_LifeEventLoad* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

__vtbl_ptr_type CLifeActor_LifeEventLoad::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad,
		/* .__delta2 = */ 22560
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_LifeEventLoad::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad,
		/* .__delta2 = */ 22560
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::GetPosition,
		/* .__delta2 = */ 7176
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_LifeEventLoad::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad,
		/* .__delta2 = */ 22560
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::Update,
		/* .__delta2 = */ 22976
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::Render,
		/* .__delta2 = */ 22984
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_LifeEventLoad virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad,
		/* .__delta2 = */ 22560
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::Initialise,
		/* .__delta2 = */ 22008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::GetUID,
		/* .__delta2 = */ 22968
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
		/* .__pfn = */ &CLifeActor_LifeEventLoad::Create,
		/* .__delta2 = */ 22712
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::Delete,
		/* .__delta2 = */ 22792
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::hamsterFactoryType,
		/* .__delta2 = */ 7168
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::QueryInterface,
		/* .__delta2 = */ 22888
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_LifeEventLoad::QueryInterface,
		/* .__delta2 = */ 22928
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_LifeEventLoad,EFactoryType_LifeActor_LifeEventLoad,ECageType_LifeSystemActors_Small> factory_lifeActor_lifeEventLoad;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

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

CAutoPtr<ILifeActor,int> CLifeActor_LifeEventLoad::Initialise(CAutoPtr<CLifePropertyStream,int> properties, uint64 uid, SLifeDataObjects *pDataObjects) {
	MAm4 matrix;
	int icon;
	EMapIcon iconType;
	int iFlags;
	int eventType;
	char *fmvName;
	EMS_MissionID parentID;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<CLifeEventData,int> *this;
	CLifeActor_LifeEventLoad *pToCopy;
	CLifeActor_LifeEventLoad *from;
	CLifeActor_LifeEventLoad *p;
	ILifeActor *from;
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

CLifeActor_LifeEventLoad* CLifeActor_LifeEventLoad::CLifeActor_LifeEventLoad() {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAv4 IGetPosition::GetPosition() {}

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

EFactoryType CLifeActor_LifeEventLoad::hamsterFactoryType() {}

MAv4 CLifeActor_LifeEventLoad::GetPosition() {}

void CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad(int __in_chrg) {
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

bool CLifeActor_LifeEventLoad::Create() {}

void CLifeActor_LifeEventLoad::Delete() {
	CLifeActor_LifeEventLoad *pToCopy;
	CLifeActor_LifeEventLoad *from;
	CLifeActor_LifeEventLoad *p;
}

CAutoPtr<IQueryActorInterface,int> CLifeActor_LifeEventLoad::QueryInterface(EActorInterface eInterface) {
	CLifeActor_LifeEventLoad *pToCopy;
	CLifeActor_LifeEventLoad *from;
	CLifeActor_LifeEventLoad *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_LifeEventLoad::QueryInterface(EActorInterface eInterface) {
	CLifeActor_LifeEventLoad *pToCopy;
	CLifeActor_LifeEventLoad *from;
	CLifeActor_LifeEventLoad *p;
}

uint64 CLifeActor_LifeEventLoad::GetUID() {}

int CLifeActor_LifeEventLoad::Update() {}

void CLifeActor_LifeEventLoad::Render() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_LifeEventLoad, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_LifeActor_LifeEventLoad.cppkHaaaa() {}
