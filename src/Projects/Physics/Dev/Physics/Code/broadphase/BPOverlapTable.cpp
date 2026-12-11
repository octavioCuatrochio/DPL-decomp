// STATUS: PORTED untested: 0x355e80(PS2 crashed on random object-list pointers; reviewed vs asm). PC-native layout (user decision)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPOverlapTable.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPOverlapTable.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// The table lives in carved broadphase memory (PC-native records, user decision).
// m_table: one 16-bit word per object pair (hi * (hi - 1) / 2 + lo): bits 14 / 15 = overlap
// on x / z, low 14 bits = the index of the pair's BPOverlap in m_overlaps while both are set.

static inline uint16_t *overlap_table(BPOverlapTable *t) { return t->m_table; }

// object i of the list (PS2: m_objects + (i << 5))
static inline OBobject *table_object(BPOverlapTable *t, unsigned int i) {
	return t->m_objectList->m_objects[i].m_object;
}

// 0x355da0 BPOverlapTable::SetOverlapBit(int, unsigned char, unsigned char, Bit, BitState): not in dpl.h (no
// skeleton), a real function on the PS2 called by RemoveObjectOverlaps. state 0: clear, 1: set, other: toggle.
static void SetOverlapBit(BPOverlapTable *t, int index, unsigned char a, unsigned char b, unsigned int bit,
                          int state) {
	uint16_t *entry = &overlap_table(t)[index];
	uint16_t old = *entry;
	bool was_both = (old & 0xc000) == 0xc000;
	uint32_t v;
	if (state == 0)
		v = old & ~bit;
	else if (state == 1)
		v = old | bit;
	else
		v = old ^ bit;
	*entry = (uint16_t)v;
	uint16_t now = overlap_table(t)[index];
	bool is_both = (now & 0xc000) == 0xc000;
	if (was_both == is_both)
		return;
	if (is_both) {
		unsigned short r = t->AddOverlapToList(a, b);
		overlap_table(t)[index] = overlap_table(t)[index] | r;
	} else {
		t->RemoveOverlapFromList(now & 0x3fff);
		overlap_table(t)[index] = overlap_table(t)[index] & 0xc000;
	}
}

// 0x3559d8 BPOverlapTable::Reset
void BPOverlapTable::Reset() {
	int n = (int)((unsigned int)m_maxObjects * (unsigned int)(m_maxObjects - 1)) / 2;
	for (int i = 0; i < n; i++)
		overlap_table(this)[i] = 0;
	m_freeHead = 1;
	m_usedHead = 0;
	m_overlaps[0].m_objA = 0;
	m_overlaps[0].m_objB = 0;
	m_overlaps[0].m_next = 0;
	m_overlaps[0].m_prev = 0;
	for (int i = 1; i < 2000; i++) {
		m_overlaps[i].m_next = (uint16_t)(i + 1);
		m_overlaps[i].m_prev = (uint16_t)(i - 1);
	}
	m_overlaps[1999].m_next = 0;
	m_overlaps[1].m_prev = 0;
}

// 0x355aa0 BPOverlapTable::SetObjectImmuneToCollisions
void BPOverlapTable::SetObjectImmuneToCollisions(unsigned char p1) {
	unsigned int cur = m_usedHead;
	while (cur != 0) {
		unsigned int a = m_overlaps[cur].m_objA;
		unsigned int b = m_overlaps[cur].m_objB;
		bool remove = false;
		if (p1 == a && dyNoCollisionsBetween(&table_object(this, a)->m_dynamics, &table_object(this, b)->m_dynamics))
			remove = true;
		else if (p1 == b && dyNoCollisionsBetween(&table_object(this, a)->m_dynamics, &table_object(this, b)->m_dynamics))
			remove = true;
		if (remove) {
			unsigned int hi = a, lo = b;
			if (a < b) {
				hi = b;
				lo = a;
			}
			int index = (int)(hi * (hi - 1)) / 2 + (int)lo;
			overlap_table(this)[index] = overlap_table(this)[index] & 0xc000;
			unsigned int prev = m_overlaps[cur].m_prev;
			RemoveOverlapFromList((unsigned short)cur);
			cur = prev;
			if (cur == 0)
				cur = m_usedHead;
		}
		cur = m_overlaps[cur].m_next;
	}
}

// 0x355c48 BPOverlapTable::SetObjectNotImmuneToCollisions
void BPOverlapTable::SetObjectNotImmuneToCollisions(unsigned char p1) {
	unsigned int obj = p1;
	int index = 0;
	if (obj != 0) {
		index = (int)(obj * (obj - 1)) / 2;
		for (unsigned int j = 0; j < obj; j = (j + 1) & 0xff, index++) {
			if (overlap_table(this)[index] == 0xc000) {
				unsigned short r = AddOverlapToList((unsigned char)obj, (unsigned char)j);
				overlap_table(this)[index] = overlap_table(this)[index] | r;
			}
		}
	}
	unsigned int k = obj;
	unsigned int j = (obj + 1) & 0xff;
	index += (int)k;
	while ((int)j < m_maxObjects - 1) {
		if (overlap_table(this)[index] == 0xc000) {
			unsigned short r = AddOverlapToList((unsigned char)j, (unsigned char)obj);
			overlap_table(this)[index] = overlap_table(this)[index] | r;
		}
		j = (j + 1) & 0xff;
		k++;
		index += (int)k;
	}
}

// 0x355e80 BPOverlapTable::AddOverlapToList
unsigned short BPOverlapTable::AddOverlapToList(unsigned char p1, unsigned char p2) {
	OBobject *objA = table_object(this, p1);
	OBobject *objB = table_object(this, p2);
	if (objA->field_0xc == nullptr || objB->field_0xc == nullptr)
		return 0;
	if (BPBroadphase__m_engine->field_0x21c[objA->field_0x70 * 16 + objB->field_0x70] == 0)
		return 0;
	if (dyNoCollisionsBetween(&objA->m_dynamics, &objB->m_dynamics) != 0)
		return 0;
	if (m_freeHead == 0)
		return 0;
	unsigned int idx = m_freeHead;
	m_freeHead = m_overlaps[idx].m_next;
	m_overlaps[idx].m_objB = p2;
	m_overlaps[idx].m_objA = p1;
	m_overlaps[idx].m_prev = 0;
	m_overlaps[idx].m_next = m_usedHead;
	if (m_usedHead != 0)
		m_overlaps[m_usedHead].m_prev = (uint16_t)idx;
	m_usedHead = (uint16_t)idx;
	m_numOverlaps = m_numOverlaps + 1;
	return (unsigned short)idx;
}

// 0x355fa0 BPOverlapTable::InitialiseInPlace
void BPOverlapTable::InitialiseInPlace(UTmemoryBlock *p1, BPDynamicObjectList *p2, int p3) {
	m_objectList = p2;
	m_block = p1;
	m_maxObjects = p3;
	char *mem = nullptr;
	utMemAllocate(p1, (unsigned int)(((int)((unsigned int)p3 * (unsigned int)(p3 - 1)) / 2) << 1), &mem);
	m_table = (uint16_t *)mem;
	Reset();
}

// 0x355ff8 BPOverlapTable::Kill
void BPOverlapTable::Kill() {
	utMemFree(m_block, (char *)m_table);
}

// 0x356018 BPOverlapTable::RemoveObjectOverlaps
void BPOverlapTable::RemoveObjectOverlaps(unsigned char p1) {
	unsigned int obj = p1;
	int index = 0;
	if (obj != 0) {
		index = (int)(obj * (obj - 1)) / 2;
		for (unsigned int j = 0; j < obj; j = (j + 1) & 0xff, index++)
			SetOverlapBit(this, index, (unsigned char)obj, (unsigned char)j, 0xc000, 0);
	}
	unsigned int k = obj;
	unsigned int j = (obj + 1) & 0xff;
	index += (int)k;
	while ((int)j < m_maxObjects - 1) {     // (the PS2 stops one object short of m_maxObjects)
		SetOverlapBit(this, index, (unsigned char)obj, (unsigned char)j, 0xc000, 0);
		k++;
		j = (j + 1) & 0xff;
		index += (int)k;
	}
}

// 0x356110 BPOverlapTable::GetNextPair
unsigned int BPOverlapTable::GetNextPair(struct BPObjectPair **p1) {
	if (m_iterator == 0) {
		*p1 = nullptr;
		return 0;
	}
	*p1 = &m_pair;
	m_pair.m_objA = (PHbaseObj *)table_object(this, m_overlaps[m_iterator].m_objA);
	m_pair.m_collision_delay = 0;
	PHbaseObj *b = (PHbaseObj *)table_object(this, m_overlaps[m_iterator].m_objB);
	(*p1)->m_collision_delay = 0;
	(*p1)->_anon4.m_objB = b;
	(*p1)->m_pairFlags = 0;
	m_iterator = m_overlaps[m_iterator].m_next;
	return 1;
}

// 0x3561b8 BPOverlapTable::RemoveOverlapFromList
void BPOverlapTable::RemoveOverlapFromList(unsigned short p1) {
	unsigned int idx = p1;
	if (idx == 0)
		return;
	unsigned int next = m_overlaps[idx].m_next;
	unsigned int prev = m_overlaps[idx].m_prev;
	if (prev != 0)
		m_overlaps[prev].m_next = (uint16_t)next;
	if (next != 0)
		m_overlaps[next].m_prev = m_overlaps[idx].m_prev;
	if (m_usedHead == idx)
		m_usedHead = (uint16_t)next;
	if (m_iterator == idx)
		m_iterator = next;
	m_overlaps[idx].m_next = m_freeHead;
	m_freeHead = (uint16_t)idx;
	m_numOverlaps = m_numOverlaps - 1;
}
