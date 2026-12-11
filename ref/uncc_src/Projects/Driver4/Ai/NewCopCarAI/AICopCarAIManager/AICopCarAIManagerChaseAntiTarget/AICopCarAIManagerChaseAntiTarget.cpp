// STATUS: NOT STARTED

#include "AICopCarAIManagerChaseAntiTarget.h"

struct SHamsterObject_InCage<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass,ECageType_ChaseAntiTarget> {
	SHamsterObject_InCage<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass,ECageType_ChaseAntiTarget>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass>,hamster::SHamsterObject_InCage<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass,ECageType_ChaseAntiTarget> > : SHamsterObject_InCage<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass,ECageType_ChaseAntiTarget> {
};

struct CHamsterObject<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass,ECageType_ChaseAntiTarget> : iif_c<false,hamster::SHamsterObject_OnHeap<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass>,hamster::SHamsterObject_InCage<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass,ECageType_ChaseAntiTarget> > {
};

struct CFactory<AIChaseAntiTargetClass,EFactoryType_ChaseAntiTarget,ECageType_ChaseAntiTarget> : CHamsterObject<AIChaseAntiTargetClass,hamster::EFactoryType,EFactoryType_ChaseAntiTarget,AIChaseAntiTargetClass,ECageType_ChaseAntiTarget> {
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
CFactory<AIChaseAntiTargetClass,EFactoryType_ChaseAntiTarget,ECageType_ChaseAntiTarget> factoryChaseAntiTarget;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

creator_function_return_type hamster::CCagedObjectCreator<AIChaseAntiTargetClass, AIChaseAntiTargetClass, 16>::Create() {}

void _GLOBAL_$I$allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseAntiTarget_AICopCarAIManagerChaseAntiTarget.cppZFaaaa() {}
