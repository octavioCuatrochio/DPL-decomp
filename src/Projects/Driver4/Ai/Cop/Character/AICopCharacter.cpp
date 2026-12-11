// STATUS: PORTED untested: 0x147cc8(lineOfSight: PS2 crashes on the random list nodes; reviewed twice by hand)
// bucket: manual   PS2 file: Projects/Driver4/Ai/Cop/Character/AICopCharacter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Cop/Character/AICopCharacter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>
#include <cmath>
extern "C" int atexit(void (*function)(void));

// (0, 0, 0, 1): built with pextlw/pcpyld from 0 and 1.0f in the PS2 code.
// VU0 vmul.xyzw then vaddy.x / vaddz.x / vaddw.x: ((x + y) + z) + w.
static float HADot4(const float a[4], const float b[4]) {
	float m[4];
	for (int i = 0; i < 4; i++) m[i] = a[i] * b[i];
	return ((m[0] + m[1]) + m[2]) + m[3];
}

// PC scratch for the Class constructor's member initialisers (not a PS2 variable).
static EVehicleDoor s_copCtorVehicleDoor;
alignas(16) static unsigned char s_copCtorWeaponBuf[sizeof(CWeapon)];

// Inlined CWeapon construction of Class::Class: m_weaponData from the weapons store (era 1 -> weapon 7, else 0),
// counters 0, m_bInfiniteClips 1. Copy-constructing m_weapon from it keeps the PC vtable and adds no call.
static CWeapon *HACopWeaponPrototype() {
	IWeaponsStore *store = (IWeaponsStore *)_7hamster_g_aSingletons[ESingletonType_WeaponsStore];
	EWeapons weapon = (EWeapons)(((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->GetEra() == 1 ? 7 : 0);
	struct WeaponData *weaponData = &store->weaponData(weapon);
	memset(s_copCtorWeaponBuf, 0, sizeof(s_copCtorWeaponBuf));
	CWeapon *w = (CWeapon *)s_copCtorWeaponBuf;
	w->m_weaponData = weaponData;
	w->m_totalAmmo = 0;
	w->m_ammo = 0;
	w->m_bInfiniteClips = true;
	w->m_fireCounter = 0;
	w->m_accuracyCounter = 0;
	return w;
}

// GetVehicleDoor() is called before GetVehicle() for m_vehicleStateGetIn.
static struct CAutoPtr_IVehicle_int_ HACopVehicleAfterDoor(struct CCharacter &cCharacter) {
	s_copCtorVehicleDoor = cCharacter.GetVehicleDoor();
	return cCharacter.GetVehicle();
}

static struct MAv2 HAMakeV2(float x, float y) {
	struct MAv2 v;
	const float f[2] = {x, y};
	memcpy(&v, f, sizeof(f));
	return v;
}

static struct MAv4 HAOrigin() {
	struct MAv4 v;
	const float f[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	memcpy(&v.m_Vector, f, sizeof(f));
	return v;
}

// 0x145d08 AI::Cop::Character::VehicleState::GetIn::Class::step
bool AI__Cop__Character__VehicleState__GetIn__Class::step(struct MAv4 &position, float heading, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, struct CAutoPtr_IVehicle_int_ &returnVehiclePtr, bool &returnEnterOrExitVehicleImmediately) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 vehicleMatrix;
	// bool vehicle;
	// bool copBehindCamera;
	// bool vehicleBehindCamera;
	// float doorPositionIgnore;
	// ePartSubType doorPartIgnore;
	// struct MAv4 vehicleDoorAnimStartVehicleSpacePosition;
	// struct CAutoPtr_IVehicle_int_ &rcpToCopy;
	// struct CAutoPtr_IVehicle_int_ &from;
	// struct MAv4 &rhs;
	// struct MAm4 gameCameraMatrix;
	// MAreal result;
	struct IVehicle *vehiclePtr = m_vehiclePtr.m_pPointer;
	struct IMovingObject *movingObject = static_cast<struct IMovingObject *>(vehiclePtr);
	bool canGetIn = false;
	struct MAm4 vehicleMatrix = movingObject->GetMatrix();
	bool vehicle = false;
	struct CAutoPtr_ICharacter_int_ noCharacter;
	noCharacter.m_pPointer = nullptr;
	if (IsVehicleEntryDoorAvailable(m_vehiclePtr, m_vehicleDoor, true, true, noCharacter)) {
		if (fabsf(m_vehiclePtr.m_pPointer->GetSpeed()) < 0.1f) { // 0x3dcccccd
			canGetIn = true;
		}
	}
	if (canGetIn) {
		struct CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = m_vehiclePtr.m_pPointer;
		eVehicleType vehicleClass = ((CVehicleSpecification *)m_vehiclePtr.m_pPointer->GetSpecification().m_pPointer)->GetVehicleClass();
		bool vehicleBike = vehicleClass == 3 || vehicleClass == 9 || vehicleClass == 10;
		float doorPositionIgnore = 0.0f;
		ePartSubType doorPartIgnore = (ePartSubType)0;
		bool ignoreDoor = IgnoreDoorOpen(constVehicle, m_vehicleDoor, doorPositionIgnore, doorPartIgnore, 0.5f);
		constVehicle.m_pPointer = m_vehiclePtr.m_pPointer;
		struct MAv4 vehicleDoorAnimStartVehicleSpacePosition =
		    getDoorAnimStartVehicleSpacePosition(constVehicle, m_vehicleDoor, &vehicleMatrix, !ignoreDoor);
		constVehicle.m_pPointer = m_vehiclePtr.m_pPointer;
		float doorHeading = getDoorAnimStartWorldSpaceHeading(constVehicle, m_vehicleDoor);
		float vehicleWidth = static_cast<struct IMovingObject *>(m_vehiclePtr.m_pPointer)->movingObjectWidth();
		float vehicleLength = static_cast<struct IMovingObject *>(m_vehiclePtr.m_pPointer)->movingObjectLength();
		m_getInToVehicle.step(position, heading, vehicleMatrix, vehicleWidth, vehicleLength, vehicleDoorAnimStartVehicleSpacePosition,
		    vehicleBike, doorHeading, returnPositionChangeDirectionUnit, returnPositionChangeSpeed, returnHeadingChangePerGameStep, vehicle);
	}
	float pos[4], vehPos[4], toVehicle[4];
	memcpy(pos, &position.m_Vector, sizeof(pos));
	memcpy(vehPos, &vehicleMatrix.m_Matrix.col[3], sizeof(vehPos));
	for (int i = 0; i < 4; i++) toVehicle[i] = vehPos[i] - pos[i];
	bool copBehindCamera = false;
	bool vehicleBehindCamera = false;
	struct GameCamera *gameCamera = GameCamera::GetInstance();
	if (gameCamera != nullptr) {
		struct MAm4 gameCameraMatrix = gameCamera->GetCameraMatrix();
		float camAt[4], camPos[4], back[4], d[4];
		memcpy(camAt, &gameCameraMatrix.m_Matrix.col[2], sizeof(camAt));
		memcpy(camPos, &gameCameraMatrix.m_Matrix.col[3], sizeof(camPos));
		for (int i = 0; i < 4; i++) back[i] = 0.0f - camAt[i]; // vf0 - col2 (vf0.w = 1)
		back[3] = 1.0f - camAt[3];
		back[3] = back[3] - 1.0f;
		for (int i = 0; i < 4; i++) d[i] = pos[i] - camPos[i];
		float dotCop = HADot4(back, d);
		float lenSqCop = HADot4(d, d);
		if (!(0.0f < dotCop) && !(lenSqCop < 0.25f)) { // 0x3e800000
			copBehindCamera = true;
		}
		for (int i = 0; i < 4; i++) d[i] = vehPos[i] - camPos[i];
		float dotVehicle = HADot4(back, d);
		float lenSqVehicle = HADot4(d, d);
		if (!(0.0f < dotVehicle) && !(lenSqVehicle < 1.0f)) {
			vehicleBehindCamera = true;
		}
	}
	if (copBehindCamera && vehicleBehindCamera && HADot4(toVehicle, toVehicle) < 400.0f) { // 0x43c80000
		returnVehiclePtr.m_pPointer = m_vehiclePtr.m_pPointer;
		returnEnterOrExitVehicleImmediately = true;
	} else {
		returnVehiclePtr.m_pPointer = vehicle ? m_vehiclePtr.m_pPointer : nullptr;
		returnEnterOrExitVehicleImmediately = false;
	}
	return !canGetIn;
}

// 0x1460c8 AI::Cop::Character::VehicleState::GetOut::Class::step
bool AI__Cop__Character__VehicleState__GetOut__Class::step(struct CCharacter &cCharacter, struct CAutoPtr_IVehicle_int_ &returnVehiclePtr, bool &returnCrouch) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 exitUp;
	// struct MAv4 exitHeading;
	// struct MAv4 exitPosition;
	// eCharacterOrientation exitOrientation;
	// struct MAv4 exitVehicleUp;
	// uint128_t t1;
	// uint128_t t2;
	EVehicleDoor vehicleDoor = cCharacter.GetVehicleDoor();
	struct MAv4 exitUp = HAOrigin();
	struct MAv4 exitHeading = cCharacter.GetHeadingVector();
	struct MAv4 exitPosition = cCharacter.GetPosition();
	eCharacterOrientation exitOrientation = (eCharacterOrientation)-1;
	struct MAv4 exitVehicleUp = HAOrigin();
	if (cCharacter.m_data.m_inCarStateMachine.ExitVehicleGetDoor(exitUp, exitHeading, exitPosition, exitOrientation, exitVehicleUp) != vehicleDoor) {
		return true;
	}
	returnVehiclePtr.m_pPointer = nullptr;
	returnCrouch = false;
	return false;
}

// 0x1461b8 AI::Cop::Character::State::RespondToFelonSuspect::Class::Class
AI__Cop__Character__State__RespondToFelonSuspect__Class::AI__Cop__Character__State__RespondToFelonSuspect__Class(struct HamsterRandomClass &hamsterRandom)
	: m_surround(m_surround), m_advance(m_advance), m_attack(m_attack) {  // PS2 runs no member ctors: leave the bytes alone
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	m_felonSuspectPtr = nullptr;
	::new (&m_surround) AI__Character__Surround__Class(hamsterRandom);
	struct MAv4 t1 = HAOrigin();
	struct MAv4 t2 = HAOrigin();
	::new (&m_advance) AI__Character__Advance__Class(t1, t2, hamsterRandom);
	m_numberOfAdvanceStepsCloseToFelon = 0;
	struct MAv4 t3 = HAOrigin();
	struct MAv4 t4 = HAOrigin();
	struct HamsterRandomClass random;
	memset(&random, 0, sizeof(random));
	random.seed(0x1e22b);
	::new (&m_attack) AI__Character__Attack__Class(t3, t4, 15, 150, 4, 4, random);
	m_lineOfArrestOrAttack = true;
	m_lineOfArrestOrAttackTime = 0;
}

// 0x1462a0 AI::Cop::Character::State::RespondToFelonSuspect::Class::Class
AI__Cop__Character__State__RespondToFelonSuspect__Class::AI__Cop__Character__State__RespondToFelonSuspect__Class(struct MAv4 &position, struct AI__Cop__Felon__Suspect__Class &felonSuspect, struct HamsterRandomClass &hamsterRandom)
	: m_surround(m_surround), m_advance(m_advance), m_attack(m_attack) {  // PS2 runs no member ctors: leave the bytes alone
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 felonSuspectCCharacterPosition;
	m_felonSuspectPtr = &felonSuspect;
	::new (&m_surround) AI__Character__Surround__Class(hamsterRandom);
	struct MAv4 t1 = HAOrigin();
	::new (&m_advance) AI__Character__Advance__Class(position, t1, hamsterRandom);
	m_numberOfAdvanceStepsCloseToFelon = 0;
	struct MAv4 t2 = HAOrigin();
	::new (&m_attack) AI__Character__Attack__Class(position, t2, 15, 150, 4, 4, hamsterRandom);
	m_lineOfArrestOrAttackTime = 0;
	m_lineOfArrestOrAttack = true;
	struct FelonySystemChaseStatusClass *chaseStatus = felonSuspect.m_felonySystemChaseStatusPtr;
	bool highFelony = 0.9f < AI__Cop__Felon__Suspect__relevantFelonLevel(*chaseStatus); // 0x3f666666
	struct MAv4 felonSuspectCCharacterPosition = AI__Cop__Felon__Suspect__cCharacter(*chaseStatus).GetPosition();
	alignas(16) unsigned char buf[sizeof(AI__Character__Attack__Class)];
	memset(buf, 0, sizeof(buf));
	AI__Character__Attack__Class *attack = ::new (buf) AI__Character__Attack__Class(position, felonSuspectCCharacterPosition, 15,
	    highFelony ? 60 : 150, highFelony ? 5 : 4, highFelony ? 5 : 4, hamsterRandom);
	memcpy(&m_attack, attack, sizeof(m_attack));
}

// 0x146438 step__Q62AI3Cop9Character5State21RespondToFelonSuspect5ClassRC4MAv4fT1RC18HamsterRandomClassfffbT8R4MAv4RQ42AI9Character5Speed4EnumRfRbN313_RPC10CCharacterT10_T13_
void AI__Cop__Character__State__RespondToFelonSuspect__Class::step(struct MAv4 &position, float heading, struct MAv4 &felonSatellitePosition, struct HamsterRandomClass &hamsterRandom, float walkSpeed, float runSpeed, float dashSpeed, bool canArrest, bool shouldArrest, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, bool &returnStrafeAndWeaponDrawn, bool &returnShootIfWeaponDrawn, bool &returnCrouch, bool &returnCowerIfCrouched, struct CCharacter *&returnMeleeCCharacterPtr, struct MAv4 &returnTargetPosition, bool &returnWeaponDrawn) {
	// locals in the PS2 build (incl. inlined callees):
	// bool &returnStrafeAndWeaponDrawn;
	// struct CCharacter &felonSuspectCCharacter;
	// struct MAv4 felonSuspectCCharacterPosition;
	// struct MAv4 toFelonSuspectCCharacterDirection;
	// float toFelonSuspectCCharacterDistanceSquared;
	// float toFelonSuspectCCharacterDistance;
	// float reciprocalToFelonSuspectCCharacterDistance;
	// struct MAv4 toFelonSuspectCCharacterDirectionUnit;
	// float felonLevel;
	// uint128_t t1;
	// uint128_t t2;
	// bool melee;
	// struct PHLineCollisionParameters lineCollisionParameters;
	// struct PHLineCollisionResult lineCollisionResult;
	// MAreal result;
	// walkSpeed / runSpeed / dashSpeed are not read by the PS2 code.
	struct FelonySystemChaseStatusClass *chaseStatus = m_felonSuspectPtr->m_felonySystemChaseStatusPtr;
	struct CCharacter *felonCCharacter = &AI__Cop__Felon__Suspect__cCharacter(*chaseStatus);
	struct MAv4 felonPosition = felonCCharacter->GetPosition();
	struct MAv4 directionUnused;
	memset(&directionUnused, 0, sizeof(directionUnused));
	float felonDistanceSquared = 3.4028235e+38f; // 0x7f7fffff (data 0x42cc38)
	float felonDistance = 3.4028235e+38f;
	float felonReciprocalDistance = 0.0f;
	struct MAv4 felonDirectionUnit = AI__directionUnit(position, felonPosition, directionUnused, felonDistanceSquared, felonDistance,
	    felonReciprocalDistance);
	returnPositionChangeDirectionUnit = felonDirectionUnit;
	returnPositionChangeSpeed = (Enum__8_28228)0;
	returnHeadingChangePerGameStep = 0.0f;
	returnStrafeAndWeaponDrawn = true;
	returnShootIfWeaponDrawn = false;
	returnCrouch = false;
	returnCowerIfCrouched = false;
	returnMeleeCCharacterPtr = nullptr;
	returnTargetPosition = felonCCharacter->GetTargettablePosition();
	returnWeaponDrawn = true;
	float felonLevel = AI__Cop__Felon__Suspect__relevantFelonLevel(*chaseStatus);
	bool arrestOpportunity = m_felonSuspectPtr->arrestOpportunity();
	bool surround = true;
	if (shouldArrest && arrestOpportunity) {
		if (1e-05f < felonCCharacter->GetHealth() && !felonCCharacter->IsArrested() && 0.0f < felonLevel) { // 0x3727c5ac
			surround = false;
			bool melee = false;
			m_advance.step(position, hamsterRandom, felonPosition, returnPositionChangeDirectionUnit, returnPositionChangeSpeed,
			    returnStrafeAndWeaponDrawn, melee);
			if (melee) {
				returnMeleeCCharacterPtr = felonCCharacter;
			}
			if (!canArrest || !m_lineOfArrestOrAttack) {
				m_numberOfAdvanceStepsCloseToFelon = 0;
			} else if (m_numberOfAdvanceStepsCloseToFelon >= 31) {
				m_felonSuspectPtr->arrest();
			} else if (felonDistance < 1.5f) { // 0x3fc00000
				m_numberOfAdvanceStepsCloseToFelon = m_numberOfAdvanceStepsCloseToFelon + 1;
			}
		}
	} else if (m_felonSuspectPtr->m_numberOfWarnSteps == 0 && 1e-05f < felonCCharacter->GetHealth() && !felonCCharacter->IsArrested() &&
	           0.0f < felonLevel && m_lineOfArrestOrAttack) {
		surround = false;
		bool highFelony = 0.9f < felonLevel; // 0x3f666666
		bool melee = false;
		m_attack.step(
		    position, 15, highFelony ? 60 : 150, 4, 6, highFelony ? 5 : 4, highFelony ? 5 : 4, hamsterRandom, felonPosition,
		    returnPositionChangeDirectionUnit, returnPositionChangeSpeed, returnStrafeAndWeaponDrawn, returnShootIfWeaponDrawn,
		    returnCrouch, returnCowerIfCrouched, melee);
		if (melee) {
			returnMeleeCCharacterPtr = felonCCharacter;
		}
	}
	if (surround) {
		m_surround.step(position, felonPosition, felonSatellitePosition, hamsterRandom, returnPositionChangeDirectionUnit,
		    returnPositionChangeSpeed, returnStrafeAndWeaponDrawn);
		if (felonLevel <= 0.0f) {
			returnStrafeAndWeaponDrawn = false;
		}
	}
	if (m_lineOfArrestOrAttackTime != 0) {
		m_lineOfArrestOrAttackTime = m_lineOfArrestOrAttackTime - 1;
		return;
	}
	// Line check from 1.4 above the cop along the felon direction, over the felon distance.
	float pos[4], dir[4];
	memcpy(pos, &position.m_Vector, sizeof(pos));
	memcpy(dir, &felonDirectionUnit.m_Vector, sizeof(dir));
	float start[4] = {pos[0] + 0.0f, pos[1] + 1.4f, pos[2] + 0.0f, 0.0f}; // 0x3fb33333; w = vf0.w - vf0.w
	alignas(16) unsigned char paramsBuf[sizeof(PHLineCollisionParameters)];
	memset(paramsBuf, 0, sizeof(paramsBuf));
	PHLineCollisionParameters &params = *(PHLineCollisionParameters *)paramsBuf;
	params.exclude = nullptr;
	memcpy(&params.point, start, sizeof(start));
	float direction[3] = {dir[0], dir[1], dir[2]};
	memcpy(&params.direction, direction, sizeof(direction));
	params.length = felonDistance;
	params.lineCheck = 0x80;
	alignas(16) unsigned char resultBuf[sizeof(PHLineCollisionResult)];
	memset(resultBuf, 0, sizeof(resultBuf));
	PHLineCollisionResult &result = *(PHLineCollisionResult *)resultBuf;
	phLineCollision(g_physics_engine, &params, &result, 1, 0.0f, nullptr, nullptr, 4);
	m_lineOfArrestOrAttack = result.result != 2;
	m_lineOfArrestOrAttackTime = 30;
}

// 0x146908 AI::Cop::Character::Class::Class
AI__Cop__Character__Class::AI__Cop__Character__Class(struct CCharacter &cCharacter, struct HamsterRandomClass &hamsterRandom, bool shouldArrest)
    // Member initialisers keep the PS2 call order: GetVehicle, GetEra, weaponData, CWeapon::Initialise, GetVehicle,
    // GetVehicleDoor, GetVehicle, GetInToVehicle::Class.
    : m_cCharacterPtr(&cCharacter), m_shouldArrest(shouldArrest),
      m_inVehicle(cCharacter.GetVehicle().m_pPointer != nullptr),
      m_weapon(*HACopWeaponPrototype()),
      m_vehicleState((m_weapon.CWeapon::Initialise(m_weapon.m_weaponData, 999, true, 0),
                      (Enum__45_35664)(cCharacter.GetVehicle().m_pPointer == nullptr))),
      m_vehicleStateGetIn{HACopVehicleAfterDoor(cCharacter), s_copCtorVehicleDoor},
      // the PS2 runs no member constructors here: self-copy leaves these members' bytes untouched
      m_stateNoFelon(m_stateNoFelon), m_stateInvestigateAnonymousFelon(m_stateInvestigateAnonymousFelon),
      m_stateRespondToFelonSuspect(m_stateRespondToFelonSuspect), m_collisionResponse(m_collisionResponse) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv2 result;
	m_state = (Enum__45_35683)0;
	struct MAv4 position = cCharacter.GetPosition();
	alignas(16) unsigned char wanderBuf[sizeof(AI__Character__Wander__Class)];
	memset(wanderBuf, 0, sizeof(wanderBuf));
	AI__Character__Wander__Class *wander = ::new (wanderBuf) AI__Character__Wander__Class(position, hamsterRandom);
	memcpy(&m_stateNoFelon.m_wander, wander, sizeof(m_stateNoFelon.m_wander));
	struct MAv4 origin = HAOrigin();
	alignas(16) unsigned char investigateBuf[sizeof(AI__Character__Investigate__Class)];
	memset(investigateBuf, 0, sizeof(investigateBuf));
	AI__Character__Investigate__Class *investigate = ::new (investigateBuf) AI__Character__Investigate__Class(origin, hamsterRandom);
	m_stateInvestigateAnonymousFelon.m_felonAnonymousPtr = nullptr;
	memcpy(&m_stateInvestigateAnonymousFelon.m_investigate, investigate, sizeof(m_stateInvestigateAnonymousFelon.m_investigate));
	::new (&m_stateRespondToFelonSuspect) AI__Cop__Character__State__RespondToFelonSuspect__Class(hamsterRandom);
	const float unitY[2] = {0.0f, 1.0f};
	m_collisionResponse.m_numberOfStepsLeft = 0;
	memcpy(&m_collisionResponse.m_positionChangeDirectionUnit2d, unitY, sizeof(unitY));
	m_collisionResponse.m_speed = (Enum__8_28228)0;
	m_collisionResponse.m_PHObjectPtr = nullptr;
	m_collisionResponse.m_staticInstancePtr = nullptr;
	memcpy(&m_collisionResponse.m_obstructionNormalDirectionUnit2d, unitY, sizeof(unitY));
	// m_collisionResponse.m_failedCount (0x140) is not written by the PS2 constructor.
	m_possiblyStuckStepCount = 0;
	m_stuckCount = 0;
	memcpy(&m_stuckDirectionUnit2d, unitY, sizeof(unitY));
}

// 0x146b60 AI::Cop::Character::Class::step
void AI__Cop__Character__Class::step(struct HamsterRandomClass &hamsterRandom, struct MAv4 &felonSatellitePosition, ColliderVectorClass &colliderVector, unsigned int numberOfNonCopColliders, bool shootFromVehicle, CharacterListClass &characterList, bool playSound) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 cCharacterMatrix;
	// struct MAv4 position;
	// struct MAv2 positionXZ;
	// float heading;
	// struct MAv2 headingDirectionUnit2d;
	// float health;
	// struct CAutoPtr_IVehicle_int_ cCharacterVehiclePtr;
	// PtrVectorClass inVehiclePtrVector;
	// struct MAv4 positionChangeDirectionUnit;
	// Enum__8_28228 positionChangeSpeed;
	// float headingChangePerGameStep;
	// bool crouch;
	// bool cowerIfCrouched;
	// bool strafeAndWeaponDrawn;
	// bool shootIfWeaponDrawn;
	// struct CCharacter *meleeCCharacterPtr;
	// bool weaponDrawn;
	// struct MAv4 targetPosition;
	// struct CAutoPtr_IVehicle_int_ vehiclePtr;
	// bool enterOrExitVehicleImmediately;
	// EVehicleDoor vehicleDoor;
	// bool directToDoor;
	// PHobject *collisionExcludePHobjectPtr;
	// bool stepState;
	// struct MAv2 positionChangeDirection2d;
	// float positionChange2dLengthSquared;
	// float positionChange2dLength;
	// float reciprocalPositionChange2dLength;
	// struct MAv2 positionChangeDirectionUnit2d;
	// bool collidedWithObject;
	// struct PHCharacterWorldCollisionResult characterWorldCollisionResult;
	// struct AI__Collider__Class *collidedColliderPtr;
	// struct MAv2 colliderCollisionNormalDirectionUnit2d;
	// MAreal result;
	// struct MAv2 result;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ characterListIterator;
	// MAreal dummy;
	// struct HamsterRandomClass &hamsterRandom;
	// bool thisVehiclesGunMan;
	// MAreal z;
	// MAreal y;
	// bool possiblyStuck;
	// struct MAm4 afterStepCCharacterMatrix;
	// struct MAv2 afterStepPositionXZ;
	// struct MAv2 positionChangeXZ;
	// CharacterSoundManagerCategoryCopVectorClass characterSoundManagerCategoryCopVector;
	// float felonLevel;
	// struct CCharacter &felonSuspectCCharacter;
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// bool respondToCollision;
	// struct MAv2 obstructionNormalDirectionUnit2d;
	// PHobject *PHObjectPtr;
	// struct static_inst__Instance *staticInstancePtr;
	// struct MAv2 obstructionNormalDirection;
	// float obstructionNormalLengthSquared;
	// float obstructionNormalLength;
	// float reciprocalObstructionNormalLength;
	// PHobject *vehicleStateGetInVehicleHandlingInternalPHobjectPtr;
	// int resultIndex;
	// float stepDistanceSquared;
	// float stepDistance;
	// float reciprocalStepDistance;
	// struct MAv2 stepDirectionUnit2d;
	// bool constructed;
	// struct MAv2 collisionTangentDirectionUnit2dArray[2];
	// float collisionTangentDirectionUnitDotPositionChangeDirectionUnit2dArray[2];
	// unsigned int collisionResponseFailedCount;
	// struct MAv2 &positionChangeDirectionUnit2d;
	// Enum__8_28228 speed;
	// unsigned int failedCount;
	struct CCharacter *cop = m_cCharacterPtr;
	struct MAm4 cCharacterMatrix = cop->GetMatrix();
	struct MAv4 position;
	memcpy(&position.m_Vector, &cCharacterMatrix.m_Matrix.col[3], sizeof(position.m_Vector));
	float pos[4];
	memcpy(pos, &position.m_Vector, sizeof(pos));
	float positionXZ[2] = {pos[0], pos[2]};
	float heading = cop->GetHeading();
	float headingSin = vu0_sin(heading);
	float headingCos = vu0_cos(heading);
	float headingVector[4] = {headingSin, 0.0f, headingCos, 0.0f};
	float health = cop->GetHealth();
	struct CAutoPtr_IVehicle_int_ cCharacterVehiclePtr = cop->GetVehicle();
	bool wasInVehicle = m_inVehicle;
	m_inVehicle = cCharacterVehiclePtr.m_pPointer != nullptr;
	if (cCharacterVehiclePtr.m_pPointer == nullptr && wasInVehicle && m_vehicleState != 1) {
		m_vehicleState = (Enum__45_35664)1; // getOut (GetOut::Class is empty)
	}
	PtrVectorClass &inVehiclePtrVector = AI__Cop__Character__Class__step__inVehiclePtrVector;
	if (AI__Cop__Character__Class__step__inVehiclePtrVector__guard == 0) {
		AI__Cop__Character__Class__step__inVehiclePtrVector__guard = 1;
		inVehiclePtrVector.m_size = 0;
		atexit(__tcf_0);
	}
	inVehiclePtrVector.m_size = 0; // inlined fixed_vector::clear()
	if (cCharacterVehiclePtr.m_pPointer != nullptr) {
		struct fixed_list_node_pointers *end = &characterList.m_end;
		for (struct fixed_list_node_pointers *node = characterList.m_end.next; node != end; node = node->next) {
			struct AI__Cop__Character__Class *character =
			    &static_cast<struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *>(node)->value;
			if (character->m_cCharacterPtr->GetVehicle__c().m_pPointer == cCharacterVehiclePtr.m_pPointer) {
				inVehiclePtrVector.m_array[(uint32_t)inVehiclePtrVector.m_size] = character;
				inVehiclePtrVector.m_size = (uint32_t)(inVehiclePtrVector.m_size + 1);
			}
		}
	}
	// targetPosition = (position + 3 * heading) + (0, 1, 0, 0); positionChangeDirectionUnit = (0, 0, 1, 0).
	float target[4];
	for (int i = 0; i < 4; i++) target[i] = pos[i] + headingVector[i] * 3.0f;
	const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	for (int i = 0; i < 4; i++) target[i] = target[i] + up[i];
	struct MAv4 targetPosition;
	memcpy(&targetPosition.m_Vector, target, sizeof(target));
	struct MAv4 positionChangeDirectionUnit;
	const float forward[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	memcpy(&positionChangeDirectionUnit.m_Vector, forward, sizeof(forward));
	Enum__8_28228 positionChangeSpeed = (Enum__8_28228)0;
	float headingChangePerGameStep = 0.0f;
	bool crouch = false;
	bool cowerIfCrouched = false;
	bool strafeAndWeaponDrawn = false;
	bool shootIfWeaponDrawn = false;
	struct CCharacter *meleeCCharacterPtr = nullptr;
	bool weaponDrawn = false;
	struct CAutoPtr_IVehicle_int_ vehiclePtr = cCharacterVehiclePtr;
	bool enterOrExitVehicleImmediately = false;
	EVehicleDoor vehicleDoor = (EVehicleDoor)0;
	bool directToDoor = false;
	PHobject *collisionExcludePHobjectPtr = nullptr;
	bool stepState = true;
	if (1e-05f < health) { // 0x3727c5ac
		if (m_vehicleState != 0) {
			if (m_inVehicle) {
				stepState = m_vehicleStateGetOut.step(*cop, vehiclePtr, crouch);
			}
		} else if (!m_inVehicle) {
			bool getInStep = m_vehicleStateGetIn.step(position, heading, positionChangeDirectionUnit, positionChangeSpeed,
			    headingChangePerGameStep, vehiclePtr, enterOrExitVehicleImmediately);
			struct IVehicle *getInVehicle = m_vehicleStateGetIn.m_vehiclePtr.m_pPointer;
			if (m_stuckCount == 0) {
				stepState = getInStep;
			}
			if (m_vehicleStateGetIn.m_getInToVehicle.m_directToDoorCount == 0) {
				directToDoor = !stepState;
			}
			vehicleDoor = m_vehicleStateGetIn.m_vehicleDoor;
			struct CAutoPtr_IHandling_int_ handling = getInVehicle->GetHandling();
			if (handling.m_pPointer != nullptr && !stepState) {
				collisionExcludePHobjectPtr = static_cast<struct IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
			}
		}
		if (stepState) {
			if (m_state == 1) {
				targetPosition = m_stateInvestigateAnonymousFelon.m_felonAnonymousPtr->m_position;
				m_stateInvestigateAnonymousFelon.m_investigate.step(position, heading, m_stateInvestigateAnonymousFelon.m_felonAnonymousPtr->m_position,
				    hamsterRandom, positionChangeDirectionUnit, positionChangeSpeed, headingChangePerGameStep);
			} else if (m_state == 2) {
				float walkSpeed = AI__Character__Speed__enumToFloat((Enum__8_28228)2, *m_cCharacterPtr);
				float runSpeed = AI__Character__Speed__enumToFloat((Enum__8_28228)3, *m_cCharacterPtr);
				float dashSpeed = AI__Character__Speed__enumToFloat((Enum__8_28228)4, *m_cCharacterPtr);
				bool canArrest = false;
				if (!m_inVehicle && !m_cCharacterPtr->IsDecomposing() && !m_cCharacterPtr->IsBallistic() && !m_cCharacterPtr->IsMeleed() &&
				    !m_cCharacterPtr->IsDead()) {
					canArrest = !m_cCharacterPtr->IsLyingDown();
				}
				m_stateRespondToFelonSuspect.step(
				    position, heading, felonSatellitePosition, hamsterRandom, walkSpeed, runSpeed, dashSpeed, canArrest, m_shouldArrest,
				    positionChangeDirectionUnit, positionChangeSpeed, headingChangePerGameStep, strafeAndWeaponDrawn, shootIfWeaponDrawn, crouch,
				    cowerIfCrouched, meleeCCharacterPtr, targetPosition, weaponDrawn);
				if (m_inVehicle) {
					bool thisVehiclesGunMan = true;
					if ((uint32_t)inVehiclePtrVector.m_size >= 2) {
						thisVehiclesGunMan = m_cCharacterPtr->GetVehicleDoor() != 0;
					}
					if (!shootFromVehicle || !thisVehiclesGunMan) {
						strafeAndWeaponDrawn = false;
						shootIfWeaponDrawn = false;
						meleeCCharacterPtr = nullptr;
						weaponDrawn = false;
					}
				}
			} else {
				m_stateNoFelon.m_wander.step(position, hamsterRandom, positionChangeDirectionUnit, positionChangeSpeed);
			}
		}
	}
	bool getInFailed = m_vehicleState == 0 && !stepState;
	if (m_collisionResponse.m_numberOfStepsLeft != 0) {
		m_collisionResponse.m_numberOfStepsLeft = m_collisionResponse.m_numberOfStepsLeft - 1;
		float responseDir[2];
		memcpy(responseDir, &m_collisionResponse.m_positionChangeDirectionUnit2d, sizeof(responseDir));
		const float dir4[4] = {responseDir[0], 0.0f, responseDir[1], 0.0f};
		memcpy(&positionChangeDirectionUnit.m_Vector, dir4, sizeof(dir4));
		headingChangePerGameStep = 0.0f;
		positionChangeSpeed = m_collisionResponse.m_speed;
		crouch = false;
	}
	float dir[4];
	memcpy(dir, &positionChangeDirectionUnit.m_Vector, sizeof(dir));
	struct MAv2 positionChangeDirection2d = HAMakeV2(dir[0], dir[2]);
	float positionChange2dLengthSquared = 0.0f;
	float positionChange2dLength = 0.0f;
	float reciprocalPositionChange2dLength = 0.0f;
	struct MAv2 positionChangeDirectionUnit2dV = AI__directionUnit(positionChangeDirection2d, positionChange2dLengthSquared,
	    positionChange2dLength, reciprocalPositionChange2dLength);
	float unit2d[2];
	memcpy(unit2d, &positionChangeDirectionUnit2dV, sizeof(unit2d));
	if (m_stuckCount != 0) {
		m_stuckCount = m_stuckCount - 1;
		float stuckDir[2];
		memcpy(stuckDir, &m_stuckDirectionUnit2d, sizeof(stuckDir));
		if (unit2d[0] * stuckDir[0] + unit2d[1] * stuckDir[1] < 0.0f) {
			m_stuckCount = 0;
		} else {
			positionChangeSpeed = (Enum__8_28228)0;
		}
	}
	if (shootIfWeaponDrawn) {
		struct CCharacter *targetCharacter = nullptr;
		if (m_state == 2) {
			targetCharacter = &AI__Cop__Felon__Suspect__cCharacter(*m_stateRespondToFelonSuspect.m_felonSuspectPtr->m_felonySystemChaseStatusPtr);
		}
		shootIfWeaponDrawn = lineOfSight(*m_cCharacterPtr, targetPosition, characterList, targetCharacter);
	}
	bool collidedWithObject = false;
	struct AI__Collider__Class *collidedColliderPtr = nullptr;
	struct MAv2 colliderCollisionNormalDirectionUnit2d = HAMakeV2(0.0f, 1.0f);
	alignas(16) unsigned char wcrBuf[sizeof(PHCharacterWorldCollisionResult)];
	memset(wcrBuf, 0, sizeof(wcrBuf));
	PHCharacterWorldCollisionResult &characterWorldCollisionResult = *(PHCharacterWorldCollisionResult *)wcrBuf;
	struct AI__Collider__Class *colliderArray = (struct AI__Collider__Class *)colliderVector.m_array;
	bool useColliders = !directToDoor && !getInFailed;
	struct CAutoPtr_CTarget_int_ noTarget;
	noTarget.m_pPointer = nullptr;
	AI__Character__stepWithSpeed(*m_cCharacterPtr, position, positionChangeDirectionUnit, positionChangeSpeed, heading,
	    headingChangePerGameStep, crouch, cowerIfCrouched, false, strafeAndWeaponDrawn, shootIfWeaponDrawn, meleeCCharacterPtr, false,
	    weaponDrawn, false, 0.2f /* 0x3e4ccccd */, vehiclePtr, enterOrExitVehicleImmediately, vehicleDoor, noTarget, targetPosition, false,
	    m_weapon, false, (ECollisionType)0, (EPhysicsObjectTypes)7, pos[1], collidedWithObject, collisionExcludePHobjectPtr,
	    characterWorldCollisionResult, useColliders ? (unsigned int)colliderVector.m_size : 0u, useColliders ? colliderArray : nullptr,
	    collidedColliderPtr, colliderCollisionNormalDirectionUnit2d);
	if (m_stuckCount == 0) {
		bool possiblyStuck = false;
		bool checkStuck = false;
		if (positionChangeSpeed != 0 && !m_cCharacterPtr->IsMeleeing()) {
			checkStuck = m_cCharacterPtr->GetCrouchState() == 0;
		}
		if (checkStuck) {
			struct MAm4 afterStepCCharacterMatrix = m_cCharacterPtr->GetMatrix();
			float after[4];
			memcpy(after, &afterStepCCharacterMatrix.m_Matrix.col[3], sizeof(after));
			float changeX = after[0] - positionXZ[0];
			float changeZ = after[2] - positionXZ[1];
			float changeLengthSquared = changeX * changeX + changeZ * changeZ;
			float expected = AI__Character__Speed__enumToFloat(positionChangeSpeed, *m_cCharacterPtr) * 0.008333334f; // 0x3c088889
			expected = expected * 0.5f;
			expected = expected * expected;
			if (changeLengthSquared < expected) {
				possiblyStuck = true;
			}
		}
		if (possiblyStuck) {
			m_possiblyStuckStepCount = m_possiblyStuckStepCount + 1;
		} else {
			m_possiblyStuckStepCount = 0;
		}
		if (m_possiblyStuckStepCount == 16) {
			m_stuckCount = 120;
			memcpy(&m_stuckDirectionUnit2d, unit2d, sizeof(unit2d));
			m_possiblyStuckStepCount = 0;
		}
	}
	CCharacterSoundManager *soundManager = (CCharacterSoundManager *)_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager];
	struct CAutoPtr_const_IMovingObject_int_ movingObject;
	movingObject.m_pPointer = static_cast<struct IMovingObject *>(m_cCharacterPtr);
	if (!soundManager->IsCharacterPlayingSound(movingObject) && !m_inVehicle && 1e-05f < health && !m_cCharacterPtr->IsMeleed()) {
		if (collidedColliderPtr != nullptr && m_state != 2) {
			uint32_t colliderIndex = (uint32_t)(collidedColliderPtr - colliderArray);
			if (colliderIndex < numberOfNonCopColliders) {
				struct CAutoPtr_const_CCharacter_int_ character;
				character.m_pPointer = m_cCharacterPtr;
				soundManager->PlayCharacterSound(character, 2);
			}
		} else if (playSound) {
			unsigned int categories[8];
			unsigned int numberOfCategories = 0;
			if (m_state == 2) {
				struct FelonySystemChaseStatusClass *chaseStatus = m_stateRespondToFelonSuspect.m_felonSuspectPtr->m_felonySystemChaseStatusPtr;
				float felonLevel = AI__Cop__Felon__Suspect__relevantFelonLevel(*chaseStatus);
				if (0.0f < felonLevel) {
					struct CCharacter &felonSuspectCCharacter = AI__Cop__Felon__Suspect__cCharacter(*chaseStatus);
					if (1e-05f < felonSuspectCCharacter.GetHealth()) {
						if (felonSuspectCCharacter.IsArrested()) {
							categories[numberOfCategories++] = 3;
						} else {
							bool vehicle = felonSuspectCCharacter.GetVehicle__c().m_pPointer != nullptr ||
							    felonSuspectCCharacter.GetEnteringVehicle__c().m_pPointer != nullptr;
							categories[numberOfCategories++] = vehicle ? 5 : 1;
							if (felonSuspectCCharacter.IsWeaponDrawn()) {
								categories[numberOfCategories++] = 6;
							}
							if (0.9f < felonLevel) { // 0x3f666666
								categories[numberOfCategories++] = 7;
							}
						}
					}
				}
			} else if (m_state == 1) {
				numberOfCategories = 1;
				categories[0] = 4;
			}
			if (numberOfCategories != 0) {
				// inlined HamsterRandomClass::asInt32
				int index = hamsterRandom.m_index;
				int newIndex = index != 0 ? index - 1 : 16;
				int otherIndex = (newIndex + 5) % 17;
				hamsterRandom.m_index = newIndex;
				hamsterRandom.m_state[newIndex] = (int)((uint32_t)hamsterRandom.m_state[newIndex] + (uint32_t)hamsterRandom.m_state[otherIndex]);
				uint32_t value = (uint32_t)hamsterRandom.m_state[hamsterRandom.m_index];
				struct CAutoPtr_const_CCharacter_int_ character;
				character.m_pPointer = m_cCharacterPtr;
				soundManager->PlayCharacterSound(character, categories[value % numberOfCategories]);
			}
		}
	}
	if (collidedColliderPtr == nullptr && !collidedWithObject) {
		return;
	}
	float obstruction[2] = {0.0f, 1.0f};
	PHobject *PHObjectPtr = nullptr;
	struct static_inst__Instance *staticInstancePtr = nullptr;
	bool respondToCollision = true;
	if (collidedColliderPtr != nullptr) {
		memcpy(obstruction, &colliderCollisionNormalDirectionUnit2d, sizeof(obstruction));
	} else if (characterWorldCollisionResult.m_iValidResults != 0 && characterWorldCollisionResult.m_wcResult != nullptr) {
		struct PHWorlCollisionResult *wcResult = characterWorldCollisionResult.m_wcResult;
		float normal[4];
		memcpy(normal, &wcResult->normal, sizeof(normal));
		const float n4[4] = {normal[0], normal[1], normal[2], 0.0f};
		const float upAxis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		float lengthSquared = 0.0f, length = 0.0f, reciprocalLength = 0.0f;
		struct MAv2 obstructionNormalDirection;
		if (fabsf(HADot4(n4, upAxis)) < 0.5f) {
			obstructionNormalDirection = HAMakeV2(normal[0], normal[2]);
		} else {
			obstructionNormalDirection = HAMakeV2(-dir[0], -dir[2]);
		}
		struct MAv2 unit = AI__directionUnit(obstructionNormalDirection, lengthSquared, length, reciprocalLength);
		memcpy(obstruction, &unit, sizeof(obstruction));
		if (m_vehicleState == 0) {
			struct CAutoPtr_IHandling_int_ handling = m_vehicleStateGetIn.m_vehiclePtr.m_pPointer->GetHandling();
			PHobject *vehicleStateGetInVehicleHandlingInternalPHobjectPtr =
			    static_cast<struct IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
			staticInstancePtr = wcResult->collisionStatic;
			PHObjectPtr = wcResult->collisionObject;
			int numberOfResults = characterWorldCollisionResult.m_iValidResults;
			for (int resultIndex = 0; resultIndex < numberOfResults; resultIndex++) {
				if (wcResult[resultIndex].collisionObject == vehicleStateGetInVehicleHandlingInternalPHobjectPtr) {
					respondToCollision = false;
				}
			}
		}
	} else {
		float lengthSquared = 0.0f, length = 0.0f, reciprocalLength = 0.0f;
		struct MAv2 unit = AI__directionUnit(positionChangeDirectionUnit2dV, lengthSquared, length, reciprocalLength);
		float u[2];
		memcpy(u, &unit, sizeof(u));
		obstruction[0] = -u[0];
		obstruction[1] = -u[1];
	}
	if (!respondToCollision) {
		return;
	}
	if (m_collisionResponse.m_numberOfStepsLeft == 0) {
		float previous[2];
		memcpy(previous, &m_collisionResponse.m_obstructionNormalDirectionUnit2d, sizeof(previous));
		if (0.9f < obstruction[0] * previous[0] + obstruction[1] * previous[1]) {
			m_collisionResponse.m_numberOfStepsLeft = 10; // same obstruction: restart the response, other fields kept
			return;
		}
	}
	float collisionTangentDirectionUnit2dArray[2][2] = {{-obstruction[1], obstruction[0]}, {obstruction[1], -obstruction[0]}};
	float dot0 = collisionTangentDirectionUnit2dArray[0][0] * unit2d[0] + collisionTangentDirectionUnit2dArray[0][1] * unit2d[1];
	float dot1 = collisionTangentDirectionUnit2dArray[1][0] * unit2d[0] + collisionTangentDirectionUnit2dArray[1][1] * unit2d[1];
	int resultIndex = dot0 <= dot1 ? 1 : 0;
	unsigned int collisionResponseFailedCount = m_collisionResponse.m_failedCount;
	if (collisionResponseFailedCount >= 5) {
		m_stuckCount = 120;
		m_possiblyStuckStepCount = 0;
		const float away[2] = {-obstruction[0], -obstruction[1]};
		memcpy(&m_stuckDirectionUnit2d, away, sizeof(away));
	}
	m_collisionResponse.m_numberOfStepsLeft = 10;
	memcpy(&m_collisionResponse.m_positionChangeDirectionUnit2d, collisionTangentDirectionUnit2dArray[resultIndex], 2 * sizeof(float));
	m_collisionResponse.m_speed = positionChangeSpeed;
	m_collisionResponse.m_PHObjectPtr = PHObjectPtr;
	m_collisionResponse.m_staticInstancePtr = staticInstancePtr;
	memcpy(&m_collisionResponse.m_obstructionNormalDirectionUnit2d, obstruction, sizeof(obstruction));
	m_collisionResponse.m_failedCount = collisionResponseFailedCount + 1;
}

// 0x147cc8 AI::Cop::Character::Class::lineOfSight
bool AI__Cop__Character__Class::lineOfSight(struct CCharacter &shootCharacter, struct MAv4 &targetPosition, CharacterListClass &characterList, struct CCharacter *targetCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 shootPosition;
	// float halfFieldOfView;
	// float distanceToShootOverCrouched;
	// struct MAv2 targetPositionXY;
	// struct MAv2 shootPositionXY;
	// struct MAv2 shooterToTarget;
	// float shooterDotTarget;
	// float shooterToTargetNormLength;
	// float reciprocalShooterToTargetNormLength;
	// struct MAv2 shooterToTargetNorm;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// MAreal result;
	// struct MAv2 result;
	// MAreal y;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ characterListIterator;
	// struct MAv4 cCharacterPosition;
	// struct MAv2 cCharacterPositionXY;
	// struct MAv2 testCopToTarget;
	// struct MAv2 shooterToTestCop;
	// float shooterDotTestCop;
	// float shooterToTestCopNormLength;
	// float reciprocalShooterToTestCopNormLength;
	// struct MAv2 shooterToTestCopNorm;
	// bool obstructed;
	struct MAv4 shootPosition = shootCharacter.GetShootPosition(1.0f);
	float shootPos[4];
	memcpy(shootPos, &shootPosition.m_Vector, sizeof(shootPos));
	shootPos[3] = 1.0f;
	memcpy(&shootPosition.m_Vector, shootPos, sizeof(shootPos));
	float halfFieldOfView = 0.3f;                // 0x3e99999a
	float distanceToShootOverCrouched = 10.0f;   // 0x41200000
	EWeapons weapon = m_weapon.CWeapon::GetWeaponData()->m_eWeapon;
	if (weapon == 5 || weapon == 12) {
		distanceToShootOverCrouched = 4.0f;
		halfFieldOfView = 0.5f;
	}
	float cosHalfFieldOfView = vu0_cos(halfFieldOfView);
	float target[4];
	memcpy(target, &targetPosition.m_Vector, sizeof(target));
	struct MAv2 shootPositionXY = HAMakeV2(shootPos[0], shootPos[2]);
	struct MAv2 targetPositionXY = HAMakeV2(target[0], target[2]);
	struct MAv2 shooterToTarget = HAMakeV2(0.0f, 0.0f);
	float shooterDotTarget = 0.0f;
	float shooterToTargetNormLength = 0.0f;
	float reciprocalShooterToTargetNormLength = 0.0f;
	struct MAv2 shooterToTargetNorm = AI__directionUnit(shootPositionXY, targetPositionXY, shooterToTarget, shooterDotTarget,
	    shooterToTargetNormLength, reciprocalShooterToTargetNormLength);
	float targetNorm[2];
	memcpy(targetNorm, &shooterToTargetNorm, sizeof(targetNorm));
	struct fixed_list_node_pointers *end = &characterList.m_end;
	for (struct fixed_list_node_pointers *node = characterList.m_end.next; node != end; node = node->next) {
		struct CCharacter *testCop =
		    static_cast<struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *>(node)->value.m_cCharacterPtr;
		if (m_cCharacterPtr == testCop) {
			continue;
		}
		struct MAv4 cCharacterPosition = testCop->GetPosition();
		float copPos[4];
		memcpy(copPos, &cCharacterPosition.m_Vector, sizeof(copPos));
		struct MAv2 cCharacterPositionXY = HAMakeV2(copPos[0], copPos[2]);
		float testCopToTarget[2] = {target[0] - copPos[0], target[2] - copPos[2]};
		if (shooterDotTarget < testCopToTarget[0] * testCopToTarget[0] + testCopToTarget[1] * testCopToTarget[1]) {
			continue;
		}
		struct MAv2 shooterToTestCop = HAMakeV2(0.0f, 0.0f);
		float shooterDotTestCop = 0.0f;
		float shooterToTestCopNormLength = 0.0f;
		float reciprocalShooterToTestCopNormLength = 0.0f;
		struct MAv2 shooterToTestCopNorm = AI__directionUnit(shootPositionXY, cCharacterPositionXY, shooterToTestCop, shooterDotTestCop,
		    shooterToTestCopNormLength, reciprocalShooterToTestCopNormLength);
		float copNorm[2];
		memcpy(copNorm, &shooterToTestCopNorm, sizeof(copNorm));
		bool obstructed = true;
		if (targetNorm[0] * copNorm[0] + targetNorm[1] * copNorm[1] < cosHalfFieldOfView) {
			obstructed = false;
		} else if (targetCharacter != nullptr) {
			bool shooterCrouched = shootCharacter.GetCrouchState() == 3;
			bool testCopCrouched = testCop->GetCrouchState() == 3;
			bool targetCrouched = targetCharacter->GetCrouchState() == 3;
			if (!shooterCrouched && testCopCrouched && !targetCrouched && shooterDotTestCop < distanceToShootOverCrouched) {
				obstructed = false;
			}
		}
		if (obstructed) {
			return false;
		}
	}
	return true;
}

// 0x148158 AI::Cop::Character::State::InvestigateAnonymousFelon::Class::felonAnonymous
struct AI__Cop__Felon__Anonymous__Class &AI__Cop__Character__State__InvestigateAnonymousFelon__Class::felonAnonymous() {
  return *(this->m_felonAnonymousPtr);
}

// 0x148168 AI::Cop::Character::State::RespondToFelonSuspect::Class::felonSuspect
struct AI__Cop__Felon__Suspect__Class &AI__Cop__Character__State__RespondToFelonSuspect__Class::felonSuspect() {
  return *(this->m_felonSuspectPtr);
}

// 0x148180 AI::Cop::Character::Class::getInToVehicle
void AI__Cop__Character__Class::getInToVehicle(struct CAutoPtr_IVehicle_int_ vehiclePtr, EVehicleDoor vehicleDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// bool setVehicleStateGetIn;
	bool setVehicleStateGetIn = true;
	if (m_vehicleState == 0) {
		setVehicleStateGetIn = !(vehiclePtr.m_pPointer == m_vehicleStateGetIn.m_vehiclePtr.m_pPointer && vehicleDoor == m_vehicleStateGetIn.m_vehicleDoor);
	}
	if (!setVehicleStateGetIn) {
		return;
	}
	alignas(16) unsigned char buf[sizeof(AI__Cop__Character__VehicleState__GetIn__Class)];
	memset(buf, 0, sizeof(buf));
	AI__Cop__Character__VehicleState__GetIn__Class &getIn = *(AI__Cop__Character__VehicleState__GetIn__Class *)buf;
	getIn.m_vehiclePtr.m_pPointer = vehiclePtr.m_pPointer;
	getIn.m_vehicleDoor = vehicleDoor;
	::new (&getIn.m_getInToVehicle) AI__Character__GetInToVehicle__Class();
	memcpy(&m_vehicleStateGetIn, &getIn, sizeof(getIn));
	m_vehicleState = (Enum__45_35664)0;
}

// 0x148208 AI::Cop::Character::Class::getOutOfVehicle
void AI__Cop__Character__Class::getOutOfVehicle() {
  if (this->m_vehicleState != getOut) {
    this->m_vehicleState = getOut;
  }
  return;
}

// 0x148230 AI::Cop::Character::Class::setNoFelon
void AI__Cop__Character__Class::setNoFelon(struct HamsterRandomClass &hamsterRandom) {
	if (m_state == 0) {
		return;
	}
	struct MAv4 position = m_cCharacterPtr->GetPosition();
	alignas(16) unsigned char buf[sizeof(Class__45_35684)];
	memset(buf, 0, sizeof(buf));
	Class__45_35684 *noFelon = (Class__45_35684 *)buf;
	::new (&noFelon->m_wander) AI__Character__Wander__Class(position, hamsterRandom);
	memcpy(&m_stateNoFelon, noFelon, sizeof(m_stateNoFelon));
	m_state = (Enum__45_35683)0;
}

// 0x1482b8 AI::Cop::Character::Class::investigateAnonymousFelon
void AI__Cop__Character__Class::investigateAnonymousFelon(struct AI__Cop__Felon__Anonymous__Class &felonAnonymous, struct HamsterRandomClass &hamsterRandom) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Cop__Felon__Anonymous__Class &felonAnonymous;
	// struct HamsterRandomClass &hamsterRandom;
	if (m_state == 1) {
		return;
	}
	alignas(16) unsigned char buf[sizeof(AI__Cop__Character__State__InvestigateAnonymousFelon__Class)];
	memset(buf, 0, sizeof(buf));
	AI__Cop__Character__State__InvestigateAnonymousFelon__Class *state = (AI__Cop__Character__State__InvestigateAnonymousFelon__Class *)buf;
	state->m_felonAnonymousPtr = &felonAnonymous;
	::new (&state->m_investigate) AI__Character__Investigate__Class(felonAnonymous.m_position, hamsterRandom);
	memcpy(&m_stateInvestigateAnonymousFelon, state, sizeof(m_stateInvestigateAnonymousFelon));
	m_state = (Enum__45_35683)1;
}

// 0x148320 AI::Cop::Character::Class::respondToFelonSuspect
void AI__Cop__Character__Class::respondToFelonSuspect(struct AI__Cop__Felon__Suspect__Class &felonSuspect, struct HamsterRandomClass &hamsterRandom) {
	if (m_state == 2) {
		return;
	}
	struct MAv4 position = m_cCharacterPtr->GetPosition();
	alignas(16) unsigned char buf[sizeof(AI__Cop__Character__State__RespondToFelonSuspect__Class)];
	memset(buf, 0, sizeof(buf));
	AI__Cop__Character__State__RespondToFelonSuspect__Class *state =
	    ::new (buf) AI__Cop__Character__State__RespondToFelonSuspect__Class(position, felonSuspect, hamsterRandom);
	memcpy(&m_stateRespondToFelonSuspect, state, sizeof(m_stateRespondToFelonSuspect));
	m_state = (Enum__45_35683)2;
}

// 0x1483f8 __tcf_0
// same signature as 0x113370 (__tcf_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x148400 AI::Cop::Character::SameCCharacterClass::operator()
bool AI__Cop__Character__SameCCharacterClass::operator()(struct AI__Cop__Character__Class &rhs) {
  return this->m_cCharacterPtr == rhs.m_cCharacterPtr;
}

