// STATUS: NOT STARTED

#include "CharacterTargetManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19011;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager> {
	SHamsterObject_OnHeap<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager>,hamster::SHamsterObject_InCage<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager,ECageType_End> > : SHamsterObject_OnHeap<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager> {
};

struct CHamsterObject<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager>,hamster::SHamsterObject_InCage<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager,ECageType_End> > {
};

struct CSingleton<CCharacterTargetManager,ESingletonType_CharacterTargetManager,ECageType_End> : CHamsterObject<CCharacterTargetManager,hamster::ESingletonType,ESingletonType_CharacterTargetManager,CCharacterTargetManager,ECageType_End> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<CCharacterTargetManager,ESingletonType_CharacterTargetManager,ECageType_End> singleton_CharacterTargetManager;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CAutoPtr<CTarget,int> CCharacterTargetManager::CreateTarget() {
	creator_function_return_type p;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
}

void CCharacterTargetManager::DeleteTarget(CAutoPtr<CTarget,int> &target) {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<CTarget,int> &r;
	CAutoPtr<CTarget,int> &r;
	CAutoPtr<CTarget,int> *this;
}

uint32 CCharacterTargetManager::AcquireTargets(MAv4 vecCentre, float fRadius) {
	uint32 uiNumAIVehicles;
	uint32 uiNumAICharacters;
	TTargetableCharacters &targetableCharacters;
	TTargetableVehicles &targetableVehicles;
	TTargetableProps &targetableProps;
	TTargetableHelicopters &targetableHelicopters;
	CNetworkCharacter *p_NetCharacter;
	CNetworkVehicle *p_NetVehicle;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> pedsPtr;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	uint32 i;
	MAreal result;
	uint32 i;
	MAreal result;
	uint i;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	MAreal result;
	uint i;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	MAreal result;
	uint i;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	MAreal result;
	uint i;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	MAreal result;
	CNetworkCharacter *this;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
	MAv4 dummy;
	MAv3 vecPos3;
	CNetworkVehicle *this;
	uint128_t t2;
	uint128_t t1;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	size_t size;
	size_t index;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal result;
	int32 currentPatrolCarTypeAsInt;
	uint32 uiNumFelVehicles;
	uint32 uiNumFelCharacters;
	uint32 i;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> p_felVehicle;
	MAreal result;
	MAreal result;
	uint32 i;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> p_felCharacter;
	MAreal result;
	size_t size;
}

void CCharacterTargetManager::AssignParentCharacter(CAutoPtr<ICharacter,int> piCharacter, CAutoPtr<CTarget,int> p_target) {
	uint32 uiNumAICharacters;
	TTargetableCharacters &targetableCharacters;
	uint32 uiNumFelCharacters;
	uint32 i;
	uint i;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	uint32 i;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> p_felCharacter;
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

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

void SLifeEventDebugging::Reset() {}

CCharacterTargetManager* CCharacterTargetManager::CCharacterTargetManager() {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
}

void CCharacterTargetManager::~CCharacterTargetManager(int __in_chrg) {}

void CCharacterTargetManager::Notify_Deletion(void *p_vDeleted, ETargetType eType) {
	CAutoPtr<CTarget,int> p_target;
}

void CCharacterTargetManager::CharacterHasLeftVehicle(CAutoPtr<ICharacter,int> piCharacter, CAutoPtr<IVehicle,int> piVehicle) {
	CAutoPtr<CTarget,int> p_target;
}

CTarget& CCharacterTargetManager::GetAcquiredTarget(uint32 uiTarget) {}

CAutoPtr<CTarget,int> CCharacterTargetManager::GetAcquiredTargetPtr(uint32 uiTarget) {
	CTarget *pToCopy;
	CTarget *from;
	CTarget *p;
	CTarget *from;
}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<CTarget>(CTarget *pPointer) {
	ECageType eCage;
	CTarget *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CCharacterTargetManager, CCharacterTargetManager>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CharacterTargetManager.cpp4Haaaa() {}
