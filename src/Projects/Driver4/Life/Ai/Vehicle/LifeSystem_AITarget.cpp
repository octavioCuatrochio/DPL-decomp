// STATUS: PORTED untested: 0x1d55f0(PS2 loops/crashes on random input; reviewed vs asm) 0x1d56a8(PS2 null crash on every input; reviewed vs asm)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AITarget.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AITarget.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d55f0 CLife_AITarget::SetTarget
void CLife_AITarget::SetTarget(struct CAutoPtr_ILifeActor_int_ pActor) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType type;
	// creator_function_return_type p;
  AIChaseTargetClass *pAVar1;
  EFactoryType EVar2;
  
  (this->m_pActor).m_pPointer = pActor.m_pPointer;
  pAVar1 = (AIChaseTargetClass *)(hamster__CreateObject(EFactoryType_ChaseTarget));
  hamster__GetFactoryName(EFactoryType_ChaseTarget);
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

// 0x1d56a8 CLife_AITarget::SetCharacterTarget
void CLife_AITarget::SetCharacterTarget(struct CAutoPtr_ILifeActor_int_ pCharacterActor) {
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
		AIChaseTargetClass *target = (this->m_pAITargetObject).m_pPointer;
		(target->m_piTargetCharacter).m_pPointer = pChar->GetCharacter();
		*(uint32_t *)&target->eTargetType = 0;
		(target->m_piTargetMovingObject).m_pPointer = nullptr;
	} else {
		AIChaseTargetClass *target = (this->m_pAITargetObject).m_pPointer;
		*(uint32_t *)&target->eTargetType = 1;
		(target->m_piTargetMovingObject).m_pPointer = (IMovingObject *)&this->m_spoolHandler;
		(target->m_piTargetCharacter).m_pPointer = nullptr;
	}
}

// 0x1d57a8 CLife_AITarget::SetTargetMovingObject
void CLife_AITarget::SetTargetMovingObject(struct CAutoPtr_ILifeActor_int_ pMovingObject) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ pMO;
	// struct QueryGameInterface_IMovingObject_ *result;
  AIChaseTargetClass *pAVar1;
  CAutoPtr_IQueryActorInterface_int_ queryInterface;
  IMovingObject *pIVar3;
  
  queryInterface = ((pMovingObject.m_pPointer))->QueryInterface(EActorInterface_MovingObject);
  // PS2: the query result is the IQueryActorInterface subobject (4 bytes in), so step back to the object.
  // On PC the subobject offset differs: use a real downcast instead of pointer arithmetic.
  pIVar3 = (queryInterface.m_pPointer == nullptr) ? nullptr : static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  *(uint32_t *)&pAVar1->eTargetType = 1;
  (pAVar1->m_piTargetMovingObject).m_pPointer = pIVar3;
  (pAVar1->m_piTargetCharacter).m_pPointer = nullptr;
  return;
}

// 0x1d5848 CLife_AITarget::~CLife_AITarget
CLife_AITarget::~CLife_AITarget() {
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

// 0x1d58d0 CLife_AITarget::GetCharacterActor
struct CAutoPtr_ILifeActor_int_ CLife_AITarget::GetCharacterActor() {
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((this->m_pActor).m_pPointer)};
}

// 0x1d58d8 CLife_AITarget::GetAIObject
struct CAutoPtr_AIChaseTargetClass_int_ CLife_AITarget::GetAIObject() {
  return CAutoPtr_AIChaseTargetClass_int_{(decltype(CAutoPtr_AIChaseTargetClass_int_::m_pPointer))((this->m_pAITargetObject).m_pPointer)};
}

// 0x1d58e0 CLife_AITarget::GetTargetPosition
struct MAv4 CLife_AITarget::GetTargetPosition() {
  MAv4 MVar1;
  
  MVar1 = ((AIChaseTargetClass *)((this->m_pAITargetObject).m_pPointer))->AIChaseTargetClass::GetTargetPosition();
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x1d5900 CLife_AITarget::SetUsed
void CLife_AITarget::SetUsed() {
  this->m_refCount = this->m_refCount + 1;
  return;
}

// 0x1d5910 CLife_AITarget::SetUnused
void CLife_AITarget::SetUnused() {
  this->m_refCount = this->m_refCount + -1;
  return;
}

// 0x1d5920 CLife_AITarget::IsUsed
bool CLife_AITarget::IsUsed() {
  return this->m_refCount != 0;
}

// 0x1d5930 CLife_AITarget::SetTargetPosition
void CLife_AITarget::SetTargetPosition(struct CAutoPtr_ILifeActor_int_ pActor) {
  AIChaseTargetClass *pAVar1;
  MAv4 position;
  
  position = (((CLifeActor_Marker *)pActor.m_pPointer))->CLifeActor_Marker::GetPosition();
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  *(uint32_t *)&pAVar1->eTargetType = 2;
  AP_COPY4((pAVar1->m_vec4TargetPosition).m_Vector, position.m_Vector);
  (pAVar1->m_piTargetCharacter).m_pPointer = nullptr;
  (pAVar1->m_piTargetMovingObject).m_pPointer = nullptr;
  return;
}

// 0x1d5970 CLife_AITarget::Create
bool CLife_AITarget::Create() {
  return true;
}

// 0x1d5978 CLife_AITarget::Delete
void CLife_AITarget::Delete() {
  return;
}

// 0x1d5980 CLife_AITarget::IsCoreCreatePossible
bool CLife_AITarget::IsCoreCreatePossible() {
  return true;
}

// 0x1d5988 CLife_AITarget::CoreCreate
void CLife_AITarget::CoreCreate() {
  AIChaseTargetClass *pAVar1;
  ILifeInstance_Character *pIVar2;
  CCharacter *character;
  
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  pIVar2 = (this->m_pCharacter).m_pPointer;
  character = (pIVar2)->GetCharacter();
  (pAVar1->m_piTargetCharacter).m_pPointer = character;
  *(uint32_t *)&pAVar1->eTargetType = 0;
  (pAVar1->m_piTargetMovingObject).m_pPointer = nullptr;
  return;
}

// 0x1d59d0 CLife_AITarget::CoreDelete
void CLife_AITarget::CoreDelete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CSpoolableMissionObject *pToCopy;
	// struct CSpoolableMissionObject *from;
	// struct CSpoolableMissionObject *p;
	// struct IMovingObject *from;
  AIChaseTargetClass *pAVar1;
  
  pAVar1 = (this->m_pAITargetObject).m_pPointer;
  *(uint32_t *)&pAVar1->eTargetType = 1;
  (pAVar1->m_piTargetMovingObject).m_pPointer = (IMovingObject *)&this->m_spoolHandler;
  (pAVar1->m_piTargetCharacter).m_pPointer = nullptr;
  return;
}

// 0x1d59f0 CLife_AITarget::SetUnowned
void CLife_AITarget::SetUnowned() {
  return;
}

// 0x1d59f8 CLife_AITarget::IsOwned
bool CLife_AITarget::IsOwned() {
  return false;
}

// 0x1d5a00 CLife_AITarget::IsWorldObjectCreated
bool CLife_AITarget::IsWorldObjectCreated() {
  return true;
}

// 0x1d5a08 CLife_AITarget::GetSpoolHandler
struct CSpoolableMissionObject *CLife_AITarget::GetSpoolHandler() {
  return &this->m_spoolHandler;
}

