// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_CHARACTER_AICHARACTER_H
#define PROJECTS_DRIVER4_AI_CHARACTER_AICHARACTER_H

enum EPhysicsObjectTypes {
	ePHOTNone = 0,
	ePHOTStatics = 1,
	ePHOTSmashables = 2,
	ePHOTDynamics = 4,
	ePHOTStaticsAndSmashables = 3,
	ePHOTStaticsAndDynamics = 5,
	ePHOTSmashablesAndDynamics = 6,
	ePHOTAll = 7
};

enum ECollisionType {
	ccmOBJECT_AND_LINE_COLLISION = 0,
	ccmLINE_CHECK_ONLY = 1,
	ccmOBJECT_COLLISION_ONLY = 2,
	ccmNO_COLLISION = 3
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type IInterface virtual table[3];
extern GroundInfo AI::Character::collisionGroundInfo;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AI::Character::stepWithVelocity(CCharacter &cCharacter, MAv4 &initialPosition, MAv4 &positionChangePerGameStep, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool scaredAnimationIfRunning, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, CCharacter *meleeCCharacterPtr, bool indiscriminateMelee, bool weaponDrawn, bool reloadIfWeaponDrawn, float inaccuracy, CAutoPtr<IVehicle,int> vehiclePtr, bool enterOrExitVehicleImmediately, EVehicleDoor vehicleDoor, CAutoPtr<CTarget,int> pTarget, MAv4 &targetPosition, bool arrested, CWeapon &passAndReturnWeapon, bool constrainPositionChange, ECollisionType collisionType, EPhysicsObjectTypes collisionPhysicsObjectTypes, float collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision, bool &returnCollidedWithObject, PHobject *collisionExcludePHobjectPtr, PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, unsigned int colliderArraySize, Class *colliderArray, Class *&returnCollidedColliderPtr, MAv2 &returnColliderCollisionNormalDirectionUnit2d);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
float AI::Character::Speed::enumToFloat(Enum value, CCharacter &cCharacter);
MAv4 AI::Character::chestPosition(CCharacter &cCharacter);
void AI::Character::stepWithSpeed(CCharacter &cCharacter, MAv4 &initialPosition, MAv4 &positionChangeDirectionUnit, Enum positionChangeSpeed, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool scaredAnimationIfRunning, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, CCharacter *meleeCCharacterPtr, bool indiscriminateMelee, bool weaponDrawn, bool reloadIfWeaponDrawn, float inaccuracy, CAutoPtr<IVehicle,int> vehiclePtr, bool enterOrExitVehicleImmediately, EVehicleDoor vehicleDoor, CAutoPtr<CTarget,int> pTarget, MAv4 &targetPosition, bool arrested, CWeapon &passAndReturnWeapon, bool constrainPositionChange, ECollisionType collisionType, EPhysicsObjectTypes collisionPhysicsObjectTypes, float collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision, bool &returnCollidedWithObject, PHobject *collisionExcludePHobjectPtr, PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, unsigned int colliderArraySize, Class *colliderArray, Class *&returnCollidedColliderPtr, MAv2 &returnColliderCollisionNormalDirectionUnit2d);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Character_AICharacter.cppeGaaaa();

#endif // PROJECTS_DRIVER4_AI_CHARACTER_AICHARACTER_H
