// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Character/DrawWeapon/CharacterDrawWeaponNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/DrawWeapon/CharacterDrawWeaponNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a9c28 Life::Node::Character::DrawWeapon::Class::~Class
Life__Node__Character__DrawWeapon__Class::~Life__Node__Character__DrawWeapon__Class() {

  return;
}

// 0x1a9c58 Life::Node::Character::DrawWeapon::Class::OnInitialise
void Life__Node__Character__DrawWeapon__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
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

// 0x1a9c98 Life::Node::Character::DrawWeapon::Class::OnEnable
void Life__Node__Character__DrawWeapon__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__DrawWeapon__Class *pToCopy;
	// struct Life__Node__Character__DrawWeapon__Class *from;
	// struct Life__Node__Character__DrawWeapon__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  long lVar1;
  CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr;
  float fVar2;
  
  *returnWireToFire__p = eWire_None;
  lVar1 = (this)->IsEnabled();
  if (lVar1 == 0) {
    weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)this;
    if (this == (Life__Node__Character__DrawWeapon__Class *)0x0) {
      weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)0x0;
    }
    ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushWeaponDrawnCallBackPtr(weaponDrawnCallBackPtr);
    fVar2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::health();
    if (0.0f < fVar2) {
      *returnWireToFire__p = eWire_Success;
    }
    else {
      (this)->Disable();
      *returnWireToFire__p = eWire_Fail;
    }
  }
  return;
}

// 0x1a9d38 Life::Node::Character::DrawWeapon::Class::OnDisable
void Life__Node__Character__DrawWeapon__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Life__Node__Character__DrawWeapon__Class *pToCopy;
	// struct Life__Node__Character__DrawWeapon__Class *from;
	// struct Life__Node__Character__DrawWeapon__Class *p;
  CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ weaponDrawnCallBackPtr;
  
  weaponDrawnCallBackPtr.m_pPointer = (WeaponDrawnCallBackClass *)this;
  if (this == nullptr) {
    weaponDrawnCallBackPtr.m_pPointer = nullptr;
  }
  ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeWeaponDrawnCallBackPtr(weaponDrawnCallBackPtr);
  return;
}

// 0x1a9d60 Life::Node::Character::DrawWeapon::Class::OnUpdate
int Life__Node__Character__DrawWeapon__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	auto *param_2 = &unused0;
  unsigned int numberOfGameStepsUntilUpdate2;
  float fVar2;
  
  returnWireToFire = eWire_None;
  numberOfGameStepsUntilUpdate2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->numberOfGameStepsUntilUpdate();
  if ((numberOfGameStepsUntilUpdate2 == 0) && (fVar2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->health(), fVar2 <= 0.0f)) {
    (this)->Disable();
    returnWireToFire = eWire_Fail;
  }
  return 1;
}

