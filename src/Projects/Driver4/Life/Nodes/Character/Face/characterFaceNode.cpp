// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Face/characterFaceNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Face/characterFaceNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// 0x1ad2a0 Life::Node::Character::Face::Class::OnInitialise
void Life__Node__Character__Face__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targetActor;
	// struct ILifeActor *p;
	CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ targetActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	characterLifeActorPtr.m_pPointer = nullptr;
	targetActor.m_pPointer = nullptr;
	if (lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Character", characterLifeActorPtr)) {
		this->m_lifeActor_characterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterLifeActorPtr.m_pPointer);
		lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Face Target", targetActor);
		this->m_targetActor.m_pPointer = targetActor.m_pPointer;
		if (targetActor.m_pPointer != nullptr) {
			if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Character) {
				this->targetType = eTargetIsCharacter;
				this->m_lifeActor_targetCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(this->m_targetActor.m_pPointer);
			}
			if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Vehicle) {
				this->targetType = eTargetIsVehicle;
				this->m_lifeActor_targetVehiclePtr.m_pPointer = static_cast<CLifeActor_Vehicle *>(this->m_targetActor.m_pPointer);
			}
			if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Prop
			    || targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_WorldProp) {
				this->targetType = eTargetIsProp;
				this->m_lifeActor_targetPropPtr.m_pPointer = static_cast<ILifeActor_Prop *>(this->m_targetActor.m_pPointer);
			}
			if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Marker) {
				this->targetType = eTargetIsMarker;
				this->m_lifeActor_targetMarkerPtr.m_pPointer = static_cast<CLifeActor_Marker *>(this->m_targetActor.m_pPointer);
			}
		}
		this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
		this->m_initialGameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
		this->m_initialActorCharacterHeading = 0.0f;
	}
}

// 0x1ad410 Life::Node::Character::Face::Class::OnEnable
void Life__Node__Character__Face__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__Face__Class *pToCopy;
	// struct Life__Node__Character__Face__Class *from;
	// struct Life__Node__Character__Face__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  unsigned int gameStepIndex;
  long lVar1;
  CLifeActor_Character *this_00;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  float fVar2;
  
  *returnWireToFire__p = eWire_None;
  lVar1 = (this)->IsEnabled();
  if (lVar1 == 0) {
    gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame);
    fVar2 = ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->CLifeActor_Character::heading(gameStepIndex)
    ;
    this->m_initialGameStepIndex = gameStepIndex;
    this->m_initialActorCharacterHeading = fVar2;
    this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
    *returnWireToFire__p = eWire_Success;
    fVar2 = ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->CLifeActor_Character::health();
    if (fVar2 <= 0.0f) {
      *returnWireToFire__p = eWire_Fail;
      (this)->Disable();
      this_00 = (this->m_lifeActor_characterPtr).m_pPointer;
    }
    else {
      *returnWireToFire__p = eWire_Success;
      this_00 = (this->m_lifeActor_characterPtr).m_pPointer;
    }
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == (Life__Node__Character__Face__Class *)0x0) {
      headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)(this_00))->CLifeActor_Character::pushHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__Face__Class *)0x0) {
      headingChangePerGameStepCallBackPtr.m_pPointer = (HeadingChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
  }
  return;
}

// 0x1ad4f8 Life::Node::Character::Face::Class::OnUpdate
int Life__Node__Character__Face__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// float characterHeading;
	// struct MAv4 characterPosition;
	// struct MAv4 faceCharacterPosition;
	// struct MAv2 charcaterToFaceCharacterDirection;
	// float smallestAngleFromCharacterHeadingToCharcaterToFaceCharacterHeading;
	// MAreal result;
	// struct MAv2 result;
	// MAreal x;
	returnWireToFire = eWire_None;
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	float characterHeading = this->m_lifeActor_characterPtr.m_pPointer->heading(gameStepIndex);
	MAv4 characterPosition = this->m_lifeActor_characterPtr.m_pPointer->position(gameStepIndex);
	float charPos[4], facePos[4] = {0, 0, 0, 0};
	memcpy(charPos, &characterPosition, 16);
	MAv4 mv;
	switch ((int)this->targetType) {
	case 1:
		mv = this->m_lifeActor_targetCharacterPtr.m_pPointer->position(gameStepIndex);
		memcpy(facePos, &mv, 16);
		break;
	case 0:
		mv = this->m_lifeActor_targetVehiclePtr.m_pPointer->position(gameStepIndex);
		memcpy(facePos, &mv, 16);
		break;
	case 2:
		mv = this->m_lifeActor_targetPropPtr.m_pPointer->GetPosition();
		memcpy(facePos, &mv, 16);
		break;
	case 3:
		mv = this->m_lifeActor_targetMarkerPtr.m_pPointer->GetPosition();
		memcpy(facePos, &mv, 16);
		break;
	default:
		break;
	}
	float dx = facePos[0] - charPos[0];
	float dz = facePos[2] - charPos[2];
	float angleB = maATan2(dx, dz);
	float angle = AI__smallestAngleFromAToB(characterHeading, angleB);
	float absAngle = __builtin_fabsf(angle);
	if (this->m_lifeActor_characterPtr.m_pPointer->numberOfGameStepsUntilUpdate() == 0) {
		float sign = 1.0f;
		if (angle < 0.0f) sign = -1.0f;
		this->m_initialGameStepIndex = gameStepIndex;
		this->m_initialActorCharacterHeading = characterHeading;
		this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
		if (vu0_from_bits(0x3e8f5c29u) < absAngle) {
			this->m_actorCharacterHeadingChangePerGameStep = sign * vu0_from_bits(0x3d8f5c29u);
		} else {
			this->m_actorCharacterHeadingChangePerGameStep = angle * vu0_from_bits(0x3e800000u);
		}
	}
	if (this->m_lifeActor_characterPtr.m_pPointer->health() <= 0.0f) {
		this->Disable();
		returnWireToFire = eWire_Fail;
	}
	return 1;
}

// 0x1ad870 Life::Node::Character::Face::Class::~Class
Life__Node__Character__Face__Class::~Life__Node__Character__Face__Class() {

  return;
}

// 0x1ad8b0 Life::Node::Character::Face::Class::OnDisable
void Life__Node__Character__Face__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__Face__Class *pToCopy;
	// struct Life__Node__Character__Face__Class *from;
	// struct Life__Node__Character__Face__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == nullptr) {
      headingCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->removeHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      headingChangePerGameStepCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->removeHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
  }
  return;
}

// 0x1ad910 Life::Node::Character::Face::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__Face__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  float aI__Move__heading;
  
  aI__Move__heading = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex, this->m_initialActorCharacterHeading, this->m_actorCharacterHeadingChangePerGameStep);
  return aI__Move__heading;
}

// 0x1ad940 Life::Node::Character::Face::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__Face__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return this->m_actorCharacterHeadingChangePerGameStep;
}

