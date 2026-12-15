// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/Crouch/CharacterCrouchNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Crouch/CharacterCrouchNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ad9b0 Life::Node::Character::Crouch::Class::~Class
Life__Node__Character__Crouch__Class::~Life__Node__Character__Crouch__Class() {

  return;
}

// 0x1ad9e0 Life::Node::Character::Crouch::Class::OnInitialise
void Life__Node__Character__Crouch__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// struct ILifeActor *p;
  bool bVar1;
  CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetActor((char *)"Character", characterLifeActorPtr);
  if (bVar1) {
    (this->m_lifeActor_CharacterPtr).m_pPointer =
         (CLifeActor_Character *)characterLifeActorPtr.m_pPointer;
  }
  return;
}

// 0x1ada20 Life::Node::Character::Crouch::Class::OnEnable
void Life__Node__Character__Crouch__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__Crouch__Class *pToCopy;
	// struct Life__Node__Character__Crouch__Class *from;
	// struct Life__Node__Character__Crouch__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  long lVar1;
  CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ crouchCallBackPtr;
  float fVar2;
  
  *returnWireToFire__p = eWire_None;
  lVar1 = (this)->IsEnabled();
  if (lVar1 == 0) {
    crouchCallBackPtr.m_pPointer = (CrouchCallBackClass *)this;
    if (this == (Life__Node__Character__Crouch__Class *)0x0) {
      crouchCallBackPtr.m_pPointer = (CrouchCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushCrouchCallBackPtr(crouchCallBackPtr);
    fVar2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::health();
    if (fVar2 <= 0.0f) {
      *returnWireToFire__p = eWire_Fail;
      (this)->Disable();
    }
    else {
      *returnWireToFire__p = eWire_Success;
    }
  }
  return;
}

// 0x1adac8 Life::Node::Character::Crouch::Class::OnDisable
void Life__Node__Character__Crouch__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__Crouch__Class *pToCopy;
	// struct Life__Node__Character__Crouch__Class *from;
	// struct Life__Node__Character__Crouch__Class *p;
  long isEnabled;
  CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ crouchCallBackPtr;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    crouchCallBackPtr.m_pPointer = (CrouchCallBackClass *)this;
    if (this == nullptr) {
      crouchCallBackPtr.m_pPointer = nullptr;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeCrouchCallBackPtr(crouchCallBackPtr);
  }
  return;
}

// 0x1adb18 Life::Node::Character::Crouch::Class::OnUpdate
int Life__Node__Character__Crouch__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	auto *param_2 = &unused0;
  float health2;
  
  returnWireToFire = eWire_None;
  health2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->health();
  if (health2 <= 0.0f) {
    returnWireToFire = eWire_Fail;
    (this)->Disable();
  }
  return 1;
}

