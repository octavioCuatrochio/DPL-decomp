// STATUS: PARTIAL FreeElement matches the asm for pool elements; the 3 failing trials pass out-of-pool element pointers (first: NULL), where PS2 index = (element - this) >> 9 is PS2 address arithmetic that PC cannot reproduce
// bucket: auto   PS2 file: Projects/Physics/Dev/Physics/CODE/Broadphase/BPObjectPair.h
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/CODE/Broadphase/BPObjectPair.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b4448 BPPairListElementPool::FreeElement
void BPPairListElementPool::FreeElement(struct BPPairListElement *element) {
	// PS2: index = (element - pool) >> 9 (elements are 0x200 bytes), so an element index here.
	// PS2 (m_Next + index)[0x80] is m_Prev[index] (m_Prev follows m_Next in memory).
	int index = (int)(element - this->m_ElementPool);
	int linkTo = -1;
	if (this->m_Next[index] != index) {
		this->m_Next[this->m_Prev[index]] = this->m_Next[index];
		this->m_Prev[this->m_Next[index]] = this->m_Prev[index];
		linkTo = this->m_Next[index];
	}
	int firstFree = this->m_FirstFree;
	this->m_FirstUsed = linkTo;
	if (firstFree == -1) {
		this->m_Next[index] = index;
		this->m_Prev[index] = index;
	} else {
		int next = this->m_Next[firstFree];
		this->m_Next[firstFree] = index;
		this->m_Prev[index] = firstFree;
		this->m_Next[index] = next;
		this->m_Prev[next] = index;
	}
	this->m_FirstFree = index;
}
