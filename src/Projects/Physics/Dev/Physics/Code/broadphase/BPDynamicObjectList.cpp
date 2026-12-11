// STATUS: PORTED untested: 0x354960 0x3549d0 0x354a08 0x354b30(PS2 crashed: tester passes this = null for methods of physics_layouts types; reviewed vs asm twice). PC-native layout (user decision): records carved by sizeof() of the PC types (PS2: 0x20 / 0x818 bytes each)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPDynamicObjectList.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPDynamicObjectList.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// The list lives in carved broadphase memory. USER DECISION: PC-native layouts, so the object records
// (PS2 0x20 bytes apart) and the BPStaticOverlaps (PS2 0x818 apart) are carved with sizeof() of the PC types.

// the BPStaticOverlaps reset inlined in Reset / ResetActiveStaticLists (BPStaticOverlaps::Reset)
static void reset_static_overlaps(BPStaticOverlaps *so) {
	so->m_LastResetRegisterCounter = g_ResetRegisterCounter;
	for (int level = 0; level < 0x10; level++)
		so->ResetLevel(level);
	so->m_HighestActiveLevel = -1;
}

// 0x354960 BPDynamicObjectList::InitialiseInPlace
void BPDynamicObjectList::InitialiseInPlace(UTmemoryBlock *p1, int p2) {
	m_block = p1;
	m_coordsToAdd = 0;
	m_maxObjects = p2;
	char *mem = nullptr;
	// PS2: p2 << 5 (0x20-byte records)
	utMemAllocate(p1, (unsigned int)((unsigned int)p2 * sizeof(BPDynamicObject)), &mem);
	m_objects = (BPDynamicObject *)mem;
	char *mem2 = nullptr;
	// PS2: m_maxObjects * 0x818
	utMemAllocate(p1, (unsigned int)((unsigned int)m_maxObjects * sizeof(BPStaticOverlaps)), &mem2);
	m_staticOverlaps = (BPStaticOverlaps *)mem2;
	Reset();
}

// 0x3549d0 BPDynamicObjectList::Kill
void BPDynamicObjectList::Kill() {
	utMemFree(m_block, (char *)m_objects);
	utMemFree(m_block, (char *)m_staticOverlaps);
}

// 0x354a08 BPDynamicObjectList::Reset
void BPDynamicObjectList::Reset() {
	m_activeHead = nullptr;
	m_freeHead = m_objects;
	for (int i = 0; i < m_maxObjects; i++) {
		BPDynamicObject *rec = &m_objects[i];
		int counter = g_ResetRegisterCounter;
		rec->m_next = rec + 1;
		rec->m_prev = rec - 1;
		rec->m_staticOverlaps = &m_staticOverlaps[i];
		BPStaticOverlaps *so = rec->m_staticOverlaps;
		so->m_LastResetRegisterCounter = counter;
		for (int level = 0; level < 0x10; level++)
			so->ResetLevel(level);
		so->m_HighestActiveLevel = -1;
	}
	m_objects[0].m_prev = nullptr;
	// the last record's m_next (written even when the list is empty, like the PS2)
	m_objects[m_maxObjects - 1].m_next = nullptr;
}

// 0x354b30 BPDynamicObjectList::ResetActiveStaticLists
void BPDynamicObjectList::ResetActiveStaticLists() {
	for (BPDynamicObject *obj = m_activeHead; obj != nullptr; obj = obj->m_next)
		reset_static_overlaps(obj->m_staticOverlaps);
}
