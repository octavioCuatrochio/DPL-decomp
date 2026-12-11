// STATUS: NOT STARTED

#include "CharacterSoundManager.h"

struct SCharSounds {
	uint32 offsetGlobal;
	uint32 offsetPlayer;
	uint32 nPlayerFootsteps;
	uint32 offsetPlayerFootsteps;
};

struct SHamsterObject_OnHeap<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager> {
	SHamsterObject_OnHeap<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager>,hamster::SHamsterObject_InCage<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager> {
};

struct CHamsterObject<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager>,hamster::SHamsterObject_InCage<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager,ECageType_End> > {
};

struct CSingleton<CCharacterSoundManager,ESingletonType_CharacterSoundManager,ECageType_End> : CHamsterObject<CCharacterSoundManager,hamster::ESingletonType,ESingletonType_CharacterSoundManager,CCharacterSoundManager,ECageType_End> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CCharacterSoundManager,ESingletonType_CharacterSoundManager,ECageType_End> singleton_CharacterSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CCharacterSoundManager::Footstep(CAutoPtr<const CCharacter,int> piCharacter) {
	SCharFootstep *pFootstep;
	int i;
	MAv4 pos;
	MAv4 vel;
}

void CCharacterSoundManager::HandlePlayerSounds() {}

void CCharacterSoundManager::StorePlayerEvents() {
	uint32 events;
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

creator_function_return_type hamster::CHamsterObjectCreator<CCharacterSoundManager, CCharacterSoundManager>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

CCharacterSoundManager* CCharacterSoundManager::CCharacterSoundManager() {}

void CCharacterSoundManager::~CCharacterSoundManager(int __in_chrg) {
	int i;
}

void CCharacterSoundManager::Initialise(SGameSoundHeader *pHeader) {
	SCharSounds *pCharHeader;
	int i;
}

void CCharacterSoundManager::Release() {}

void CCharacterSoundManager::Step(uint32 loadBalanceFrame) {}

void CCharacterSoundManager::Silence() {
	int i;
	int i;
}

void CCharacterSoundManager::HealthPickup() {}

void CCharacterSoundManager::UseSwitch(MAv4ref pos) {}

void CCharacterSoundManager::Melee(MAv4ref pos) {
	SCharPlayerMelee *pMelee;
}

void CCharacterSoundManager::Fell(MAv4ref pos) {
	int i;
}

void CCharacterSoundManager::Splash(MAv4ref pos) {
	int i;
}

void CCharacterSoundManager::Thwack(MAv4ref pos) {
	int i;
}

void CCharacterSoundManager::Shot(MAv4ref pos) {
	int i;
	int index;
}

void CCharacterSoundManager::Kicked(MAv4ref pos) {
	int i;
}

int CCharacterSoundManager::PlayCharacterSound(CAutoPtr<const CCharacter,int> piCharacter, uint category) {}

int CCharacterSoundManager::PlayCharacterSound(CAutoPtr<const IMovingObject,int> piMovingObject, ECharacterType characterType, uint category) {
	CharacterSoundModule *this;
}

void CCharacterSoundManager::StopCharacterSound(CAutoPtr<const IMovingObject,int> piMovingObject) {
	int i;
}

bool CCharacterSoundManager::IsCharacterPlayingSound(CAutoPtr<const IMovingObject,int> piMovingObject) {
	int i;
}

void CCharacterSoundManager::EnableCharacterSounds(bool bEnabled) {}

SCharFootstep* CCharacterSoundManager::GetFootstepSettings(int material) {
	uint64 bit;
	uint32 i;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CharacterSoundManager.cppZIaaaa() {}
