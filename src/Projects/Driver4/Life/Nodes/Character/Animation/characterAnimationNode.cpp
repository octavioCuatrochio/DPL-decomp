// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/Animation/characterAnimationNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Animation/characterAnimationNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b1118 Life::Node::Character::Animation::Class::OnInitialise
void Life__Node__Character__Animation__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {nullptr};
	int hashName = 0;
	int slot = 0;
	int flags = 0;
	CLifePropertyStream *ps = lifePropertyStreamPtr.m_pPointer;
	if (ps->GetActor((char *)"Character", characterLifeActorPtr)) {
		this->m_lifeActor_characterPtr.m_pPointer = static_cast<CLifeActor_Character *>(characterLifeActorPtr.m_pPointer);
		ps->GetInteger((char *)"Animation Clip", hashName);
		this->m_hashName = hashName;
		ps->GetEnum((char *)"Animation Type", slot);
		if (slot == 1) {
			this->m_slot = 0;
		}
		if (slot == 2) {
			this->m_slot = 1;
		}
		ps->GetFlags((char *)"Flags", flags);
		this->m_looping = (flags >> 16) & 1;
		this->m_initialGameStepIndex = ((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame;
	}
}

// 0x1b1320 Life::Node::Character::Animation::Class::~Class
Life__Node__Character__Animation__Class::~Life__Node__Character__Animation__Class() {

  return;
}

// 0x1b1348 Life::Node::Character::Animation::Class::OnEnable
void Life__Node__Character__Animation__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  int iVar1;
  long lVar2;
  float fVar3;
  
  *returnWireToFire__p = eWire_None;
  lVar2 = (this)->IsEnabled();
  if (lVar2 == 0) {
    iVar1 = ((CGameTime *)(_7hamster_g_aSingletons[0x25]))->m_nGameFrame;
    ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->CLifeActor_Character::PlayMissionSpecificAnimation(this->m_hashName, this->m_slot, true);
    this->m_initialGameStepIndex = iVar1;
    fVar3 = ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->CLifeActor_Character::health();
    if (fVar3 <= 0.0f) {
      *returnWireToFire__p = eWire_Fail;
      (this)->Disable();
    }
  }
  return;
}

// 0x1b1400 Life::Node::Character::Animation::Class::OnDisable
void Life__Node__Character__Animation__Class::OnDisable() {
  eMissionAnimationPlayingState eVar1;
  long isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if ((isEnabled != 0) && (eVar1 = ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->IsPlayMissionSpecificAnimation(this->m_hashName, this->m_slot), eVar1 == eMissionAnimationPlayingState_playing)) {
    ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->KillMissionAnimations();
  }
  return;
}

// 0x1b1460 Life::Node::Character::Animation::Class::OnUpdate
int Life__Node__Character__Animation__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// eMissionAnimationPlayingState animState;
	auto *param_2 = &unused0;
  eMissionAnimationPlayingState animState;
  float health2;
  
  returnWireToFire = eWire_None;
  animState = ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->IsPlayMissionSpecificAnimation(this->m_hashName, this->m_slot);
  if (animState == eMissionAnimationPlayingState_finished) {
    if (this->m_looping == false) {
      (this)->Disable();
      returnWireToFire = eWire_Success;
    }
    else {
      ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->PlayMissionSpecificAnimation(this->m_hashName, this->m_slot, false);
    }
  }
  if (animState == eMissionAnimationPlayingState_failed) {
  }
  else {
    health2 = ((CLifeActor_Character *)((this->m_lifeActor_characterPtr).m_pPointer))->health();
    if (0.0f < health2) {
      return 1;
    }
  }
  (this)->Disable();
  returnWireToFire = eWire_Fail;
  return 1;
}

