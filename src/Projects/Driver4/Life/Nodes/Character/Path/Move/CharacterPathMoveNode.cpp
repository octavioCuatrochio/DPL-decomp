// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Path/Move/CharacterPathMoveNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Path/Move/CharacterPathMoveNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1adba8 Life::Node::Character::PathMove::Class::Class
Life__Node__Character__PathMove__Class::Life__Node__Character__PathMove__Class() : m_actorPathSection(0.0f, 1.0f) {
	// Hand-written from the asm (0x1adba8); PS2 vtable stores: no PC equivalent
	this->m_actorCharacterPtr.m_pPointer = nullptr;
	this->m_actorPathPtr.m_pPointer = nullptr;
	this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
	this->m_speedMetersPerGameStep = 0.0f;
	this->m_speedMetersPerActorCharacterUpdate = 0.0f;
	this->m_actorPathParameterIncrementPerActorCharacterUpdate = 0.0f;
	this->m_initialActorCharacterHeading = 0.0f;
	AP_SET4(this->m_initialActorCharacterTargetPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_actorCharacterTargetPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_physicsObjectType = ePHOTDynamics;
	this->m_collisionType = ccmOBJECT_COLLISION_ONLY;
	this->m_moveToMode = Enum__238_18819__numberOf;
	this->m_repeat = false;
	this->m_repeatMode = Enum__238_18820__numberOf;
	this->m_targetStrafeAndDrawWeaponActorCharacterPtr.m_pPointer = nullptr;
	this->m_initialGameStepIndex = 0;
	AP_SET4(this->m_initialActorCharacterPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_actorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_direction = (AIDirectionEnum)0;
}

// 0x1adce0 Life::Node::Character::PathMove::Class::OnInitialise
void Life__Node__Character__PathMove__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterActorPtr;
	// struct CAutoPtr_ILifeActor_int_ pathActorPtr;
	// float actorPathParameterArray[2];
	// int initiallyMoveTo;
	// int repeat;
	// int speedType;
	// float speedMetersPerSecond;
	// struct CAutoPtr_ILifeActor_int_ targetStrafeAndDrawWeaponActorPtr;
	// int flags;
	// struct ILifeActor *p;
	// Hand-written from the asm (0x1adce0)
	CLifePropertyStream *stream = propertyStreamPtr.m_pPointer;
	CAutoPtr_ILifeActor_int_ characterActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	characterActorPtr.m_pPointer = nullptr;
	if (!stream->GetActor((char *)"Character", characterActorPtr)) return;
	this->m_actorCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterActorPtr.m_pPointer);
	CAutoPtr_ILifeActor_int_ pathActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	pathActorPtr.m_pPointer = nullptr;
	if (!stream->GetActor((char *)"Path", pathActorPtr)) return;
	this->m_actorPathPtr.m_pPointer = static_cast<Life__Actor__Path__Class *>(pathActorPtr.m_pPointer);
	float actorPathParameterArray[2] = {0.0f, 0.0f};
	if (!stream->GetScalar((char *)"Start Path Parameter", actorPathParameterArray[0])) return;
	if (!stream->GetScalar((char *)"End Path Parameter", actorPathParameterArray[1])) return;
	Life__Node__Character__Section__Class section(actorPathParameterArray[0], actorPathParameterArray[1]);
	this->m_actorPathSection = section;
	this->m_direction = (AIDirectionEnum)(actorPathParameterArray[1] < actorPathParameterArray[0] ? 1 : 0);
	int initiallyMoveTo = 0;
	stream->GetEnum((char *)"Initially Move To", initiallyMoveTo);
	this->m_moveToMode = closest;
	if (initiallyMoveTo != 0 && initiallyMoveTo == 1) this->m_moveToMode = (Enum__238_18819)initiallyMoveTo;
	int repeat = 0;
	stream->GetEnum((char *)"Repeat", repeat);
	this->m_repeat = false;
	this->m_repeatMode = Enum__238_18820__numberOf;
	if (repeat == 1) {
		this->m_repeat = true;
		this->m_repeatMode = pingPong;
	} else if (repeat < 2) {
		this->m_repeat = false;
		this->m_repeatMode = Enum__238_18820__numberOf;
	} else if (repeat == 2) {
		this->m_repeatMode = loop;
		this->m_repeat = true;
	} else {
		this->m_repeat = false;
		this->m_repeatMode = Enum__238_18820__numberOf;
	}
	int speedType = 0;
	stream->GetEnum((char *)"Speed Type", speedType);
	float speedMetersPerSecond = 0.0f;
	if (speedType == 1) {
		speedMetersPerSecond = this->m_actorCharacterPtr.m_pPointer->walkSpeed();
	} else if (speedType == 2) {
		speedMetersPerSecond = this->m_actorCharacterPtr.m_pPointer->runSpeed();
	} else if (speedType == 3) {
		speedMetersPerSecond = this->m_actorCharacterPtr.m_pPointer->dashSpeed();
	} else {
		if (!stream->GetScalar((char *)"Speed (mps)", speedMetersPerSecond)) return;
	}
	float perGameStep = speedMetersPerSecond * 0.008333334f;
	float perUpdate = perGameStep * 4.0f;
	this->m_speedMetersPerGameStep = perGameStep;
	this->m_speedMetersPerActorCharacterUpdate = perUpdate;
	CAutoPtr_ILifeActor_int_ targetStrafeAndDrawWeaponActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	targetStrafeAndDrawWeaponActorPtr.m_pPointer = nullptr;
	this->m_actorPathParameterIncrementPerActorCharacterUpdate = perUpdate * this->m_actorPathPtr.m_pPointer->m_reciprocalLength;
	stream->GetActor((char *)"Target Strafe And Draw Weapon", targetStrafeAndDrawWeaponActorPtr);
	this->m_targetStrafeAndDrawWeaponActorCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(targetStrafeAndDrawWeaponActorPtr.m_pPointer);
	int flags = 0;
	stream->GetFlags((char *)"Flags", flags);
	if ((flags & 0x10000) != 0) {
		this->m_physicsObjectType = (EPhysicsObjectTypes)0;
		this->m_collisionType = (ECollisionType)3;
	} else {
		this->m_collisionType = ccmOBJECT_COLLISION_ONLY;
		this->m_physicsObjectType = ePHOTDynamics;
	}
}

// 0x1adfa0 Life::Node::Character::PathMove::Class::OnEnable
void Life__Node__Character__PathMove__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 characterPosition;
	// uint128_t t1;
	// uint128_t t2;
	// struct Life__Node__Character__PathMove__Class *pToCopy;
	// struct Life__Node__Character__PathMove__Class *from;
	// struct Life__Node__Character__PathMove__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  unsigned int gameStepIndex;
  long lVar1;
  MAv4 MVar2;
  CLifeActor_Character *pCVar3;
  CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_
  strafeAndWeaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_
  physicsObjectTypesCallBackPtr;
  unsigned __int128 auVar4;
  float fVar5;
  
  auVar4 = (unsigned __int128)0x0;
  *returnWireToFire__p = eWire_None;
  lVar1 = (this)->IsEnabled();
  if (lVar1 == 0) {
    gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame);
    MVar2 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::position(gameStepIndex);
    auVar4 = auVar4 | (unsigned __int128)MVar2.m_Vector;
    fVar5 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::heading(gameStepIndex);
    pCVar3 = (this->m_targetStrafeAndDrawWeaponActorCharacterPtr).m_pPointer;
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0] = AP_LN<0,4>(auVar4);
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1] = AP_LN<4,4>(auVar4);
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2] = AP_LN<8,4>(auVar4);
    AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3] = AP_LN<12,4>(auVar4);
    this->m_initialActorCharacterHeading = fVar5;
    this->m_initialGameStepIndex = gameStepIndex;
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[0] = 0.0f;
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[1] = 0.0f;
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[2] = 0.0f;
    AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[3] = 0.0f;
    this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
    if (pCVar3 == (CLifeActor_Character *)0x0) {
      AP_F4((this->m_actorCharacterTargetPositionChangePerGameStep).m_Vector)[0] = 0.0f;
      AP_F4((this->m_actorCharacterTargetPositionChangePerGameStep).m_Vector)[1] = 0.0f;
      AP_F4((this->m_actorCharacterTargetPositionChangePerGameStep).m_Vector)[2] = 0.0f;
      AP_F4((this->m_actorCharacterTargetPositionChangePerGameStep).m_Vector)[3] = 0.0f;
      AP_F4((this->m_initialActorCharacterTargetPosition).m_Vector)[0] = 0.0f;
      AP_F4((this->m_initialActorCharacterTargetPosition).m_Vector)[1] = 0.0f;
      AP_F4((this->m_initialActorCharacterTargetPosition).m_Vector)[2] = 0.0f;
      AP_F4((this->m_initialActorCharacterTargetPosition).m_Vector)[3] = 1.0f;
      pCVar3 = (this->m_actorCharacterPtr).m_pPointer;
    }
    else {
      Life__Node__Character__Target__get(*(pCVar3), gameStepIndex, this->m_initialActorCharacterTargetPosition, this->m_actorCharacterTargetPositionChangePerGameStep);
      pCVar3 = (this->m_actorCharacterPtr).m_pPointer;
    }
    positionCallBackPtr.m_pPointer = (PositionCallBackClass *)this;
    if (this == (Life__Node__Character__PathMove__Class *)0x0) {
      positionCallBackPtr.m_pPointer = (PositionCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)(pCVar3))->CLifeActor_Character::pushPositionCallBackPtr(positionCallBackPtr);
    positionChangePerGameStepCallBackPtr.m_pPointer =
         (PositionChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__PathMove__Class *)0x0) {
      positionChangePerGameStepCallBackPtr.m_pPointer =
           (PositionChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushPositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
    constrainPositionChangeCallBackPtr.m_pPointer =
         (ConstrainPositionChangeCallBackClass *)this;
    if (this == (Life__Node__Character__PathMove__Class *)0x0) {
      constrainPositionChangeCallBackPtr.m_pPointer = (ConstrainPositionChangeCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == (Life__Node__Character__PathMove__Class *)0x0) {
      headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__PathMove__Class *)0x0) {
      headingChangePerGameStepCallBackPtr.m_pPointer = (HeadingChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    if ((this->m_targetStrafeAndDrawWeaponActorCharacterPtr).m_pPointer != (CLifeActor_Character *)0x0) {
      strafeAndWeaponDrawnCallBackPtr.m_pPointer =
           (StrafeAndWeaponDrawnCallBackClass *)this;
      if (this == (Life__Node__Character__PathMove__Class *)0x0) {
        strafeAndWeaponDrawnCallBackPtr.m_pPointer = (StrafeAndWeaponDrawnCallBackClass *)0x0;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushStrafeAndWeaponDrawnCallBackPtr(strafeAndWeaponDrawnCallBackPtr);
      targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
      if (this == (Life__Node__Character__PathMove__Class *)0x0) {
        targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)0x0;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushTargetPositionCallBackPtr(targetPositionCallBackPtr);
    }
    physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)this;
    if (this == (Life__Node__Character__PathMove__Class *)0x0) {
      physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushPhysicsObjectTypesCallBackPtr(physicsObjectTypesCallBackPtr);
  }
  return;
}

// 0x1ae108 Life::Node::Character::PathMove::Class::OnDisable
void Life__Node__Character__PathMove__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__PathMove__Class *pToCopy;
	// struct Life__Node__Character__PathMove__Class *from;
	// struct Life__Node__Character__PathMove__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_
  strafeAndWeaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_
  physicsObjectTypesCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    positionCallBackPtr.m_pPointer = (PositionCallBackClass *)this;
    if (this == nullptr) {
      positionCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePositionCallBackPtr(positionCallBackPtr);
    positionChangePerGameStepCallBackPtr.m_pPointer =
         (PositionChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      positionChangePerGameStepCallBackPtr.m_pPointer =
           (PositionChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
    constrainPositionChangeCallBackPtr.m_pPointer =
         (ConstrainPositionChangeCallBackClass *)this;
    if (this == nullptr) {
      constrainPositionChangeCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == nullptr) {
      headingCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      headingChangePerGameStepCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    if ((this->m_targetStrafeAndDrawWeaponActorCharacterPtr).m_pPointer != nullptr) {
      strafeAndWeaponDrawnCallBackPtr.m_pPointer =
           (StrafeAndWeaponDrawnCallBackClass *)this;
      if (this == nullptr) {
        strafeAndWeaponDrawnCallBackPtr.m_pPointer = nullptr;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeStrafeAndWeaponDrawnCallBackPtr(strafeAndWeaponDrawnCallBackPtr);
      targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
      if (this == nullptr) {
        targetPositionCallBackPtr.m_pPointer = nullptr;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeTargetPositionCallBackPtr(targetPositionCallBackPtr);
    }
    physicsObjectTypesCallBackPtr.m_pPointer = (PhysicsObjectTypesCallBackClass *)this;
    if (this == nullptr) {
      physicsObjectTypesCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removePhysicsObjectTypesCallBackPtr(physicsObjectTypesCallBackPtr);
  }
  return;
}

// 0x1ae1d0 Life::Node::Character::PathMove::Class::OnUpdate
int Life__Node__Character__PathMove__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 actorCharacterPosition;
	// float actorCharacterHeading;
	// bool isMeleed;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 destinationPosition;
	// Enum__238_28049 headingMode;
	// unsigned char headingActorPathAISplineLineIndex;
	// struct MAv4 toDestinationDirection;
	// float toDestinationDistanceSquared;
	// float toDestinationDistance;
	// float reciprocalToDestinationDistance;
	// struct MAv4 toDestinationDirectionUnit;
	// float idealHeading;
	// float smallestAngleFromActorCharacterHeadingToIdealHeading;
	// struct MAv4 extremityActorPathPosition;
	// struct MAv4 actorCharacterToActorPathExtremityDirection;
	// float actorCharacterToActorPathExtremityDistanceSquared;
	// float actorCharacterToActorPathExtremityDistance;
	// float reciprocalActorCharacterToActorPathExtremityDistance;
	// float headingActorPathAISplineLineParameter;
	// struct MAv4 headingActorPathAISplineLineStartPosition;
	// float closestActorPathParameterWithinSection;
	// struct MAv4 closestActorPathPositionWithinSection;
	// struct MAv4 toClosestActorPathPositionWithinSectionDirection;
	// struct MAv4 toClosestActorPathPositionWithinSectionDirectionUnit;
	// float toClosestActorPathPositionWithinSectionDistanceSquared;
	// float toClosestActorPathPositionWithinSectionDistance;
	// float reciprocalToClosestActorPathPositionWithinSectionDistance;
	// float destinationActorPathParameter;
	// struct MAv4 headingActorPathAISplineLineDirectionUnit;
	// unsigned char index;
	// MAreal x;
	// MAreal dummy;
	// Hand-written from the asm (0x1ae1d0)
	returnWireToFire = eWire_None;
	CLifeActor_Character *actor = this->m_actorCharacterPtr.m_pPointer;
	if (actor->numberOfGameStepsUntilUpdate() != 0) return 1;
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	MAv4 actorCharacterPosition = this->m_actorCharacterPtr.m_pPointer->position(gameStepIndex);
	float heading = this->m_actorCharacterPtr.m_pPointer->heading(gameStepIndex);
	CLifeActor_Character *targetActorCharacter = this->m_targetStrafeAndDrawWeaponActorCharacterPtr.m_pPointer;
	this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
	this->m_initialActorCharacterPosition = actorCharacterPosition;
	AP_SET4(this->m_actorCharacterPositionChangePerGameStep.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_initialGameStepIndex = gameStepIndex;
	this->m_initialActorCharacterHeading = heading;
	if (targetActorCharacter != nullptr) {
		Life__Node__Character__Target__get(*targetActorCharacter, gameStepIndex, this->m_initialActorCharacterTargetPosition, this->m_actorCharacterTargetPositionChangePerGameStep);
	}
	bool meleed = false;
	ILifeInstance_Character *instance = this->m_actorCharacterPtr.m_pPointer->m_piCharacterInstance.m_pPointer;
	if (instance != nullptr && instance->GetCharacter() != nullptr) {
		meleed = instance->GetCharacter()->IsMeleed();
	}
	if (this->m_actorCharacterPtr.m_pPointer->health() < 1e-05f) {
		returnWireToFire = eWire_Fail;
		this->Disable();
		return 1;
	}
	if (meleed) return 1;
	bool headTowardsDestination = true;
	unsigned int lineIndex = 0xff;
	MAv4 destinationPosition = actorCharacterPosition;
	Life__Actor__Path__Class *path = (Life__Actor__Path__Class *)this->m_actorPathPtr.m_pPointer;
	if (this->m_moveToMode == extremity) {
		float parameter = this->m_actorPathSection.m_extremityValueArray[this->m_direction != 0 ? 1 : 0];
		MAv4 extremityActorPathPosition = path->position(parameter);
		destinationPosition = extremityActorPathPosition;
		MAv4 direction;
		AP_SET4(direction.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		float distanceSquared = 0.0f, distance = 0.0f, reciprocal = 0.0f;
		AI__directionUnit(actorCharacterPosition, extremityActorPathPosition, direction, distanceSquared, distance, reciprocal);
		if (distance < 0.05f) {
			this->m_moveToMode = closest;
			MAv4 startPosition;
			AP_SET4(startPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			float lineParameter = 0.0f;
			headTowardsDestination = false;
			lineIndex = ((Life__Actor__Path__Class *)this->m_actorPathPtr.m_pPointer)->AISplineLineIndex(parameter, lineParameter, startPosition);
		}
	} else {
		float closestParameter = 0.0f;
		MAv4 closestPosition, toClosest, toClosestUnit;
		AP_SET4(closestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(toClosest.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(toClosestUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
		float distanceSquared = 0.0f, distance = 0.0f, reciprocal = 0.0f;
		Life__Node__Character__Section__closestActorPathDataWithinSection(*path, this->m_actorPathSection, actorCharacterPosition, closestParameter, closestPosition, toClosest, toClosestUnit, distanceSquared, distance, reciprocal);
		if (!(distance < 0.05f)) {
			destinationPosition = closestPosition;
		} else {
			unsigned int direction = (unsigned int)this->m_direction;
			float increment = this->m_actorPathParameterIncrementPerActorCharacterUpdate;
			if (direction != 0) increment = -increment;
			float parameter = closestParameter + increment;
			float extremityValue = this->m_actorPathSection.m_extremityValueArray[direction == 0 ? 1 : 0];
			bool reached = (direction == 0) ? (extremityValue < parameter) : (parameter < extremityValue);
			if (reached) {
				parameter = extremityValue;
				if (!this->m_repeat) {
					returnWireToFire = eWire_Success;
					this->Disable();
				} else {
					int mode = (int)this->m_repeatMode;
					if (mode == 1) {
						this->m_moveToMode = (Enum__238_18819)mode;
					} else if (mode == 0) {
						this->m_direction = (AIDirectionEnum)(direction == 0 ? 1 : 0);
					}
				}
			}
			Life__Actor__Path__Class *path2 = (Life__Actor__Path__Class *)this->m_actorPathPtr.m_pPointer;
			headTowardsDestination = false;
			destinationPosition = path2->position(parameter);
			MAv4 startPosition;
			AP_SET4(startPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			float lineParameter = 0.0f;
			lineIndex = ((Life__Actor__Path__Class *)this->m_actorPathPtr.m_pPointer)->AISplineLineIndex(parameter, lineParameter, startPosition);
		}
	}
	MAv4 toDestinationDirection;
	AP_SET4(toDestinationDirection.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	float toDestinationDistanceSquared = 0.0f, toDestinationDistance = 0.0f, reciprocalToDestinationDistance = 0.0f;
	MAv4 toDestinationDirectionUnit = AI__directionUnit(actorCharacterPosition, destinationPosition, toDestinationDirection, toDestinationDistanceSquared, toDestinationDistance, reciprocalToDestinationDistance);
	float angle;
	if (headTowardsDestination) {
		angle = maATan2(AP_F4(toDestinationDirection.m_Vector)[0], AP_F4(toDestinationDirection.m_Vector)[2]);
	} else {
		Life__Actor__Path__Class *path3 = (Life__Actor__Path__Class *)this->m_actorPathPtr.m_pPointer;
		MAv4 lineDirection = path3->m_AISplineLineArray[lineIndex].directionUnit();
		angle = maATan2(AP_F4(lineDirection.m_Vector)[0], AP_F4(lineDirection.m_Vector)[2]);
		if ((int)this->m_direction == 1) angle = angle - 3.1415927f;
	}
	float difference = AI__smallestAngleFromAToB(heading, AI__normaliseAngle(angle));
	float sign = 1.0f;
	if (difference < 0.0f) sign = -1.0f;
	float absDifference = __builtin_fabsf(difference);
	this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
	if (0.28f < absDifference) this->m_actorCharacterHeadingChangePerGameStep = sign * 0.07f;
	else this->m_actorCharacterHeadingChangePerGameStep = difference * 0.25f;
	if (!(absDifference < 0.7853982f) && this->m_targetStrafeAndDrawWeaponActorCharacterPtr.m_pPointer == nullptr) return 1;
	const float *v;
	float scale;
	if (this->m_speedMetersPerActorCharacterUpdate < toDestinationDistance) {
		scale = this->m_speedMetersPerGameStep;
		v = AP_F4(toDestinationDirectionUnit.m_Vector);
	} else {
		scale = 0.25f;
		v = AP_F4(toDestinationDirection.m_Vector);
	}
	AP_SET4(this->m_actorCharacterPositionChangePerGameStep.m_Vector, v[0] * scale, v[1] * scale, v[2] * scale, v[3] * scale);
	return 1;
}

// 0x1ae8f0 Life::Node::Character::PathMove::Class::~Class
Life__Node__Character__PathMove__Class::~Life__Node__Character__PathMove__Class() {
                    /* end of inlined section */

  this->OnDisable();

  return;
}

// 0x1ae998 Life::Node::Character::PathMove::Class::lifeActorCharacterPositionCallBack
struct MAv4 Life__Node__Character__PathMove__Class::lifeActorCharacterPositionCallBack(unsigned int gameStepIndex) {
  MAv4 MVar1;
  
  MVar1 = AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialActorCharacterPosition, this->m_actorCharacterPositionChangePerGameStep);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x1ae9c8 Life::Node::Character::PathMove::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__PathMove__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  float aI__Move__heading;
  
  aI__Move__heading = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex, this->m_initialActorCharacterHeading, this->m_actorCharacterHeadingChangePerGameStep);
  return aI__Move__heading;
}

// 0x1ae9f8 Life::Node::Character::PathMove::Class::lifeActorCharacterTargetPositionCallBack
struct MAv4 Life__Node__Character__PathMove__Class::lifeActorCharacterTargetPositionCallBack(unsigned int gameStepIndex) {
  MAv4 MVar1;
  
  MVar1 = AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialActorCharacterTargetPosition, this->m_actorCharacterTargetPositionChangePerGameStep);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

