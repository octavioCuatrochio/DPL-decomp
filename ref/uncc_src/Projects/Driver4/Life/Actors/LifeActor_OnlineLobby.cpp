// STATUS: NOT STARTED

#include "LifeActor_OnlineLobby.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10742;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_OnlineLobby : ILifeActor, ILifeEntity {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAv4 m_v4Position;
	float m_activationDistance;
	bool m_bEnabled;
	bool m_Triggered;
	bool m_Message;
	uint64 m_uID;
	Input m_select;
	
public:
	CLifeActor_OnlineLobby& operator=();
	CLifeActor_OnlineLobby();
	CLifeActor_OnlineLobby();
	/* vtable[1] */ virtual CLifeActor_OnlineLobby(CLifeActor_OnlineLobby*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> piPropertyStream, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render(CAutoPtr<IViewport_Draw,int> piViewport);
};

struct SHamsterObject_InCage<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_OnlineLobby,EFactoryType_LifeActor_OnlineLobby,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_OnlineLobby,hamster::EFactoryType,EFactoryType_LifeActor_OnlineLobby,ILifeActor,ECageType_LifeSystemActors_Small> {
};

__vtbl_ptr_type CLifeActor_OnlineLobby::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::~CLifeActor_OnlineLobby,
		/* .__delta2 = */ 23760
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::Update,
		/* .__delta2 = */ 23416
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::Render,
		/* .__delta2 = */ 23432
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_OnlineLobby virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::~CLifeActor_OnlineLobby,
		/* .__delta2 = */ 23760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::Initialise,
		/* .__delta2 = */ 23024
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::GetUID,
		/* .__delta2 = */ 23960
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
		/* .__pfn = */ &CLifeActor_OnlineLobby::Create,
		/* .__delta2 = */ 23264
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::Delete,
		/* .__delta2 = */ 23864
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::hamsterFactoryType,
		/* .__delta2 = */ 7224
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::QueryInterface,
		/* .__delta2 = */ 23968
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_OnlineLobby::QueryInterface,
		/* .__delta2 = */ 23976
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_OnlineLobby,EFactoryType_LifeActor_OnlineLobby,ECageType_LifeSystemActors_Small> factory_lifeActor_onlineLobby;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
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

CAutoPtr<ILifeActor,int> CLifeActor_OnlineLobby::Initialise(CAutoPtr<CLifePropertyStream,int> piPropertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	MAm4 matrix;
	SPrimitiveData primData;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CLifeActor_OnlineLobby *pToCopy;
	CLifeActor_OnlineLobby *from;
	CLifeActor_OnlineLobby *p;
	ILifeActor *from;
}

bool CLifeActor_OnlineLobby::Create() {
	CLifeActor_OnlineLobby *pToCopy;
	CLifeActor_OnlineLobby *from;
	CLifeActor_OnlineLobby *p;
	CLifeActor_OnlineLobby *pToCopy;
	CLifeActor_OnlineLobby *from;
	CLifeActor_OnlineLobby *p;
}

int CLifeActor_OnlineLobby::Update() {
	SMapItem item;
}

void CLifeActor_OnlineLobby::Render(CAutoPtr<IViewport_Draw,int> piViewport) {
	FontSpecs spec;
	short unsigned int ntext[40];
	uint128_t t2;
	uint128_t t1;
	UTF16 *dest;
	uint128_t t1;
	uint128_t t2;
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

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

EFactoryType CLifeActor_OnlineLobby::hamsterFactoryType() {}

void CLifeActor_OnlineLobby::~CLifeActor_OnlineLobby(int __in_chrg) {
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

void CLifeActor_OnlineLobby::Delete() {
	CLifeActor_OnlineLobby *pToCopy;
	CLifeActor_OnlineLobby *from;
	CLifeActor_OnlineLobby *p;
}

uint64 CLifeActor_OnlineLobby::GetUID() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_OnlineLobby::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_OnlineLobby::QueryInterface() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_OnlineLobby, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_LifeActor_OnlineLobby.cppADaaaa() {}
