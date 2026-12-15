// STATUS: PORTED fails: 0x1afb48(ctor: PS2 calls CActorSetCollection ctor after HamsterRandom seed, C++ runs the member ctor before the body; call order differs)
// bucket: broken   PS2 file: Projects/Driver4/Life/Nodes/Character/FaceDrawTargetShoot/characterFaceDrawTargetShootNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/FaceDrawTargetShoot/characterFaceDrawTargetShootNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "fuz_inline.h"
#include <string.h>

// PS2 cvt.w.s: truncate toward zero, saturating
static int fds_cvt_w_s(float f) {
	if (!(f < 2147483648.0f)) {
		return 0x7fffffff;
	}
	if (f <= -2147483648.0f) {
		return (int)0x80000000;
	}
	return (int)f;
}

// 0x1afb48 Life::Node::Character::FaceDrawTargetShoot::Class::Class
Life__Node__Character__FaceDrawTargetShoot__Class::Life__Node__Character__FaceDrawTargetShoot__Class() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;

  (this->m_lifeActor_CharacterPtr).m_pPointer = nullptr;

  ((HamsterRandomClass *)(&this->m_hamsterRandom))->seed(0x1e22b);
  (this->m_targetActor).m_pPointer = nullptr;
  (this->m_lifeActor_targetCharacterPtr).m_pPointer = nullptr;
  (this->m_lifeActor_targetVehiclePtr).m_pPointer = nullptr;
  this->targetType = eTargetTypeIsNotAvailable;
  AP_SET4((this->m_actorCharacterTargetPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
}

// 0x1afc18 Life::Node::Character::FaceDrawTargetShoot::Class::OnInitialise
void Life__Node__Character__FaceDrawTargetShoot__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// float shootSpeed;
	// struct CAutoPtr_ILifeActor_int_ targetActor;
	// float accuracy;
	// struct ILifeActor *p;
	// int seed;
	// int i;
	// float result;
	// int128_t vec1;
	CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ targetActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	characterLifeActorPtr.m_pPointer = nullptr;
	targetActor.m_pPointer = nullptr;
	CLifePropertyStream *props = lifePropertyStreamPtr.m_pPointer;
	if (!props->GetActor((char *)"Character", characterLifeActorPtr)) {
		return;
	}
	m_lifeActor_CharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterLifeActorPtr.m_pPointer);
	m_initialActorCharacterHeading = 0.0f;
	m_actorCharacterHeadingChangePerGameStep = 0.0f;
	m_initialGameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	float shootSpeed = 1.0f;
	props->GetScalar((char *)"Shoot Speed", shootSpeed);
	if (20.0f < shootSpeed || shootSpeed < vu0_from_bits(0x3c23d70a)) {
		shootSpeed = 5.0f;
	}
	m_shootSpeed = shootSpeed;
	// inlined HamsterRandomClass seed(0x3039) + 20 warm-up asInt32 calls
	m_hamsterRandom.m_index = 0;
	{
		int v = 0x3039;
		for (int i = 0; i <= 16; i++) {
			m_hamsterRandom.m_state[i] = v;
			v = (int)((uint32)v * 0x1e0f3u + 0x23ec4eu);
		}
	}
	for (int i = 0x13; i >= 0; i--) {
		m_hamsterRandom.asInt32();
	}
	m_numberOfLifeActorCharacterStepsUntilShoot = 0;
	m_actorCharacterShoot = true;
	props->GetActor((char *)"Target", targetActor);
	m_targetActor.m_pPointer = targetActor.m_pPointer;
	if (props->GetActorSet((char *)"Target Actor Set Index", m_actorSet)) {
		targetType = eTargetIsSet;
	} else {
		if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Character) {
			targetType = eTargetIsCharacter;
			m_lifeActor_targetCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(m_targetActor.m_pPointer);
		}
		if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Vehicle) {
			targetType = eTargetIsVehicle;
			m_lifeActor_targetVehiclePtr.m_pPointer = static_cast<CLifeActor_Vehicle *>(m_targetActor.m_pPointer);
		}
		if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Prop || targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_WorldProp) {
			targetType = eTargetIsProp;
			m_lifeActor_targetPropPtr.m_pPointer = static_cast<ILifeActor_Prop *>(m_targetActor.m_pPointer);
		}
		if (targetActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Marker) {
			targetType = eTargetIsProp;  // sic: the PS2 stores 2 (eTargetIsProp) for markers too
			m_lifeActor_targetMarkerPtr.m_pPointer = static_cast<CLifeActor_Marker *>(m_targetActor.m_pPointer);
		}
	}
	if (targetType == eTargetIsSet) {
		m_currentTargetInSet = 0;
		// inlined HamsterRandomClass::asUint32 on the LifeSystemRandom singleton
		HamsterRandomClass *rnd = (HamsterRandomClass *)_7hamster_g_aSingletons[ESingletonType_LifeSystemRandom];
		uint32 r = fuz_inline::hamster_uint32(*rnd);
		uint32 size = (uint32)m_actorSet.SizeOfSet();
		// PS2 divu: division by zero leaves HI = rs
		m_currentTargetInSet = (int)(size == 0 ? r : r % size);
	}
	float accuracy = 0.5f;
	props->GetScalar((char *)"Accuracy", accuracy);
	m_inaccuracy = vu0_sin(accuracy * vu0_from_bits(0x3c8ef921));  // vcallms 0x478: sin
}

// 0x1affa8 Life::Node::Character::FaceDrawTargetShoot::Class::OnEnable
void Life__Node__Character__FaceDrawTargetShoot__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__FaceDrawTargetShoot__Class *pToCopy;
	// struct Life__Node__Character__FaceDrawTargetShoot__Class *from;
	// struct Life__Node__Character__FaceDrawTargetShoot__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  unsigned int gameStepIndex;
  long lVar1;
  CLifeActor_Character *pCVar2;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_
  shootIfWeaponDrawnCallBackPtr;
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
    if (this == (Life__Node__Character__FaceDrawTargetShoot__Class *)0x0) {
      headingCallBackPtr.m_pPointer = (HeadingCallBackClass *)0x0;
    }
    this->m_actorCharacterHeadingChangePerGameStep = 0.0f;
    this->m_initialActorCharacterHeading = fVar3;
    ((CLifeActor_Character *)(pCVar2))->CLifeActor_Character::pushHeadingCallBackPtr(headingCallBackPtr);
    headingChangePerGameStepCallBackPtr.m_pPointer =
         (HeadingChangePerGameStepCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTargetShoot__Class *)0x0) {
      headingChangePerGameStepCallBackPtr.m_pPointer = (HeadingChangePerGameStepCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushHeadingChangePerGameStepCallBackPtr(headingChangePerGameStepCallBackPtr);
    targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTargetShoot__Class *)0x0) {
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
    shootIfWeaponDrawnCallBackPtr.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTargetShoot__Class *)0x0) {
      shootIfWeaponDrawnCallBackPtr.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)(pCVar2))->CLifeActor_Character::pushShootIfWeaponDrawnCallBackPtr(shootIfWeaponDrawnCallBackPtr);
    pCVar2 = (this->m_lifeActor_CharacterPtr).m_pPointer;
    this->m_numberOfLifeActorCharacterStepsUntilShoot = 0;
    weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTargetShoot__Class *)0x0) {
      weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)0x0;
    }
    this->m_actorCharacterShoot = true;
    ((CLifeActor_Character *)(pCVar2))->CLifeActor_Character::pushWeaponDrawnCallBackPtr(weaponDrawnCallBackPtr);
    targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)this;
    if (this == (Life__Node__Character__FaceDrawTargetShoot__Class *)0x0) {
      targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
  }
  return;
}

// 0x1b0110 Life::Node::Character::FaceDrawTargetShoot::Class::OnDisable
void Life__Node__Character__FaceDrawTargetShoot__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__FaceDrawTargetShoot__Class *pToCopy;
	// struct Life__Node__Character__FaceDrawTargetShoot__Class *from;
	// struct Life__Node__Character__FaceDrawTargetShoot__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ headingCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_
  headingChangePerGameStepCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_
  shootIfWeaponDrawnCallBackPtr;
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
    shootIfWeaponDrawnCallBackPtr.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)this;
    if (this == nullptr) {
      shootIfWeaponDrawnCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeShootIfWeaponDrawnCallBackPtr(shootIfWeaponDrawnCallBackPtr);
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

// 0x1b01b0 Life::Node::Character::FaceDrawTargetShoot::Class::OnUpdate
int Life__Node__Character__FaceDrawTargetShoot__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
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
	// float framesStepsPerSecond;
	// float framesBetweenShotsAverage;
	// float minTimeBetweenShots;
	// float halfTimeBetweenShots;
	// unsigned int minimumNumberOfLifeActorCharacterStepsUntilShoot;
	// unsigned int numberOfLifeActorCharacterStepsUntilShootRange;
	returnWireToFire = eWire_None;
	if (m_lifeActor_CharacterPtr.m_pPointer->health() <= 0.0f) {
		Disable();
		returnWireToFire = eWire_Fail;
	}
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	bool targetIsDead = false;
	switch ((int)targetType) {
	case 0: {  // eTargetIsVehicle
		m_actorCharacterTargetPosition = m_lifeActor_targetVehiclePtr.m_pPointer->position(gameStepIndex);
		CAutoPtr_IQueryActorInterface_int_ atom = m_lifeActor_targetVehiclePtr.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Vehicle *piVehicleInstance = nullptr;
		if (atom.m_pPointer != nullptr) {
			piVehicleInstance = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atom.m_pPointer)));
		}
		if (piVehicleInstance != nullptr) {
			CAutoPtr_IVehicle_int_ piVehicle = piVehicleInstance->IVehiclePtr();
			if (piVehicle.m_pPointer != nullptr) {
				targetIsDead = piVehicle.m_pPointer->QueryVehicleDeathState() != 0;
			}
		}
		break;
	}
	case 1:  // eTargetIsCharacter
		m_actorCharacterTargetPosition = m_lifeActor_targetCharacterPtr.m_pPointer->GetTargettablePosition();
		targetIsDead = m_lifeActor_targetCharacterPtr.m_pPointer->health() <= 0.0f;
		break;
	case 2:  // eTargetIsProp
		m_actorCharacterTargetPosition = m_lifeActor_targetPropPtr.m_pPointer->GetPosition();
		targetIsDead = m_lifeActor_targetPropPtr.m_pPointer->IsSmashed();
		break;
	case 3:  // eTargetIsMarker
		m_actorCharacterTargetPosition = m_lifeActor_targetMarkerPtr.m_pPointer->GetPosition();
		break;
	case 4:  // eTargetIsSet
		m_actorSet.GetPositionOfMember(m_currentTargetInSet, m_actorCharacterTargetPosition);
		if (!m_actorSet.IsMemberAlive(m_currentTargetInSet)) {
			m_currentTargetInSet = m_currentTargetInSet + 1;
			if ((unsigned int)m_currentTargetInSet == m_actorSet.SizeOfSet()) {
				m_currentTargetInSet = 0;
			}
		}
		targetIsDead = m_actorSet.GetState() == EStateOfActors_AllDead;
		break;
	default:
		break;
	}
	if (targetIsDead) {
		Disable();
		returnWireToFire = eWire_Success;
		return 1;
	}
	if (m_lifeActor_CharacterPtr.m_pPointer->health() <= 0.0f) {
		Disable();
		returnWireToFire = eWire_Fail;
		return 1;
	}
	float characterHeading = m_lifeActor_CharacterPtr.m_pPointer->heading(gameStepIndex);
	MAv4 characterPosition = m_lifeActor_CharacterPtr.m_pPointer->position(gameStepIndex);
	float dx = AP_F4(m_actorCharacterTargetPosition.m_Vector)[0] - AP_F4(characterPosition.m_Vector)[0];
	float dz = AP_F4(m_actorCharacterTargetPosition.m_Vector)[2] - AP_F4(characterPosition.m_Vector)[2];
	float targetHeading = maATan2(dx, dz);
	float angle = AI__smallestAngleFromAToB(characterHeading, targetHeading);
	float absAngle = fabsf(angle);
	if (m_lifeActor_CharacterPtr.m_pPointer->numberOfGameStepsUntilUpdate() != 0) {
		return 1;
	}
	float sign = 1.0f;
	if (angle < 0.0f) {
		sign = -1.0f;
	}
	m_initialGameStepIndex = gameStepIndex;
	m_initialActorCharacterHeading = characterHeading;
	m_actorCharacterHeadingChangePerGameStep = 0.0f;
	if (vu0_from_bits(0x3e8f5c29) < absAngle) {
		m_actorCharacterHeadingChangePerGameStep = sign * vu0_from_bits(0x3d8f5c29);
	} else {
		m_actorCharacterHeadingChangePerGameStep = angle * 0.25f;
	}
	if (m_numberOfLifeActorCharacterStepsUntilShoot == 0) {
		m_actorCharacterShoot = true;
		float base = m_shootSpeed * 30.0f;
		int range = fds_cvt_w_s(base * 0.5f);
		int minimum = fds_cvt_w_s(base * 0.75f);
		uint32 r = fuz_inline::hamster_uint32(m_hamsterRandom);
		// PS2 divu: division by zero leaves HI = rs
		uint32 rem = (uint32)range == 0 ? r : r % (uint32)range;
		m_numberOfLifeActorCharacterStepsUntilShoot = (unsigned int)minimum + rem;
	} else {
		m_actorCharacterShoot = false;
		m_numberOfLifeActorCharacterStepsUntilShoot = m_numberOfLifeActorCharacterStepsUntilShoot - 1;
	}
	return 1;
}

// 0x1b0638 Life::Node::Character::FaceDrawTargetShoot::Class::~Class
Life__Node__Character__FaceDrawTargetShoot__Class::~Life__Node__Character__FaceDrawTargetShoot__Class() {
                    /* end of inlined section */

  return;
}

// 0x1b06d0 Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__FaceDrawTargetShoot__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  float aI__Move__heading;
  
  aI__Move__heading = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex, this->m_initialActorCharacterHeading, this->m_actorCharacterHeadingChangePerGameStep);
  return aI__Move__heading;
}

// 0x1b0700 Life::Node::Character::FaceDrawTargetShoot::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__FaceDrawTargetShoot__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return this->m_actorCharacterHeadingChangePerGameStep;
}

