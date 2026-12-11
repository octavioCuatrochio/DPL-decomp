// STATUS: NOT STARTED

#include "AICop.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19735;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct FelonAnonymousPositionApproxEqualClass {
private:
	MAv4 m_position;
	
public:
	FelonAnonymousPositionApproxEqualClass& operator=();
	FelonAnonymousPositionApproxEqualClass();
	FelonAnonymousPositionApproxEqualClass();
	bool operator()();
};

struct CharacterGettingInToThisVehicleClass {
private:
	CAutoPtr<const IVehicle,int> m_vehiclePtr;
	
public:
	CharacterGettingInToThisVehicleClass& operator=();
	CharacterGettingInToThisVehicleClass();
	CharacterGettingInToThisVehicleClass();
	bool operator()();
};

struct CAutoPtr<const PedestrianClass,int> {
	PedestrianClass *m_pPointer;
	
	CAutoPtr<const PedestrianClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const PedestrianClass,int>& operator=();
	PedestrianClass* operator->();
	PedestrianClass* operator PedestrianClass *();
	bool operator<();
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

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
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
Class AI::Cop::manager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

Class* AI::Cop::Class::Class(time &someDifferentTime) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	HamsterRandomClass *this;
	uint32 t;
	int seed;
	int i;
}

void AI::Cop::Class::characterSetWeapon(CCharacter &cCharacter, EWeapons weapon) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::characterSetShouldArrest(CCharacter &cCharacter) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::characterClearShouldArrest(CCharacter &cCharacter) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::characterGetInToVehicle(CCharacter &cCharacter, CAutoPtr<IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::characterGetOutOfVehicle(CCharacter &cCharacter) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::characterSetNoFelon(CCharacter &cCharacter) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::characterInvestigateAnonymousFelon(CCharacter &cCharacter, MAv4 &position) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	MAv4 &position;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::characterRespondToFelonSuspect(CCharacter &cCharacter, FelonySystemChaseStatusClass &felonySystemChaseStatus) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	FelonySystemChaseStatusClass &felonySystemChaseStatus;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::removeFelonSuspect(FelonySystemChaseStatusClass &felonySystemChaseStatus) {
	FelonySystemChaseStatusClass &felonySystemChaseStatus;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
}

void AI::Cop::Class::disassociateCharacter(Class &character) {
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > felonAnonymousListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > felonSuspectListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

void AI::Cop::Class::removeCharacter(CCharacter &cCharacter) {
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CCharacter &cCharacter;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	SameCCharacterClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::vehicleAboutToBeDeleted(CAutoPtr<const IVehicle,int> vehiclePtr) {
	bool finished;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	CharacterGettingInToThisVehicleClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
}

void AI::Cop::Class::step(unsigned int characterManagerDrawStepCounter, bool shootFromVehicle) {
	static ColliderVectorClass colliderVector;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > playSoundCharacterListIterator;
	bool anyCharacterPlayingSound;
	size_t size;
	CAutoPtr<const CCharacter,int> playerCCharacterPtr;
	MAv4 playerCCharacterPosition;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	CAutoPtr<PedestrianClass,int> *pedestrianListIterator;
	size_t index;
	CAutoPtr<PedestrianClass,int> &rcpToCopy;
	CAutoPtr<PedestrianClass,int> &from;
	PedestrianClass *p;
	PedestrianClass *from;
	MAv4 pedestrianCCharacterPosition;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > felonAnonymousListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > felonSuspectListIterator;
	CAutoPtr<const IVehicle,int> felonSuspectCCharacterVehiclePtr;
	CAutoPtr<const IVehicle,int> felonSuspectCCharacterEnteringVehiclePtr;
	MAv4 felonSuspectCCharacterPosition;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterListIterator;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterListIterator;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	MAv4 felonSuspectSatellitePosition;
	size_t index;
	ptrdiff_t num_remove;
	Class *begin_ptr;
	Class *to;
	size_t size;
	size_t size;
	size_t size;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > innerCharacterListIterator;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const IVehicle,int> cCharacterVehiclePtr;
	CAutoPtr<const IVehicle,int> cCharacterEnteringVehiclePtr;
	MAv4 position;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > felonSuspectCharacterDataListIterator;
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
	uint32 t;
}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

Class* AI::Cop::Character::Class::Class(Class &_ctor_arg) {}

Class* AI::Cop::Felon::Suspect::Class::Class(Class &_ctor_arg) {
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

unsigned int AI::Cop::getNumberOfStepsUntilSound(HamsterRandomClass &hamsterRandom) {
	HamsterRandomClass *this;
	HamsterRandomClass *this;
}

fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class, 4, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > find_if<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class, 4, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, AI::Cop::FelonAnonymousPositionApproxEqualClass>(fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, FelonAnonymousPositionApproxEqualClass __pred) {
	uint128_t resultI;
	uint64_t result64;
}

void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::push_front(Class &val) {
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &val;
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Class &from;
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	Class &_ctor_arg;
	Class &from;
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> *to;
	void *place;
	Class &val;
	Class &_ctor_arg;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
}

bool AI::Cop::felonAnonymousCharacterPtrListEmpty(Class &felonAnonymous) {}

bool AI::Cop::felonSuspectCharacterDataListEmpty(Class &felonSuspect) {}

void void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::remove_if<bool (*)>(bool (*pred)(/* parameters unknown */)) {
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate(fixed_list_node_pointers *ptr) {
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::CharacterData::Class,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
}

static void __tcf_0() {
	size_t size;
}

fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy>* fuz::fixed_list<AI::Cop::Character::Class *, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> &rhs) {
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> *this;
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

void _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_AICop.cppSzaaaa() {}
