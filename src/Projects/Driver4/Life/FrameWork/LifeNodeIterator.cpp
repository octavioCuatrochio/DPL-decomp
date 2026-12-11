// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/LifeNodeIterator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/LifeNodeIterator.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a3fa0 LifeNodeIterator::LifeNodeIterator
LifeNodeIterator::LifeNodeIterator(struct CAutoPtr_ILifeNodeCollection_int_ collection) {
  long lVar1;
  
  this->m_uCurrent = 0xffffffff;
  (this->m_Collection).m_pPointer = collection.m_pPointer;
  if ((collection.m_pPointer != nullptr) && (lVar1 = ((collection.m_pPointer))->GetCount(), lVar1 != 0)) {
    this->m_uCurrent = 0;
  }
}

// 0x1a3ff8 LifeNodeIterator::~LifeNodeIterator
LifeNodeIterator::~LifeNodeIterator() {
  return;
}

// 0x1a4028 LifeNodeIterator::Remove
void LifeNodeIterator::Remove() {
	if (this->m_uCurrent != 0xffffffff) {
		m_Collection.m_pPointer->Remove(this->m_uCurrent);
		uint32 count = m_Collection.m_pPointer->GetCount();
		if (!(this->m_uCurrent < count)) {
			this->m_uCurrent = 0xffffffff;
		}
	}
}

// 0x1a40a8 LifeNodeIterator::IsDone
bool LifeNodeIterator::IsDone() {
  return this->m_uCurrent == 0xffffffff;
}

// 0x1a40b8 LifeNodeIterator::GetNode
struct ILifeNode *LifeNodeIterator::GetNode() {
  ILifeNodeCollection *pIVar1;
  ILifeNode *node;
  
  pIVar1 = (this->m_Collection).m_pPointer;
  node = (ILifeNode *)(pIVar1)->GetNode(this->m_uCurrent);
  return node;
}

// 0x1a40e8 LifeNodeIterator::operator++
struct LifeNodeIterator &LifeNodeIterator::operator++() {
  ILifeNodeCollection *pIVar1;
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

// 0x1a4160 LifeNodeIterator::operator->
struct ILifeNode *LifeNodeIterator::operator->() {
  ILifeNodeCollection *pIVar1;
  ILifeNode *node;
  
  pIVar1 = (this->m_Collection).m_pPointer;
  node = (ILifeNode *)(pIVar1)->GetNode(this->m_uCurrent);
  return node;
}

