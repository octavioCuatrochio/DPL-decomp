// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Character/Target/characterTargetNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Target/characterTargetNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "fuz_inline.h"
#include <string.h>

// 0x1acaa8 Life::Node::Character::Target::Class::Class
Life__Node__Character__Target__Class::Life__Node__Character__Target__Class() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;

  (this->m_lifeActor_CharacterPtr).m_pPointer = nullptr;
  (this->m_targetActor).m_pPointer = nullptr;
  (this->m_lifeActor_targetCharacterPtr).m_pPointer = nullptr;
  (this->m_lifeActor_targetVehiclePtr).m_pPointer = nullptr;

  this->targetType = eTargetTypeIsNotAvailable;

  this->m_inaccuracy = 0.0f;
  this->m_currentTargetInSet = 0;
  AP_SET4((this->m_actorCharacterTargetPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
}

// 0x1acb58 Life::Node::Character::Target::Class::OnInitialise
void Life__Node__Character__Target__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targetActor;
	// float accuracy;
	// struct ILifeActor *p;
	// float result;
	// int128_t vec1;
	// PS2 passes pointers to uninitialised stack slots; GetActor / GetScalar normally fill them
	CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ targetActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	characterLifeActorPtr.m_pPointer = nullptr;
	targetActor.m_pPointer = nullptr;
	CLifePropertyStream *props = lifePropertyStreamPtr.m_pPointer;
	props->GetActor((char *)"Character", characterLifeActorPtr);
	m_lifeActor_CharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterLifeActorPtr.m_pPointer);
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
	float accuracy = 0.5f;
	props->GetScalar((char *)"Accuracy", accuracy);
	m_inaccuracy = vu0_sin(accuracy * vu0_from_bits(0x3c8ef921));  // vcallms 0x478: sin
	m_actorCharacterHeadingChangePerGameStep = 0.0f;
	m_initialGameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	m_initialActorCharacterHeading = 0.0f;
}

// 0x1acd30 Life::Node::Character::Target::Class::OnEnable
void Life__Node__Character__Target__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__Target__Class *pToCopy;
	// struct Life__Node__Character__Target__Class *from;
	// struct Life__Node__Character__Target__Class *p;
	returnWireToFire = eWire_None;
	if (IsEnabled()) {
		return;
	}
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	float heading = m_lifeActor_CharacterPtr.m_pPointer->heading(gameStepIndex);
	m_initialGameStepIndex = gameStepIndex;
	m_actorCharacterHeadingChangePerGameStep = 0.0f;
	m_initialActorCharacterHeading = heading;
	m_lifeActor_CharacterPtr.m_pPointer->pushTargetPositionCallBackPtr(CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_{static_cast<TargetPositionCallBackClass *>(this)});
	m_lifeActor_CharacterPtr.m_pPointer->pushTargetInaccuracyCallBackPtr(CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_{static_cast<TargetInaccuracyCallBackClass *>(this)});
	if (m_lifeActor_CharacterPtr.m_pPointer->health() <= 0.0f) {
		Disable();
		returnWireToFire = eWire_Fail;
	}
	if (targetType == eTargetIsCharacter) {
		if (m_lifeActor_targetCharacterPtr.m_pPointer->health() <= 0.0f) {
			Disable();
			returnWireToFire = eWire_Success;
		}
	}
	if (targetType == eTargetIsSet) {
		// inlined HamsterRandomClass::asUint32 on the LifeSystemRandom singleton
		HamsterRandomClass *rnd = (HamsterRandomClass *)_7hamster_g_aSingletons[ESingletonType_LifeSystemRandom];
		uint32 r = fuz_inline::hamster_uint32(*rnd);
		uint32 size = m_actorSet.SizeOfSet();
		// PS2 divu: division by zero leaves HI = rs
		m_currentTargetInSet = (int)(size == 0 ? r : r % size);
	}
}

// 0x1acee0 Life::Node::Character::Target::Class::OnUpdate
int Life__Node__Character__Target__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool targetIsDead;
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ piVehicleInstance;
	// struct ILifeInstance_Vehicle *result;
	returnWireToFire = eWire_None;
	if (m_lifeActor_CharacterPtr.m_pPointer->numberOfGameStepsUntilUpdate() != 0) {
		return 1;
	}
	bool kill = false;
	switch ((int)targetType) {
	case 0: {  // eTargetIsVehicle
		unsigned int gameStep = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
		m_actorCharacterTargetPosition = m_lifeActor_targetVehiclePtr.m_pPointer->position(gameStep);
		CAutoPtr_IQueryActorInterface_int_ atom = m_lifeActor_targetVehiclePtr.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Vehicle *piVehicleInstance = nullptr;
		if (atom.m_pPointer != nullptr) {
			piVehicleInstance = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atom.m_pPointer)));
		}
		if (piVehicleInstance != nullptr) {
			CAutoPtr_IVehicle_int_ piVehicle = piVehicleInstance->IVehiclePtr();
			if (piVehicle.m_pPointer != nullptr) {
				kill = piVehicle.m_pPointer->QueryVehicleDeathState() != 0;
			}
		}
		break;
	}
	case 1:  // eTargetIsCharacter
		m_actorCharacterTargetPosition = m_lifeActor_targetCharacterPtr.m_pPointer->GetTargettablePosition();
		kill = m_lifeActor_targetCharacterPtr.m_pPointer->health() <= 0.0f;
		break;
	case 2:  // eTargetIsProp
		m_actorCharacterTargetPosition = m_lifeActor_targetPropPtr.m_pPointer->GetPosition();
		kill = m_lifeActor_targetPropPtr.m_pPointer->IsSmashed();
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
		kill = m_actorSet.GetState() == EStateOfActors_AllDead;
		break;
	default:
		break;
	}
	if (kill) {
		Disable();
		returnWireToFire = eWire_Success;
	} else if (m_lifeActor_CharacterPtr.m_pPointer->health() <= 0.0f) {
		Disable();
		returnWireToFire = eWire_Fail;
	}
	return 1;
}

// 0x1ad168 Life::Node::Character::Target::Class::~Class
Life__Node__Character__Target__Class::~Life__Node__Character__Target__Class() {
                    /* end of inlined section */

  return;
}

// 0x1ad1e8 Life::Node::Character::Target::Class::OnDisable
void Life__Node__Character__Target__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__Target__Class *pToCopy;
	// struct Life__Node__Character__Target__Class *from;
	// struct Life__Node__Character__Target__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ targetPositionCallBackPtr;
  CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_
  targetInaccuracyCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    targetPositionCallBackPtr.m_pPointer = (TargetPositionCallBackClass *)this;
    if (this == nullptr) {
      targetPositionCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeTargetPositionCallBackPtr(targetPositionCallBackPtr);
    targetInaccuracyCallBackPtr.m_pPointer = (TargetInaccuracyCallBackClass *)this;
    if (this == nullptr) {
      targetInaccuracyCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeTargetInaccuracyCallBackPtr(targetInaccuracyCallBackPtr);
  }
  return;
}

// 0x1ad248 Life::Node::Character::Target::Class::lifeActorCharacterHeadingCallBack
float Life__Node__Character__Target__Class::lifeActorCharacterHeadingCallBack(unsigned int gameStepIndex) {
  float aI__Move__heading;
  
  aI__Move__heading = AI__Move__heading(gameStepIndex,this->m_initialGameStepIndex, this->m_initialActorCharacterHeading, this->m_actorCharacterHeadingChangePerGameStep);
  return aI__Move__heading;
}

// 0x1ad278 Life::Node::Character::Target::Class::lifeActorCharacterHeadingChangePerGameStepCallBack
float Life__Node__Character__Target__Class::lifeActorCharacterHeadingChangePerGameStepCallBack(unsigned int gameStepIndex) {
  return this->m_actorCharacterHeadingChangePerGameStep;
}

