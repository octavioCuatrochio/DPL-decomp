// STATUS: NOT STARTED

#include "AIManagerCharacter.h"

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type AIManagerCharacterClass virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerCharacterClass::~AIManagerCharacterClass,
		/* .__delta2 = */ 16552
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerCharacterClass::residentAreaDependantPosition,
		/* .__delta2 = */ 16712
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerCharacterClass::residentAreaDependantRadius,
		/* .__delta2 = */ 16816
	},
	/* [4] = */ {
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
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

bool AIManagerCharacterClass::AIManagerCharacterInitialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, bool goingToGetOut, float timeToGetOut, ECharacterType characterType) {
	MAv4 offset;
	AIVehicleClass *rhs;
	AIVehicleClass *from;
	AIVehicleClass *p;
	AIVehicleClass *from;
	ECharacterType inCharacterType;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
}

void AIManagerCharacterClass::release() {
	CAutoPtr<const ICharacter,int> piToDelete1;
	ICharacter *p;
	ICharacter *from;
}

bool AIManagerCharacterClass::Devirtualise() {
	MAv4 offset;
	tVSCTEntry *pVSCT;
	uint32 uiCharacterCategory;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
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

bool AIManagerCharacterClass::operator==(AIManagerCharacterClass &rhs) {}

AIVirtualCharacterClass AIManagerCharacterClass::GetVirtualCharacter() {}

AIManagerCharacterClass* AIManagerCharacterClass::AIManagerCharacterClass() {
	ResidentAreaDependantInterface *this;
	IInterface *this;
}

void AIManagerCharacterClass::~AIManagerCharacterClass(int __in_chrg) {
	ResidentAreaDependantInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<ICharacter,int> AIManagerCharacterClass::AIManagerCharacterCharacterAutoPtr() {}

CAutoPtr<const AIVehicleClass,int> AIManagerCharacterClass::GetAIVehicleAutoPtr() {}

void AIManagerCharacterClass::SetAIVehicleAutoPtr(CAutoPtr<AIVehicleClass,int> inAIVehicleAutoPtr) {}

bool AIManagerCharacterClass::AIManagerCharacterGoingToGetOut() {}

float AIManagerCharacterClass::AIManagerCharacterTimeToGetOut() {}

void AIManagerCharacterClass::AIManagerCharacterDecrementTimeToGetOut(float timeSinceLastAIManagerCharacterDecrementTimeToGetOut) {}

MAv2 AIManagerCharacterClass::residentAreaDependantPosition() {}

float AIManagerCharacterClass::residentAreaDependantRadius() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Manager_Character_AIManagerCharacter.cppwyaaaa() {}
