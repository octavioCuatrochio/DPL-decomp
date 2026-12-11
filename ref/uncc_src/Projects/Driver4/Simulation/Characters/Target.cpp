// STATUS: NOT STARTED

#include "Target.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19271;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CAutoPtr<AIManagerCharacterClass,int> {
	AIManagerCharacterClass *m_pPointer;
	
	CAutoPtr<AIManagerCharacterClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIManagerCharacterClass,int>& operator=();
	AIManagerCharacterClass* operator->();
	AIManagerCharacterClass* operator AIManagerCharacterClass *();
	bool operator<();
};

struct SHamsterObject_InCage<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget,ECageType_CharacterTarget> {
	SHamsterObject_InCage<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget,ECageType_CharacterTarget>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget>,hamster::SHamsterObject_InCage<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget,ECageType_CharacterTarget> > : SHamsterObject_InCage<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget,ECageType_CharacterTarget> {
};

struct CHamsterObject<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget,ECageType_CharacterTarget> : iif_c<false,hamster::SHamsterObject_OnHeap<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget>,hamster::SHamsterObject_InCage<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget,ECageType_CharacterTarget> > {
};

struct CFactory<CTarget,EFactoryType_CharacterTarget,ECageType_CharacterTarget> : CHamsterObject<CTarget,hamster::EFactoryType,EFactoryType_CharacterTarget,CTarget,ECageType_CharacterTarget> {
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
CFactory<CTarget,EFactoryType_CharacterTarget,ECageType_CharacterTarget> factory_CharacterTarget;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CTarget::InvalidateIfMatches(void *p_vObject, ETargetType eType) {
	bool bInvalidate;
	CTarget *this;
}

MAv4 CTarget::GetPosition() {
	MAv4 vecPos;
	MAreal result;
	MAreal dummy;
}

MAv4 CTarget::GetPosition_Internal() {
	MAv3 vecPos3;
	MAv4 vecPos;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	MAv3 *this;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
}

float CTarget::GetScale_Internal() {
	CAutoPtr<IVehicle,int> p_vehicle;
}

float CTarget::GetHealth() {}

bool CTarget::Matches(CAutoPtr<CTarget,int> p_target) {
	CTarget *this;
	bool bMatch;
}

CAutoPtr<ICharacter,int> CTarget::GetICharacter() {
	CTarget *this;
	CTarget *this;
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

void SLifeEventDebugging::Reset() {}

CTarget* CTarget::CTarget() {}

void CTarget::~CTarget(int __in_chrg) {}

bool CTarget::IsValid() {}

void CTarget::Invalidate() {}

void CTarget::AssignTarget(CTarget &NewTargetRef) {}

void CTarget::AssignTarget(CAutoPtr<CTarget,int> p_NewTarget) {
	CTarget *this;
}

float CTarget::GetScale() {}

Instance* CTarget::GetInstance() {}

PHobject* CTarget::GetPhysicsObject() {}

bool CTarget::IsAggressiveToPlayer() {}

void CTarget::SetAsPosition(MAv4ref pos) {
	CTarget *this;
}

void CTarget::SetAsCharacter(CAutoPtr<ICharacter,int> character) {
	CTarget *this;
}

CAutoPtr<ICharacter,int> CTarget::GetCharacter() {}

void CTarget::SetAsAIVehicle(CAutoPtr<AIVehicleClass,int> p_aiVehicle) {
	CTarget *this;
}

void CTarget::SetAsAICharacter(CAutoPtr<AIManagerCharacterClass,int> p_aiCharacter) {
	CTarget *this;
}

void CTarget::SetAsNetworkCharacter(CNetworkCharacter *p_netCharacter) {
	CTarget *this;
}

void CTarget::SetAsNetworkVehicle(CNetworkVehicle *p_netVehicle) {
	CTarget *this;
}

void CTarget::SetAsPedestrian(CAutoPtr<PedestrianClass,int> p_pedestrian) {
	CTarget *this;
}

void CTarget::SetAsFelonyVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> p_felVehicle) {
	CTarget *this;
}

void CTarget::SetAsFelonyCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> p_felCharacter) {
	CTarget *this;
}

void CTarget::SetAsLifeSystemCharacter(CAutoPtr<CLifeInstance_Character,int> p_lsCharacter) {
	CTarget *this;
}

void CTarget::SetAsLifeSystemVehicle(CAutoPtr<CLifeInstance_Vehicle,int> p_lsVehicle) {
	CTarget *this;
}

void CTarget::SetAsLifeSystemProp(CAutoPtr<ILifeActor_Prop,int> p_lsProp) {
	CTarget *this;
}

void CTarget::SetAsLifeSystemHelicopter(CAutoPtr<CLifeActor_Helicopter,int> p_lsHelicopter) {
	CTarget *this;
}

void CTarget::SetAsFelonyHelicopter(CAutoPtr<AIHelicopterClass,int> p_felHelicopter) {
	CTarget *this;
}

CAutoPtr<PedestrianClass,int> CTarget::GetPedestrianPtr() {}

bool CTarget::Matches(CTarget &targetRef) {}

CAutoPtr<IVehicle,int> CTarget::GetIVehicle() {}

bool CTarget::operator==(CTarget &targetRef) {}

bool CTarget::operator!=(CTarget &targetRef) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CTarget, CTarget, 23>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Target.cpp1Eaaaa() {}
