// STATUS: PORTED (Remove(uint) FAILs only when m_size==0: PS2 reads m_array[-1] = vtable ptr, not representable on 64-bit)
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/ActorCollection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/ActorCollection.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a42b0 CLifeActorCollection<1024>::~CLifeActorCollection
CLifeActorCollection_1024_::~CLifeActorCollection_1024_() {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// size_t index;
	// int i;
	// struct ILifeActor *pPointer;
	// ECageType eCage;
	// struct ILifeActor *ptr;
	// size_t size;
	// int __in_chrg;
		// (deleting-destructor __in_chrg & 1 -> delete dropped: C++ delete does it)
	// elements destroyed from last to first; the trailing empty loop in the PS2 code does nothing
	for (int i = (int)m_Collection.m_size; i > 0; i--) {
		ILifeActor *ptr = m_Collection.m_array[i - 1].m_pPointer;
		if (ptr != nullptr) {
			ECageType eCage = hamster__FindCageSlot(ptr);
			if (eCage == ECageType_End) {
				delete ptr;
			} else {
				ptr->~ILifeActor();
				hamster__cage_detail__FreeCageSlot(eCage, ptr);
			}
		}
	}
}

// 0x3a4408 CLifeActorCollection<1024>::GetCount
uint32 CLifeActorCollection_1024_::GetCount() {
  return (this->m_Collection).m_size;
}

// 0x3a4410 CLifeActorCollection<1024>::Remove
void CLifeActorCollection_1024_::Remove(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  if (index != (this->m_Collection).m_size - 1) {
    (this->m_Collection).m_array[index] =
         (this->m_Collection).m_array[(this->m_Collection).m_size - 1];
  }
  (this->m_Collection).m_size = (this->m_Collection).m_size - 1;
  return;
}

// 0x3a4458 CLifeActorCollection<1024>::Remove
void CLifeActorCollection_1024_::Remove(struct CAutoPtr_ILifeActor_int_ actor) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
		for (uint32 index = 0; index < m_Collection.m_size; index++) {
		if (m_Collection.m_array[index].m_pPointer == actor.m_pPointer) {
			this->Remove(index);
			return;
		}
	}
}

// 0x3a44c0 CLifeActorCollection<1024>::AddActor
void CLifeActorCollection_1024_::AddActor(struct CAutoPtr_ILifeActor_int_ actor) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
		m_Collection.m_array[m_Collection.m_size] = actor;
	m_Collection.m_size = m_Collection.m_size + 1;
}

// 0x3a44e8 CLifeActorCollection<1024>::GetActor
struct ILifeActor *CLifeActorCollection_1024_::GetActor(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  if (index < (this->m_Collection).m_size) {
    return (ILifeActor *)(((this->m_Collection).m_array[index]).m_pPointer);
  }
  return (ILifeActor *)0x0;
}

// 0x3a4510 CLifeActorCollection<1024>::GetActor
// same signature as 0x3a44e8 (CLifeActorCollection<1024>::GetActor): GCC emits several copies of ctors/dtors; port it once there.

// 0x3a4538 CLifeActorCollection<1024>::GetActorByUID
struct ILifeActor *CLifeActorCollection_1024_::GetActorByUID(uint64 index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ *it;
	// size_t index;
		for (uint32 i = 0; i != m_Collection.m_size; i++) {
		ILifeActor *actor = m_Collection.m_array[i].m_pPointer;
		if (actor->GetUID() == index) {
			return actor;
		}
	}
	return nullptr;
}

