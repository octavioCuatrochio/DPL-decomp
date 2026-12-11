// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_COP_CHARACTER_AICOPCHARACTER_H
#define PROJECTS_DRIVER4_AI_COP_CHARACTER_AICOPCHARACTER_H

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	none = 0,
	strafe = 1,
	walk = 2,
	run = 3,
	dash = 4,
	numberOf = 5
};

typedef fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> CharacterListClass;

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	getIn = 0,
	getOut = 1,
	numberOf = 2
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	CAutoPtr<IVehicle,int> m_vehiclePtr;
	EVehicleDoor m_vehicleDoor;
	Class m_getInToVehicle;
	
public:
	Class& operator=();
	Class();
private:
	Class();
public:
	CAutoPtr<IVehicle,int> vehiclePtr();
	EVehicleDoor vehicleDoor();
	Class& getInToVehicle(CAutoPtr<IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor);
private:
	bool step();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
	Class& operator=();
	Class();
private:
	Class();
	bool step();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	noFelon = 0,
	investigateAnonymousFelon = 1,
	respondToFelonSuspect = 2,
	numberOf = 3
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Class m_wander;
	
public:
	Class& operator=();
	Class();
private:
	Class();
public:
	Class& wander();
private:
	void step();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Class *m_felonAnonymousPtr;
	Class m_investigate;
	
public:
	Class& operator=();
	Class();
private:
	Class();
	Class();
public:
	Class& felonAnonymous();
	Class& investigate();
private:
	void step();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	Class *m_felonSuspectPtr;
	Class m_surround;
	Class m_advance;
	unsigned int m_numberOfAdvanceStepsCloseToFelon;
	Class m_attack;
	bool m_lineOfArrestOrAttack;
	unsigned int m_lineOfArrestOrAttackTime;
	
public:
	Class& operator=();
	Class();
private:
	Class();
	Class();
public:
	Class& felonSuspect();
	Class& surround();
	Class& advance();
	unsigned int numberOfAdvanceStepsCloseToFelon();
	Class& attack();
	bool lineOfArrestOrAttack();
	unsigned int lineOfArrestOrAttackTime();
private:
	void step();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_numberOfStepsLeft;
	MAv2 m_positionChangeDirectionUnit2d;
	Enum m_speed;
	PHobject *m_PHObjectPtr;
	Instance *m_staticInstancePtr;
	MAv2 m_obstructionNormalDirectionUnit2d;
	unsigned int m_failedCount;
	
public:
	Class& operator=();
	Class();
private:
	Class();
public:
	Class();
	unsigned int numberOfStepsLeft();
	MAv2& positionChangeDirectionUnit2d();
	Enum speed();
	PHobject* PHObjectPtr();
	Instance* staticInstancePtr();
	MAv2& obstructionNormalDirectionUnit2d();
	unsigned int failedCount();
private:
	void step();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	CCharacter *m_cCharacterPtr;
	bool m_shouldArrest;
	bool m_inVehicle;
	CWeapon m_weapon;
	Enum m_vehicleState;
	Class m_vehicleStateGetIn;
	Class m_vehicleStateGetOut;
	Enum m_state;
	Class m_stateNoFelon;
	Class m_stateInvestigateAnonymousFelon;
	Class m_stateRespondToFelonSuspect;
	Class m_collisionResponse;
	unsigned int m_possiblyStuckStepCount;
	unsigned int m_stuckCount;
	MAv2 m_stuckDirectionUnit2d;
	
public:
	Class& operator=();
	Class();
	Class(Class*, int, void);
private:
	Class();
	Class();
	Class();
public:
	CCharacter& cCharacter();
private:
	CCharacter& privateCCharacter();
public:
	bool shouldArrest();
	void setShouldArrest();
	void clearShouldArrest();
	bool inVehicle();
	CWeapon& weapon();
private:
	void setWeapon();
public:
	Enum vehicleState();
	Class& vehicleStateGetIn();
	Class& vehicleStateGetOut();
	Enum state();
	Class& stateNoFelon();
	Class& stateInvestigateAnonymousFelon();
	Class& stateRespondToFelonSuspect();
	Class& collisionResponse();
	unsigned int possiblyStuckStepCount();
	unsigned int stuckCount();
	MAv2& stuckDirectionUnit2d();
private:
	void getInToVehicle();
	void getOutOfVehicle();
	void setNoFelon(HamsterRandomClass &hamsterRandom);
	void investigateAnonymousFelon(Class &felonAnonymous, HamsterRandomClass &hamsterRandom);
	void respondToFelonSuspect(Class &felonSuspect, HamsterRandomClass &hamsterRandom);
	void step();
public:
	bool lineOfSight(CCharacter &shootCharacter, MAv4 &targetPosition, CharacterListClass &characterList, CCharacter *targetCharacter);
};

struct a8 {
};

typedef fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy> ColliderVectorClass;

struct SameCCharacterClass {
private:
	CCharacter *m_cCharacterPtr;
	
public:
	SameCCharacterClass& operator=();
	SameCCharacterClass();
	SameCCharacterClass();
	bool operator()(Class &rhs);
};

struct fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy> {
private:
	a8 m_array[144];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy>*, int, void);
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
	reverse_iterator<AI::Collider::Class *> rbegin();
	reverse_iterator<const AI::Collider::Class *> rbegin();
	reverse_iterator<AI::Collider::Class *> rend();
	reverse_iterator<const AI::Collider::Class *> rend();
	Class& front();
	Class& front();
	Class& back();
	Class& back();
	void push_back();
	void pop_back();
	fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy>& operator=();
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

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void step__Q62AI3Cop9Character5State21RespondToFelonSuspect5ClassRC4MAv4fT1RC18HamsterRandomClassfffbT8R4MAv4RQ42AI9Character5Speed4EnumRfRbN313_RPC10CCharacterT10_T13_(MAv4 &position, float heading, MAv4 &felonSatellitePosition, HamsterRandomClass &hamsterRandom, float walkSpeed, float runSpeed, float dashSpeed, bool canArrest, bool shouldArrest, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, bool &returnStrafeAndWeaponDrawn, bool &returnShootIfWeaponDrawn, bool &returnCrouch, bool &returnCowerIfCrouched, CCharacter *&returnMeleeCCharacterPtr, MAv4 &returnTargetPosition, bool &returnWeaponDrawn);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_Character_AICopCharacter.cppFGaaaa();

#endif // PROJECTS_DRIVER4_AI_COP_CHARACTER_AICOPCHARACTER_H
