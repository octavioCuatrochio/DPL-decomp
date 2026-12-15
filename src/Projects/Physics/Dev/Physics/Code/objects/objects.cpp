// STATUS: PORTED untested: 0x357a18(PS2 crashes on the random block) 0x357e70 0x358b68 0x358bf8 0x358dd0(null list) 0x357c68 0x357f88 0x358eb8 0x358f18(null engine); obSizeOfObjectList returns PC sizes (user decision); obEvolveAll steps the objects in place (PS2: scratchpad DMA pipeline) | all untested asm-reviewed line by line 2026-12-12
// note (retest 2026-12-11, ticked per policy): obSizeOfObjectList = PC sizes; obResolveCollision matches asm, the diff is inside dyCollision: the tester builds the object as PHbaseObj (bytes at 0x1d8) while dyCollision reads OBobject::field_0x1d8 (a pointer), different PC layouts of the same memory
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/objects/objects.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/objects/objects.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// The OBobject transform matrix: 4 rows of 4 floats at PS2 0x10..0x4c (field_0x10 .. field_0x4c, contiguous)
static inline float *ob_matrix(OBobject *o) { return &o->field_0x10; }

// the object's bounds from its model (inlined obBoundsBuild switch, PS2 0x358df0): type at m_dynamics +0x144
// 0x65 / 0x96: loose bounds of p2 (or of the model's first primitive); 0x6e / 0x78 / 0xa0: tight bounds
static void build_bounds(OBobject *p1, struct PHprimitive *p2, bool use_p2) {
	int type = p1->m_dynamics.field_0x144;
	MAv3 *mn = (MAv3 *)p1->m_boundsMin;
	MAv3 *mx = (MAv3 *)p1->m_boundsMax;
	MAm4 *m = (MAm4 *)ob_matrix(p1);
	if (type == 0x65 || type == 0x96) {
		if (!use_p2 || p2 == nullptr) {
			PHcollisionModel *model = p1->field_0xc;
			if (model == nullptr || model->count < 1)
				return;
			p2 = dpl_ptr32<struct PHprimitive>(model->primitives);
		}
		mmBuildLooseBounds(p2, mn, mx, m);
		return;
	}
	if (type == 0x6e || type == 0x78 || type == 0xa0)
		mmBuildTightBounds(p1->field_0xc, mn, mx, m);
}

// selection sort of the item slots begin + 1 .. end (inclusive) by item value (pointer, sltu); inlined in
// obCreateObjectList 0x357a18 and obReInitObjectList 0x358880 (the utAS calls are real calls)
static void sort_free_items(UTallocationStack *as) {
	for (char **i = as->m_begin + 1; i < as->m_end; i++) {
		char **next = i + 1;
		char *minv = utASitemContents(i);
		char **mini = i;
		for (char **j = next; !(as->m_end < j); j++) {
			if (utASitemContents(j) < minv) {
				mini = j;
				minv = utASitemContents(mini);
			}
		}
		utASswapItems(mini, i);
	}
}

// 0x357a18 obCreateObjectList
int obCreateObjectList(UTmemoryBlock *p1, OBlist **p2, unsigned int p3, unsigned int p4) {
	OBlist *list;
	UTallocationStack *as;
	utMemAllocate(p1, sizeof(OBlist), (char **)&list);
	// PS2: p3 * 0x1e0 (the 0x1dc-byte object, 16-byte aligned); PC: the PC object size
	utMemAllocate(p1, p3 * (unsigned int)sizeof(OBobject), (char **)&list->field_0x4);
	utMemAllocate(p1, sizeof(UTallocationStack), (char **)&as);
	utStackCreate(p1, 1, &as->m_stack);
	utMemAllocate(p1, sizeof(UTasIterator), (char **)&as->m_iterators);
	utMemAllocate(p1, (p3 + 1) * (unsigned int)sizeof(char *), (char **)&as->m_begin);
	_utASinitialise(as, p1, as->m_begin, p3, as->m_iterators, 1);
	list->field_0x8 = as;
	for (unsigned int i = 0; i < p3; i++) {
		list->field_0x4[i].field_0x4 = i;
		UTallocationStack *s = list->field_0x8;
		OBobject *obj = &list->field_0x4[i];
		if (s->m_free.m_index != s->m_used.m_index) {
			*s->m_free.m_item = (char *)obj;
			_utASdecrementReference(&s->m_free);
		}
	}
	sort_free_items(list->field_0x8);
	list->field_0x0 = p1;
	list->field_0xc = (int)p3;
	list->field_0x10 = 0.0f;
	list->field_0x14 = 0.0f;
	list->field_0x18 = 0.0f;
	list->field_0x1c = 0.0f;
	list->field_0x20 = -1.0f;
	list->field_0x24 = -1.0f;
	*p2 = list;
	return 0;
}

// 0x357c68 obTerrainDummyObjectInitialise
void obTerrainDummyObjectInitialise(OBobject *p1, PHengine *p2, OBlist *p3, struct MAv3 *p4) {
	// PS2: memset(p1, 0, 0x1e0) then an inlined byte loop over the same 0x1e0 bytes (4 past the 0x1dc-byte
	// object); PC: the whole PC object
	memset(p1, 0, sizeof(OBobject));
	unsigned char *b = (unsigned char *)p1;
	for (unsigned int i = 0; i < sizeof(OBobject); i++)
		b[i] = 0;
	MAv3 pos;
	MAq rot;
	AP_F4(pos.m_Vector)[0] = 0.0f;
	AP_F4(pos.m_Vector)[1] = 0.0f;
	AP_F4(pos.m_Vector)[2] = 0.0f;
	AP_F4(pos.m_Vector)[3] = 0.0f;
	AP_F4(rot.m_Quaternion)[0] = 0.0f;
	AP_F4(rot.m_Quaternion)[1] = 0.0f;
	AP_F4(rot.m_Quaternion)[2] = 0.0f;
	AP_F4(rot.m_Quaternion)[3] = 1.0f;
	p1->field_0x0 = 1;
	dyInitialise(&p1->m_dynamics, &pos, &rot, p4);
	obUpdateTransMatrix(p1);
	p1->field_0x1d4 = p3;
	p1->field_0x78 = nullptr;
	p1->field_0x4 = 0xffffffffu;
	p1->field_0x74 = nullptr;
	p1->m_dynamics.field_0x144 = 0x8c;
}

// 0x357d78 obSortObjectList
void obSortObjectList(OBlist *p1) {
	// insertion sort of the used items (begin .. used slot) by their object's key (+4, sltu)
	UTallocationStack *as = p1->field_0x8;
	if (as->m_begin == as->m_used.m_item)
		return;
	char **p = as->m_begin + 1;
	if (p == as->m_used.m_item)
		return;
	do {
		char **q = p;
		char **prev = p - 1;
		while (((OBobject *)*q)->field_0x4 < ((OBobject *)*prev)->field_0x4) {
			char *a = *q;
			char *b = *prev;
			*prev = a;
			*q = b;
			q = prev;
			if (q == p1->field_0x8->m_begin)
				break;
			prev = q - 1;
		}
		p++;
	} while (p != p1->field_0x8->m_used.m_item);
}

// 0x357e70 obFreeObject
void obFreeObject(OBobject *p1) {
	UTallocationStack *as = p1->field_0x1d4->field_0x8;
	*as->m_used.m_item = (char *)p1;          // sentinel: the search below always stops
	char **p = as->m_begin;
	while (utASitemContents(p) != (char *)p1)
		p++;
	if (p != as->m_used.m_item) {
		// back to the free slots, then close the gap in the used items
		*as->m_free.m_item = *p;
		_utASdecrementReference(&as->m_free);
		for (char **q = p; q < as->m_used.m_item; q++)
			q[0] = q[1];
		// the iterators at or past the removed slot move back one
		for (unsigned int i = 0; i < utStackMaxItems(as->m_stack); i++) {
			UTasIterator *it = &as->m_iterators[i];
			if (!(it->m_item < p))
				it->m_item = it->m_item - 1;
		}
		_utASdecrementReference(&as->m_used);
	}
}

// 0x357f88 obChangeObjToStatic
void obChangeObjToStatic(OBobject *p1) {
	DYdynamics *d = &p1->m_dynamics;
	d->field_0x30 = 0.0f; d->field_0x34 = 0.0f; d->field_0x38 = 0.0f; d->field_0x3c = 0.0f;
	dyDeriveOrientationChange(d);
	_dyWakeUp(d);
	d->field_0x10 = 0.0f; d->field_0x14 = 0.0f; d->field_0x18 = 0.0f; d->field_0x1c = 0.0f;
	_dyWakeUp(d);
	d->field_0x144 = 0x6e;
	dyUpdateState(d);
	// the inlined obBoundsBuild(p1, 0) switch, on the type dyUpdateState left
	build_bounds(p1, nullptr, false);
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(p1);
	g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectImmuneToCollisions(p1);
}

// 0x3580c0 obEvolveAll
void obEvolveAll(OBlist *p1, OBmultilist *p2, float p3) {
	// jointed bodies first
	for (char **it = p2->field_0x8->m_begin; it != p2->field_0x8->m_used.m_item; it++)
		obMultiForward((OBmulti *)*it, p3);
	// a pending explosion: every object of the list, through an iterator of the allocation stack
	if (0.0f < p1->field_0x20) {
		UTallocationStack *as = p1->field_0x8;
		UTasIterator *it = (UTasIterator *)utStackPopItem(as->m_stack);
		it->m_owner = as;
		it->m_item = as->m_begin;
		while (it->m_item != it->m_owner->m_used.m_item) {
			OBobject *obj = (OBobject *)*it->m_item;
			dyExplode(&obj->m_dynamics, obj, (struct MAv3 *)&p1->field_0x10, p1->field_0x20, p1->field_0x24);
			it->m_item = it->m_item + 1;
		}
		utStackPushItem(it->m_owner->m_stack, (char *)it);
	}
	// PS2: a three-stage pipeline on the scratchpad with interrupts off: object k is DMA'd in (SPR channel
	// 0x1000d400) while object k - 1 is stepped and its model's first primitive DMA'd next to it, and
	// object k - 2 gets its loose bounds from that copy and is DMA'd back (channel 0x1000d000). PC: the
	// objects are stepped in place (the DMA copies are exact), the calls in the PS2 order: step k, bounds k - 1
	FlushCache(0);
	DIntr();
	char **item = p1->field_0x8->m_begin;
	OBobject *prev = nullptr;
	bool prevBounds = false;
	for (;;) {
		OBobject *obj = item != p1->field_0x8->m_used.m_item ? (OBobject *)*item : nullptr;
		bool bounds = false;
		if (obj != nullptr) {
			bool step = true;
			if (obj->field_0x0 == 1 || obj->field_0x1d8 == nullptr) {
				int type = obj->m_dynamics.field_0x144;
				if (type == 0x6e || type == 0xa0) {
					step = false;
				} else if (type == 0x78) {
					_dyCheckSuport(&obj->m_dynamics);
					step = false;
				} else {
					dyForwardDynamics(&obj->m_dynamics, p3);
				}
			}
			if (step) {
				obUpdateTransMatrix(obj);
				PHcollisionModel *model = obj->field_0xc;
				bounds = model != nullptr && model->count > 0;
			}
		}
		if (prevBounds)
			mmBuildLooseBounds(dpl_ptr32<struct PHprimitive>(prev->field_0xc->primitives), (struct MAv3 *)prev->m_boundsMin,
			                   (struct MAv3 *)prev->m_boundsMax, (struct MAm4 *)ob_matrix(prev));
		if (obj == nullptr)
			break;
		prev = obj;
		prevBounds = bounds;
		item++;
	}
	EIntr();
	p1->field_0x24 = -1.0f;
	p1->field_0x20 = -1.0f;
}

// 0x358588 obResolveCollision
bool obResolveCollision(PHbaseObj *p1, PHbaseObj *p2, PHclosestPoints *p3) {
	// restitution boost from the depth: (1 + (10 * -depth)^2), at most 2
	float d = -p3->field_0x30 * 10.0f;
	float d2 = d * d;
	float boost = d2 + 1.0f;
	float friction = p3->field_0x48 * p3->field_0x4c;
	float elasticity = p3->field_0x38 * p3->field_0x3c;
	float eT = (p3->field_0x50 + p3->field_0x54) * 0.5f;
	if (2.0f < boost)
		boost = 2.0f;
	PHengine *eng = g_ThePhysicsEngine;
	const float *g1 = phEngineGravity(eng)->field_0x0;
	const float *g2 = phEngineGravity(eng)->field_0x0;
	float gg[3];
	for (int i = 0; i < 3; i++) gg[i] = vu0_mul(g1[i], g2[i]);
	// the resting speed: 4 * sqrt(0.02 * |g|)
	float rest = __builtin_sqrtf(vu0_add(vu0_add(gg[0], gg[1]), gg[2]));
	rest = rest * 0.02f;
	rest = __builtin_sqrtf(rest);
	rest = rest * 4.0f;
	DYcollisionInput in;
	in.field_0x0 = (struct MAv3 *)&p3->field_0x0;        // contact point on A
	in.field_0x4 = (OBobject *)p1;                       // OBobject is the engine's PHbaseObj
	in.field_0x8 = (int)p3->field_0x40;
	in.field_0xc = p3->field_0x58;
	in.field_0x10 = (struct MAv3 *)&p3->field_0x10;      // contact point on B
	in.field_0x14 = (OBobject *)p2;
	in.field_0x18 = (int)p3->field_0x44;
	in.field_0x1c = (int)p3->field_0x5c;
	struct MAv3 normal;
	memcpy(&normal, &p3->field_0x20, sizeof normal);
	return dyCollision(&in, &normal, p3->field_0x30, friction, elasticity, eT, boost, rest) != 5;
}

// 0x358720 obUpdateTransMatrix
void obUpdateTransMatrix(OBobject *p1) {
	float *m = ob_matrix(p1);            // rows r0 = m[0..3], r1 = m[4..7], r2 = m[8..11], r3 = m[12..15]
	const float *pos = &p1->m_dynamics.field_0x0;
	const float *q = &p1->m_dynamics.field_0x20;
	// identity
	for (int i = 0; i < 16; i++)
		m[i] = 0.0f;
	m[0] = 1.0f; m[5] = 1.0f; m[10] = 1.0f; m[15] = 1.0f;
	float x = q[0], y = q[1], z = q[2], w = q[3];
	float xx = x * x, yy = y * y, zz = z * z;
	float xw = x * w, yw = y * w, zw = z * w;
	// r0 = (-yy, 0, 0, 0), r1 = (0, -xx, 0, 0), r2 = (0, 0, -xx, 0) (VU0 vsub from vf0: 0 - a)
	m[0] = 0.0f - yy; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
	m[5] = 0.0f - xx;
	m[10] = 0.0f - xx;
	m[0] = m[0] - zz;
	m[5] = m[5] - zz;
	m[10] = m[10] - yy;
	m[1] = y * x; m[2] = z * x;
	m[4] = x * y; m[6] = z * y;
	m[8] = x * z; m[9] = y * z;
	m[1] = m[1] + zw;
	m[4] = m[4] - zw;
	m[9] = m[9] - xw;
	m[2] = m[2] - yw;
	m[6] = m[6] + xw;
	m[8] = m[8] + yw;
	for (int i = 0; i < 12; i++)
		m[i] = m[i] + m[i];
	m[0] = m[0] + 1.0f;
	m[12] = 0.0f + pos[0];
	m[13] = 0.0f + pos[1];
	m[14] = 0.0f + pos[2];
	m[5] = m[5] + 1.0f;
	m[10] = m[10] + 1.0f;
	m[15] = 1.0f;
}

// 0x358880 obReInitObjectList
void obReInitObjectList(OBlist *p1) {
	sort_free_items(p1->field_0x8);
}

// 0x358960 obSizeOfObjectList
int obSizeOfObjectList(unsigned int p1, unsigned int p2) {
	// PS2 sizes 0x30, p1 * 0x1e0, 0x28, 8, (p1 + 1) * 4: the PC sizes of the same records (user decision)
	unsigned int list = utMemAlign(sizeof(OBlist));
	unsigned int objects = utMemAlign(p1 * (unsigned int)sizeof(OBobject));
	unsigned int as = utMemAlign(sizeof(UTallocationStack));
	unsigned int stack = utMemAlign(utStackSizeOf(1));
	unsigned int iters = utMemAlign(sizeof(UTasIterator));
	unsigned int items = utMemAlign((p1 + 1) * (unsigned int)sizeof(char *));
	return (int)(list + objects + utMemAlign(as + stack + iters + items));
}

// 0x358a18 obObjectListKill
void obObjectListKill(OBlist *p1) {
	while (p1->field_0x8->m_used.m_index > 0)
		obDestroyObject((OBobject *)*p1->field_0x8->m_begin);
	UTallocationStack *as = p1->field_0x8;
	utMemFree(as->m_block, (char *)as->m_begin);
	utMemFree(as->m_block, (char *)as->m_iterators);
	utStackKill(as->m_stack);
	utMemFree(as->m_block, (char *)as);
	utMemFree(p1->field_0x0, (char *)p1->field_0x4);
	utMemFree(p1->field_0x0, (char *)p1);
}

// 0x358aa8 obSetExplosion
void obSetExplosion(OBlist *p1, struct MAv3 *p2, float p3, float p4) {
	// lq / sq: the 16-byte vector copied as is
	p1->field_0x24 = p4;
	p1->field_0x10 = AP_F4(p2->m_Vector)[0];
	p1->field_0x14 = AP_F4(p2->m_Vector)[1];
	p1->field_0x18 = AP_F4(p2->m_Vector)[2];
	p1->field_0x1c = AP_F4(p2->m_Vector)[3];
	p1->field_0x20 = p3;
}

// 0x358ac0 obWakeUp
void obWakeUp(OBobject *p1) {
	if (p1->m_dynamics.field_0x144 != 0x78)
		return;
	bool multi = p1->field_0x0 != 1 && p1->field_0x1d8 != nullptr;
	if (multi)
		obMultiWakeUp(p1->field_0x1d8->field_0x324);
	else
		_dyWakeUp(&p1->m_dynamics);
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(p1);
	g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectNotImmuneToCollisions(p1);
}

// the inlined allocation of obCheckForFreeObject / obCreateObject: the next free slot (0 when the 'free'
// index reached the item count), its item appended to the used items
static char **take_free_item(UTallocationStack *as) {
	if ((unsigned int)as->m_free.m_index == as->m_maxItems)
		return nullptr;
	_utASincrementReference(&as->m_free);
	char **slot = as->m_free.m_item;
	*as->m_used.m_item = *slot;
	_utASincrementReference(&as->m_used);
	return slot;
}

// 0x358b68 obCheckForFreeObject
bool obCheckForFreeObject(PHengine *p1, OBlist *p2) {
	char **slot = take_free_item(p2->field_0x8);
	if (slot == nullptr)
		return true;
	OBobject *obj = (OBobject *)*slot;
	obj->field_0x1d4 = p2;
	obFreeObject(obj);
	return false;
}

// 0x358bf8 obCreateObject
unsigned int obCreateObject(PHengine *p1, OBlist *p2, struct PHcollisionModel *p3, struct MAv3 *p4, struct MAq *p5, struct MAv3 *p6, OBobject **p7) {
	char **slot = take_free_item(p2->field_0x8);
	if (slot == nullptr)
		return 1;
	OBobject *obj = (OBobject *)*slot;
	obj->field_0x4 = (unsigned int)obHash((char *)p4, 0xc);
	obSortObjectList(p2);
	obj->field_0x1d4 = p2;
	obj->field_0xc = p3;
	obj->field_0x0 = 0;
	obj->field_0x1d8 = nullptr;
	dyInitialise(&obj->m_dynamics, p4, p5, p6);
	obj->field_0x74 = nullptr;
	obj->field_0x78 = nullptr;
	*p7 = obj;
	obUpdateTransMatrix(obj);
	obBoundsBuild(obj, nullptr);
	obj->field_0x7c = 0x1ef;
	obj->field_0x70 = 0;
	if (obj->field_0xc != nullptr) {
		if (phCMGetFlags(obj->field_0xc) & 1)
			obj->field_0x7c &= 0xffffff7fu;
		if (obj->field_0xc != nullptr && (phCMGetFlags(obj->field_0xc) & 2))
			obj->field_0x7c &= 0xfffffffdu;
	}
	return 0;
}

// 0x358d88 obHash
int obHash(char *p1, int p2) {
	unsigned int h = 0;
	while (p2 > 0) {
		h = h + (unsigned int)(int)(signed char)*p1;   // lb: sign-extended byte
		p1++;
		p2--;
		h = h + (h << 10);
		h = h ^ (unsigned int)((int)h >> 6);           // sra
	}
	h = h + (h << 3);
	h = h ^ (unsigned int)((int)h >> 11);
	return (int)(h + (h << 15));
}

// 0x358dd0 obDestroyObject
void obDestroyObject(OBobject *p1) {
	obFreeObject(p1);
}

// 0x358df0 obBoundsBuild
void obBoundsBuild(OBobject *p1, struct PHprimitive *p2) {
	build_bounds(p1, p2, true);
}

// the material callback's data for both sides of a contact: elasticity / friction / eT into the closest points
static void ob_materials(PHclosestPoints *pts, void (*cb)(int, struct PHmaterialData *)) {
	PHmaterialData m = {};
	cb((int)pts->field_0x40, &m);
	pts->field_0x38 = m.elasticity;
	pts->field_0x48 = m.friction;
	pts->field_0x50 = m.eT;
	cb((int)pts->field_0x44, &m);
	pts->field_0x3c = m.elasticity;
	pts->field_0x4c = m.friction;
	pts->field_0x54 = m.eT;
}

// 0x358eb8 obChangeObjToBallistic
void obChangeObjToBallistic(OBobject *p1) {
	p1->m_dynamics.field_0x144 = 0x65;
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(p1);
	g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectNotImmuneToCollisions(p1);
}

// 0x358f18 obChangeObjToAnimated
void obChangeObjToAnimated(OBobject *p1) {
	p1->m_dynamics.field_0x144 = 0xa0;
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(p1);
	g_ThePhysicsEngine->field_0x20c->field_0xc.SetObjectImmuneToCollisions(p1);
}

// 0x358f80 obObjToObjCollision
int obObjToObjCollision(PHbaseObj *p1, PHbaseObj *p2, void (*p3)(int, struct PHmaterialData *), unsigned char p4) {
	PHclosestPoints *pts = nullptr;
	mmCollisionDetection(p1, p2, &pts);
	// +0x34: the contact count (lw / beqz); +0x30: the depth, against 1e-5 (0x3727c5ac)
	if (BITCAST(uint32_t, pts->field_0x34) == 0 || !(BITCAST(float, 0x3727c5acu) < pts->field_0x30))
		return 1;
	PHengine *eng = g_ThePhysicsEngine;
	if (pts->field_0x40 == (unsigned int)eng->field_0x218 || pts->field_0x44 == (unsigned int)eng->field_0x218)
		return 1;
	if (p4 == 0) {
		typedef int (*PreCb)(PHbaseObj *, PHbaseObj *, struct sPHcollisionFrameInfo *);
		PreCb cb = (PreCb)phEnginePreCollisionCallBack(eng);
		if (cb != nullptr)
			cb(p1, p2, nullptr);
		return 1;
	}
	ob_materials(pts, p3);
	return obResolveCollision(p1, p2, pts);
}

// 0x3590b0 obObjectToTerrainCollision
int obObjectToTerrainCollision(OBobject *p1, OBobject *p2, void (*p3)(struct MAv3 *, struct PHterrainData *), void (*p4)(int, struct PHmaterialData *)) {
	if (p3 == nullptr)
		return 6;
	// the collision group table: row p1->field_0x70 (16 words), column 0
	if (g_ThePhysicsEngine->field_0x21c[p1->field_0x70 * 16] == 0)
		return 6;
	if (dyImmuneToCollisions(&p1->m_dynamics) != 0)
		return 6;
	if (p1->field_0xc == nullptr)
		return 6;
	PHclosestPoints pts = {};
	// OBobject is the PS2's PHbaseObj (same object, the physics API's base type)
	if (mmObjectToTerrainCollisionDetection((PHbaseObj *)p1, p3, &pts) != 5)
		return 6;
	ob_materials(&pts, p4);
	return obResolveCollision((PHbaseObj *)p1, (PHbaseObj *)p2, &pts);
}
