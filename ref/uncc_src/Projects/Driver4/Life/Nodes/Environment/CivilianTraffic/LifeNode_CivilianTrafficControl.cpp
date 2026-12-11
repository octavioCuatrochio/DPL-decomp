// STATUS: NOT STARTED

#include "LifeNode_CivilianTrafficControl.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9703;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeNode_CivilianTrafficControl : BaseLifeNode {
private:
	MAreal m_activeTrafficDensity;
	MAreal m_parkedTrafficDensity;
	short unsigned int m_vehicleIds[20];
	unsigned char m_density[20];
	int m_vehicleTypeCount;
	float m_litterDensity;
	
public:
	CLifeNode_CivilianTrafficControl& operator=();
	CLifeNode_CivilianTrafficControl();
	CLifeNode_CivilianTrafficControl();
	/* vtable[1] */ virtual CLifeNode_CivilianTrafficControl(CLifeNode_CivilianTrafficControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_CivilianTrafficControl,EFactoryType_LifeNode_CivilianTrafficControl,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_CivilianTrafficControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianTrafficControl,ILifeNode,ECageType_MissionNodes_Medium> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

list_entry<LitterDensityEvent> fuz_detail::event::list_entry<LitterDensityEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<LitterDensityEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<LitterDensityEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<LitterDensityEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ 32064
		}
	}
};

__vtbl_ptr_type CLifeNode_CivilianTrafficControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianTrafficControl::~CLifeNode_CivilianTrafficControl,
		/* .__delta2 = */ 32032
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Update,
		/* .__delta2 = */ -31008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Render,
		/* .__delta2 = */ -31016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Enable,
		/* .__delta2 = */ -32024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Disable,
		/* .__delta2 = */ -31592
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::IsEnabled,
		/* .__delta2 = */ -31048
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Initialise,
		/* .__delta2 = */ -31216
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::SetNodeName,
		/* .__delta2 = */ -30832
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetNodeName,
		/* .__delta2 = */ -30824
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetOwnerID,
		/* .__delta2 = */ -30808
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetUID,
		/* .__delta2 = */ -30768
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianTrafficControl::OnInitialise,
		/* .__delta2 = */ -28632
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianTrafficControl::OnEnable,
		/* .__delta2 = */ -28104
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnEnable,
		/* .__delta2 = */ 19968
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianTrafficControl::OnDisable,
		/* .__delta2 = */ -27576
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianTrafficControl::OnUpdate,
		/* .__delta2 = */ -27568
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnUpdate,
		/* .__delta2 = */ 19992
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CLifeNode_CivilianTrafficControl,EFactoryType_LifeNode_CivilianTrafficControl,ECageType_MissionNodes_Medium> factorytype_lifenode_CilvilianTrafficControl;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeNode_CivilianTrafficControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	SAssetDensity assetDensities;
	bool newSystem;
	uint i;
	char propString[32];
	char valueString[32];
	int iValue;
	MAreal fValue;
}

void CLifeNode_CivilianTrafficControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	LitterDensityEvent litter_event;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void CLifeNode_CivilianTrafficControl::~CLifeNode_CivilianTrafficControl(int __in_chrg) {}

void CLifeNode_CivilianTrafficControl::OnDisable() {}

int CLifeNode_CivilianTrafficControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

void fuz_detail::event::list_entry<LitterDensityEvent>::fuz_event_receiver_call() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CivilianTrafficControl, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianTraffic_LifeNode_CivilianTrafficControl.cppCEaaaa() {}
