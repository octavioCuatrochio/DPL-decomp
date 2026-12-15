// STATUS: PORTED intended: PC sizes (utMemBlockSizeOf returns the PC header size 0x20, PS2 0x10)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/utilities/memory.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/utilities/memory.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x350cc0 utMemInitialiseBlock
void utMemInitialiseBlock(UTmemoryBlock *p1, char *p2, unsigned int p3) {
	p1->field_0x0 = p2;
	p1->field_0x4 = p2;
	p1->field_0x8 = p2 + p3;
	p1->field_0xc = p3;
	memset(p2, 0, p3);
}

// 0x350d00 utMemTerminateBlock
void utMemTerminateBlock(UTmemoryBlock *p1) {
  p1->field_0x0 = nullptr;
  p1->field_0x4 = nullptr;
  p1->field_0x8 = nullptr;
  p1->field_0xc = 0;
  return;
}

// 0x350d18 utMemBlockSizeOf
unsigned int utMemBlockSizeOf() {
	// PS2: utMemAlign(0x10), the header's three pointers and size. PC sizes (user decision): the same fields
	// end at 28 bytes on PC, so the pool must start past them or utMemInitialiseBlock's memset clears the header.
	return utMemAlign((unsigned int)(offsetof(UTmemoryBlock, field_0xc) + sizeof(unsigned int)));
}

// 0x350d38 utMemAllocate
unsigned int utMemAllocate(UTmemoryBlock *p1, unsigned int p2, char **p3) {
	char *cur = p1->field_0x4;
	if (p1->field_0x8 < cur + p2) {
		*p3 = nullptr;
		return 3;
	}
	*p3 = cur;
	char *next = p1->field_0x4 + p2;
	p1->field_0x4 = next;
	// utMemAlign on the pointer value (inlined here: a 64-bit pointer does not fit its unsigned int)
	uintptr_t addr = (uintptr_t)next;
	uintptr_t rem = addr & 0xf;
	if (rem != 0) addr = addr + 0x10 - rem;
	p1->field_0x4 = (char *)addr;
	return 2;
}

// 0x350d98 utMemFree
void utMemFree(UTmemoryBlock *p1, char *p2) {
	// empty in original
}

// 0x350da0 utMemAlign
unsigned int utMemAlign(unsigned int p1) {
  if ((p1 & 0xf) != 0) {
    p1 = (p1 + 0x10) - (p1 & 0xf);
  }
  return p1;
}

