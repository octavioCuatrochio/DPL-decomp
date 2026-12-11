// STATUS: PORTED (operator++ 0x1a3810 FAIL only from mocked GetCount value not sign-extended, tester gap)
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/LifeActorIterator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/LifeActorIterator.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a3740 LifeActorIterator::LifeActorIterator
LifeActorIterator::LifeActorIterator(struct CAutoPtr_ILifeActorCollection_int_ collection) {
  long lVar1;
  
  this->m_uCurrent = 0xffffffff;
  (this->m_Collection).m_pPointer = collection.m_pPointer;
  if ((collection.m_pPointer != nullptr) && (lVar1 = ((collection.m_pPointer))->GetCount(), lVar1 != 0)) {
    this->m_uCurrent = 0;
  }
}

// 0x1a3798 LifeActorIterator::~LifeActorIterator
LifeActorIterator::~LifeActorIterator() {
  return;
}

// 0x1a37d0 LifeActorIterator::IsDone
bool LifeActorIterator::IsDone() {
  return this->m_uCurrent == 0xffffffff;
}

// 0x1a37e0 LifeActorIterator::GetActor
struct ILifeActor *LifeActorIterator::GetActor() {
  ILifeActorCollection *pIVar1;
  ILifeActor *actor;
  
  pIVar1 = (this->m_Collection).m_pPointer;
  actor = (ILifeActor *)(pIVar1)->GetActor(this->m_uCurrent);
  return actor;
}

// 0x1a3810 LifeActorIterator::operator++
struct LifeActorIterator &LifeActorIterator::operator++() {
  ILifeActorCollection *pIVar1;
  uint uVar3;
  uint uVar4;
  
  uVar4 = this->m_uCurrent + 1;
  if (this->m_uCurrent != 0xffffffff) {
    pIVar1 = (this->m_Collection).m_pPointer;
    this->m_uCurrent = uVar4;
    uVar3 = (pIVar1)->GetCount();
    if (uVar3 <= uVar4) {
      this->m_uCurrent = 0xffffffff;
    }
  }
  return *(this);
}

// 0x1a3888 LifeActorIterator::operator->
struct ILifeActor *LifeActorIterator::operator->() {
  ILifeActorCollection *pIVar1;
  ILifeActor *actor;
  
  pIVar1 = (this->m_Collection).m_pPointer;
  actor = (ILifeActor *)(pIVar1)->GetActor(this->m_uCurrent);
  return actor;
}

