// STATUS: NOT STARTED

#include "GunSoundManager.h"

struct SHamsterObject_OnHeap<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager> {
	SHamsterObject_OnHeap<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager>,hamster::SHamsterObject_InCage<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager> {
};

struct CHamsterObject<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager>,hamster::SHamsterObject_InCage<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager,ECageType_End> > {
};

struct CSingleton<CGunSoundManager,ESingletonType_GunSoundManager,ECageType_End> : CHamsterObject<CGunSoundManager,hamster::ESingletonType,ESingletonType_GunSoundManager,CGunSoundManager,ECageType_End> {
};

signed char CGunSoundManager::m_sampleRandom[21] = {
	/* [0] = */ 0,
	/* [1] = */ 1,
	/* [2] = */ 0,
	/* [3] = */ 3,
	/* [4] = */ 2,
	/* [5] = */ 1,
	/* [6] = */ 2,
	/* [7] = */ 2,
	/* [8] = */ 1,
	/* [9] = */ 3,
	/* [10] = */ 0,
	/* [11] = */ 1,
	/* [12] = */ 3,
	/* [13] = */ 0,
	/* [14] = */ 2,
	/* [15] = */ 1,
	/* [16] = */ 0,
	/* [17] = */ 2,
	/* [18] = */ 3,
	/* [19] = */ 1,
	/* [20] = */ -1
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
CSingleton<CGunSoundManager,ESingletonType_GunSoundManager,ECageType_End> singleton_GunSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

CGunSoundManager* CGunSoundManager::CGunSoundManager() {}

void CGunSoundManager::~CGunSoundManager(int __in_chrg) {
	C2DSoundWrapper *this;
}

void CGunSoundManager::Silence() {
	int i;
	int i;
	int i;
	int i;
}

void CGunSoundManager::Gunshot(MAv4ref position, EWeapons weapon) {
	SGunSound *pGun;
	int i;
	int index;
}

void CGunSoundManager::Reload(MAv4ref position, EWeapons weapon) {
	int bank;
	int sample;
	float pitch;
	float volume;
	CAutoPtr<const IVehicle,int> piVehicle;
	SGunSound *pGun;
	int i;
}

void CGunSoundManager::Bullet(MAv4ref position, EWeapons weapon, int surface) {
	SBulletSound *pBullet;
	int i;
	int index;
}

void CGunSoundManager::GunPickup() {
	C2DSoundWrapper *this;
	CAutoPtr<ISound2D,int> *this;
}

void CGunSoundManager::GunDrop() {
	C2DSoundWrapper *this;
	CAutoPtr<ISound2D,int> *this;
}

void CGunSoundManager::AmmoPickup() {
	C2DSoundWrapper *this;
	CAutoPtr<ISound2D,int> *this;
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

void C2DSoundWrapper::SoundCallback(ESoundCallbackCause cause, int param) {}

void C2DSoundWrapper::Stop() {
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
}

void CGunSoundManager::Initialise(SGameSoundHeader *pHeader) {
	int i;
}

void CGunSoundManager::Release() {}

void CGunSoundManager::Step() {}

void CGunSoundManager::Cock(MAv4ref position, EWeapons weapon) {
	SGunSound *pGun;
	int i;
}

void CGunSoundManager::Shell(MAv4ref position, EWeapons weapon) {
	SGunSound *pGun;
	int i;
}

SGunSound* CGunSoundManager::GetWeaponSampleData(EWeapons weapon) {
	uint32 i;
}

SBulletSound* CGunSoundManager::GetBulletSampleData(int surface) {
	uint64 val;
	uint32 i;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGunSoundManager, CGunSoundManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GunSoundManager.cppUPaaaa() {}
