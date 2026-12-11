// STATUS: NOT STARTED

#include "LifeActor_Prop.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10192;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_Prop : ILifeActor_Prop, ICallbackReceiver, QueryGameInterface<IGetPosition> {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	PI_HANDLE m_propModelHandle;
	Handle m_propHandle;
	Handle m_animPropHandle;
	uint64 m_uid;
	int m_gadgetID;
	bool m_bCanBeTargeted;
	bool m_bPlayingForwards;
	bool m_bCreated;
	ESmashResult m_propState;
	
public:
	CLifeActor_Prop& operator=();
	CLifeActor_Prop();
	CLifeActor_Prop();
	/* vtable[1] */ virtual CLifeActor_Prop(CLifeActor_Prop*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[10] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual MAv4 GetPosition();
	/* vtable[12] */ virtual bool IsSmashed();
	/* vtable[13] */ virtual bool IsDestroyed();
	/* vtable[14] */ virtual void HideProp();
	/* vtable[15] */ virtual void AnimateProp(MAreal speed, bool forwards);
	/* vtable[16] */ virtual void StopAnimation();
	/* vtable[17] */ virtual bool IsAnimating();
	/* vtable[19] */ virtual void Move(MAm4ref matrix);
	/* vtable[18] */ virtual Instance* GetInstance();
	/* vtable[6] */ virtual void OnRuntimePropSmashed(Handle propHandle, RuntimeInstSmashData &smash_data);
};

struct SHamsterObject_InCage<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Prop,EFactoryType_LifeActor_Prop,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Prop,hamster::EFactoryType,EFactoryType_LifeActor_Prop,ILifeActor,ECageType_LifeSystemActors_Small> {
};

__vtbl_ptr_type CLifeActor_Prop::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::~CLifeActor_Prop,
		/* .__delta2 = */ 29608
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Prop::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::~CLifeActor_Prop,
		/* .__delta2 = */ 29608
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
		/* .__pfn = */ &CLifeActor_Prop::GetPosition,
		/* .__delta2 = */ 29792
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Prop::prop::ICallbackReceiver virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::~CLifeActor_Prop,
		/* .__delta2 = */ 29608
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCreate,
		/* .__delta2 = */ 26800
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropBehaviourChange,
		/* .__delta2 = */ 26808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropDelete,
		/* .__delta2 = */ 26816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCollision,
		/* .__delta2 = */ 26824
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::OnRuntimePropSmashed,
		/* .__delta2 = */ 29968
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Prop virtual table[21] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::~CLifeActor_Prop,
		/* .__delta2 = */ 29608
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::Initialise,
		/* .__delta2 = */ 28120
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::GetUID,
		/* .__delta2 = */ 8152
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
		/* .__pfn = */ &CLifeActor_Prop::Create,
		/* .__delta2 = */ 28312
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::Delete,
		/* .__delta2 = */ 28632
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::hamsterFactoryType,
		/* .__delta2 = */ 8160
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::QueryInterface,
		/* .__delta2 = */ 29952
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::QueryInterface,
		/* .__delta2 = */ 29960
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::GetMatrix,
		/* .__delta2 = */ 29752
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::GetPosition,
		/* .__delta2 = */ 29792
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::IsSmashed,
		/* .__delta2 = */ 29800
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::IsDestroyed,
		/* .__delta2 = */ 29816
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::HideProp,
		/* .__delta2 = */ 29832
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::AnimateProp,
		/* .__delta2 = */ 28800
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::StopAnimation,
		/* .__delta2 = */ 29840
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::IsAnimating,
		/* .__delta2 = */ 29104
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::GetInstance,
		/* .__delta2 = */ 29944
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Prop::Move,
		/* .__delta2 = */ 29280
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CFactory<CLifeActor_Prop,EFactoryType_LifeActor_Prop,ECageType_LifeSystemActors_Small> factory_lifeActor_prop;
Handle g_propHack;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type prop::ICallbackReceiver virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::~ICallbackReceiver,
		/* .__delta2 = */ 26752
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCreate,
		/* .__delta2 = */ 26800
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropBehaviourChange,
		/* .__delta2 = */ 26808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropDelete,
		/* .__delta2 = */ 26816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCollision,
		/* .__delta2 = */ 26824
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropSmashed,
		/* .__delta2 = */ 26832
	},
	/* [7] = */ {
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

CAutoPtr<ILifeActor,int> CLifeActor_Prop::Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects) {
	int gadgetID;
	int flags;
	CLifeActor_Prop *pToCopy;
	CLifeActor_Prop *from;
	CLifeActor_Prop *p;
	ILifeActor *from;
}

bool CLifeActor_Prop::Create() {
	CreationData creationData;
	uint128_t t2;
	uint128_t t1;
	unsigned int nContainerID;
	unsigned int nId;
	CLifeActor_Prop *pToCopy;
	CLifeActor_Prop *from;
	CLifeActor_Prop *p;
	ILifeActor_Prop *from;
}

void CLifeActor_Prop::Delete() {
	Handle prop_handle;
	CLifeActor_Prop *pToCopy;
	CLifeActor_Prop *from;
	CLifeActor_Prop *p;
	ILifeActor_Prop *from;
}

void CLifeActor_Prop::AnimateProp(MAreal speed, bool forwards) {}

bool CLifeActor_Prop::IsAnimating() {
	bool animating;
	MAreal animTime;
	MAreal checkValue;
}

void CLifeActor_Prop::Move(MAm4ref matrix) {
	MAm4 propMatrix;
	MAm4 *this;
	Handle prop_handle;
	RuntimeProp *this;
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

CLifeActor_Prop* CLifeActor_Prop::CLifeActor_Prop() {
	ILifeActor_Prop *this;
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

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

void prop::ICallbackReceiver::OnRuntimePropCreate() {}

void prop::ICallbackReceiver::OnRuntimePropBehaviourChange() {}

void prop::ICallbackReceiver::OnRuntimePropDelete() {}

bool prop::ICallbackReceiver::OnRuntimePropCollision() {}

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

uint64 CLifeActor_Prop::GetUID() {}

EFactoryType CLifeActor_Prop::hamsterFactoryType() {}

void CLifeActor_Prop::~CLifeActor_Prop(int __in_chrg) {
	ILifeActor_Prop *this;
	int __in_chrg;
	int __in_chrg;
	ILifeActor *this;
	IQueryActorInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

MAm4 CLifeActor_Prop::GetMatrix() {}

MAv4 CLifeActor_Prop::GetPosition() {}

bool CLifeActor_Prop::IsSmashed() {}

bool CLifeActor_Prop::IsDestroyed() {}

void CLifeActor_Prop::HideProp() {}

void CLifeActor_Prop::StopAnimation() {}

Instance* CLifeActor_Prop::GetInstance() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Prop::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Prop::QueryInterface() {}

void CLifeActor_Prop::OnRuntimePropSmashed(Handle propHandle, RuntimeInstSmashData &smash_data) {
	Handle &lhs;
	CLifeActor_Prop *pToCopy;
	CLifeActor_Prop *from;
	CLifeActor_Prop *p;
	ILifeActor_Prop *from;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Prop, ILifeActor, 30>::Create() {}

void prop::ICallbackReceiver::~ICallbackReceiver(int __in_chrg) {}

void prop::ICallbackReceiver::OnRuntimePropSmashed() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Prop_LifeActor_Prop.cppaGaaaa() {}
