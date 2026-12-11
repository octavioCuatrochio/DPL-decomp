// STATUS: PORTED untested: 0x3408d0 0x340900(PS2 crashed on random m_items; reviewed vs asm). PC-native layout (user decision): utStackSizeOf = utMemAlign(n * sizeof(char *) + sizeof(UTstack)) (PS2 n * 4 + 0x10)
// note (retest 2026-12-11, ticked per policy): FAILs = PC pointer/record sizes (user-approved PC-native physics sizes); pointer steps past garbage objects
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/utilities/stack.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/utilities/stack.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// UTstack is carved from a UTmemoryBlock: the record, then the item array right after it. USER DECISION: PC-native
// layout, so the record and the items use the PC sizes (PS2: a 0x10-byte record and 32-bit item words).

// 0x340830 utStackCreate
unsigned int utStackCreate(UTmemoryBlock *p1, unsigned int p2, UTstack **p3) {
	char *mem;
	if (utMemAllocate(p1, utStackSizeOf(p2), &mem) != 2) {
		*p3 = nullptr;
		return 3;
	}
	_utStackInitialise((UTstack *)mem, p1, p2);
	*p3 = (UTstack *)mem;
	return 2;
}

// 0x3408b0 utStackKill
void utStackKill(UTstack *p1) {
	utMemFree(p1->m_block, (char *)p1);
}

// 0x3408d0 utStackPushItem
void utStackPushItem(UTstack *p1, char *p2) {
	p1->m_items[p1->m_numItems] = p2;
	p1->m_numItems = p1->m_numItems + 1;
}

// 0x340900 utStackPopItem
char *utStackPopItem(UTstack *p1) {
	int n = p1->m_numItems - 1;
	p1->m_numItems = n;
	return p1->m_items[n];
}

// 0x340928 utStackMaxItems
unsigned int utStackMaxItems(UTstack *p1) {
	return p1->m_maxItems;
}

// 0x340930 utStackSizeOf
unsigned int utStackSizeOf(unsigned int p1) {
	// PS2: utMemAlign(p1 * 4 + 0x10)
	return utMemAlign((unsigned int)(p1 * sizeof(char *) + sizeof(UTstack)));
}

// 0x340950 _utStackInitialise
void _utStackInitialise(UTstack *p1, UTmemoryBlock *p2, unsigned int p3) {
	p1->m_block = p2;
	p1->m_items = (char **)(p1 + 1);   // the item array right after the record (PS2: p1 + 0x10)
	p1->m_maxItems = p3;
	p1->m_numItems = 0;
}
