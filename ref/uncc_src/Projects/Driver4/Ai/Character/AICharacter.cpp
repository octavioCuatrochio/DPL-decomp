// STATUS: NOT STARTED

#include "AICharacter.h"

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	MAv4 m_startPosition;
	MAv4 m_directionUnit;
	float m_length;
	bool m_headingCached;
	float m_cachedHeading;
	
public:
	Class& operator=();
	Class();
	Class();
	MAv4& startPosition();
	MAv4& directionUnit();
	float length();
	float heading();
	bool headingCached();
	float cachedHeading();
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
GroundInfo AI::Character::collisionGroundInfo;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void AI::Character::stepWithVelocity(CCharacter &cCharacter, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool scaredAnimationIfRunning, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, CCharacter *meleeCCharacterPtr, bool indiscriminateMelee, bool weaponDrawn, bool reloadIfWeaponDrawn, float inaccuracy, CAutoPtr<IVehicle,int> vehiclePtr, bool enterOrExitVehicleImmediately, EVehicleDoor vehicleDoor, CAutoPtr<CTarget,int> pTarget, MAv4 &targetPosition, bool arrested, CWeapon &passAndReturnWeapon, bool constrainPositionChange, ECollisionType collisionType, EPhysicsObjectTypes collisionPhysicsObjectTypes, float collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision, bool &returnCollidedWithObject, PHobject *collisionExcludePHobjectPtr, PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, unsigned int colliderArraySize, Class *colliderArray, Class *&returnCollidedColliderPtr, MAv2 &returnColliderCollisionNormalDirectionUnit2d) {
	bool indiscriminateMelee;
	bool weaponDrawn;
	bool reloadIfWeaponDrawn;
	bool enterOrExitVehicleImmediately;
	bool arrested;
	CWeapon &passAndReturnWeapon;
	bool constrainPositionChange;
	EPhysicsObjectTypes collisionPhysicsObjectTypes;
	PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult;
	MAm4 beforeStepMatrix;
	MAv2 beforeStepPosition2d;
	MAv2 result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal dummy;
	CWeapon *pToCopy;
	CWeapon *from;
	CWeapon *p;
	IWeapon *from;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAm4 characterMatrix;
	static SCharacterCollisionParams collisionParams;
	MAreal result;
	MAreal result;
	MAreal result;
	MAm4 matrix;
	MAv2 positionChange2dPerGameStep;
	float positionChange2dDistanceSquared;
	float positionChange2dDistance;
	float reciprocalPositionChange2dDistance;
	MAv2 positionChange2dDirectionUnit;
	MAm4 afterStepMatrix;
	MAv2 afterStepPosition2d;
	MAv2 stepPositionChange2d;
	float parameter;
	float maximumPositionChange2dDistance;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAm4 afterStepMatrix;
	MAv2 afterStepPosition2d;
	MAv2 stepPositionChange2d;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	Class *colliderPtr;
	unsigned int colliderIndex;
	MAv2 colliderPosition;
	MAv2 beforeStepPositionToColliderPositionDirection2d;
	Class *this;
	MAv2 result;
	MAv2 afterStepPositionToColliderPositionDirection2d;
	Class *this;
	MAv2 result;
	MAreal result;
	Class *this;
	Class *this;
	float intersectionParameter[2];
	MAv2 collisionPosition;
	MAv2 collisionNormalDirection;
	float collisionNormalLengthSquared;
	float collisionNormalLength;
	float reciprocalCollisionNormalLength;
	MAv2 result;
	MAv2 result;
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
	uint128_t t1;
	uint128_t t1;
}

float AI::Character::Speed::enumToFloat(Enum value, CCharacter &cCharacter) {}

float AI::Character::Line::Class::heading() {}

MAv4 AI::Character::chestPosition(CCharacter &cCharacter) {
	MAv4 position;
	uint128_t t1;
	uint128_t t2;
}

void AI::Character::stepWithSpeed(CCharacter &cCharacter, MAv4 &initialPosition, MAv4 &positionChangeDirectionUnit, Enum positionChangeSpeed, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool scaredAnimationIfRunning, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, CCharacter *meleeCCharacterPtr, bool indiscriminateMelee, bool weaponDrawn, bool reloadIfWeaponDrawn, float inaccuracy, CAutoPtr<IVehicle,int> vehiclePtr, bool enterOrExitVehicleImmediately, EVehicleDoor vehicleDoor, CAutoPtr<CTarget,int> pTarget, MAv4 &targetPosition, bool arrested, CWeapon &passAndReturnWeapon, bool constrainPositionChange, ECollisionType collisionType, EPhysicsObjectTypes collisionPhysicsObjectTypes, float collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision, bool &returnCollidedWithObject, PHobject *collisionExcludePHobjectPtr, PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, unsigned int colliderArraySize, Class *colliderArray, Class *&returnCollidedColliderPtr, MAv2 &returnColliderCollisionNormalDirectionUnit2d) {
	bool shootIfWeaponDrawn;
	CCharacter *meleeCCharacterPtr;
	bool indiscriminateMelee;
	bool weaponDrawn;
	bool reloadIfWeaponDrawn;
	bool enterOrExitVehicleImmediately;
	EVehicleDoor vehicleDoor;
	MAv4 &targetPosition;
	bool arrested;
	CWeapon &passAndReturnWeapon;
	bool constrainPositionChange;
	ECollisionType collisionType;
	EPhysicsObjectTypes collisionPhysicsObjectTypes;
	bool &returnCollidedWithObject;
	PHobject *collisionExcludePHobjectPtr;
	PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult;
	unsigned int colliderArraySize;
	Class *colliderArray;
	Class *&returnCollidedColliderPtr;
	MAv2 &returnColliderCollisionNormalDirectionUnit2d;
	MAv4 positionChangePerGameStep;
	CCharacter &cCharacter;
	MAv4 *this;
	MAreal dummy;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Character_AICharacter.cppeGaaaa() {}
