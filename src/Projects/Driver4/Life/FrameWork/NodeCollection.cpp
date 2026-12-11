// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/NodeCollection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/NodeCollection.cpp
#include "dpl.h"

// 0x3a4760 CLifeNodeCollection<1024>::~CLifeNodeCollection
CLifeNodeCollection_1024_::~CLifeNodeCollection_1024_() {
	// SHamsterDelete of every node, first to last (inlined); the trailing empty loop does nothing.
	// (deleting-destructor __in_chrg & 1 -> delete dropped: C++ delete does it)
	for (uint32 i = 0; i != (uint32)this->m_Collection.m_size; i++) {
		ILifeNode *ptr = this->m_Collection.m_array[i].node.m_pPointer;
		ECageType eCage = hamster__FindCageSlot(ptr);
		if (eCage == ECageType_End) {
			if (ptr != nullptr) delete ptr;
		} else {
			ptr->~ILifeNode();
			hamster__cage_detail__FreeCageSlot(eCage, ptr);
		}
	}
}

// 0x3a48c0 CLifeNodeCollection<1024>::GetCount
uint32 CLifeNodeCollection_1024_::GetCount() {
	return (uint32)this->m_Collection.m_size;
}

// 0x3a48c8 CLifeNodeCollection<1024>::Remove
void CLifeNodeCollection_1024_::Remove(uint32 index) {
	if (index != (uint32)this->m_Collection.m_size - 1)
		this->m_Collection.m_array[index] = this->m_Collection.m_array[this->m_Collection.m_size - 1];
	this->m_Collection.m_size = this->m_Collection.m_size - 1;
}

// 0x3a4920 CLifeNodeCollection<1024>::Remove
void CLifeNodeCollection_1024_::Remove(struct CAutoPtr_ILifeNode_int_ node) {
	for (uint32 index = 0; index < (uint32)this->m_Collection.m_size; index++) {
		if (this->m_Collection.m_array[index].node.m_pPointer == node.m_pPointer) {
			this->Remove(index);   // virtual
			return;
		}
	}
}

// 0x3a4988 CLifeNodeCollection<1024>::AddNode
void CLifeNodeCollection_1024_::AddNode(struct CAutoPtr_ILifeNode_int_ node) {
	// push_back(NodeRef{0, 1, node}) (no capacity check)
	struct NodeRef &reference = this->m_Collection.m_array[this->m_Collection.m_size];
	reference.iStepCounter = 0;
	reference.nStepsPerUpdate = 1;
	reference.node = node;
	this->m_Collection.m_size = this->m_Collection.m_size + 1;
}

// 0x3a49e0 CLifeNodeCollection<1024>::GetNode
struct ILifeNode *CLifeNodeCollection_1024_::GetNode(uint32 index) {
	if (index < (uint32)this->m_Collection.m_size) return this->m_Collection.m_array[index].node.m_pPointer;
	return nullptr;
}

// 0x3a4a10 CLifeNodeCollection<1024>::GetNode
// same signature as 0x3a49e0 (CLifeNodeCollection<1024>::GetNode): GCC emits several copies of ctors/dtors; port it once there.

// 0x3a4a40 CLifeNodeCollection<1024>::BroadcastUpdate
void CLifeNodeCollection_1024_::BroadcastUpdate() {
	for (uint32 i = 0; i != (uint32)this->m_Collection.m_size; i++) {
		struct NodeRef &ref = this->m_Collection.m_array[i];
		int counter = ref.iStepCounter + 1;
		ref.iStepCounter = counter;
		if (counter != ref.nStepsPerUpdate) continue;
		if (!ref.node.m_pPointer->IsEnabled()) {
			ref.iStepCounter = 0;
		} else {
			ref.nStepsPerUpdate = ref.node.m_pPointer->Update();
			ref.iStepCounter = 0;
		}
	}
}

// 0x3a4b08 CLifeNodeCollection<1024>::BroadcastRender
void CLifeNodeCollection_1024_::BroadcastRender(struct CAutoPtr_IViewport_Draw_int_ viewport) {
	for (uint32 i = 0; i != (uint32)this->m_Collection.m_size; i++) this->m_Collection.m_array[i].node.m_pPointer->Render(viewport);
}
