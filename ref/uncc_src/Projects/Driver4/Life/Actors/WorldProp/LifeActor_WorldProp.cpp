// STATUS: NOT STARTED

#include "LifeActor_WorldProp.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10314;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeActor_WorldProp : ILifeActor_Prop, IDataObserver, ILifeEntity, QueryGameInterface<IGetPhysicsObject> {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_diffRotation;
	MAv4 m_centre;
	Instance *m_exportedInstanceData;
	uint64 m_uid;
	Region *m_pRegion;
	SWORMSData *m_pWormsData;
	SmashBase m_staticSmashData;
	Handle m_animHandle;
	Handle m_runtimeHandle;
	bool m_bPropSmashed;
	bool m_bPlayingForwards;
	bool m_bRegionSpooled;
	bool m_bRegionPresent;
	bool m_bHideProp;
	bool m_bSmashProp;
	bool m_bCreated;
	bool m_bTargetable;
	
public:
	CLifeActor_WorldProp& operator=();
	CLifeActor_WorldProp();
	CLifeActor_WorldProp();
	/* vtable[1] */ virtual CLifeActor_WorldProp(CLifeActor_WorldProp*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[10] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual MAv4 GetPosition();
	/* vtable[12] */ virtual bool IsSmashed();
	/* vtable[13] */ virtual bool IsDestroyed();
	/* vtable[14] */ virtual void HideProp(bool hide);
	void SmashProp(MAv4ref impactDirection, MAreal impactForce);
	/* vtable[15] */ virtual void AnimateProp(MAreal speed, bool forwards);
	/* vtable[16] */ virtual void StopAnimation();
	/* vtable[17] */ virtual bool IsAnimating();
	/* vtable[19] */ virtual void Move(MAm4ref _matrix);
	/* vtable[18] */ virtual Instance* GetInstance();
	/* vtable[2] */ virtual void OnDataEvent(void *event_data, void *observer_user_data);
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
	/* vtable[2] */ virtual PHbaseObj* GetPhysicsObject();
private:
	void OnInstanceDataEvent(void *event_data);
	void OnPropDataEvent(void *event_data);
	void GetInstanceData();
	void DeleteAnimatedProp();
};

struct SHamsterObject_InCage<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor,ECageType_LifeSystemActors_Medium> {
	SHamsterObject_InCage<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor,ECageType_LifeSystemActors_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor,ECageType_LifeSystemActors_Medium> > : SHamsterObject_InCage<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor,ECageType_LifeSystemActors_Medium> {
};

struct CHamsterObject<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor,ECageType_LifeSystemActors_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor,ECageType_LifeSystemActors_Medium> > {
};

struct CFactory<CLifeActor_WorldProp,EFactoryType_LifeActor_WorldProp,ECageType_LifeSystemActors_Medium> : CHamsterObject<CLifeActor_WorldProp,hamster::EFactoryType,EFactoryType_LifeActor_WorldProp,ILifeActor,ECageType_LifeSystemActors_Medium> {
};

__vtbl_ptr_type CLifeActor_WorldProp::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::~CLifeActor_WorldProp,
		/* .__delta2 = */ -28096
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_WorldProp::QueryGameInterface<IGetPhysicsObject> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::~CLifeActor_WorldProp,
		/* .__delta2 = */ -28096
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::GetPhysicsObject,
		/* .__delta2 = */ -30224
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_WorldProp::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::~CLifeActor_WorldProp,
		/* .__delta2 = */ -28096
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::Update,
		/* .__delta2 = */ -30000
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::Render,
		/* .__delta2 = */ 9200
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_WorldProp::IDataObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::~CLifeActor_WorldProp,
		/* .__delta2 = */ -28096
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::OnDataEvent,
		/* .__delta2 = */ -27584
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_WorldProp virtual table[21] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::~CLifeActor_WorldProp,
		/* .__delta2 = */ -28096
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::Initialise,
		/* .__delta2 = */ 31592
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::GetUID,
		/* .__delta2 = */ 9184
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
		/* .__pfn = */ &CLifeActor_WorldProp::Create,
		/* .__delta2 = */ 31832
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::Delete,
		/* .__delta2 = */ 32384
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::hamsterFactoryType,
		/* .__delta2 = */ 9192
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::QueryInterface,
		/* .__delta2 = */ -27664
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::QueryInterface,
		/* .__delta2 = */ -27624
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::GetMatrix,
		/* .__delta2 = */ -27936
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::GetPosition,
		/* .__delta2 = */ -27832
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::IsSmashed,
		/* .__delta2 = */ -27824
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::IsDestroyed,
		/* .__delta2 = */ -27808
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::HideProp,
		/* .__delta2 = */ -32568
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::AnimateProp,
		/* .__delta2 = */ -31568
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::StopAnimation,
		/* .__delta2 = */ -27792
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::IsAnimating,
		/* .__delta2 = */ -31208
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::GetInstance,
		/* .__delta2 = */ -27672
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_WorldProp::Move,
		/* .__delta2 = */ -31032
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_WorldProp,EFactoryType_LifeActor_WorldProp,ECageType_LifeSystemActors_Medium> factory_lifeActor_worldprop;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type IDataObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IDataObserver::~IDataObserver,
		/* .__delta2 = */ 9600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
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

CAutoPtr<ILifeActor,int> CLifeActor_WorldProp::Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects) {
	SMD5Key key;
	int flags;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor *from;
}

bool CLifeActor_WorldProp::Create() {
	SObserverData obs;
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	CLifeActor_WorldProp *rhs;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	DataObservee<30> *this;
	SObserverData observer;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	DataObservee<33> *this;
	SObserverData observer;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor_Prop *from;
}

void CLifeActor_WorldProp::Delete() {
	Handle prop_handle;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
	uint32_t index;
	InstanceDataHeader *this;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
	uint32_t index;
	InstanceDataHeader *this;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor_Prop *from;
}

void CLifeActor_WorldProp::HideProp(bool hide) {
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor_Prop *from;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
	uint32_t index;
	InstanceDataHeader *this;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor_Prop *from;
}

void CLifeActor_WorldProp::SmashProp(MAv4ref impactDirection, MAreal impactForce) {
	Handle propHandle;
	RuntimeInstSmashData smashData;
	StaticInstSmashData smashData;
	uint128_t t1;
	uint128_t t2;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor_Prop *from;
}

void CLifeActor_WorldProp::AnimateProp(MAreal speed, bool forwards) {
	RuntimeInstRef animRef;
	RuntimeInstRef instance_ref;
}

bool CLifeActor_WorldProp::IsAnimating() {
	bool animating;
	MAreal animTime;
	MAreal checkValue;
}

void CLifeActor_WorldProp::Move(MAm4ref _matrix) {
	RuntimeInstRef instRef;
	CreationData creationData;
	MAm4 invRot;
	uint128_t t2;
	uint128_t t1;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	uint128_t t2;
	MAm4 prop_matrix;
	Handle prop_handle;
	RuntimeProp *this;
}

PHbaseObj* CLifeActor_WorldProp::GetPhysicsObject() {
	PHobject *pObject;
	Handle prop_handle;
	Handle prop_handle;
}

int CLifeActor_WorldProp::Update() {
	fixed_list_iterator<fuz::fixed_node_allocator<static_inst::Region,11,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > r;
	StaticInstSmashData smashData;
	uint128_t t1;
	uint128_t t2;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
}

void CLifeActor_WorldProp::OnInstanceDataEvent(void *event_data) {
	IChunkDataModule *p;
	IChunkDataModule *p;
	Handle prop_handle;
}

void CLifeActor_WorldProp::OnPropDataEvent(void *event_data) {
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor_Prop *from;
	Handle propHandle;
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
	ILifeActor_Prop *from;
}

void CLifeActor_WorldProp::GetInstanceData() {
	CPropData propData;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	MAm4 itw;
	Instance *this;
	Instance *this;
}

void CLifeActor_WorldProp::DeleteAnimatedProp() {
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
	uint32_t index;
	InstanceDataHeader *this;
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

SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val) {
	ptrdiff_t __trip_count;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
	SObserverData &lhs;
	SObserverData &rhs;
	CAutoPtr<IDataObserver,int> &rhs;
	CAutoPtr<IDataObserver,int> &lhs;
}

CLifeActor_WorldProp* CLifeActor_WorldProp::CLifeActor_WorldProp() {
	ILifeActor_Prop *this;
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
	uint128_t t2;
	uint128_t t1;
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

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

MAm4 static_inst::Instance::GetRotationOnlyTransform() {
	float cos_a;
	float sin_a;
	MAv4 position;
	Instance *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal col0_0;
	MAreal col0_2;
	MAreal col2_2;
	MAm4 result;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

uint64 CLifeActor_WorldProp::GetUID() {}

EFactoryType CLifeActor_WorldProp::hamsterFactoryType() {}

void CLifeActor_WorldProp::Render() {}

void CLifeActor_WorldProp::~CLifeActor_WorldProp(int __in_chrg) {
	ILifeActor_Prop *this;
	int __in_chrg;
	int __in_chrg;
	ILifeActor *this;
	IQueryActorInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void DataObservee<30>::UnregisterObserver(CAutoPtr<IDataObserver,int> observer) {
	SObserverData obs;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	SObserverData *from;
	size_t size;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,30,ri::fuz_container_failure_policy> *this;
}

void DataObservee<33>::UnregisterObserver(CAutoPtr<IDataObserver,int> observer) {
	SObserverData obs;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	SObserverData *from;
	size_t size;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> *this;
}

MAm4 CLifeActor_WorldProp::GetMatrix() {
	Instance *this;
	Instance *this;
}

MAv4 CLifeActor_WorldProp::GetPosition() {}

bool CLifeActor_WorldProp::IsSmashed() {}

bool CLifeActor_WorldProp::IsDestroyed() {}

void CLifeActor_WorldProp::StopAnimation() {}

Instance* CLifeActor_WorldProp::GetInstance() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_WorldProp::QueryInterface(EActorInterface eInterface) {
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_WorldProp::QueryInterface(EActorInterface eInterface) {
	CLifeActor_WorldProp *pToCopy;
	CLifeActor_WorldProp *from;
	CLifeActor_WorldProp *p;
}

void CLifeActor_WorldProp::OnDataEvent(void *event_data, void *observer_user_data) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_WorldProp, ILifeActor, 31>::Create() {}

void IDataObserver::~IDataObserver(int __in_chrg) {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_WorldProp_LifeActor_WorldProp.cppoPaaaa() {}
