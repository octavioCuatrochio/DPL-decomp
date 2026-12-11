// STATUS: NOT STARTED

#include "AIPedestrianState.h"

struct SHamsterObject_OnHeap<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass> {
	SHamsterObject_OnHeap<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass>,hamster::SHamsterObject_InCage<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass,ECageType_End> > : SHamsterObject_OnHeap<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass> {
};

struct CHamsterObject<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass>,hamster::SHamsterObject_InCage<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass,ECageType_End> > {
};

struct CSingleton<PersonalityClass,ESingletonType_AIPersonalityManager,ECageType_End> : CHamsterObject<PersonalityClass,hamster::ESingletonType,ESingletonType_AIPersonalityManager,PersonalityClass,ECageType_End> {
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	ePedestrianReaction& operator*();
	ePedestrianReaction* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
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
CSingleton<PersonalityClass,ESingletonType_AIPersonalityManager,ECageType_End> singleton_AIPersonalityManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

PersonalityClass* PersonalityClass::PersonalityClass() {
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
	ePedestrianReaction *INpActions;
}

void PersonalityClass::initialise() {
	ePedestrianReaction local_None[1];
	ePedestrianReaction local_Worried[1];
	ePedestrianReaction local_Scared[1];
	ePedestrianReaction local_Lost[1];
	ePedestrianReaction local_Gun_Fight[11];
	ePedestrianReaction local_Is_Blocked_Passive[4];
	ePedestrianReaction local_Is_Blocked_Agressive[5];
	ePedestrianReaction local_Avoid_Moving_Object[1];
	ePedestrianReaction local_Bumped[1];
	ePedestrianReaction local_Car_Jacked_Passive[1];
	ePedestrianReaction local_Car_Jacked_Aggressive[1];
	ePedestrianReaction local_Hit_By_Car_Passive[1];
	ePedestrianReaction local_Hit_By_Car_Aggressive[1];
	ePedestrianReaction local_Shot_Miss_Passive[1];
	ePedestrianReaction local_Shot_Miss_Agressive[2];
	ePedestrianReaction local_Shot_Hit_Passive[1];
	ePedestrianReaction local_Shot_Hit_Aggressive[2];
	ePedestrianReaction local_Meleed_Passive[1];
	ePedestrianReaction local_Meleed_Aggressive[2];
	ePedestrianReaction local_Targeted_Passive[2];
	ePedestrianReaction local_Targeted_Aggressive[2];
	ePedestrianReaction local_ACT_BIDI_Blocked[1];
	Personality_State_Reaction_Class Personality_State_Reaction_Matrix_local[16][3];
	PersonalityClass *this;
	ePedestrianReaction *OUTeReaction;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	PersonalityClass *this;
	int iDim1;
	int iDim2;
}

void PersonalityClass::Overrides(uint16 &ui16State) {}

ePedestrianReaction PersonalityClass::GetReaction(uint16 INui16Personality, uint16 INui16State) {
	uint16 ui16Personality;
	uint16 ui16State;
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itBuffer;
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> *this;
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> *this;
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	uint16 iPersonality;
	uint16 iState;
	uint16 shift;
	uint16 Mask;
	uint16 shift;
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itBuffer;
	fixed_node<ePedestrianReaction,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<ePedestrianReaction,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<ePedestrianReaction,fuz::fixed_list_node_pointers> *to;
	void *place;
	uint32 ii;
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

PedestrianAction* PedestrianAction::PedestrianAction(ePedestrianAction INeAction, MAreal INrTime, BehaviourPersistence ePersist, uint8 uiCount) {}

void Personality_State_Reaction_Class::operator=(Personality_State_Reaction_Class &pCopied) {}

Personality_State_Reaction_Class* Personality_State_Reaction_Class::Personality_State_Reaction_Class() {}

Personality_State_Reaction_Class* Personality_State_Reaction_Class::Personality_State_Reaction_Class(ePedestrianReaction *INpActions, int arraySize) {}

ePedestrianReaction Personality_State_Reaction_Class::PedestrianReaction() {}

void PersonalityClass::fillArray(ePedestrianReaction *OUTeReaction, ePedestrianReaction *eReaction, int arraySize) {
	int iSize;
	int index;
}

creator_function_return_type hamster::CHamsterObjectCreator<PersonalityClass, PersonalityClass>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianState.cppFHaaaa() {}
