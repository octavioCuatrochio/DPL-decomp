// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Life/Nodes/Character/GetOutOfVehicle/CharacterGetOutOfVehicleNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/GetOutOfVehicle/CharacterGetOutOfVehicleNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ac1e0 Life::Node::Character::GetOutOfVehicle::Class::Class
Life__Node__Character__GetOutOfVehicle__Class::Life__Node__Character__GetOutOfVehicle__Class() {

  (this->m_actorCharacterPtr).m_pPointer = nullptr;
}

// 0x1ac270 Life::Node::Character::GetOutOfVehicle::Class::OnInitialise
void Life__Node__Character__GetOutOfVehicle__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targetActor;
	// struct ILifeActor *p;
	CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ targetActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	characterLifeActorPtr.m_pPointer = nullptr;
	if (lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Character", characterLifeActorPtr)) {
		m_actorCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterLifeActorPtr.m_pPointer);
		targetActor.m_pPointer = nullptr;
		lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Target", targetActor);
		m_targetActor.m_pPointer = targetActor.m_pPointer;
		float dashSpeed = m_actorCharacterPtr.m_pPointer->dashSpeed();
		m_lifeActor_targetMarkerPtr.m_pPointer = nullptr;
		float perStep = dashSpeed * 0.008333334f;
		m_speedMetersPerGameStep = perStep;
		m_speedMetersPerActorCharacterUpdate = perStep * 4.0f;
		if (targetActor.m_pPointer != nullptr) {
			if (targetActor.m_pPointer->hamsterFactoryType() == (EFactoryType)0x77) {
				m_lifeActor_targetMarkerPtr.m_pPointer = (CLifeActor_Marker *)m_targetActor.m_pPointer;
			}
		}
	}
}

// 0x1ac340 Life::Node::Character::GetOutOfVehicle::Class::OnEnable
void Life__Node__Character__GetOutOfVehicle__Class::OnEnable(bool &returnEnabled, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 characterPosition;
	// struct Life__Node__Character__GetOutOfVehicle__Class *pToCopy;
	// struct Life__Node__Character__GetOutOfVehicle__Class *from;
	// struct Life__Node__Character__GetOutOfVehicle__Class *p;
	// uint128_t t1;
	// uint128_t t2;
  unsigned int gameStepIndex;
  long isEnabled;
  MAv4 position2;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ vehiclePtrCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ vehicleDoorCallBackPtr;
  unsigned __int128 auVar3;
  float fVar4;
  
  auVar3 = (unsigned __int128)0x0;
  returnWireToFire = eWire_None;
  isEnabled = (this)->IsEnabled();
  if (isEnabled == 0) {
    fVar4 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->health();
    if (fVar4 <= 0.0f) {
      returnEnabled = false;
      returnWireToFire = eWire_Fail;
    }
    else {
      headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
      if (this == nullptr) {
        headingCallBackPtr.m_pPointer = nullptr;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->pushHeadingCallBackPtr(headingCallBackPtr);
      headingChangePerGameStepCallBackPtr.m_pPointer =
           (HeadingChangePerGameStepCallBackClass *)this;
      if (this == nullptr) {
        headingChangePerGameStepCallBackPtr.m_pPointer =
             (HeadingChangePerGameStepCallBackClass *)0x0;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->pushHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
      vehiclePtrCallBackPtr.m_pPointer = (VehiclePtrCallBackClass *)this;
      if (this == nullptr) {
        vehiclePtrCallBackPtr.m_pPointer = nullptr;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->pushVehiclePtrCallBackPtr(vehiclePtrCallBackPtr);
      vehicleDoorCallBackPtr.m_pPointer = (VehicleDoorCallBackClass *)this;
      if (this == nullptr) {
        vehicleDoorCallBackPtr.m_pPointer = nullptr;
      }
      ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->pushVehicleDoorCallBackPtr(vehicleDoorCallBackPtr);
      gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame);
      position2 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->position(gameStepIndex);
      auVar3 = auVar3 | (unsigned __int128)position2.m_Vector;
      fVar4 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->heading(gameStepIndex);
      this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
      this->m_initialGameStepIndex = gameStepIndex;
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0] = AP_LN<0,4>(auVar3);
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1] = AP_LN<4,4>(auVar3);
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2] = AP_LN<8,4>(auVar3);
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3] = AP_LN<12,4>(auVar3);
      AP_SET4((this->m_actorCharacterPositionChangePerGameStep).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
      this->m_initialActorCharacterHeading = fVar4;
      this->m_Emovement = E_GettingOutOfCar;
    }
  }
  return;
}

// 0x1ac460 Life::Node::Character::GetOutOfVehicle::Class::OnDisable
void Life__Node__Character__GetOutOfVehicle__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__GetOutOfVehicle__Class *pToCopy;
	// struct Life__Node__Character__GetOutOfVehicle__Class *from;
	// struct Life__Node__Character__GetOutOfVehicle__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ vehiclePtrCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ vehicleDoorCallBackPtr;
  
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
    vehiclePtrCallBackPtr.m_pPointer = (VehiclePtrCallBackClass *)this;
    if (this == nullptr) {
      vehiclePtrCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeVehiclePtrCallBackPtr(vehiclePtrCallBackPtr);
    vehicleDoorCallBackPtr.m_pPointer = (VehicleDoorCallBackClass *)this;
    if (this == nullptr) {
      vehicleDoorCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->removeVehicleDoorCallBackPtr(vehicleDoorCallBackPtr);
  }
  return;
}

// 0x1ac510 Life::Node::Character::GetOutOfVehicle::Class::OnUpdate
int Life__Node__Character__GetOutOfVehicle__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 targetPosition;
	// MAreal result;
	// struct Life__Node__Character__GetOutOfVehicle__Class *pToCopy;
	// struct Life__Node__Character__GetOutOfVehicle__Class *from;
	// struct Life__Node__Character__GetOutOfVehicle__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  unsigned int gameStepIndex;
  CLifeActor_Character *pCVar1;
  ILifeInstance_Character *pIVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  bool bVar7;
  unsigned int uVar8;
  CLifeActor_Marker *pCVar9;
  MovementType MVar10;
  MAv4 MVar11;
  CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ positionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_
  positionChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_
  constrainPositionChangeCallBackPtr;
  MAv4 targetPosition;
  
  *returnWireToFire__p = eWire_None;
  gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame);
  if (this->m_Emovement == E_WalkingToTarget) {
    uVar8 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::numberOfGameStepsUntilUpdate();
    if (uVar8 != 0) {
      pCVar9 = (this->m_lifeActor_targetMarkerPtr).m_pPointer;
      goto LAB_001ac614;
    }
    pCVar1 = (this->m_actorCharacterPtr).m_pPointer;
    pIVar2 = (pCVar1->m_piCharacterInstance).m_pPointer;
    if (pIVar2 == (ILifeInstance_Character *)0x0) {
      MVar11 = ((CLifeActor_Character *)(pCVar1))->CLifeActor_Character::position(gameStepIndex);
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0] = AP_F4(MVar11.m_Vector)[0];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1] = AP_F4(MVar11.m_Vector)[1];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2] = AP_F4(MVar11.m_Vector)[2];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3] = AP_F4(MVar11.m_Vector)[3];
    }
    else {
      MVar11 = (pIVar2)->position(gameStepIndex);
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0] = AP_F4(MVar11.m_Vector)[0];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1] = AP_F4(MVar11.m_Vector)[1];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2] = AP_F4(MVar11.m_Vector)[2];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3] = AP_F4(MVar11.m_Vector)[3];
    }
    MVar11 = ((CLifeActor_Marker *)((this->m_lifeActor_targetMarkerPtr).m_pPointer))->CLifeActor_Marker::GetPosition();
    AP_F4(targetPosition.m_Vector)[0] = AP_F4(MVar11.m_Vector)[0];
    AP_F4(targetPosition.m_Vector)[1] = AP_F4(MVar11.m_Vector)[1];
    AP_F4(targetPosition.m_Vector)[2] = AP_F4(MVar11.m_Vector)[2];
    AP_F4(targetPosition.m_Vector)[3] = AP_F4(MVar11.m_Vector)[3];
    this->translate(gameStepIndex, targetPosition, this->m_initialActorCharacterPosition, this->m_initialActorCharacterHeading);
    fVar3 = AP_F4(targetPosition.m_Vector)[0] - AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0];
    fVar4 = AP_F4(targetPosition.m_Vector)[1] - AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1];
    fVar5 = AP_F4(targetPosition.m_Vector)[2] - AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2];
    fVar6 = AP_F4(targetPosition.m_Vector)[3] - AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3];
    if (0.25f <= fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6) {
      pCVar9 = (this->m_lifeActor_targetMarkerPtr).m_pPointer;
      goto LAB_001ac614;
    }
    *returnWireToFire__p = eWire_Success;
    (this)->Disable();
  }
  pCVar9 = (this->m_lifeActor_targetMarkerPtr).m_pPointer;
LAB_001ac614:
  if (pCVar9 == (CLifeActor_Marker *)0x0) {
    bVar7 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::inVehicle();
    if (bVar7) {
      MVar10 = this->m_Emovement;
    }
    else {
      *returnWireToFire__p = eWire_Success;
      (this)->Disable();
      MVar10 = this->m_Emovement;
    }
  }
  else {
    MVar10 = this->m_Emovement;
  }
  bVar7 = false;
  if ((MVar10 != E_WalkingToTarget) && (bVar7 = false, (this->m_lifeActor_targetMarkerPtr).m_pPointer != (CLifeActor_Marker *)0x0)) {
    bVar7 = ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::inVehicle();
    bVar7 = !bVar7;
  }
  if (bVar7) {
    pCVar1 = (this->m_actorCharacterPtr).m_pPointer;
    positionCallBackPtr.m_pPointer = (PositionCallBackClass *)this;
    this->m_Emovement = E_WalkingToTarget;
    if (this == (Life__Node__Character__GetOutOfVehicle__Class *)0x0) {
      positionCallBackPtr.m_pPointer = (PositionCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)(pCVar1))->CLifeActor_Character::pushPositionCallBackPtr(positionCallBackPtr);
    positionChangePerGameStepCallBackPtr.m_pPointer =
         (PositionChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__GetOutOfVehicle__Class *)0x0) {
      positionChangePerGameStepCallBackPtr.m_pPointer =
           (PositionChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushPositionChangePerGameStepCallBackPtr(positionChangePerGameStepCallBackPtr);
    constrainPositionChangeCallBackPtr.m_pPointer =
         (ConstrainPositionChangeCallBackClass *)this;
    if (this == (Life__Node__Character__GetOutOfVehicle__Class *)0x0) {
      constrainPositionChangeCallBackPtr.m_pPointer = (ConstrainPositionChangeCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_actorCharacterPtr).m_pPointer))->CLifeActor_Character::pushConstrainPositionChangeCallBackPtr(constrainPositionChangeCallBackPtr);
    pCVar1 = (this->m_actorCharacterPtr).m_pPointer;
    pIVar2 = (pCVar1->m_piCharacterInstance).m_pPointer;
    if (pIVar2 == (ILifeInstance_Character *)0x0) {
      MVar11 = ((CLifeActor_Character *)(pCVar1))->CLifeActor_Character::position(gameStepIndex);
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0] = AP_F4(MVar11.m_Vector)[0];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1] = AP_F4(MVar11.m_Vector)[1];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2] = AP_F4(MVar11.m_Vector)[2];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3] = AP_F4(MVar11.m_Vector)[3];
    }
    else {
      MVar11 = (pIVar2)->position(gameStepIndex);
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[0] = AP_F4(MVar11.m_Vector)[0];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[1] = AP_F4(MVar11.m_Vector)[1];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[2] = AP_F4(MVar11.m_Vector)[2];
      AP_F4((this->m_initialActorCharacterPosition).m_Vector)[3] = AP_F4(MVar11.m_Vector)[3];
    }
  }
  return 1;
}

// 0x1ac708 Life::Node::Character::GetOutOfVehicle::Class::translate
void Life__Node__Character__GetOutOfVehicle__Class::translate(unsigned int gameStepIndex, struct MAv4 &targetPosition, struct MAv4 &characterPosition, float characterHeading) {
	// locals in the PS2 build (incl. inlined callees):
	// float smallestAngleFromCharacterHeadingToLineHeading;
	// float headingChangePerGameStep;
	// struct MAv4 &rhs;
	// MAreal result;
	// MAreal dummy;
	// struct MAv4 result;
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
  float characterPosition_w;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAreal angleB;
  float result2;
  float result3;
  float result4;
  float fVar10;
  float fVar11;
  
  fVar2 = AP_F4(targetPosition.m_Vector)[0] - AP_F4(characterPosition.m_Vector)[0];
  fVar3 = AP_F4(targetPosition.m_Vector)[1] - AP_F4(characterPosition.m_Vector)[1];
  fVar4 = AP_F4(targetPosition.m_Vector)[2] - AP_F4(characterPosition.m_Vector)[2];
  fVar10 = AP_F4(targetPosition.m_Vector)[3] - AP_F4(characterPosition.m_Vector)[3];
  result4 = 0.0f;
  fVar6 = fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4;
  if (1e-05f < fVar6) {
    result4 = SQRT(fVar6);
  }
  if (1e-05f < result4) {
    fVar6 = 1.0f / result4;
  }
  else {
    fVar6 = 0.0f;
  }
  angleB = maATan2(fVar2 * fVar6,fVar4 * fVar6);
  result2 = AI__smallestAngleFromAToB(characterHeading,angleB);
  fVar5 = 1.0f;
  if (result2 < 0.0f) {
    fVar5 = -1.0f;
  }
  if (0.28f < ABS(result2)) {
    fVar5 = fVar5 * 0.07f;
  }
  else {
    fVar5 = result2 * 0.25f;
  }
  if (0.7853982f < ABS(result2)) {
    this->m_initialGameStepIndex = gameStepIndex;
    fVar6 = AP_F4(characterPosition.m_Vector)[0];
    fVar2 = AP_F4(characterPosition.m_Vector)[1];
    fVar3 = AP_F4(characterPosition.m_Vector)[2];
    fVar4 = AP_F4(characterPosition.m_Vector)[3];
    this->m_actorCharacterHeadingChangePerGameStep = fVar5;
    AP_SET4((this->m_initialActorCharacterPosition).m_Vector, fVar6, fVar2, fVar3, fVar4);
    AP_SET4((this->m_actorCharacterPositionChangePerGameStep).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  }
  else {
    this->m_initialGameStepIndex = gameStepIndex;
    result3 = this->m_speedMetersPerActorCharacterUpdate;
    result2 = AP_F4(characterPosition.m_Vector)[1];
    fVar11 = AP_F4(characterPosition.m_Vector)[2];
    characterPosition_w = AP_F4(characterPosition.m_Vector)[3];
    AP_SET4((this->m_initialActorCharacterPosition).m_Vector, AP_F4(characterPosition.m_Vector)[0], result2, fVar11, characterPosition_w);
    if (result3 < result4) {
      result4 = this->m_speedMetersPerGameStep;
      AP_SET4((this->m_actorCharacterPositionChangePerGameStep).m_Vector, fVar2 * fVar6 * result4, fVar3 * fVar6 * result4, fVar4 * fVar6 * result4, fVar10 * fVar6 * result4);
    }
    else {
      AP_SET4((this->m_actorCharacterPositionChangePerGameStep).m_Vector, fVar2 * 0.25f, fVar3 * 0.25f, fVar4 * 0.25f, fVar10 * 0.25f);
    }
    fVar6 = AP_F4(characterPosition.m_Vector)[0];
    fVar2 = AP_F4(characterPosition.m_Vector)[1];
    fVar3 = AP_F4(characterPosition.m_Vector)[2];
    fVar4 = AP_F4(characterPosition.m_Vector)[3];
    fVar10 = AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[0];
    result4 = AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[1];
    result2 = AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[2];
    fVar11 = AP_F4((this->m_actorCharacterPositionChangePerGameStep).m_Vector)[3];
    this->m_actorCharacterHeadingChangePerGameStep = fVar5;
    AP_SET4((this->m_initialActorCharacterPosition).m_Vector, fVar6 + fVar10, fVar2 + result4, fVar3 + result2, fVar4 + fVar11);
  }
  this->m_initialActorCharacterHeading = characterHeading + fVar5;
  return;
}

// 0x1ac998 Life::Node::Character::GetOutOfVehicle::Class::~Class
Life__Node__Character__GetOutOfVehicle__Class::~Life__Node__Character__GetOutOfVehicle__Class() {
                    /* end of inlined section */

  return;
}

// 0x1aca18 Life::Node::Character::GetOutOfVehicle::Class::lifeActorCharacterPositionCallBack
struct MAv4 Life__Node__Character__GetOutOfVehicle__Class::lifeActorCharacterPositionCallBack(unsigned int gameStepIndex) {
  MAv4 MVar1;
  
  MVar1 = AI__Move__position(gameStepIndex, this->m_initialGameStepIndex, this->m_initialActorCharacterPosition, this->m_actorCharacterPositionChangePerGameStep);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x1aca48 Life::Node::Character::GetOutOfVehicle::Class::lifeActorCharacterPositionChangePerGameStepCallBack
struct MAv4 Life__Node__Character__GetOutOfVehicle__Class::lifeActorCharacterPositionChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return AP_VEC<MAv4>(*&(this->m_actorCharacterPositionChangePerGameStep).m_Vector);
}

// 0x1aca50 Life::Node::Character::GetOutOfVehicle::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__GetOutOfVehicle__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  float aI__Move__heading;
  
  aI__Move__heading = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex, this->m_initialActorCharacterHeading, this->m_actorCharacterHeadingChangePerGameStep);
  return aI__Move__heading;
}

// 0x1aca80 Life::Node::Character::GetOutOfVehicle::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__GetOutOfVehicle__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return this->m_actorCharacterHeadingChangePerGameStep;
}

