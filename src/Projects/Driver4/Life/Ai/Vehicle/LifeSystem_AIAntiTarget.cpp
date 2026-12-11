// STATUS: PORTED untested: 0x1d3c20(PS2 did not return) 0x1d3cd8(PS2 null deref on random input); reviewed against asm
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AIAntiTarget.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AIAntiTarget.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d3c20 CLife_AIAntiTarget::SetTarget
void CLife_AIAntiTarget::SetTarget(struct CAutoPtr_ILifeActor_int_ pActor) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType type;
	// creator_function_return_type p;
  AIChaseAntiTargetClass *pAVar1;
  EFactoryType EVar2;
  
  (this->m_pActor).m_pPointer = pActor.m_pPointer;
  pAVar1 = (AIChaseAntiTargetClass *)(hamster__CreateObject(EFactoryType_ChaseAntiTarget));
  hamster__GetFactoryName(EFactoryType_ChaseAntiTarget);
  (this->m_pAITargetObject).m_pPointer = pAVar1;
  EVar2 = ((pActor.m_pPointer))->hamsterFactoryType();
  if (EVar2 == EFactoryType_LifeActor_Character) {
    this->SetCharacterTarget(pActor);
  }
  else if (EVar2 == EFactoryType_LifeActor_Marker) {
    this->SetTargetPosition(pActor);
  }
  else {
    this->SetTargetMovingObject(pActor);
  }
  this->m_refCount = 1;
  return;
}

// 0x1d3cd8 CLife_AIAntiTarget::SetCharacterTarget
void CLife_AIAntiTarget::SetCharacterTarget(struct CAutoPtr_ILifeActor_int_ pCharacterActor) {
	// locals in the PS2 build (incl. inlined callees):
	// PS2: the query result is the IQueryActorInterface subobject (4 bytes in); on PC use a real downcast.
	CAutoPtr_IQueryActorInterface_int_ queried = pCharacterActor.m_pPointer->QueryInterface(EActorInterface_Atom);
	ILifeInstance_Character *pChar = (queried.m_pPointer == nullptr) ? nullptr : static_cast<ILifeInstance_Character *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(queried.m_pPointer)));
	CCharacter *character = pChar->GetCharacter();
	pChar->Touch();
	this->m_useSpoolHandler = true;
	(this->m_pCharacter).m_pPointer = pChar;
	CAutoPtr_ISpoolableMissionObject_int_ creation = {this};
	CAutoPtr_const_IMovingObject_int_ moving = {pChar == nullptr ? nullptr : static_cast<QueryGameInterface_IMovingObject_ *>(pChar)};
	CAutoPtr_ISpoolableMissionObject_int_ dependee = {pChar};
	CAutoPtr_IVirtualObject_int_ virt = {nullptr};
	this->m_spoolHandler.Initialise(creation, moving, dependee, virt, true);
	if (character != nullptr) {
		AIChaseAntiTargetClass *target = (this->m_pAITargetObject).m_pPointer;
		(target->m_piAntiTargetCharacter).m_pPointer = pChar->GetCharacter();
		*(uint32_t *)&target->eAntiTargetType = 0;
		(target->m_piAntiTargetMovingObject).m_pPointer = nullptr;
	} else {
		AIChaseAntiTargetClass *target = (this->m_pAITargetObject).m_pPointer;
		*(uint32_t *)&target->eAntiTargetType = 1;
		(target->m_piAntiTargetMovingObject).m_pPointer = (IMovingObject *)&this->m_spoolHandler;
		(target->m_piAntiTargetCharacter).m_pPointer = nullptr;
	}
}

// 0x1d3dd8 CLife_AIAntiTarget::SetTargetMovingObject
void CLife_AIAntiTarget::SetTargetMovingObject(struct CAutoPtr_ILifeActor_int_ pMovingObject) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ pMO;
	// struct QueryGameInterface_IMovingObject_ *result;
  AIChaseAntiTargetClass *pAVar1;
  CAutoPtr_IQueryActorInterface_int_ queryInterface;
  IMovingObject *pIVar3;
  
  queryInterface = ((pMovingObject.m_pPointer))->QueryInterface(EActorInterface_MovingObject);
  // PS2: result is the IQueryActorInterface subobject (4 bytes in); on PC use a real downcast.
  pIVar3 = (queryInterface.m_pPointer == nullptr) ? nullptr : static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  *(uint32_t *)&pAVar1->eAntiTargetType = 1;
  (pAVar1->m_piAntiTargetMovingObject).m_pPointer = pIVar3;
  (pAVar1->m_piAntiTargetCharacter).m_pPointer = nullptr;
  return;
}

// 0x1d3f70 CLife_AIAntiTarget::~CLife_AIAntiTarget
CLife_AIAntiTarget::~CLife_AIAntiTarget() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  void_hamster__SHamsterDelete d;

  this->m_refCount = 0;
  if (this->m_useSpoolHandler != false) {
    ((CSpoolableMissionObject *)(&this->m_spoolHandler))->Uninitialise(false);
  }
  d = void_hamster__SHamsterDelete();
  (&d)->operator()((this->m_pAITargetObject).m_pPointer);

  return;
}

// 0x1d3ff8 CLife_AIAntiTarget::GetCharacterActor
struct CAutoPtr_ILifeActor_int_ CLife_AIAntiTarget::GetCharacterActor() {
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((this->m_pActor).m_pPointer)};
}

// 0x1d4000 CLife_AIAntiTarget::GetAIObject
struct CAutoPtr_AIChaseAntiTargetClass_int_ CLife_AIAntiTarget::GetAIObject() {
  return CAutoPtr_AIChaseAntiTargetClass_int_{(decltype(CAutoPtr_AIChaseAntiTargetClass_int_::m_pPointer))((this->m_pAITargetObject).m_pPointer)};
}

// 0x1d4010 CLife_AIAntiTarget::SetUsed
void CLife_AIAntiTarget::SetUsed() {
  this->m_refCount = this->m_refCount + 1;
  return;
}

// 0x1d4028 CLife_AIAntiTarget::SetTargetPosition
void CLife_AIAntiTarget::SetTargetPosition(struct CAutoPtr_ILifeActor_int_ pActor) {
  AIChaseAntiTargetClass *pAVar1;
  MAv4 position;
  
  position = (((CLifeActor_Marker *)pActor.m_pPointer))->CLifeActor_Marker::GetPosition();
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  *(uint32_t *)&pAVar1->eAntiTargetType = 2;
  AP_COPY4((pAVar1->m_vec4AntiTargetPosition).m_Vector, position.m_Vector);
  (pAVar1->m_piAntiTargetCharacter).m_pPointer = nullptr;
  (pAVar1->m_piAntiTargetMovingObject).m_pPointer = nullptr;
  return;
}

// 0x1d4068 CLife_AIAntiTarget::Create
bool CLife_AIAntiTarget::Create() {
  return true;
}

// 0x1d4070 CLife_AIAntiTarget::Delete
void CLife_AIAntiTarget::Delete() {
  return;
}

// 0x1d4078 CLife_AIAntiTarget::IsCoreCreatePossible
bool CLife_AIAntiTarget::IsCoreCreatePossible() {
  return true;
}

// 0x1d4080 CLife_AIAntiTarget::CoreCreate
void CLife_AIAntiTarget::CoreCreate() {
  AIChaseAntiTargetClass *pAVar1;
  ILifeInstance_Character *pIVar2;
  CCharacter *character;
  
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  pIVar2 = (this->m_pCharacter).m_pPointer;
  character = (pIVar2)->GetCharacter();
  (pAVar1->m_piAntiTargetCharacter).m_pPointer = character;
  *(uint32_t *)&pAVar1->eAntiTargetType = 0;
  (pAVar1->m_piAntiTargetMovingObject).m_pPointer = nullptr;
  return;
}

// 0x1d40c8 CLife_AIAntiTarget::CoreDelete
void CLife_AIAntiTarget::CoreDelete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CSpoolableMissionObject *pToCopy;
	// struct CSpoolableMissionObject *from;
	// struct CSpoolableMissionObject *p;
	// struct IMovingObject *from;
  AIChaseAntiTargetClass *pAVar1;
  
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  *(uint32_t *)&pAVar1->eAntiTargetType = 1;
  (pAVar1->m_piAntiTargetMovingObject).m_pPointer = (IMovingObject *)&this->m_spoolHandler;
  (pAVar1->m_piAntiTargetCharacter).m_pPointer = nullptr;
  return;
}

// 0x1d40e8 CLife_AIAntiTarget::SetUnowned
void CLife_AIAntiTarget::SetUnowned() {
  return;
}

// 0x1d40f0 CLife_AIAntiTarget::IsOwned
bool CLife_AIAntiTarget::IsOwned() {
  return true;
}

// 0x1d40f8 CLife_AIAntiTarget::IsWorldObjectCreated
bool CLife_AIAntiTarget::IsWorldObjectCreated() {
  return true;
}

// 0x1d4100 CLife_AIAntiTarget::GetSpoolHandler
struct CSpoolableMissionObject *CLife_AIAntiTarget::GetSpoolHandler() {
  return &this->m_spoolHandler;
}

