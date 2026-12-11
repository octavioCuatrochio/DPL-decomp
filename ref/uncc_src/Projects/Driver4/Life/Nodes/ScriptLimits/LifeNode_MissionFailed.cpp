// STATUS: NOT STARTED

#include "LifeNode_MissionFailed.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb13019;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeNode_MissionFailed : BaseLifeNode {
private:
	COneTimeSound m_sound;
	Input m_input;
	LocalisedString localisedReason;
	bool m_bStopLogic;
	char *m_text;
	MAreal m_timer;
	bool m_allowRetry;
	bool m_retry;
	bool m_dead;
	int m_counter;
	int m_lastCounter;
	
public:
	CLifeNode_MissionFailed& operator=();
	CLifeNode_MissionFailed();
	CLifeNode_MissionFailed();
	/* vtable[1] */ virtual CLifeNode_MissionFailed(CLifeNode_MissionFailed*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> piStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_MissionFailed,EFactoryType_LifeNode_MissionFailed,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_MissionFailed,hamster::EFactoryType,EFactoryType_LifeNode_MissionFailed,ILifeNode,ECageType_MissionNodes_Medium> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeNode_MissionFailed virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MissionFailed::~CLifeNode_MissionFailed,
		/* .__delta2 = */ 15720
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
		/* .__pfn = */ &CLifeNode_MissionFailed::OnInitialise,
		/* .__delta2 = */ 13776
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MissionFailed::OnEnable,
		/* .__delta2 = */ 14000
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
		/* .__pfn = */ &CLifeNode_MissionFailed::OnDisable,
		/* .__delta2 = */ 15840
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MissionFailed::OnUpdate,
		/* .__delta2 = */ 14472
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

__vtbl_ptr_type wipe::fade_from_colour virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::~fade_from_colour,
		/* .__delta2 = */ -10360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Step,
		/* .__delta2 = */ -10312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Draw,
		/* .__delta2 = */ -10248
	},
	/* [4] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<CLifeNode_MissionFailed,EFactoryType_LifeNode_MissionFailed,ECageType_MissionNodes_Medium> factory_lifenode_missionfailed;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeNode_MissionFailed::OnInitialise(CAutoPtr<CLifePropertyStream,int> piStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int flags;
}

void CLifeNode_MissionFailed::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	uint128_t t1;
	uint128_t t2;
}

int CLifeNode_MissionFailed::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	bool done;
	uint128_t t1;
	uint128_t t2;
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

fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_from_colour &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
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

void wipe::fade_from_colour::~fade_from_colour(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

bool wipe::fade_from_colour::Step() {}

void wipe::fade_from_colour::Draw(WipeDrawHelper &helper) {}

void CLifeNode_MissionFailed::~CLifeNode_MissionFailed(int __in_chrg) {}

void CLifeNode_MissionFailed::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_MissionFailed, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionFailed.cppwyaaaa() {}
