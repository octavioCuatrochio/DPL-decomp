// STATUS: NOT STARTED

#include "AIFelonySystemPatrolCharacter.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11363;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_InCage<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass,ECageType_PatrolCharacter> {
	SHamsterObject_InCage<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass,ECageType_PatrolCharacter>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass>,hamster::SHamsterObject_InCage<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass,ECageType_PatrolCharacter> > : SHamsterObject_InCage<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass,ECageType_PatrolCharacter> {
};

struct CHamsterObject<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass,ECageType_PatrolCharacter> : iif_c<false,hamster::SHamsterObject_OnHeap<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass>,hamster::SHamsterObject_InCage<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass,ECageType_PatrolCharacter> > {
};

struct CFactory<AIFelonySystemPatrolCharacterClass,EFactoryType_PatrolCharacter,ECageType_PatrolCharacter> : CHamsterObject<AIFelonySystemPatrolCharacterClass,hamster::EFactoryType,EFactoryType_PatrolCharacter,AIFelonySystemPatrolCharacterClass,ECageType_PatrolCharacter> {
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
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CFactory<AIFelonySystemPatrolCharacterClass,EFactoryType_PatrolCharacter,ECageType_PatrolCharacter> factoryPatrolCharacter;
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

void AIFelonySystemPatrolCharacterClass::~AIFelonySystemPatrolCharacterClass(int __in_chrg) {}

creator_function_return_type hamster::CCagedObjectCreator<AIFelonySystemPatrolCharacterClass, AIFelonySystemPatrolCharacterClass, 20>::Create() {}

void _GLOBAL_$I$allocate__t24__default_alloc_template2b0i0Uiz__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolCharacter_AIFelonySystemPatrolCharacter.cppGHaaaa() {}
