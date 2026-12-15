// STATUS: PORTED; OnInitialise 0x1b0808 FAIL only m_lifeActor_CharacterPtr (PS2 0x1002c60 = this, port 0x0) in ~10% trials: mocked GetActor out-param pointer that the tester maps back to null (tester gap?); all else PASS
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/FaceDrawTarget/characterFaceDrawTargetNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/FaceDrawTarget/characterFaceDrawTargetNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "fuz_inline.h"
#include <math.h>
#include <new>

// 0x1b0728 Life::Node::Character::FaceDrawTarget::Class::Class
Life__Node__Character__FaceDrawTarget__Class::Life__Node__Character__FaceDrawTarget__Class() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;

  (this->m_lifeActor_CharacterPtr).m_pPointer = nullptr;
  (this->m_targetActor).m_pPointer = nullptr;
  (this->m_lifeActor_targetCharacterPtr).m_pPointer = nullptr;
  (this->m_lifeActor_targetVehiclePtr).m_pPointer = nullptr;
  (this->m_lifeActor_targetPropPtr).m_pPointer = nullptr;
  (this->m_lifeActor_targetMarkerPtr).m_pPointer = nullptr;

  this->targetType = eTargetTypeIsNotAvailable;

  ((HamsterRandomClass *)(&this->m_hamsterRandom))->seed(0x1e22b);
  AP_SET4((this->m_actorCharacterTargetPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  new (&this->m_actorSet) CActorSetCollection();

  this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
  this->m_initialActorCharacterHeading = 0.0f;
  this->m_initialGameStepIndex = 0;
}

// 0x1b0808 Life::Node::Character::FaceDrawTarget::Class::OnInitialise
void Life__Node__Character__FaceDrawTarget__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targetActor;
	// float accuracy;
	// struct ILifeActor *p;
	// float result;
	// int128_t vec1;
	CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ targetActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	characterLifeActorPtr.m_pPointer = nullptr;
	targetActor.m_pPointer = nullptr;
	if (!lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Character", characterLifeActorPtr)) {
		return;
	}
	this->m_lifeActor_CharacterPtr.m_pPointer = (CLifeActor_Character *)characterLifeActorPtr.m_pPointer;
	lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Target", targetActor);
	this->m_targetActor.m_pPointer = targetActor.m_pPointer;
	if (lifePropertyStreamPtr.m_pPointer->GetActorSet((char *)"Target Actor Set Index", this->m_actorSet)) {
		this->targetType = eTargetIsSet;
	} else {
		if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Character) {
			this->targetType = eTargetIsCharacter;
			this->m_lifeActor_targetCharacterPtr.m_pPointer = (CLifeActor_Character *)this->m_targetActor.m_pPointer;
		}
		if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Vehicle) {
			this->targetType = eTargetIsVehicle;
			this->m_lifeActor_targetVehiclePtr.m_pPointer = (CLifeActor_Vehicle *)this->m_targetActor.m_pPointer;
		}
		EFactoryType t = targetActor.m_pPointer->hamsterFactoryType();
		if (t == EFactoryType_LifeActor_Prop || targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_WorldProp) {
			this->targetType = eTargetIsProp;
			this->m_lifeActor_targetPropPtr.m_pPointer = (ILifeActor_Prop *)this->m_targetActor.m_pPointer;
		}
		if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Marker) {
			this->targetType = eTargetIsProp; // sic: the PS2 stores 2 (eTargetIsProp) here, not eTargetIsMarker
			this->m_lifeActor_targetMarkerPtr.m_pPointer = (CLifeActor_Marker *)this->m_targetActor.m_pPointer;
		}
	}
	if (this->targetType == eTargetIsSet) {
		this->m_currentTargetInSet = 0;
		HamsterRandomClass *rng = (HamsterRandomClass *)_7hamster_g_aSingletons[0xae];
		uint32 r = fuz_inline::hamster_uint32(*rng);
		uint32 size = (uint32)this->m_actorSet.SizeOfSet();
		this->m_currentTargetInSet = (int)(size == 0 ? r : r % size);
	}
	float accuracy = 0.5f;
	lifePropertyStreamPtr.m_pPointer->GetScalar((char *)"Accuracy", accuracy);
	this->m_inaccuracy = vu0_sin(accuracy * vu0_from_bits(0x3c8ef921u));
	this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
	this->m_initialGameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame);
	this->m_initialActorCharacterHeading = 0.0f;
}

// 0x1b0a88 Life::Node::Character::FaceDrawTarget::Class::OnEnable
void Life__Node__Character__FaceDrawTarget__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__FaceDrawTarget__Class *pToCopy;
	// struct Life__Node__Character__FaceDrawTarget__Class *from;
	// struct Life__Node__Character__FaceDrawTarget__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  unsigned int gameStepIndex;
  long lVar1;
  CLifeActor_Character *pCVar2;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_
  targetInaccuracyCallBackPtr;
  float fVar3;
  
  *returnWireToFire__p = eWire_None;
  lVar1 = (this)->IsEnabled();
  if (lVar1 == 0) {
    fVar3 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::health();
    if (fVar3 <= 0.0f) {
      *returnWireToFire__p = eWire_Fail;
      (this)->Disable();
    }
    gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame);
    fVar3 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::heading(gameStepIndex)
    ;
    pCVar2 = (this->m_lifeActor_CharacterPtr).m_pPointer;
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    this->m_initialGameStepIndex = gameStepIndex;
    if (this == (Life__Node__Character__FaceDrawTarget__Class *)0x0) {
      headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)0x0;
    }
    this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
    this->m_initialActorCharacterHeading = fVar3;
    ((CLifeActor_Character *)(pCVar2))->CLifeActor_Character::pushHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTarget__Class *)0x0) {
      headingChangePerGameStepCallBackPtr.m_pPointer = (HeadingChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTarget__Class *)0x0) {
      targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushTargetPositionCallBackPtr(targetPositionCallBackPtr);
    if (this->targetType == eTargetIsCharacter) {
      fVar3 = ((CLifeActor_Character *)((this->m_lifeActor_targetCharacterPtr).m_pPointer))->CLifeActor_Character::health();
      if (fVar3 <= 0.0f) {
        (this)->Disable()
        ;
        *returnWireToFire__p = eWire_Success;
        pCVar2 = (this->m_lifeActor_CharacterPtr).m_pPointer;
      }
      else {
        pCVar2 = (this->m_lifeActor_CharacterPtr).m_pPointer;
      }
    }
    else {
      pCVar2 = (this->m_lifeActor_CharacterPtr).m_pPointer;
    }
    weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTarget__Class *)0x0) {
      weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)(pCVar2))->CLifeActor_Character::pushWeaponDrawnCallBackPtr(weaponDrawnCallBackPtr);
    targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTarget__Class *)0x0) {
      targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
  }
  return;
}

// 0x1b0bd0 Life::Node::Character::FaceDrawTarget::Class::OnDisable
void Life__Node__Character__FaceDrawTarget__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__FaceDrawTarget__Class *pToCopy;
	// struct Life__Node__Character__FaceDrawTarget__Class *from;
	// struct Life__Node__Character__FaceDrawTarget__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_
  targetInaccuracyCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)this;
    if (this == nullptr) {
      headingCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == nullptr) {
      headingChangePerGameStepCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
    if (this == nullptr) {
      targetPositionCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeTargetPositionCallBackPtr(targetPositionCallBackPtr);
    weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)this;
    if (this == nullptr) {
      weaponDrawnCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeWeaponDrawnCallBackPtr(weaponDrawnCallBackPtr);
    targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)this;
    if (this == nullptr) {
      targetInaccuracyCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
  }
  return;
}

// 0x1b0c60 Life::Node::Character::FaceDrawTarget::Class::OnUpdate
int Life__Node__Character__FaceDrawTarget__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool targetIsDead;
	// float characterHeading;
	// struct MAv4 characterPosition;
	// struct MAv2 charcaterToFaceCharacterDirection;
	// float smallestAngleFromCharacterHeadingToCharcaterToFaceCharacterHeading;
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ piVehicleInstance;
	// struct ILifeInstance_Vehicle *result;
	// MAreal result;
	// struct MAv2 result;
	// MAreal x;
	*(&returnWireToFire) = eWire_None;
	unsigned int gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame);
	if (this->m_lifeActor_CharacterPtr.m_pPointer->CLifeActor_Character::health() <= 0.0f) {
		this->Disable();
		returnWireToFire = eWire_Fail;
	}
	bool done = false;
	switch ((int)this->targetType) {
	case 0: { // vehicle
		MAv4 p = this->m_lifeActor_targetVehiclePtr.m_pPointer->CLifeActor_Vehicle::position(gameStepIndex);
		this->m_actorCharacterTargetPosition = p;
		CAutoPtr_IQueryActorInterface_int_ q = this->m_lifeActor_targetVehiclePtr.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Vehicle *veh = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q.m_pPointer)));
		if (veh != nullptr) {
			IVehicle *iv = veh->IVehiclePtr().m_pPointer;
			if (iv != nullptr) {
				done = (long)iv->QueryVehicleDeathState() != 0;
			}
		}
		break;
	}
	case 1: { // character
		MAv4 p = this->m_lifeActor_targetCharacterPtr.m_pPointer->CLifeActor_Character::GetTargettablePosition();
		this->m_actorCharacterTargetPosition = p;
		done = !(this->m_lifeActor_targetCharacterPtr.m_pPointer->CLifeActor_Character::health() > 0.0f);
		break;
	}
	case 2: { // prop
		MAv4 p = this->m_lifeActor_targetPropPtr.m_pPointer->GetPosition();
		this->m_actorCharacterTargetPosition = p;
		done = this->m_lifeActor_targetPropPtr.m_pPointer->IsSmashed();
		break;
	}
	case 3: { // marker
		MAv4 p = this->m_lifeActor_targetMarkerPtr.m_pPointer->CLifeActor_Marker::GetPosition();
		this->m_actorCharacterTargetPosition = p;
		break;
	}
	case 4: { // set
		this->m_actorSet.GetPositionOfMember(this->m_currentTargetInSet, this->m_actorCharacterTargetPosition);
		if (!this->m_actorSet.IsMemberAlive(this->m_currentTargetInSet)) {
			int next = this->m_currentTargetInSet + 1;
			this->m_currentTargetInSet = next;
			if (next == this->m_actorSet.SizeOfSet()) {
				this->m_currentTargetInSet = 0;
			}
		}
		done = this->m_actorSet.GetState() == EStateOfActors_AllDead;
		break;
	}
	default:
		break;
	}
	float characterHeading = this->m_lifeActor_CharacterPtr.m_pPointer->CLifeActor_Character::heading(gameStepIndex);
	MAv4 characterPosition = this->m_lifeActor_CharacterPtr.m_pPointer->CLifeActor_Character::position(gameStepIndex);
	float dx = AP_F4(this->m_actorCharacterTargetPosition.m_Vector)[0] - AP_F4(characterPosition.m_Vector)[0];
	float dz = AP_F4(this->m_actorCharacterTargetPosition.m_Vector)[2] - AP_F4(characterPosition.m_Vector)[2];
	float angleB = maATan2(dx, dz);
	float smallest = AI__smallestAngleFromAToB(characterHeading, angleB);
	float absSmallest = fabsf(smallest);
	if (this->m_lifeActor_CharacterPtr.m_pPointer->CLifeActor_Character::numberOfGameStepsUntilUpdate() == 0) {
		float sign = 1.0f;
		if (smallest < 0.0f) {
			sign = -1.0f;
		}
		this->m_initialGameStepIndex = gameStepIndex;
		this->m_initialActorCharacterHeading = characterHeading;
		this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
		float change;
		if (vu0_from_bits(0x3e8f5c29u) < absSmallest) {
			change = sign * vu0_from_bits(0x3d8f5c29u);
		} else {
			change = smallest * 0.25f;
		}
		this->m_actorCharacterHeadingChangePerGameStep = change;
	}
	if (done) {
		this->Disable();
		returnWireToFire = eWire_Success;
	} else if (!(this->m_lifeActor_CharacterPtr.m_pPointer->CLifeActor_Character::health() > 0.0f)) {
		this->Disable();
		returnWireToFire = eWire_Fail;
	}
	return 1;
}

// 0x1b1030 Life::Node::Character::FaceDrawTarget::Class::~Class
Life__Node__Character__FaceDrawTarget__Class::~Life__Node__Character__FaceDrawTarget__Class() {
                    /* end of inlined section */

  return;
}

// 0x1b10c0 Life::Node::Character::FaceDrawTarget::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__FaceDrawTarget__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  float aI__Move__heading;
  
  aI__Move__heading = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex, this->m_initialActorCharacterHeading, this->m_actorCharacterHeadingChangePerGameStep);
  return aI__Move__heading;
}

// 0x1b10f0 Life::Node::Character::FaceDrawTarget::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__FaceDrawTarget__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return this->m_actorCharacterHeadingChangePerGameStep;
}

