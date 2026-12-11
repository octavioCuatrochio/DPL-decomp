// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Ai/Character/AICharacter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Character/AICharacter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cstring>

// The repeated "no vehicle given, not in / entering a vehicle, not attached" test (each call made as on the PS2).
static bool characterFree(struct CCharacter &cCharacter, struct CAutoPtr_IVehicle_int_ &vehiclePtr) {
	if (vehiclePtr.m_pPointer != nullptr) return false;
	if (cCharacter.GetVehicle().m_pPointer != nullptr) return false;
	if (cCharacter.GetEnteringVehicle().m_pPointer != nullptr) return false;
	if (cCharacter.GetAttached().m_pPointer != nullptr) return false;
	return true;
}

// 0x142aa8 AI::Character::stepWithVelocity
void AI__Character__stepWithVelocity(struct CCharacter &cCharacter, struct MAv4 &initialPosition, struct MAv4 &positionChangePerGameStep, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool scaredAnimationIfRunning, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, struct CCharacter *meleeCCharacterPtr, bool indiscriminateMelee, bool weaponDrawn, bool reloadIfWeaponDrawn, float inaccuracy, struct CAutoPtr_IVehicle_int_ vehiclePtr, bool enterOrExitVehicleImmediately, EVehicleDoor vehicleDoor, struct CAutoPtr_CTarget_int_ pTarget, struct MAv4 &targetPosition, bool arrested, struct CWeapon &passAndReturnWeapon, bool constrainPositionChange, ECollisionType collisionType, EPhysicsObjectTypes collisionPhysicsObjectTypes, float collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision, bool &returnCollidedWithObject, PHobject *collisionExcludePHobjectPtr, struct PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, unsigned int colliderArraySize, struct AI__Collider__Class *colliderArray, struct AI__Collider__Class *&returnCollidedColliderPtr, struct MAv2 &returnColliderCollisionNormalDirectionUnit2d) {
	// locals in the PS2 build (incl. inlined callees):
	// bool indiscriminateMelee;
	// bool weaponDrawn;
	// bool reloadIfWeaponDrawn;
	// bool enterOrExitVehicleImmediately;
	// bool arrested;
	// struct CWeapon &passAndReturnWeapon;
	// bool constrainPositionChange;
	// EPhysicsObjectTypes collisionPhysicsObjectTypes;
	// struct PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult;
	// struct MAm4 beforeStepMatrix;
	// struct MAv2 beforeStepPosition2d;
	// struct MAv2 result;
	// MAreal result;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// struct CWeapon *pToCopy;
	// struct CWeapon *from;
	// struct CWeapon *p;
	// struct IWeapon *from;
	// struct MAm4 characterMatrix;
	// struct SCharacterCollisionParams collisionParams;
	// struct MAm4 matrix;
	// struct MAv2 positionChange2dPerGameStep;
	// float positionChange2dDistanceSquared;
	// float positionChange2dDistance;
	// float reciprocalPositionChange2dDistance;
	// struct MAv2 positionChange2dDirectionUnit;
	// struct MAm4 afterStepMatrix;
	// struct MAv2 afterStepPosition2d;
	// struct MAv2 stepPositionChange2d;
	// float parameter;
	// float maximumPositionChange2dDistance;
	// struct AI__Collider__Class *colliderPtr;
	// unsigned int colliderIndex;
	// struct MAv2 colliderPosition;
	// struct MAv2 beforeStepPositionToColliderPositionDirection2d;
	// struct MAv2 afterStepPositionToColliderPositionDirection2d;
	// float intersectionParameter[2];
	// struct MAv2 collisionPosition;
	// struct MAv2 collisionNormalDirection;
	// float collisionNormalLengthSquared;
	// float collisionNormalLength;
	// float reciprocalCollisionNormalLength;
	// Hand-written from the asm (0x142aa8)
	MAv4 &p = positionChangePerGameStep;
	const float *pc = AP_F4(p.m_Vector);
	returnCollidedWithObject = false;
	returnCollidedColliderPtr = nullptr;
	returnColliderCollisionNormalDirectionUnit2d.m_Vector.v[0] = 0.0f;
	returnColliderCollisionNormalDirectionUnit2d.m_Vector.v[1] = 1.0f;

	// move / turn
	if (characterFree(cCharacter, vehiclePtr)) {
		bool turnOnly = false;
		if (__builtin_fabsf(pc[0]) <= 1e-05f && __builtin_fabsf(pc[2]) <= 1e-05f && 1e-05f < __builtin_fabsf(headingChangePerGameStep)) turnOnly = true;
		if (turnOnly) {
			float heading = initialHeading + headingChangePerGameStep * 4.0f;
			float s = vu0_sin(heading);
			float c = vu0_cos(heading);
			MAv4 worldVec;
			AP_SET4(worldVec.m_Vector, s, 0.0f, c, 0.0f);
			cCharacter.FaceDirection(worldVec);
		} else {
			MAv4 velocity;
			AP_SCALE4(velocity.m_Vector, p.m_Vector, 120.0f);
			cCharacter.Walk(velocity, strafeAndWeaponDrawn, scaredAnimationIfRunning);
		}
	}
	cCharacter.Crouch(crouch, cowerIfCrouched);

	// weapon
	if (strafeAndWeaponDrawn || weaponDrawn) {
		if (cCharacter.GetWeaponType() == eWeapon_Invalid) {
			CAutoPtr_IWeapon_int_ weapon;
			weapon.m_pPointer = static_cast<IWeapon *>(&passAndReturnWeapon);
			cCharacter.DrawWeapon(weapon);
		} else {
			if (reloadIfWeaponDrawn && passAndReturnWeapon.CanReload()) cCharacter.ReloadWeapon();
			if (shootIfWeaponDrawn) {
				if (passAndReturnWeapon.GetAmmo() != 0 || !passAndReturnWeapon.CanReload()) {
					if (cCharacter.CanTarget(targetPosition)) cCharacter.ShootWeapon(true, true, inaccuracy);
				} else {
					cCharacter.ReloadWeapon();
				}
			}
		}
	} else {
		if (cCharacter.GetWeaponType() != eWeapon_Invalid) cCharacter.HolsterWeapon();
	}

	// target
	if (pTarget.m_pPointer != nullptr && pTarget.m_pPointer->IsValid()) cCharacter.SetTarget(pTarget);
	else cCharacter.SetTarget(targetPosition);

	// melee
	if (meleeCCharacterPtr != nullptr) cCharacter.Melee(meleeCCharacterPtr);
	else if (indiscriminateMelee) cCharacter.Melee(nullptr);

	// vehicle
	if (vehiclePtr.m_pPointer != nullptr) {
		if (cCharacter.GetVehicle().m_pPointer == nullptr) {
			if (enterOrExitVehicleImmediately) {
				cCharacter.EnterVehicleImmediate(vehiclePtr, vehicleDoor, true);
			} else if (cCharacter.IsValidEnterVehicleBySpeed(vehiclePtr, vehicleDoor)) {
				cCharacter.EnterVehicle(vehiclePtr, vehicleDoor, vehicleDoor == EVehicleDoor_FrontLeft, true);
			}
		}
	} else {
		bool inVehicle = cCharacter.GetVehicle().m_pPointer != nullptr;
		if (!inVehicle && cCharacter.IsStandingOnMissionTruck()) inVehicle = true;
		if (inVehicle) {
			if (enterOrExitVehicleImmediately) cCharacter.ExitVehicleImmediate();
			else cCharacter.ExitVehicle(eChangeVehicle_OnOwnAccord);
		}
	}
	if (arrested) cCharacter.SetArrested();

	MAm4 beforeStepMatrix = cCharacter.GetMatrix();
	const float *beforeCol3 = AP_F4(beforeStepMatrix.m_Matrix.col[3]);
	MAv2 beforeStepPosition2d;
	beforeStepPosition2d.m_Vector.v[0] = beforeCol3[0];
	beforeStepPosition2d.m_Vector.v[1] = beforeCol3[2];
	cCharacter.Step();

	// hand the character's weapon state back (inlined CWeapon copy; the destination keeps its vtable)
	CAutoPtr_const_IWeapon_int_ weapon = cCharacter.GetWeapon();
	if (weapon.m_pPointer != nullptr) {
		IWeapon *w = weapon.m_pPointer;
		WeaponData *weaponData = w->GetWeaponData();
		uint32 totalAmmo = w->totalAmmo();
		uint32 ammo = w->GetAmmo();
		bool infiniteClips = w->HasInfinteAmmo();
		int32 fireCounter = w->fireCounter();
		passAndReturnWeapon.m_weaponData = weaponData;
		passAndReturnWeapon.m_totalAmmo = totalAmmo;
		passAndReturnWeapon.m_ammo = ammo;
		passAndReturnWeapon.m_bInfiniteClips = infiniteClips;
		passAndReturnWeapon.m_fireCounter = fireCounter;
		passAndReturnWeapon.m_accuracyCounter = 0;
	}

	// collisions
	if (characterFree(cCharacter, vehiclePtr) && !cCharacter.StepDidCollisions()) {
		MAm4 characterMatrix = cCharacter.GetMatrix();
		const float *col3 = AP_F4(characterMatrix.m_Matrix.col[3]);
		SCharacterCollisionParams &collisionParams = AI__Character__stepWithVelocity__collisionParams;
		PHCharacterWorldCollisionParams &cp = collisionParams.m_collision_params;
		if (AI__Character__stepWithVelocity__collisionParams__guard == 0) {
			cp.m_object_types = ePHOTAll;
			AI__Character__stepWithVelocity__collisionParams__guard = 1;
			cp.m_iMaxResults = 0;
			cp.m_collision_quality = (ECollisionQuality)0;
			cp.m_exclude = nullptr;
		}
		collisionParams.m_collision_type = cCharacter.IsBallistic() ? ccmOBJECT_AND_LINE_COLLISION : collisionType;
		collisionParams.m_ballistic_collision = cCharacter.IsBallistic();
		bool ballistic = cCharacter.IsBallistic();
		cp.m_collision_quality = (ECollisionQuality)0;
		float *inPoint = AP_F4(cp.m_in.point.m_Vector);
		inPoint[0] = col3[0];
		inPoint[1] = col3[1];
		inPoint[2] = col3[2];
		inPoint[3] = 0.0f;
		cp.m_object_types = ballistic ? ePHOTStaticsAndDynamics : collisionPhysicsObjectTypes;
		float *position = AP_F4(cp.m_position.m_Vector);
		position[0] = col3[0];
		position[1] = col3[1] + 1.05f;
		position[2] = col3[2];
		cp.m_height = 1.3f;
		cp.m_radius = 0.4f;
		inPoint[1] = inPoint[1] + 0.3f;
		cp.m_in.length = 0.6f;
		cp.m_in.exclude = collisionExcludePHobjectPtr;
		float *inDirection = AP_F4(cp.m_in.direction.m_Vector);
		inDirection[1] = -1.0f;
		cp.m_in.lineCheck = 0x20;
		cp.m_exclude = collisionExcludePHobjectPtr;
		inDirection[0] = 0.0f;
		inDirection[2] = 0.0f;
		returnPHCharacterWorldCollisionResult.m_collision_result = 0;
		returnPHCharacterWorldCollisionResult.m_wcResult = nullptr;
		returnPHCharacterWorldCollisionResult.m_iValidResults = 0;
		returnPHCharacterWorldCollisionResult.m_out.result = 0;
		returnPHCharacterWorldCollisionResult.m_out.hitObj = nullptr;
		returnPHCharacterWorldCollisionResult.m_out.hitStatic = nullptr;
		returnPHCharacterWorldCollisionResult.m_out.model = nullptr;
		returnCollidedWithObject = cCharacter.DoCollisions(collisionParams, returnPHCharacterWorldCollisionResult, true);
		if (returnPHCharacterWorldCollisionResult.m_iValidResults != 0 && returnPHCharacterWorldCollisionResult.m_wcResult != nullptr) {
			if (cCharacter.InsideVehicle(returnPHCharacterWorldCollisionResult.m_wcResult->collisionObject, nullptr, 0.0f, false)) {
				MAm4 matrix = cCharacter.GetMatrix();
				AP_F4(matrix.m_Matrix.col[3])[1] = AP_F4(matrix.m_Matrix.col[3])[1] + 0.3f;
				cCharacter.SetMatrix(matrix);
			}
		}
	}

	// ground
	if (characterFree(cCharacter, vehiclePtr) && !cCharacter.StepDidCollisions() && !returnCollidedWithObject) {
		if (!characterCollisionManagerDoCollisionSetCharacterGroundInfo(collisionType)) {
			_Q22AI9Character_collisionGroundInfo.m_floor_position = collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision;
			cCharacter.SetGroundInfo(_Q22AI9Character_collisionGroundInfo);
		}
	}

	// keep the step on the requested line
	if (characterFree(cCharacter, vehiclePtr) && !cCharacter.IsMeleed() && !cCharacter.StepDidCollisions() && !returnCollidedWithObject &&
	    constrainPositionChange) {
		MAv2 positionChange2dPerGameStep;
		positionChange2dPerGameStep.m_Vector.v[0] = pc[0];
		positionChange2dPerGameStep.m_Vector.v[1] = pc[2];
		float positionChange2dDistanceSquared = 0.0f;
		float positionChange2dDistance = 0.0f;
		float reciprocalPositionChange2dDistance = 0.0f;
		MAv2 positionChange2dDirectionUnit = AI__directionUnit(positionChange2dPerGameStep, positionChange2dDistanceSquared,
		                                                       positionChange2dDistance, reciprocalPositionChange2dDistance);
		MAm4 characterMatrix = cCharacter.GetMatrix();
		float *col3 = AP_F4(characterMatrix.m_Matrix.col[3]);
		float dx = col3[0] - beforeStepPosition2d.m_Vector.v[0];
		float dz = col3[2] - beforeStepPosition2d.m_Vector.v[1];
		float parameter = dx * positionChange2dDirectionUnit.m_Vector.v[0] + dz * positionChange2dDirectionUnit.m_Vector.v[1];
		float maximumPositionChange2dDistance = positionChange2dDistance * 4.0f;
		if (parameter < 0.0f) parameter = 0.0f;
		else if (maximumPositionChange2dDistance < parameter) parameter = maximumPositionChange2dDistance;
		float x = beforeStepPosition2d.m_Vector.v[0] + positionChange2dDirectionUnit.m_Vector.v[0] * parameter;
		float y = AP_F4(initialPosition.m_Vector)[1] + pc[1] * 4.0f;
		float z = beforeStepPosition2d.m_Vector.v[1] + positionChange2dDirectionUnit.m_Vector.v[1] * parameter;
		col3[0] = x;
		col3[1] = y;
		col3[2] = z;
		col3[3] = 1.0f;
		cCharacter.SetMatrix(characterMatrix);
	}

	// colliders
	if (characterFree(cCharacter, vehiclePtr) && !returnCollidedWithObject) {
		MAm4 characterMatrix = cCharacter.GetMatrix();
		const float *col3 = AP_F4(characterMatrix.m_Matrix.col[3]);
		MAv2 afterStepPosition2d;
		afterStepPosition2d.m_Vector.v[0] = col3[0];
		afterStepPosition2d.m_Vector.v[1] = col3[2];
		returnCollidedColliderPtr = nullptr;
		MAv2 stepPositionChange2d;
		stepPositionChange2d.m_Vector.v[0] = afterStepPosition2d.m_Vector.v[0] - beforeStepPosition2d.m_Vector.v[0];
		stepPositionChange2d.m_Vector.v[1] = afterStepPosition2d.m_Vector.v[1] - beforeStepPosition2d.m_Vector.v[1];
		float stepLengthSquared = stepPositionChange2d.m_Vector.v[0] * stepPositionChange2d.m_Vector.v[0] +
		                          stepPositionChange2d.m_Vector.v[1] * stepPositionChange2d.m_Vector.v[1];
		if (1e-05f < stepLengthSquared && colliderArraySize != 0) {
			float beforeY = beforeCol3[1];
			for (unsigned int colliderIndex = 0;;) {
				AI__Collider__Class *colliderPtr = &colliderArray[colliderIndex];
				MAv2 colliderPosition = colliderPtr->m_position;
				float bx = colliderPosition.m_Vector.v[0] - beforeStepPosition2d.m_Vector.v[0];
				float bz = colliderPosition.m_Vector.v[1] - beforeStepPosition2d.m_Vector.v[1];
				if (0.0f < stepPositionChange2d.m_Vector.v[0] * bx + stepPositionChange2d.m_Vector.v[1] * bz) {
					float ax = colliderPosition.m_Vector.v[0] - afterStepPosition2d.m_Vector.v[0];
					float az = colliderPosition.m_Vector.v[1] - afterStepPosition2d.m_Vector.v[1];
					float r = colliderPtr->m_radius + 0.35f;
					float radiusSquared = r * r;
					if (ax * ax + az * az < radiusSquared && !(colliderPtr->m_topHeight < beforeY) &&
					    !(beforeY + 1.8f < colliderPtr->m_bottomHeight)) {
						returnCollidedColliderPtr = colliderPtr;
						float intersectionParameter[2];
						memset(intersectionParameter, 0, 8);
						MAv2 linePositionMinusCirclePosition;
						linePositionMinusCirclePosition.m_Vector.v[0] = beforeStepPosition2d.m_Vector.v[0] - colliderPosition.m_Vector.v[0];
						linePositionMinusCirclePosition.m_Vector.v[1] = beforeStepPosition2d.m_Vector.v[1] - colliderPosition.m_Vector.v[1];
						unsigned int count = AI__infiniteLineIntersectHorizontalCircleSizeOrderResults(
							linePositionMinusCirclePosition, stepPositionChange2d, radiusSquared, intersectionParameter[0], intersectionParameter[1]);
						float cx = 0.0f, cz = 0.0f;
						if (count != 0) {
							cx = stepPositionChange2d.m_Vector.v[0] * intersectionParameter[0];
							cz = stepPositionChange2d.m_Vector.v[1] * intersectionParameter[0];
						}
						MAv2 collisionPosition;
						collisionPosition.m_Vector.v[0] = beforeStepPosition2d.m_Vector.v[0] + cx;
						collisionPosition.m_Vector.v[1] = beforeStepPosition2d.m_Vector.v[1] + cz;
						MAv2 collisionNormalDirection;
						collisionNormalDirection.m_Vector.v[0] = 0.0f;
						collisionNormalDirection.m_Vector.v[1] = 0.0f;
						float collisionNormalLengthSquared = 0.0f;
						float collisionNormalLength = 0.0f;
						float reciprocalCollisionNormalLength = 0.0f;
						MAv2 normal = AI__directionUnit(colliderPosition, collisionPosition, collisionNormalDirection,
						                                collisionNormalLengthSquared, collisionNormalLength, reciprocalCollisionNormalLength);
						characterMatrix.m_Matrix.col[3] = beforeStepMatrix.m_Matrix.col[3];
						returnColliderCollisionNormalDirectionUnit2d = normal;
						cCharacter.SetMatrix(characterMatrix);
					}
				}
				colliderIndex++;
				if (!(colliderIndex < colliderArraySize)) break;
				if (returnCollidedColliderPtr != nullptr) break;
			}
		}
	}
}

// 0x143d18 AI::Character::Speed::enumToFloat
float AI__Character__Speed__enumToFloat(Enum__8_28228 value, struct CCharacter &cCharacter) {
	// jump table at 0x42ca50 (values 0..5); none and out-of-range values give 0
	switch (value) {
	case strafe: return cCharacter.GetStrafeSpeed();
	case walk: return cCharacter.GetWalkSpeed();
	case run: return cCharacter.GetRunSpeed();
	case dash: return cCharacter.GetDashSpeed();
	default: return 0.0f;
	}
}

// 0x143da8 AI::Character::stepWithSpeed
void AI__Character__stepWithSpeed(struct CCharacter &cCharacter, struct MAv4 &initialPosition, struct MAv4 &positionChangeDirectionUnit, Enum__8_28228 positionChangeSpeed, float initialHeading, float headingChangePerGameStep, bool crouch, bool cowerIfCrouched, bool scaredAnimationIfRunning, bool strafeAndWeaponDrawn, bool shootIfWeaponDrawn, struct CCharacter *meleeCCharacterPtr, bool indiscriminateMelee, bool weaponDrawn, bool reloadIfWeaponDrawn, float inaccuracy, struct CAutoPtr_IVehicle_int_ vehiclePtr, bool enterOrExitVehicleImmediately, EVehicleDoor vehicleDoor, struct CAutoPtr_CTarget_int_ pTarget, struct MAv4 &targetPosition, bool arrested, struct CWeapon &passAndReturnWeapon, bool constrainPositionChange, ECollisionType collisionType, EPhysicsObjectTypes collisionPhysicsObjectTypes, float collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision, bool &returnCollidedWithObject, PHobject *collisionExcludePHobjectPtr, struct PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, unsigned int colliderArraySize, struct AI__Collider__Class *colliderArray, struct AI__Collider__Class *&returnCollidedColliderPtr, struct MAv2 &returnColliderCollisionNormalDirectionUnit2d) {
	// locals in the PS2 build (incl. inlined callees):
	// bool shootIfWeaponDrawn;
	// struct CCharacter *meleeCCharacterPtr;
	// bool indiscriminateMelee;
	// bool weaponDrawn;
	// bool reloadIfWeaponDrawn;
	// bool enterOrExitVehicleImmediately;
	// EVehicleDoor vehicleDoor;
	// struct MAv4 &targetPosition;
	// bool arrested;
	// struct CWeapon &passAndReturnWeapon;
	// bool constrainPositionChange;
	// ECollisionType collisionType;
	// EPhysicsObjectTypes collisionPhysicsObjectTypes;
	// bool &returnCollidedWithObject;
	// PHobject *collisionExcludePHobjectPtr;
	// struct PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult;
	// unsigned int colliderArraySize;
	// struct AI__Collider__Class *colliderArray;
	// struct AI__Collider__Class *&returnCollidedColliderPtr;
	// struct MAv2 &returnColliderCollisionNormalDirectionUnit2d;
	// struct MAv4 positionChangePerGameStep;
	// struct CCharacter &cCharacter;
	// MAreal dummy;
	// Hand-written from the asm (0x143da8); Speed::enumToFloat is inlined (jump table at 0x42ca70)
	Enum__8_28228 speed = none;
	if (positionChangeSpeed != none) speed = strafeAndWeaponDrawn ? strafe : positionChangeSpeed;
	float speedValue;
	switch ((unsigned int)speed) {
	case strafe: speedValue = cCharacter.GetStrafeSpeed(); break;
	case walk: speedValue = cCharacter.GetWalkSpeed(); break;
	case run: speedValue = cCharacter.GetRunSpeed(); break;
	case dash: speedValue = cCharacter.GetDashSpeed(); break;
	default: speedValue = 0.0f; break;
	}
	MAv4 positionChangePerGameStep;
	AP_SCALE4(positionChangePerGameStep.m_Vector, positionChangeDirectionUnit.m_Vector, speedValue * 0.008333334f);
	AI__Character__stepWithVelocity(cCharacter, initialPosition, positionChangePerGameStep, initialHeading, headingChangePerGameStep, crouch,
	                                 cowerIfCrouched, scaredAnimationIfRunning, strafeAndWeaponDrawn, shootIfWeaponDrawn, meleeCCharacterPtr,
	                                 indiscriminateMelee, weaponDrawn, reloadIfWeaponDrawn, inaccuracy, vehiclePtr, enterOrExitVehicleImmediately,
	                                 vehicleDoor, pTarget, targetPosition, arrested, passAndReturnWeapon, constrainPositionChange, collisionType,
	                                 collisionPhysicsObjectTypes, collisionGroundInfoFloorPositionIfCharacterGroundInfoNotSetByDoCollision,
	                                 returnCollidedWithObject, collisionExcludePHobjectPtr, returnPHCharacterWorldCollisionResult, colliderArraySize,
	                                 colliderArray, returnCollidedColliderPtr, returnColliderCollisionNormalDirectionUnit2d);
}

