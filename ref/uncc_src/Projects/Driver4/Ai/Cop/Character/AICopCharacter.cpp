// STATUS: NOT STARTED

#include "AICopCharacter.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb14868;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	health = 0,
	persue = 1,
	obstruct = 2,
	arrest = 3,
	investigate = 4,
	stopCar = 5,
	stopGun = 6,
	maximumFelony = 7,
	NumberOf = 8
};

typedef fixed_vector<const AI::Cop::Character::Class *,48,ri::fuz_container_failure_policy> PtrVectorClass;

struct fixed_vector<const AI::Cop::Character::Class *,48,ri::fuz_container_failure_policy> {
private:
	a4 m_array[48];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<const AI::Cop::Character::Class *,48,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Class*& at();
	Class*& at();
	Class*& operator[]();
	Class*& operator[]();
	Class** begin();
	Class** begin();
	Class** end();
	Class** end();
	reverse_iterator<const AI::Cop::Character::Class **> rbegin();
	reverse_iterator<const AI::Cop::Character::Class *const *> rbegin();
	reverse_iterator<const AI::Cop::Character::Class **> rend();
	reverse_iterator<const AI::Cop::Character::Class *const *> rend();
	Class*& front();
	Class*& front();
	Class*& back();
	Class*& back();
	void push_back();
	void pop_back();
	fixed_vector<const AI::Cop::Character::Class *,48,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Class** erase();
	Class** erase();
	void clear();
	Class** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Class** typed_array();
	Class** typed_array();
	Class** indexed_pointer();
	Class** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

typedef fixed_vector<CharacterSoundManager::Category::Cop::Enum,8,ri::fuz_container_failure_policy> CharacterSoundManagerCategoryCopVectorClass;

struct fixed_vector<CharacterSoundManager::Category::Cop::Enum,8,ri::fuz_container_failure_policy> {
private:
	a4 m_array[8];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CharacterSoundManager::Category::Cop::Enum,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Enum& at();
	Enum& at();
	Enum& operator[]();
	Enum& operator[]();
	Enum* begin();
	Enum* begin();
	Enum* end();
	Enum* end();
	reverse_iterator<CharacterSoundManager::Category::Cop::Enum *> rbegin();
	reverse_iterator<const CharacterSoundManager::Category::Cop::Enum *> rbegin();
	reverse_iterator<CharacterSoundManager::Category::Cop::Enum *> rend();
	reverse_iterator<const CharacterSoundManager::Category::Cop::Enum *> rend();
	Enum& front();
	Enum& front();
	Enum& back();
	Enum& back();
	void push_back();
	void pop_back();
	fixed_vector<CharacterSoundManager::Category::Cop::Enum,8,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Enum* erase();
	Enum* erase();
	void clear();
	Enum* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Enum* typed_array();
	Enum* typed_array();
	Enum* indexed_pointer();
	Enum* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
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
size_t boost::mpl::size_t<8>::value;

bool AI::Cop::Character::VehicleState::GetIn::Class::step(MAv4 &position, float heading, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, CAutoPtr<IVehicle,int> &returnVehiclePtr, bool &returnEnterOrExitVehicleImmediately) {
	MAm4 vehicleMatrix;
	bool vehicle;
	bool copBehindCamera;
	bool vehicleBehindCamera;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	float doorPositionIgnore;
	ePartSubType doorPartIgnore;
	MAv4 vehicleDoorAnimStartVehicleSpacePosition;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	MAm4 *this;
	MAv4 &rhs;
	MAm4 gameCameraMatrix;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

bool AI::Cop::Character::VehicleState::GetOut::Class::step(CCharacter &cCharacter, CAutoPtr<IVehicle,int> &returnVehiclePtr, bool &returnCrouch) {
	MAv4 exitUp;
	MAv4 exitHeading;
	MAv4 exitPosition;
	eCharacterOrientation exitOrientation;
	MAv4 exitVehicleUp;
	uint128_t t1;
	uint128_t t2;
	CCharacter *this;
	CAutoPtr<IVehicle,int> *this;
}

Class* AI::Cop::Character::State::RespondToFelonSuspect::Class::Class(HamsterRandomClass &hamsterRandom) {
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 *this;
}

Class* AI::Cop::Character::State::RespondToFelonSuspect::Class::Class(MAv4 &position, Class &felonSuspect, HamsterRandomClass &hamsterRandom) {
	uint128_t t1;
	uint128_t t2;
	MAv4 felonSuspectCCharacterPosition;
	Class *this;
}

void step__Q62AI3Cop9Character5State21RespondToFelonSuspect5ClassRC4MAv4fT1RC18HamsterRandomClassfffbT8R4MAv4RQ42AI9Character5Speed4EnumRfRbN313_RPC10CCharacterT10_T13_(MAv4 &position, float heading, MAv4 &felonSatellitePosition, HamsterRandomClass &hamsterRandom, float walkSpeed, float runSpeed, float dashSpeed, bool canArrest, bool shouldArrest, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, bool &returnStrafeAndWeaponDrawn, bool &returnShootIfWeaponDrawn, bool &returnCrouch, bool &returnCowerIfCrouched, CCharacter *&returnMeleeCCharacterPtr, MAv4 &returnTargetPosition, bool &returnWeaponDrawn) {
	bool &returnStrafeAndWeaponDrawn;
	CCharacter &felonSuspectCCharacter;
	MAv4 felonSuspectCCharacterPosition;
	MAv4 toFelonSuspectCCharacterDirection;
	float toFelonSuspectCCharacterDistanceSquared;
	float toFelonSuspectCCharacterDistance;
	float reciprocalToFelonSuspectCCharacterDistance;
	MAv4 toFelonSuspectCCharacterDirectionUnit;
	float felonLevel;
	Class *this;
	uint128_t t1;
	uint128_t t2;
	bool melee;
	Class *this;
	bool melee;
	uint128_t t1;
	uint128_t t2;
	PHLineCollisionParameters lineCollisionParameters;
	PHLineCollisionResult lineCollisionResult;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal result;
}

Class* AI::Cop::Character::Class::Class(CCharacter &cCharacter, HamsterRandomClass &hamsterRandom, bool shouldArrest) {
	uint128_t t1;
	uint128_t t2;
	MAv2 result;
	MAv2 result;
	MAv2 result;
}

Class* AI::Cop::Character::Class::Class(CCharacter &cCharacter, HamsterRandomClass &hamsterRandom, Class &felonAnonymous, bool shouldArrest) {
	Class &felonAnonymous;
	HamsterRandomClass &hamsterRandom;
	Class *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
}

Class* AI::Cop::Character::Class::Class(CCharacter &cCharacter, HamsterRandomClass &hamsterRandom, Class &felonSuspect, bool shouldArrest) {
	uint128_t t1;
	uint128_t t2;
	MAv2 result;
	MAv2 result;
	MAv2 result;
}

void AI::Cop::Character::Class::step(HamsterRandomClass &hamsterRandom, MAv4 &felonSatellitePosition, ColliderVectorClass &colliderVector, unsigned int numberOfNonCopColliders, bool shootFromVehicle, CharacterListClass &characterList, bool playSound) {
	MAm4 cCharacterMatrix;
	MAv4 position;
	MAv2 positionXZ;
	float heading;
	MAv2 headingDirectionUnit2d;
	float health;
	CAutoPtr<IVehicle,int> cCharacterVehiclePtr;
	static PtrVectorClass inVehiclePtrVector;
	MAv4 positionChangeDirectionUnit;
	Enum positionChangeSpeed;
	float headingChangePerGameStep;
	bool crouch;
	bool cowerIfCrouched;
	bool strafeAndWeaponDrawn;
	bool shootIfWeaponDrawn;
	CCharacter *meleeCCharacterPtr;
	bool weaponDrawn;
	MAv4 targetPosition;
	CAutoPtr<IVehicle,int> vehiclePtr;
	bool enterOrExitVehicleImmediately;
	EVehicleDoor vehicleDoor;
	bool directToDoor;
	PHobject *collisionExcludePHobjectPtr;
	bool stepState;
	MAv2 positionChangeDirection2d;
	float positionChange2dLengthSquared;
	float positionChange2dLength;
	float reciprocalPositionChange2dLength;
	MAv2 positionChangeDirectionUnit2d;
	bool collidedWithObject;
	PHCharacterWorldCollisionResult characterWorldCollisionResult;
	Class *collidedColliderPtr;
	MAv2 colliderCollisionNormalDirectionUnit2d;
	MAm4 *this;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterListIterator;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	float heading;
	HamsterRandomClass &hamsterRandom;
	Class *this;
	bool thisVehiclesGunMan;
	HamsterRandomClass &hamsterRandom;
	MAreal z;
	MAreal x;
	MAreal x;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv2 result;
	fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy> *this;
	bool possiblyStuck;
	MAm4 afterStepCCharacterMatrix;
	MAv2 afterStepPositionXZ;
	MAv2 positionChangeXZ;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Collider::Class,48,ri::fuz_container_failure_policy> *this;
	CharacterSoundManagerCategoryCopVectorClass characterSoundManagerCategoryCopVector;
	float felonLevel;
	CCharacter &felonSuspectCCharacter;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	bool respondToCollision;
	MAv2 obstructionNormalDirectionUnit2d;
	PHobject *PHObjectPtr;
	Instance *staticInstancePtr;
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv2 obstructionNormalDirection;
	float obstructionNormalLengthSquared;
	float obstructionNormalLength;
	float reciprocalObstructionNormalLength;
	MAv2 result;
	MAv2 obstructionNormalDirection;
	float obstructionNormalLengthSquared;
	float obstructionNormalLength;
	float reciprocalObstructionNormalLength;
	MAv2 result;
	PHobject *vehicleStateGetInVehicleHandlingInternalPHobjectPtr;
	int resultIndex;
	float stepDistanceSquared;
	float stepDistance;
	float reciprocalStepDistance;
	MAv2 stepDirectionUnit2d;
	MAv2 result;
	bool constructed;
	MAv2 collisionTangentDirectionUnit2dArray[2];
	float collisionTangentDirectionUnitDotPositionChangeDirectionUnit2dArray[2];
	unsigned int collisionResponseFailedCount;
	MAreal y;
	MAreal y;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 &positionChangeDirectionUnit2d;
	Enum speed;
	PHobject *PHObjectPtr;
	Instance *staticInstancePtr;
	unsigned int failedCount;
}

bool AI::Cop::Character::Class::lineOfSight(CCharacter &shootCharacter, MAv4 &targetPosition, CharacterListClass &characterList, CCharacter *targetCharacter) {
	MAv4 shootPosition;
	float halfFieldOfView;
	float distanceToShootOverCrouched;
	MAv2 targetPositionXY;
	MAv2 shootPositionXY;
	MAv2 shooterToTarget;
	float shooterDotTarget;
	float shooterToTargetNormLength;
	float reciprocalShooterToTargetNormLength;
	MAv2 shooterToTargetNorm;
	MAv4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv2 result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterListIterator;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> *this;
	MAv4 cCharacterPosition;
	MAv2 cCharacterPositionXY;
	MAv2 testCopToTarget;
	MAv2 shooterToTestCop;
	float shooterDotTestCop;
	float shooterToTestCopNormLength;
	float reciprocalShooterToTestCopNormLength;
	MAv2 shooterToTestCopNorm;
	bool obstructed;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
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

void HamsterRandomClass::seed(int seed) {
	int i;
}

Class* AI::Cop::Character::VehicleState::GetIn::Class::Class(CAutoPtr<IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor) {}

Class* AI::Cop::Character::VehicleState::GetOut::Class::Class() {}

Class* AI::Cop::Character::State::NoFelon::Class::Class(Class &wander) {}

void AI::Cop::Character::State::NoFelon::Class::step(MAv4 &position, HamsterRandomClass &hamsterRandom, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed) {}

Class* AI::Cop::Character::State::InvestigateAnonymousFelon::Class::Class(Class &felonAnonymous, HamsterRandomClass &hamsterRandom) {
	Class *this;
}

Class& AI::Cop::Character::State::InvestigateAnonymousFelon::Class::felonAnonymous() {}

void AI::Cop::Character::State::InvestigateAnonymousFelon::Class::step(MAv4 &position, float heading, HamsterRandomClass &hamsterRandom, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, MAv4 &returnTargetPosition) {
	Class *this;
}

Class& AI::Cop::Character::State::RespondToFelonSuspect::Class::felonSuspect() {}

Class* AI::Cop::Character::CollisionResponse::Class::Class() {
	MAv2 result;
	MAv2 result;
}

void AI::Cop::Character::CollisionResponse::Class::step(MAv4 &returnPositionChangeDirectionUnit, float &returnHeadingChangePerGameStep, bool &returnCrouch, Enum &returnSpeed) {
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void AI::Cop::Character::Class::getInToVehicle(CAutoPtr<IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor) {
	bool setVehicleStateGetIn;
}

void AI::Cop::Character::Class::getOutOfVehicle() {}

void AI::Cop::Character::Class::setNoFelon(HamsterRandomClass &hamsterRandom) {}

void AI::Cop::Character::Class::investigateAnonymousFelon(Class &felonAnonymous, HamsterRandomClass &hamsterRandom) {
	Class &felonAnonymous;
	HamsterRandomClass &hamsterRandom;
	Class *this;
}

void AI::Cop::Character::Class::respondToFelonSuspect(Class &felonSuspect, HamsterRandomClass &hamsterRandom) {}

static void __tcf_0() {}

bool AI::Cop::Character::SameCCharacterClass::operator()(Class &rhs) {}

int32 HamsterRandomClass::asInt32() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_Character_AICopCharacter.cppFGaaaa() {}
