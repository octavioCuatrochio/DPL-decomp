// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPStaticOverlap.h
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPStaticOverlap.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3da5e0 BPNodeStore::increment
int BPNodeStore::increment(int p1) {
	// next index in a ring of 32
	int next = p1 + 1;
	return next == 0x20 ? 0 : next;
}

// 0x3da638 BPNodeStore::decrement
int BPNodeStore::decrement(int p1) {
	// previous index in a ring of 32
	return p1 != 0 ? p1 - 1 : 0x1f;
}

