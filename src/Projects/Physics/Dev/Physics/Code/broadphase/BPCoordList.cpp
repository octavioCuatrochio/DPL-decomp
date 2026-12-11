// STATUS: PORTED untested: 0x35bec8 0x35c468(PS2 crashed on random coordinate links; reviewed vs asm). PC-native layout (user decision): coordinates carved by sizeof(BPCoord) (PS2 0x18)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPCoordList.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPCoordList.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Coordinates live in carved broadphase memory (PS2 0x18 bytes apart; PC-native records, user decision).
// Lists: m_toAddHead (coordinates of newly added objects, sorted, m_toAdd set), m_head / m_tail (the sorted list).

// 0x355da0 BPOverlapTable::SetOverlapBit(int, uchar, uchar, Bit, BitState): no dpl.h declaration (no skeleton);
// a real function on the PS2, the same as BPOverlapTable.cpp's copy. state 0: clear, 1: set, other: toggle.
static void SetOverlapBit(BPOverlapTable *t, int index, unsigned char a, unsigned char b, unsigned int bit,
                          int state) {
	uint16_t *table = t->m_table;
	uint16_t old = table[index];
	bool was_both = (old & 0xc000) == 0xc000;
	uint32_t v;
	if (state == 0)
		v = old & ~bit;
	else if (state == 1)
		v = old | bit;
	else
		v = old ^ bit;
	table[index] = (uint16_t)v;
	uint16_t now = t->m_table[index];
	bool is_both = (now & 0xc000) == 0xc000;
	if (was_both == is_both)
		return;
	if (is_both) {
		unsigned short r = t->AddOverlapToList(a, b);
		t->m_table[index] = t->m_table[index] | r;
	} else {
		t->RemoveOverlapFromList(now & 0x3fff);
		t->m_table[index] = t->m_table[index] & 0xc000;
	}
}

// coordinate `self` passed coordinate `c`: an overlap starts / ends on that axis (x: kind 0 / 1, z: kind 2 / 3)
static void cross(BPOverlapTable *table, BPCoord *self, BPCoord *c, bool is_x, int state) {
	unsigned char a = self->m_object;
	unsigned char b = c->m_object;
	int idx = table->GetOverlapTableIndex(a, b);
	SetOverlapBit(table, idx, a, b, is_x ? 0x8000 : 0x4000, state);
}

// 0x35bcd8 BPCoordList::RestoreCoherence
void BPCoordList::RestoreCoherence(BPOverlapTable &p1) {
	BPOverlapTable *table = &p1;
	BPCoord *after = nullptr;
	if (m_toAddHead == nullptr)
		return;
	BPCoord *cur = m_head;
	for (;;) {
		BPCoord *add = m_toAddHead;
		// main-list coordinates below the first one to add: it passes each of them
		while (cur != nullptr && cur->m_value < add->m_value) {
			BPCoord *m = cur;
			bool is_x = m->m_kind < 2;
			unsigned int par = m->m_kind & 1;
			int state = (int)(par ^ 1);
			for (BPCoord *c = add; c != nullptr; c = c->m_next) {
				if ((c->m_kind & 1) == par)
					continue;
				if (c->m_object == m->m_object)
					continue;
				cross(table, m, c, is_x, state);
			}
			after = cur;
			add = m_toAddHead;
			cur = m->m_next;
		}
		// move the first coordinate to add into the main list, after `after`
		BPCoord *a = add;
		BPCoord *nx = a->m_next;
		m_toAddHead = nx;
		if (nx != nullptr)
			nx->m_prev = nullptr;
		if (after == nullptr) {
			a->m_prev = nullptr;
			a->m_next = m_head;
			if (m_head != nullptr)
				m_head->m_prev = add;
			BPCoord *tail = m_tail;
			m_head = add;
			if (tail == nullptr)
				m_tail = add;
		} else {
			a->m_prev = after;
			a->m_next = after->m_next;
			if (after->m_next != nullptr)
				after->m_next->m_prev = add;
			after->m_next = add;
			if (m_tail == after)
				m_tail = add;
		}
		a->m_toAdd = 0;
		cur = add;
		if (m_toAddHead == nullptr)
			return;
		after = cur->m_prev;
	}
}

// unlink a coordinate from a list's sorted main list (head / tail)
static void unlink_main(BPCoord *self, BPCoordList *list) {
	if (self->m_prev != nullptr)
		self->m_prev->m_next = self->m_next;
	if (self->m_next != nullptr)
		self->m_next->m_prev = self->m_prev;
	if (list->m_head == self)
		list->m_head = self->m_next;
	if (list->m_tail == self)
		list->m_tail = self->m_prev;
}

// 0x35bec8 BPCoord::Update
void BPCoord::Update(float p1, BPCoordList &p2, BPOverlapTable &p3) {
	BPCoordList *list = &p2;
	BPOverlapTable *table = &p3;
	BPCoord *self = this;
	m_value = p1;
	if (m_toAdd != 0) {
		UpdateStillToAdd(p2);
		return;
	}
	BPCoord *prev = m_prev;
	if (prev != nullptr && p1 < prev->m_value) {
		// moving down: pass every coordinate above the new value
		bool is_x = m_kind < 2;
		unsigned int par = m_kind & 1;
		int state = (int)(par ^ 1);
		BPCoord *c = prev;
		for (;;) {
			if ((c->m_kind & 1) != par && c->m_object != m_object)
				cross(table, this, c, is_x, state);
			c = c->m_prev;
			if (c == nullptr || !(m_value < c->m_value))
				break;
		}
		unlink_main(this, list);
		if (c == nullptr) {
			m_prev = nullptr;
			m_next = list->m_head;
			if (list->m_head != nullptr)
				list->m_head->m_prev = self;
			BPCoord *tail = list->m_tail;
			list->m_head = self;
			if (tail == nullptr)
				list->m_tail = self;
		} else {
			m_prev = c;
			m_next = c->m_next;
			if (c->m_next != nullptr)
				c->m_next->m_prev = self;
			c->m_next = self;
			if (list->m_tail == c)
				list->m_tail = self;
		}
		return;
	}
	BPCoord *next = m_next;
	if (next == nullptr || !(next->m_value < m_value))
		return;
	// moving up: pass every coordinate below the new value
	bool is_x = m_kind < 2;
	unsigned int par = m_kind & 1;
	int state = (int)par;
	BPCoord *last = nullptr;
	BPCoord *c = next;
	for (;;) {
		if ((c->m_kind & 1) != par && c->m_object != m_object)
			cross(table, this, c, is_x, state);
		last = c;
		c = c->m_next;
		if (c == nullptr || !(c->m_value < m_value))
			break;
	}
	unlink_main(this, list);
	if (last == nullptr)
		return;
	m_prev = last;
	m_next = last->m_next;
	if (last->m_next != nullptr)
		last->m_next->m_prev = self;
	last->m_next = self;
	if (list->m_tail == last)
		list->m_tail = self;
}

// 0x35c278 BPCoord::UpdateStillToAdd
void BPCoord::UpdateStillToAdd(BPCoordList &p1) {
	BPCoordList *list = &p1;
	BPCoord *self = this;
	BPCoord *prev = m_prev;
	if (prev != nullptr && m_value < prev->m_value) {
		BPCoord *at = prev->m_prev;
		while (at != nullptr && m_value < at->m_value)
			at = at->m_prev;
		// unlink from the to-add list (prev is known non-null)
		prev->m_next = m_next;
		if (m_next != nullptr)
			m_next->m_prev = m_prev;
		if (list->m_toAddHead == self)
			list->m_toAddHead = m_next;
		if (at == nullptr) {
			m_prev = nullptr;
			m_next = list->m_toAddHead;
			if (list->m_toAddHead != nullptr)
				list->m_toAddHead->m_prev = self;
			list->m_toAddHead = self;
			return;
		}
		m_prev = at;
		m_next = at->m_next;
		if (at->m_next != nullptr)
			at->m_next->m_prev = self;
		at->m_next = self;
		return;
	}
	BPCoord *next = m_next;
	if (next == nullptr || !(next->m_value < m_value))
		return;
	BPCoord *at = next;
	BPCoord *p = m_prev;
	while (at->m_next != nullptr && at->m_next->m_value < m_value)
		at = at->m_next;
	if (p != nullptr)
		p->m_next = m_next;
	if (m_next != nullptr)
		m_next->m_prev = m_prev;
	if (list->m_toAddHead == self)
		list->m_toAddHead = m_next;
	m_prev = at;
	m_next = at->m_next;
	if (at->m_next != nullptr)
		at->m_next->m_prev = self;
	at->m_next = self;
}

// 0x35c3f8 BPCoordList::InitialiseInPlace
void BPCoordList::InitialiseInPlace(UTmemoryBlock *p1, int p2) {
	m_maxCoords = p2;
	m_block = p1;
	char *mem = nullptr;
	// PS2: p2 * 0x18
	utMemAllocate(p1, (unsigned int)((unsigned int)p2 * sizeof(BPCoord)), &mem);
	m_coords = (BPCoord *)mem;
	Reset();
}

// 0x35c448 BPCoordList::Kill
void BPCoordList::Kill() {
	utMemFree(m_block, (char *)m_coords);
}

// 0x35c468 BPCoordList::Reset
void BPCoordList::Reset() {
	m_freeHead = m_coords;
	m_toAddHead = nullptr;
	m_head = nullptr;
	m_tail = nullptr;
	for (int i = 0; i < m_maxCoords; i++) {
		m_coords[i].m_next = &m_coords[i] + 1;
		m_coords[i].m_prev = &m_coords[i] - 1;
	}
	m_coords[0].m_prev = nullptr;
	// the last coordinate's m_next (written even when the list is empty, like the PS2)
	m_coords[m_maxCoords - 1].m_next = nullptr;
}
