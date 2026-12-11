// STATUS: NOT STARTED

#include "CCharacterManager.h"

struct SHamsterObject_OnHeap<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager> {
	SHamsterObject_OnHeap<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager>,hamster::SHamsterObject_InCage<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager,ECageType_End> > : SHamsterObject_OnHeap<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager> {
};

struct CHamsterObject<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager>,hamster::SHamsterObject_InCage<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager,ECageType_End> > {
};

struct CSingleton<CCharacterManager,ESingletonType_CharacterManager,ECageType_End> : CHamsterObject<CCharacterManager,hamster::ESingletonType,ESingletonType_CharacterManager,CCharacterManager,ECageType_End> {
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

unsigned int CCharacterManager::m_maxCharacterType[3] = {
	/* [0] = */ 32,
	/* [1] = */ 12,
	/* [2] = */ 20
};

uint32 CCharacterManager::CCharEnterExitManager::s_nEnterExitVehicles;
uint32 CCharacterManager::CCharEnterExitManager::s_nEnterExitCharactersPerVehicle;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CCharacterManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacterManager::~CCharacterManager,
		/* .__delta2 = */ 20408
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCharacterManager::DeleteObject,
		/* .__delta2 = */ 27392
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CCharacterManager,ESingletonType_CharacterManager,ECageType_End> singleton_CharacterManager;
uint32 g_numWalkers;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CCharacterManager::~CCharacterManager(int __in_chrg) {
	CCharEnterExitManager *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	int i;
	CAutoPtr<ICharacter,int> *character_it;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t size;
	IDelete<const ICharacter> *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CCharacterManager::Initialise() {
	uint c;
	uint i;
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

void CCharacterManager::Step() {
	int i;
	CAutoPtr<ICharacter,int> *iterator;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> *this;
	int i;
	CAutoPtr<ICharacter,int> *it;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> *this;
}

void CCharacterManager::ClearUpDeadCharacters() {
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

void CCharacterManager::Draw(CAutoPtr<IViewport_Draw,int> piDraw) {
	CAutoPtr<ICharacter,int> *character_it;
	CheapRenderSpeedup speedupStruct;
	int i;
	int i;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	MAreal sf;
	CAutoPtr<ICharacter,int> *this;
	CCharacterManager *this;
	MAreal sf;
	MAreal rsf;
	unsigned int stepCounter;
	CCharacterManager *this;
	MAreal sf;
	MAreal rsf;
	unsigned int stepCounter;
	CAutoPtr<ICharacter,int> *this;
}

void CCharacterManager::FreeCharacter(CAutoPtr<const ICharacter,int> &piCharacter) {
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list_node_pointers *ptrs;
	ICharacter *p;
	CAutoPtr<const ICharacter,int> &r;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	int i;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const ICharacter,int> &__val;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const ICharacter,int> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> *from;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<ICharacter,int> CCharacterManager::CreatePingedCharacter(MAv4ref position, MAreal heading, ECharacterRoles role, ECreationReason reason, ECharacterType eCharacterType) {
	EnumAnimCondition cond;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv4 *this;
	CCharacterManager *this;
	ECharacterType eType;
	MAreal fHeading;
	EnumAnimCondition eAnimCondition;
	ECharacterRoles eRole;
	CAutoPtr<ICharacter,int> pCharacter;
	MAv4 tempTargetPosition;
	MAv4 tempVelocity;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
}

void CCharacterManager::AddCharacterToTrack(CAutoPtr<ICharacter,int> piCharacter, ECreationReason reason) {
	SCreatedCharacters scc;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CCharacterManager::SCreatedCharacters,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CCharacterManager::SCreatedCharacters,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CCharacterManager::SCreatedCharacters,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
}

bool CCharacterManager::InNeighborhood(CAutoPtr<ICharacter,int> &us, CAutoPtr<ICharacter,int> &other, MAreal minDistance, MAreal maxDistance, MAreal cosMaxAngle) {
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<ICharacter,int> *this;
	MAreal result;
	MAreal dummy;
	CAutoPtr<ICharacter,int> *this;
	MAreal result;
}

bool CCharacterManager::CCharEnterExitManager::Add(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter, EVehicleDoor enterExitDoor) {
	SCharEnterExitCharacters *enterExitCharacters;
	CAutoPtr<IVehicle,int> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	SCharEnterExitCharacters firstEnterExitCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

bool CCharacterManager::CCharEnterExitManager::Remove(CAutoPtr<IVehicle,int> piVehicle) {
	CAutoPtr<IVehicle,int> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void CCharacterManager::CCharEnterExitManager::ExitVehicleImmediate(CAutoPtr<IVehicle,int> piVehicle) {
	CAutoPtr<IVehicle,int> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
}

EVehicleDoor CCharacterManager::CCharEnterExitManager::Find(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter) {
	CAutoPtr<IVehicle,int> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<ICharacter,int> CCharacterManager::CCharEnterExitManager::Find(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door) {
	CAutoPtr<IVehicle,int> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
}

bool CCharacterManager::CCharEnterExitManager::Find(SCharEnterExitCharacters *&enterExitCharacters, CAutoPtr<IVehicle,int> piVehicle) {
	CAutoPtr<IVehicle,int> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
}

bool CCharacterManager::CCharEnterExitManager::Find(SCharEnterExitCharacters *&enterExitCharacters, CAutoPtr<IVehicle,int> piVehicle) {
	CAutoPtr<IVehicle,int> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
}

bool CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Add(CAutoPtr<ICharacter,int> piCharacter, EVehicleDoor enterExitDoor) {
	EVehicleDoor door;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
}

bool CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Remove(CAutoPtr<ICharacter,int> piCharacter) {
	EVehicleDoor door;
	bool ret;
	EVehicleDoor &__x;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fit;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > it;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fit;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::ExitVehicleImmediate() {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > it;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
}

EVehicleDoor CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Find(CAutoPtr<ICharacter,int> piCharacter) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > cit;
	bool bFound;
	CAutoPtr<ICharacter,int> ret;
	EVehicleDoor retDoor;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<ICharacter,int> CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Find(EVehicleDoor door) {
	EVehicleDoor &__x;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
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

CAutoPtr<ICharacter,int>* hamster::CAutoPtr<ICharacter, int> * find<hamster::CAutoPtr<ICharacter, int> *, hamster::CAutoPtr<ICharacter, int> >(CAutoPtr<ICharacter,int> *__first, CAutoPtr<ICharacter,int> *__last, CAutoPtr<const ICharacter,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<ICharacter,int> &lhs;
	CAutoPtr<const ICharacter,int> &rhs;
}

CCharacterManager* hamster::SHamsterNew<CCharacterManager>::New() {
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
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

void HamsterRandomClass::seed(int seed) {
	int i;
}

CCharacterManager* CCharacterManager::CCharacterManager() {
	IDelete<const ICharacter> *this;
	IInterface *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> *this;
}

uint32 CCharacterManager::GetMaxEnterExitVehicles() {}

uint32 CCharacterManager::GetMaxEnterExitCharactersPerVehicle() {}

CCharEnterExitManager* CCharacterManager::CCharEnterExitManager::CCharEnterExitManager() {
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
}

void CCharacterManager::CCharEnterExitManager::Reset() {
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
}

void CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::~SCharEnterExitCharacters(int __in_chrg) {
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Reset() {
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
}

SBonedInstanceWrapper* SBonedInstanceWrapper::SBonedInstanceWrapper() {
	uint128_t t2;
	uint128_t t1;
}

uint32 CCharacterManager::GetMaxCharacterType(ECreationReason reason) {}

uint32 CCharacterManager::GetNumberCreated(ECreationReason reason) {}

MAreal CCharacterManager::GetCharacterStepFraction(bool bStep, bool bBound) {
	unsigned int stepCounter;
	MAreal rsf;
	MAreal sf;
}

fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy>& CCharacterManager::GetCharacters(ECharacterRoles eRole) {}

CAutoPtr<ICharacter,int> CCharacterManager::CreateRemoteCharacter(ECharacterType eType, MAv4 &v4Position, MAreal fHeading, EnumAnimCondition eAnimCondition, ECharacterRoles eRole) {
	CAutoPtr<ICharacter,int> pCharacter;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<ICharacter,int> CCharacterManager::CreateCharacter(ECharacterType eType, MAv4 &v4Position, MAreal fHeading, EnumAnimCondition eAnimCondition, ECharacterRoles eRole, MAv4 &velocity, bool strafe, CAutoPtr<IWeapon,int> weaponPtr, MAv4 &targetPosition, bool crouch, float health) {
	MAv4 &targetPosition;
	CAutoPtr<ICharacter,int> pCharacter;
	MAv4 tempVelocity;
	MAv4 tempTargetPosition;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<ICharacter,int> CCharacterManager::CreateCharacter(ECharacterType eType, CAutoPtr<IVehicle,int> piVehicle, MAv4 &v4Offset, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, CAutoPtr<IWeapon,int> weapon, eWeaponAnimType eHanded, float health) {
	eWeaponAnimType eHanded;
	CAutoPtr<ICharacter,int> pCharacter;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
}

eCharAnimType CCharacterManager::GetCharacterAnimationType(ECharacterType eType) {}

eCharAnimType CCharacterManager::GetSkinGenericAnimationType(ECharacterType eType) {}

uint16 CCharacterManager::GetCharacterIdleFlags(ECharacterType eType) {}

ECharacterType CCharacterManager::GetCharacterTypeFromCategory(uint32 uiSelectionSeed, uint32 uiIncludeCategories, uint32 uiExcludeCategories, bool bAllowNullReturn, bool bIgnoreProbabilities) {}

void CCharacterManager::DeleteObject(CAutoPtr<const ICharacter,int> &piCharacter) {}

bool CCharacterManager::CreateUninitialisedCharacter(ECharacterType eType, ECharacterRoles eRole, CAutoPtr<ICharacter,int> &pC) {
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
}

CAutoPtr<ICharacter,int> CCharacterManager::GetFreeCharacter() {
	CAutoPtr<ICharacter,int> pCharacter;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CCharacterManager::GetPossiblePingInPoints() {}

bool CCharacterManager::IsEnterExitVehicle(CAutoPtr<IVehicle,int> piVehicle) {}

EVehicleDoor CCharacterManager::FindEnterExitCharacterInVehicle(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter) {}

CAutoPtr<ICharacter,int> CCharacterManager::FindEnterExitCharacterInVehicle(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door) {}

bool CCharacterManager::AddEnterExitCharacterToVehicle(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter, EVehicleDoor enterExitDoor) {}

bool CCharacterManager::RemoveEnterExitCharacterFromVehicle(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter) {}

uint32 CCharacterManager::TotalPingedCharacters() {}

float CCharacterManager::GetRandomFloat01() {}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<IVehicle,int> &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> &__y;
	CAutoPtr<IVehicle,int> &rhs;
	CAutoPtr<IVehicle,int> &__x;
	CAutoPtr<IVehicle,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

SCharEnterExitCharacters& fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<IVehicle,int> &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<IVehicle,int> &__a;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_list_node_pointers *new_node;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy>& fuz::fixed_list<pair<EVehicleDoor, hamster::CAutoPtr<ICharacter, int> >, 4, ri::fuz_container_failure_policy>::operator=(fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> &rhs) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
}

bool CCharacterManager::CCharEnterExitManager::Remove(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter) {
	SCharEnterExitCharacters *enterExitCharacters;
	bool ret;
	SCharEnterExitCharacters *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

bool CCharacterManager::CCharEnterExitManager::IsEnterExitVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	SCharEnterExitCharacters *dummy;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<IVehicle,int> &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> &__y;
	CAutoPtr<IVehicle,int> &rhs;
	CAutoPtr<IVehicle,int> &__x;
	CAutoPtr<IVehicle,int> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::equal_range(EVehicleDoor &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	EVehicleDoor &__y;
	EVehicleDoor &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

CAutoPtr<ICharacter,int>& fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::operator[](EVehicleDoor &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	EVehicleDoor &__a;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::equal_range(EVehicleDoor &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	EVehicleDoor &__y;
	EVehicleDoor &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

FDeleteFactoryObject hamster::FDeleteFactoryObject for_each<hamster::CAutoPtr<ICharacter, int> *, hamster::FDeleteFactoryObject>(CAutoPtr<ICharacter,int> *__first, CAutoPtr<ICharacter,int> *__last, FDeleteFactoryObject __f) {
	CAutoPtr<ICharacter,int> &ref;
	CAutoPtr<ICharacter,int> &rpiObject;
	CAutoPtr<ICharacter,int> &r;
	ICharacter *pPointer;
	ECageType eCage;
	ICharacter *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CCharacterManager, CCharacterManager>::Create() {}

int32 HamsterRandomClass::asInt32() {}

uint32 CCharacterManager::CCharEnterExitManager::GetMaxEnterExitVehicles() {}

uint32 CCharacterManager::CCharEnterExitManager::GetMaxEnterExitCharactersPerVehicle() {}

fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy>* fuz::fixed_list<pair<EVehicleDoor, hamster::CAutoPtr<ICharacter, int> >, 4, ri::fuz_container_failure_policy>::fixed_list(fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> &rhs) {
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<pair<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &val) {
	fixed_node<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,fuz::fixed_list_node_pointers> *to;
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &from;
	void *place;
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &val;
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &_ctor_arg;
	fixed_node<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,fuz::fixed_list_node_pointers> *to;
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &from;
	void *place;
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &val;
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &_ctor_arg;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterManager.cppFHaaaa() {}
