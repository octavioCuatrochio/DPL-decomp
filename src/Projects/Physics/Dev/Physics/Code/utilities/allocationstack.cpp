// STATUS: PORTED
// note (retest 2026-12-11, ticked per policy): FAILs = PC pointer/record sizes (user-approved PC-native physics sizes); pointer steps past garbage objects
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/utilities/allocationstack.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/utilities/allocationstack.cpp
#include "dpl.h"

// 0x3da4e8 utASswapItems
void utASswapItems(char **p1, char **p2) {
	char *b = *p2;
	char *a = *p1;
	*p1 = b;
	*p2 = a;
}

// 0x3da500 utASitemContents
char *utASitemContents(char **p1) {
	return *p1;
}

// 0x3da508 _utASinitialise
void _utASinitialise(UTallocationStack *p1, UTmemoryBlock *p2, char **p3, unsigned int p4, UTasIterator *p5, unsigned int p6) {
	// n + 1 item slots: begin .. end = begin + n; 'used' starts empty at begin, 'free' at index n / slot end
	char **end = p3 + p4;
	p1->m_block = p2;
	p1->m_maxItems = p4;
	p1->m_end = end;
	p1->m_begin = p3;
	p1->m_used.m_index = 0;
	p1->m_used.m_item = p3;
	p1->m_free.m_index = (int)p4;
	p1->m_free.m_item = end;
	p1->m_iterators = p5;
	// the p6 iterators (8 bytes apart on the PS2) are pushed on the stack
	for (unsigned int i = 0; i < p6; i++) {
		utStackPushItem(p1->m_stack, (char *)p5);
		p5++;
	}
}

// 0x3da5a0 _utASincrementReference
void _utASincrementReference(_UTitemReference *p1) {
	p1->m_index = p1->m_index + 1;
	p1->m_item = p1->m_item + 1;
}

// 0x3da5c0 _utASdecrementReference
void _utASdecrementReference(_UTitemReference *p1) {
	p1->m_index = p1->m_index - 1;
	p1->m_item = p1->m_item - 1;
}
