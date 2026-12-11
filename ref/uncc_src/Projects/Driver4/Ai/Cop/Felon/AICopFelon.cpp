// STATUS: NOT STARTED

#include "AICopFelon.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19412;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

typedef fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> VectorClass;

// warning: multiple differing types with the same name (name not equal)
struct Class {
private:
	MAv4 m_position;
	bool m_assigned;
	
public:
	Class& operator=();
	Class();
	Class();
	MAv4& position();
	bool assigned();
	void setAssigned();
};

struct fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> {
private:
	a16 m_array[20];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Class& at();
	Class& at();
	Class& operator[]();
	Class& operator[]();
	Class* begin();
	Class* begin();
	Class* end();
	Class* end();
	reverse_iterator<AI::Cop::Felon::Suspect::Satellite::Class *> rbegin();
	reverse_iterator<const AI::Cop::Felon::Suspect::Satellite::Class *> rbegin();
	reverse_iterator<AI::Cop::Felon::Suspect::Satellite::Class *> rend();
	reverse_iterator<const AI::Cop::Felon::Suspect::Satellite::Class *> rend();
	Class& front();
	Class& front();
	Class& back();
	Class& back();
	void push_back();
	void pop_back();
	fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Class* erase();
	Class* erase();
	void clear();
	Class* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Class* typed_array();
	Class* typed_array();
	Class* indexed_pointer();
	Class* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct SameCharacterClass {
private:
	Class *m_characterPtr;
	
public:
	SameCharacterClass& operator=();
	SameCharacterClass();
	SameCharacterClass();
	bool operator()();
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
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void AI::Cop::Felon::Anonymous::Class::addCharacter(Class &character) {
	Class *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AI::Cop::Felon::Suspect::CharacterData::Class::step(MAv4 &felonPosition, VectorClass &satelliteVector) {
	Class *this;
	MAv4 cCharacterPosition;
	Class *closestUnassignedSatelliteVectorIterator;
	float closestUnassignedSatelliteDistanceSquared;
	Class *endSatelliteVectorIterator;
	fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> *this;
	Class *satelliteVectorIterator;
	fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Cop::Felon::Suspect::Satellite::Class,10,ri::fuz_container_failure_policy> *this;
	Class *this;
	Class *this;
	MAreal result;
	Class *this;
	Class *this;
	uint128_t t1;
	uint128_t t2;
}

void AI::Cop::Felon::Suspect::Class::addCharacter(Class &character, HamsterRandomClass &hamsterRandom) {
	Class *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	uint128_t t1;
	uint128_t t2;
	HamsterRandomClass &hamsterRandom;
	Class &character;
	HamsterRandomClass &hamsterRandom;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

bool AI::Cop::Felon::Suspect::Class::arrestOpportunity() {
	CAutoPtr<const CCharacter,int> cCharacterPtr;
}

void AI::Cop::Felon::Suspect::Class::step() {
	MAv4 felonPosition;
	unsigned int numberOfAliveCharacters;
	static VectorClass satelliteVector;
	float minimumCharacterToFelonDistanceSquared;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterDataListIterator;
	size_t size;
	float angle;
	float angleIncrement;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterDataListIterator;
	MAreal result;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterDataListIterator;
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

Class* AI::Cop::Felon::Anonymous::Class::Class(MAv4 &position, Class &character) {
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Felon::Anonymous::Class::removeCharacter(Class &character) {}

float AI::Cop::Felon::Suspect::CharacterData::getSatelliteRadius(HamsterRandomClass &hamsterRandom) {
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

Class* AI::Cop::Felon::Suspect::CharacterData::Class::Class(HamsterRandomClass &hamsterRandom, Class &character, MAv4 &satellitePosition) {
	HamsterRandomClass &hamsterRandom;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

CCharacter& AI::Cop::Felon::Suspect::cCharacter(FelonySystemChaseStatusClass &felonySystemChaseStatus) {}

float AI::Cop::Felon::Suspect::relevantFelonLevel(FelonySystemChaseStatusClass &felonySystemChaseStatus) {
	FelonySystemChaseStatusClass *this;
	FelonySystemChaseStatusClass *this;
	FelonySystemChaseStatusClass *this;
}

Class* AI::Cop::Felon::Suspect::Class::Class(HamsterRandomClass &hamsterRandom, FelonySystemChaseStatusClass &felonySystemChaseStatus, Class &character) {
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

void fuz::fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class, 10, ri::fuz_container_failure_policy>::push_back(Class &val) {
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &val;
	fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &from;
	fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	Class &from;
	fixed_node<AI::Cop::Felon::Suspect::CharacterData::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Felon::Suspect::Class::removeCharacter(Class &character) {}

void AI::Cop::Felon::Suspect::Class::arrest() {
	FelonySystemChaseStatusClass &felonySystemChaseStatus;
	FelonySystemChaseStatusClass *this;
}

static void __tcf_0() {
	size_t size;
}

void fuz::fixed_list<AI::Cop::Character::Class *, 8, ri::fuz_container_failure_policy>::remove(Class *&val) {
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void fuz::fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class, 10, ri::fuz_container_failure_policy>::remove_if<AI::Cop::Felon::Suspect::SameCharacterClass>(SameCharacterClass pred) {
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_Felon_AICopFelon.cpp9Aaaaa() {}
