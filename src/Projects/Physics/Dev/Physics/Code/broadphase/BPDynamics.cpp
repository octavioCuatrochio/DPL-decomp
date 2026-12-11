// STATUS: PORTED untested: 0x354bb8 0x354f98 0x3557e8 0x3558d0 0x3559a8(PS2 crashed on random list pointers; reviewed vs asm). PC-native layout (user decision): SizeOf 0x355750 uses sizeof() of the PC records (PS2 0x20 / 0x818 / 0x18)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPDynamics.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPDynamics.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// BPDynamics lives in carved broadphase memory (PC-native records, user decision).

// take a free coordinate of `list`, set it up and insert it, sorted, into the list's 'to add' list
static BPCoord *add_coord(BPCoordList *list, float value, unsigned char object, int kind) {
	BPCoord *c = list->m_freeHead;
	list->m_freeHead = c->m_next;
	c->m_value = value;
	c->m_object = object;
	c->m_kind = kind;
	BPCoord *after = nullptr;
	BPCoord *h = list->m_toAddHead;
	if (h != nullptr && h->m_value < value) {
		after = h;
		while (after->m_next != nullptr && after->m_next->m_value < c->m_value)
			after = after->m_next;
	}
	if (after == nullptr) {
		c->m_prev = nullptr;
		c->m_next = list->m_toAddHead;
		if (list->m_toAddHead != nullptr)
			list->m_toAddHead->m_prev = c;
		list->m_toAddHead = c;
	} else {
		c->m_prev = after;
		c->m_next = after->m_next;
		if (after->m_next != nullptr)
			after->m_next->m_prev = c;
		after->m_next = c;
	}
	c->m_toAdd = 1;
	return c;
}

// unlink coordinate c from every list of `list` and put it on the free list
static void remove_coord(BPCoordList *list, BPCoord *c) {
	if (c->m_prev != nullptr)
		c->m_prev->m_next = c->m_next;
	if (c->m_next != nullptr)
		c->m_next->m_prev = c->m_prev;
	if (list->m_head == c)
		list->m_head = c->m_next;
	if (list->m_tail == c)
		list->m_tail = c->m_prev;
	if (list->m_toAddHead == c)
		list->m_toAddHead = c->m_next;
	c->m_next = list->m_freeHead;
	list->m_freeHead = c;
}

// the BPStaticOverlaps reset inlined here (BPStaticOverlaps::Reset)
static void reset_static_overlaps(BPStaticOverlaps *so) {
	so->m_LastResetRegisterCounter = g_ResetRegisterCounter;
	for (int level = 0; level < 0x10; level++)
		so->ResetLevel(level);
	so->m_HighestActiveLevel = -1;
}

// index of a record in the object list (PS2: (e - m_objects) >> 5, kept in a byte)
static inline unsigned char record_index(BPDynamicObjectList *list, BPDynamicObject *e) {
	return (unsigned char)(e - list->m_objects);
}

// 0x354bb8 BPDynamics::AddObject
unsigned int BPDynamics::AddObject(OBobject *p1) {
	BPDynamicObjectList *list = &field_0x8;
	BPDynamicObject *e = list->m_freeHead;
	if (e != nullptr) {
		list->m_freeHead = e->m_next;
		e->m_object = p1;
		p1->field_0x8 = e;
		reset_static_overlaps(e->m_staticOverlaps);
		e->m_prev = nullptr;
		e->m_next = list->m_activeHead;
		if (list->m_activeHead != nullptr)
			list->m_activeHead->m_prev = e;
		list->m_activeHead = e;
		list->m_coordsToAdd = 1;
	}
	// (no free record: the PS2 goes on with record 0 and faults)
	OBobject *obj = e->m_object;
	unsigned char index = record_index(list, e);
	e->m_coords[0] = add_coord(&m_xCoords, obj->m_boundsMin[0], index, 0);
	e->m_coords[1] = add_coord(&m_xCoords, obj->m_boundsMax[0], index, 1);
	e->m_coords[2] = add_coord(&m_zCoords, obj->m_boundsMin[2], index, 2);
	e->m_coords[3] = add_coord(&m_zCoords, obj->m_boundsMax[2], index, 3);
	m_numObjects = m_numObjects + 1;
	return 2;
}

// 0x354f98 BPDynamics::RemoveObject
void BPDynamics::RemoveObject(OBobject *p1) {
	BPDynamicObject *rec = p1->field_0x8;
	m_overlapTable.RemoveObjectOverlaps(record_index(&field_0x8, rec));
	remove_coord(&m_xCoords, rec->m_coords[0]);
	remove_coord(&m_xCoords, rec->m_coords[1]);
	remove_coord(&m_zCoords, rec->m_coords[2]);
	remove_coord(&m_zCoords, rec->m_coords[3]);
	BPDynamicObjectList *list = &field_0x8;
	if (rec->m_prev != nullptr)
		rec->m_prev->m_next = rec->m_next;
	if (rec->m_next != nullptr)
		rec->m_next->m_prev = rec->m_prev;
	if (list->m_activeHead == rec)
		list->m_activeHead = rec->m_next;
	int counter = g_ResetRegisterCounter;
	rec->m_next = list->m_freeHead;
	list->m_freeHead = rec;
	BPStaticOverlaps *so = rec->m_staticOverlaps;
	so->m_LastResetRegisterCounter = counter;
	for (int level = 0; level < 0x10; level++)
		so->ResetLevel(level);
	so->m_HighestActiveLevel = -1;
	m_numObjects = m_numObjects - 1;
}

// the four coordinate updates of one object (inlined UpdateObject)
static void update_object_coords(BPDynamics *d, BPDynamicObject *rec) {
	OBobject *obj = rec->m_object;
	rec->m_coords[0]->Update(obj->m_boundsMin[0], d->m_xCoords, d->m_overlapTable);
	rec->m_coords[1]->Update(obj->m_boundsMax[0], d->m_xCoords, d->m_overlapTable);
	rec->m_coords[2]->Update(obj->m_boundsMin[2], d->m_zCoords, d->m_overlapTable);
	rec->m_coords[3]->Update(obj->m_boundsMax[2], d->m_zCoords, d->m_overlapTable);
}

// 0x355248 BPDynamics::UpdateAllCollisionDecisions
void BPDynamics::UpdateAllCollisionDecisions() {
	if (field_0x8.m_coordsToAdd != 0) {
		m_xCoords.RestoreCoherence(m_overlapTable);
		m_zCoords.RestoreCoherence(m_overlapTable);
		field_0x8.m_coordsToAdd = 0;
	}
	for (BPDynamicObject *e = field_0x8.m_activeHead; e != nullptr; e = e->m_next)
		update_object_coords(this, e);
}

// 0x355330 BPDynamics::GetSingleObjectCollisionList
void BPDynamics::GetSingleObjectCollisionList(struct MAv3 *p1, struct MAv3 *p2) {
	// pick the list end (x / z, head / tail) closest to the box (p1 min, p2 max); walk from it
	float best = BITCAST(float, 0x7f7fffffu);   // 0x44dd9c: FLT_MAX
	bool forward = false;                      // [sp+0]: 1 = from a head, forward
	BPCoord *start = nullptr;                  // [sp+8]
	float ref = 0.0f;                          // [sp+0xc]
	BPCoordList *lists[2] = {&m_xCoords, &m_zCoords};
	for (int axis = 0; axis < 2; axis++) {
		BPCoordList *l = lists[axis];
		float lo = AP_F4(p1->m_Vector)[axis * 2];
		float hi = AP_F4(p2->m_Vector)[axis * 2];
		if (l->m_head == nullptr)
			return;
		float d = hi - l->m_head->m_value;
		if (d < best) {
			if (d < 0.0f)
				return;
			best = d;
			forward = true;
			start = l->m_head;
			ref = hi;
		}
		float d2 = l->m_tail->m_value - lo;
		if (d2 < best) {
			if (d2 < 0.0f)
				return;
			best = d2;
			start = l->m_tail;
			forward = false;
			ref = lo;
		}
	}
	BPCoord *c = start;
	if (c == nullptr)
		return;
	if (forward ? !(c->m_value < ref) : !(ref < c->m_value))
		return;
	for (;;) {
		// from a head: the min coordinates (kind bit 0 clear); from a tail: the max ones
		if (((c->m_kind & 1) != 0) != forward) {
			BPDynamicObject *rec = &field_0x8.m_objects[c->m_object];
			bool overlap = false;
			if (rec->m_coords[0]->m_value <= AP_F4(p2->m_Vector)[0] && rec->m_coords[2]->m_value <= AP_F4(p2->m_Vector)[2] &&
			    AP_F4(p1->m_Vector)[0] <= rec->m_coords[1]->m_value && AP_F4(p1->m_Vector)[2] <= rec->m_coords[3]->m_value)
				overlap = true;
			if (overlap) {
				BPObjectPair *pair = &m_soclPairs[m_soclCount];
				pair->m_collision_delay = 0;
				pair->m_objA = nullptr;
				pair->_anon4.m_objB = (PHbaseObj *)rec->m_object;
				pair->m_collision_delay = 0;
				pair->m_pairFlags = 0;
				m_soclCount = m_soclCount + 1;
				if (m_soclCount >= 50)
					return;
			}
		}
		c = forward ? c->m_next : c->m_prev;
		if (c == nullptr)
			return;
		if (forward ? !(c->m_value < ref) : !(ref < c->m_value))
			return;
	}
}

// 0x355750 BPDynamics::SizeOf
int BPDynamics::SizeOf(unsigned int p1) {
	// PS2 sizes: p1 << 5, p1 * 0x818, p1 * 2 * 0x18 (PC-native records, user decision)
	unsigned int objects = utMemAlign((unsigned int)(p1 * sizeof(BPDynamicObject)));
	unsigned int statics = utMemAlign((unsigned int)(p1 * sizeof(BPStaticOverlaps)));
	unsigned int coords = (unsigned int)(p1 * 2 * sizeof(BPCoord));
	unsigned int xs = utMemAlign(coords);
	unsigned int zs = utMemAlign(coords);
	unsigned int table = utMemAlign(((p1 * (p1 - 1)) >> 1) << 1);
	return (int)(objects + statics + xs + zs + table);
}

// 0x3557e8 BPDynamics::InitialiseInPlace
void BPDynamics::InitialiseInPlace(UTmemoryBlock *p1, BPBroadphase *p2) {
	m_broadphase = p2;
	m_block = p1;
	int n = BPBroadphase__m_engine->field_0x1fc->field_0xc;    // the engine's maximum object count
	field_0x8.InitialiseInPlace(p1, n);
	m_xCoords.InitialiseInPlace(m_block, n * 2);
	m_zCoords.InitialiseInPlace(m_block, n * 2);
	m_overlapTable.InitialiseInPlace(m_block, &field_0x8, n);
}

// 0x355880 BPDynamics::Kill
void BPDynamics::Kill() {
	m_overlapTable.Kill();
	m_zCoords.Kill();
	m_xCoords.Kill();
	field_0x8.Kill();
	utMemFree(m_block, (char *)this);
}

// 0x3558d0 BPDynamics::UpdateObject
void BPDynamics::UpdateObject(OBobject *p1) {
	update_object_coords(this, p1->field_0x8);
}

// 0x355978 BPDynamics::SetObjectImmuneToCollisions
void BPDynamics::SetObjectImmuneToCollisions(OBobject *p1) {
	m_overlapTable.SetObjectImmuneToCollisions(record_index(&field_0x8, p1->field_0x8));
}

// 0x3559a8 BPDynamics::SetObjectNotImmuneToCollisions
void BPDynamics::SetObjectNotImmuneToCollisions(OBobject *p1) {
	m_overlapTable.SetObjectNotImmuneToCollisions(record_index(&field_0x8, p1->field_0x8));
}
