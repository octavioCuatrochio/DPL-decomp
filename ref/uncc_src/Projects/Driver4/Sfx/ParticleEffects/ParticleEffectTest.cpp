// STATUS: NOT STARTED

#include "ParticleEffectTest.h"

struct CParticleEffectTest {
private:
	bool m_bStepCalled;
	bool m_bEffectsActive;
	uint32_t m_uiCounter;
	PARTICLE_EFFECT_HANDLE m_hParticleEffect1;
	PARTICLE_EFFECT_HANDLE m_hParticleEffect2;
	
public:
	CParticleEffectTest& operator=();
	CParticleEffectTest();
	CParticleEffectTest();
	CParticleEffectTest(CParticleEffectTest*, int, void);
	void Step();
};

struct SHamsterObject_OnHeap<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest> {
	SHamsterObject_OnHeap<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest>,hamster::SHamsterObject_InCage<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest,ECageType_End> > : SHamsterObject_OnHeap<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest> {
};

struct CHamsterObject<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest>,hamster::SHamsterObject_InCage<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest,ECageType_End> > {
};

struct CSingleton<CParticleEffectTest,ESingletonType_ParticleEffectTest,ECageType_End> : CHamsterObject<CParticleEffectTest,hamster::ESingletonType,ESingletonType_ParticleEffectTest,CParticleEffectTest,ECageType_End> {
};

Type EffectType;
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
CSingleton<CParticleEffectTest,ESingletonType_ParticleEffectTest,ECageType_End> singleton_particleeffecttest;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CParticleEffectTest::Step() {
	MAv4 v4PlayerPos;
	MAv4 v4ParticleEffect1Pos;
	MAv4 v4ParticleEffect2Pos;
	MAm4 m4Transform;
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

CParticleEffectTest* CParticleEffectTest::CParticleEffectTest() {}

void CParticleEffectTest::~CParticleEffectTest(int __in_chrg) {}

creator_function_return_type hamster::CHamsterObjectCreator<CParticleEffectTest, CParticleEffectTest>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_ParticleEffects_ParticleEffectTest.cppXEaaaa() {}
