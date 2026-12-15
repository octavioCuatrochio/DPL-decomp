// STATUS: PORTED intended: PC sizes (0x353e08 SizeOf: PC record sizes; 0x353ea8 Kill: diffs only in the BPDynamicObject records rewritten by the ticked BPDynamicObjectList::Kill on the PC layout; 0x354108 AddAdditionalOverlapPair: only with a negative random count, the out-of-range slot lands in different PC fields) untested: 0x350dd0 0x353d98 0x354470 (PS2 crashes on null inputs)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPBroadphase.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPBroadphase.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_scratchpad.h"
#include <string.h>

// Helpers for code the PS2 compiler inlined.

static const float FLT_MAX_BITS = 3.40282347e+38f;   // 0x7f7fffff (0x44dd64 / 0x44dd68)

// the collision groups of the object type against statics (words 0 and 3 of its row)
static inline bool collides_with_statics(unsigned int type) {
	unsigned int *row = &BPBroadphase__m_engine->field_0x21c[type * 16u];
	return row[0] != 0 || row[3] != 0;
}

// the grid position of a region's statics (lhu of IndexX / IndexZ); 0xfffd / 0xfffd marks the interiors
static inline unsigned int region_key(BPstatics *st) {
	return (unsigned int)(unsigned short)st->m_IndexX | ((unsigned int)(unsigned short)st->m_IndexZ << 16);
}

static inline void reset_overlaps(BPStaticOverlaps *so) {
	so->m_LastResetRegisterCounter = g_ResetRegisterCounter;
	for (int l = 0; l < 0x10; l++) so->ResetLevel(l);
	so->m_HighestActiveLevel = -1;
}

// BPPairListElementPool: take the first free element onto the used list (0 if none is free)
static BPPairListElement *pool_alloc(BPPairListElementPool *pool) {
	int e = pool->m_FirstFree;
	if (e == -1) return 0;
	int nextFree;
	if (pool->m_Next[e] == e) {
		nextFree = -1;
	} else {
		pool->m_Next[pool->m_Prev[e]] = pool->m_Next[e];
		pool->m_Prev[pool->m_Next[e]] = pool->m_Prev[e];
		nextFree = pool->m_Next[e];
	}
	pool->m_FirstFree = nextFree;
	int used = pool->m_FirstUsed;
	if (used == -1) {
		pool->m_Next[e] = e;
		pool->m_Prev[e] = e;
	} else {
		int after = pool->m_Next[used];
		pool->m_Next[used] = e;
		pool->m_Prev[e] = used;
		pool->m_Next[e] = after;
		pool->m_Prev[after] = e;
	}
	pool->m_FirstUsed = e;
	return &pool->m_ElementPool[e];
}

// ... and give one back to the free list
static void pool_free(BPPairListElementPool *pool, BPPairListElement *elem) {
	int e = (int)(elem - pool->m_ElementPool);
	int nextUsed;
	if (pool->m_Next[e] == e) {
		nextUsed = -1;
	} else {
		pool->m_Next[pool->m_Prev[e]] = pool->m_Next[e];
		pool->m_Prev[pool->m_Next[e]] = pool->m_Prev[e];
		nextUsed = pool->m_Next[e];
	}
	pool->m_FirstUsed = nextUsed;
	int fr = pool->m_FirstFree;
	if (fr == -1) {
		pool->m_Next[e] = e;
		pool->m_Prev[e] = e;
	} else {
		int after = pool->m_Next[fr];
		pool->m_Next[fr] = e;
		pool->m_Prev[e] = fr;
		pool->m_Next[e] = after;
		pool->m_Prev[after] = e;
	}
	pool->m_FirstFree = e;
}

// free the overlap elements from e on, up to the first empty slot
static void free_elements(BPStaticOverlaps *so, int e) {
	BPPairListElementPool *pool = g_pOverlapPairsPool;
	while (e < 0x10 && so->m_OverlapArray.m_Elements[e] != 0) {
		pool_free(pool, so->m_OverlapArray.m_Elements[e]);
		so->m_OverlapArray.m_Elements[e] = 0;
		e++;
	}
}

// the index-th overlap pair of the active levels (allocating its element if it has none): false past the end
static bool overlap_pair_at(BPStaticOverlaps *so, int index, BPObjectPair **out) {
	int h = so->m_HighestActiveLevel;
	if (h == -1 || !(index < so->m_FirstFreeOverlapAtLevel[h])) return false;
	BPPairListElement **slot = &so->m_OverlapArray.m_Elements[index >> 5];
	if (*slot == 0) {
		BPPairListElement *elem = pool_alloc(g_pOverlapPairsPool);
		*slot = elem;
		*out = elem != 0 ? &elem->m_Pairs[index & 31] : 0;
	} else {
		*out = &(*slot)->m_Pairs[index & 31];
	}
	return true;
}

// the order the region's line walk visits the children: nearest quadrant first along the direction
static void set_quad_order(BPRegion *region, const float *dir) {
	int *q = region->m_quadOrder;
	float dx = dir[0], dz = dir[2];
	if (dx < 0.0f) {
		if (dz < 0.0f) {
			q[0] = 3;
			if (-dz < -dx) { q[1] = 1; q[2] = 2; } else { q[1] = 2; q[2] = 1; }
			q[3] = 0;
		} else {
			q[0] = 1;
			if (dz < -dx) { q[1] = 3; q[2] = 0; } else { q[1] = 0; q[2] = 3; }
			q[3] = 2;
		}
	} else {
		if (dz < 0.0f) {
			q[0] = 2;
			if (-dz < dx) { q[1] = 0; q[2] = 3; } else { q[1] = 3; q[2] = 0; }
			q[3] = 1;
		} else {
			q[0] = 0;
			if (dz < dx) { q[1] = 2; q[2] = 1; } else { q[1] = 1; q[2] = 2; }
			q[3] = 3;
		}
	}
}

// the sweep start: the end of the x or z coordinate list nearest to the bounds (false: nothing can overlap)
struct CoordWalk {
	int fwd;
	BPCoord *coord;
	float limit;
	float best;
};

static bool pick_start(BPCoordList *list, float lo, float hi, CoordWalk *w) {
	BPCoord *head = list->m_head;
	if (head == 0) return false;
	float d = hi - head->m_value;
	if (d < w->best) {
		if (d < 0.0f) return false;
		w->best = d;
		w->fwd = 1;
		w->coord = list->m_head;
		w->limit = hi;
	}
	float d2 = list->m_tail->m_value - lo;
	if (!(d2 < w->best)) return true;
	if (d2 < 0.0f) return false;
	w->best = d2;
	w->coord = list->m_tail;
	w->fwd = 0;
	w->limit = lo;
	return true;
}

// does the line (point, direction) cross the x / z rectangle: its corners are not all on one side of it (a
// direction shorter than 0.001 in x and z counts as a hit)
static inline bool line_crosses(float minX, float maxX, float minZ, float maxZ, const float *pt, const float *dir) {
	const float eps = 0.001f;   // 0x3a83126f
	if (fabsf(dir[0]) < eps && fabsf(dir[2]) < eps) return true;
	float px = pt[0], pz = pt[2], dx = dir[0], dz = dir[2];
	float a = dx * (minZ - pz);
	float b = dz * (minX - px);
	bool s1 = 0.0f < b - a;
	float c = dz * (maxX - px);
	if (s1 != (0.0f < c - a)) return true;
	float d = dx * (maxZ - pz);
	if (s1 != (0.0f < b - d)) return true;
	if (s1 != (0.0f < c - d)) return true;
	return false;
}

// shrink the line bounds to point .. point + direction * t
static inline void clip_line_bounds(float *lmin, float *lmax, const float *pt, const float *dir, float t) {
	float hit[3];
	for (int c = 0; c < 3; c++) hit[c] = dir[c] * t + pt[c];   // vmulx.xyz, vadd
	for (int c = 0; c < 3; c++) {
		if (dir[c] < 0.0f) {
			lmin[c] = hit[c];
			lmax[c] = pt[c];
		} else {
			lmin[c] = pt[c];
			lmax[c] = hit[c];
		}
	}
}

// one dynamic object against one line; true when the line is stopped (hit at t <= 0)
static bool line_vs_object(BPDynamicObject *rec, PHLineCollisionParameters *params, PHLineCollisionResult *res,
                           float *mn, float *mx, float p5) {
	if (!(rec->m_coords[0]->m_value <= mx[0])) return false;
	if (!(rec->m_coords[2]->m_value <= mx[2])) return false;
	if (!(mn[0] <= rec->m_coords[1]->m_value)) return false;
	if (!(mn[2] <= rec->m_coords[3]->m_value)) return false;
	const float *pt = AP_F4(params->point.m_Vector);
	const float *dir = AP_F4(params->direction.m_Vector);
	if (!line_crosses(rec->m_coords[0]->m_value, rec->m_coords[1]->m_value, rec->m_coords[2]->m_value,
	                  rec->m_coords[3]->m_value, pt, dir))
		return false;
	OBobject *obj = rec->m_object;
	PHcollisionModel *model = obj->field_0xc;
	if (model == 0) return false;
	if (obj == params->exclude) return false;
	if ((obj->field_0x7c & params->lineCheck) == 0) return false;
	int material;
	struct MAv3 normal;
	float t = mmLineSegmentIntercept(model, (struct MAm4 *)&obj->field_0x10, &params->point, &params->direction,
	                                 res->intercept, &material, &normal, p5);
	if (!(t < res->intercept)) return false;
	res->intercept = t;
	res->hitObj = rec->m_object;
	res->material = material;
	res->normal = normal;
	res->result = 2;
	res->hitStatic = 0;
	res->model = rec->m_object->field_0xc;
	res->imodelPrimitive = (PHint)mmLineSegmentGetLastInterceptModel();
	if (res->intercept < res->water_intercept) res->water_intercept = -1.0f;
	if (t <= 0.0f) return true;
	clip_line_bounds(mn, mx, pt, dir, t);
	return false;
}

// the safe area of a level: the bounds rounded out to the node grid of that size
static void safe_area(SafeArea *sa, const float *mn, const float *mx, float size, float x0, float z0) {
	int ia = (int)((mx[0] - x0) / size + 1.5f);
	int ib = (int)((mx[2] - z0) / size + 1.5f);
	int ic = (int)((mn[0] - x0) / size - 0.5f);
	int id = (int)((mn[2] - z0) / size - 0.5f);
	sa->m_MaxX = ((float)ia - 0.5f) * size + x0;
	sa->m_MaxZ = ((float)ib - 0.5f) * size + z0;
	sa->m_MinX = ((float)ic + 0.5f) * size + x0;
	sa->m_MinZ = ((float)id + 0.5f) * size + z0;
}

// 0x350dd0 BPBroadphase::InitialiseInPlace
void BPBroadphase::InitialiseInPlace(UTmemoryBlock *p1, PHengine *p2, unsigned int p3) {
	BPBroadphase__m_engine = p2;
	m_block = p1;
	field_0x32a8 = -1.0f;
	field_0x32ac = 2.0f;
	m_numRegions = p3;
	field_0x32a0 = 0;
	field_0x32a4 = -1.0f;
	m_numStaticPairs = 0;
	m_pairPhase = 0;
	m_pairObject = 0;
	for (int i = 31; i >= 0; i--) m_modelLists[i] = 0;
	// PC: the regions are PC-sized BPRegion records (PS2: 0x1e0 each)
	utMemAllocate(m_block, p3 * (unsigned int)sizeof(BPRegion), (char **)&m_regions);
	for (unsigned int i = 0; i < m_numRegions; i++) m_regions[i].Initialise();
	field_0xc.InitialiseInPlace(m_block, this);
	// PC: sizeof(CObjectCache) (PS2: 0x64e8)
	utMemAllocate(m_block, utMemAlign((unsigned int)sizeof(CObjectCache)), (char **)&m_objectCache);
	CObjectCache *cache = m_objectCache;
	cache->m_useAlt = 0;
	static const float kIdentity[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
	for (int r = 0; r < 0xc3; r++) {
		PHbaseObj *rec = &cache->m_objects[r];
		rec->field_0xc = 0;
		memcpy(&rec->field_0x10, kIdentity, sizeof(kIdentity));   // the transform, 0x10..0x4f
		phObjectPreCollisionCallBackDataSet(rec, 0);
		phObjectPostCollisionCallBackDataSet(rec, 0);
		rec->field_0x4 = 0;
		rec->field_0x0 = 1;
		rec->field_0x7c = 0x1ef;
		rec->field_0x70 = 0;
		rec->field_0x8 = 0;
	}
	for (int i = 0xc1; i >= 0; i--) cache->m_keys[i] = -1;
	cache->m_flagsA.m_words = cache->m_wordsA;
	cache->m_usedA = &cache->m_flagsA;
	cache->m_flagsA.m_numBits = 0xc3;
	cache->m_flagsA.clearall();
	cache->m_usedB = &cache->m_flagsB;
	cache->m_flagsB.m_words = cache->m_wordsB;
	cache->m_flagsB.m_numBits = 0xc2;
	cache->m_flagsB.clearall();
#ifdef DPL_PC_BUILD
	// PC: the records are PC-sized PHbaseObj (PS2 0x80-byte records: 98 fit at scratchpad 0x400..0x3500), so the
	// alternate copy of bank 0 + the overflow record gets its own buffer (maininterface.cpp copies 98 records)
	alignas(16) static PHbaseObj s_pcAltObjects[0x62];
	cache->m_altObjects = s_pcAltObjects;
#else
	cache->m_altObjects = (PHbaseObj *)PS2_SPR(0x400);   // PS2 0x70000400
#endif
	g_theObjectCache = m_objectCache;
	BPPairListElementPool *pool = &m_pairPool;
	pool->m_FirstUsed = -1;
	pool->m_FirstFree = 0;
	for (int i = 0; i < 0x80; i++) {
		pool->m_Prev[i] = i - 1;
		pool->m_Next[i] = i + 1;
	}
	pool->m_Prev[0] = 0x7f;
	pool->m_Next[0x7f] = 0;
	g_pOverlapPairsPool = pool;
	// PC: 2000 PC-sized pairs (PS2: 0x7d00)
	utMemAllocate(m_block, 0x7d0 * (unsigned int)sizeof(BPObjectPair), (char **)&m_staticPairs);
}

// 0x3511f8 BPBroadphase::UpdateAllCollisionDecisions
void BPBroadphase::UpdateAllCollisionDecisions() {
	m_numStaticPairs = 0;
	m_numAdditionalPairs = 0;
	for (BPDynamicObject *d = field_0xc.field_0x8.m_activeHead; d != 0; d = d->m_next) {
		OBobject *obj = d->m_object;
		int kind = obj->m_dynamics.field_0x144;
		if ((kind == 0x65 || kind == 0x96) && obj->field_0xc != 0) {
			struct MAv3 mn, mx;
			memcpy(&mx, obj->m_boundsMax, sizeof(mx));
			memcpy(&mn, d->m_object->m_boundsMin, sizeof(mn));
			UpdateStaticCollisions((PHbaseObj *)d->m_object, &mn, &mx, d->m_staticOverlaps, (EPhysicsObjectTypes)7, 0);
			AddStaticInteriorCollisions((PHbaseObj *)d->m_object, &mn, &mx, (EPhysicsObjectTypes)7);
		} else {
			BPStaticOverlaps *so = d->m_staticOverlaps;
			if (so->m_HighestActiveLevel >= 0) reset_overlaps(so);
		}
	}
	field_0xc.UpdateAllCollisionDecisions();
}

// 0x351340 BPBroadphase::GetNextPairInternal
unsigned int BPBroadphase::GetNextPairInternal(struct BPObjectPair **p1) {
	switch (m_pairPhase) {
	case 1:
		// the static pairs found by the region walk
		if (m_pairIndex != m_numStaticPairs) {
			*p1 = &m_staticPairs[m_pairIndex];
			m_pairIndex = m_pairIndex + 1;
			return 1;
		}
		m_pairPhase = 2;
		m_pairObject = field_0xc.field_0x8.m_activeHead;
		m_pairIndex = 0;
		/* fall through */
	case 2:
		// the static overlaps of each dynamic object
		while (m_pairObject != 0) {
			if (overlap_pair_at(m_pairObject->m_staticOverlaps, m_pairIndex, p1)) {
				m_pairIndex = m_pairIndex + 1;
				return 1;
			}
			m_pairIndex = 0;
			m_pairObject = m_pairObject->m_next;
		}
		m_pairPhase = 3;
		m_pairObject = field_0xc.field_0x8.m_activeHead;
		m_pairIndex = 0;
		/* fall through */
	case 3:
		while (m_pairObject != 0) {
			m_pairIndex = 0;
			m_pairObject = m_pairObject->m_next;
		}
		field_0xc.m_overlapTable.m_iterator = field_0xc.m_overlapTable.m_usedHead;
		if (field_0xc.m_overlapTable.GetNextPair(p1) & 0xff) {
			m_pairIndex = 0;
			m_pairPhase = 4;
			return 1;
		}
		if (m_numAdditionalPairs > 0) {
			m_pairIndex = 0;
			m_pairPhase = 5;
			*p1 = &m_additionalPairs[0];
			m_pairIndex = m_pairIndex + 1;
			return 1;
		}
		break;
	case 4:
		if (field_0xc.m_overlapTable.GetNextPair(p1) & 0xff) return 1;
		m_pairIndex = 0;
		m_pairPhase = 5;
		/* fall through */
	case 5:
		if (m_pairIndex < m_numAdditionalPairs) {
			*p1 = &m_additionalPairs[m_pairIndex];
			m_pairIndex = m_pairIndex + 1;
			return 1;
		}
		m_pairIndex = 0;
		break;
	default:
		break;
	}
	m_pairPhase = 0;
	*p1 = 0;
	return 0;
}

// 0x351668 BPBroadphase::LineInterceptCheck
void BPBroadphase::LineInterceptCheck(struct PHLineCollisionParameters *p1, struct PHLineCollisionResult *p2, struct MAv3 *p3, struct MAv3 *p4, float p5) {
	for (unsigned int i = 0; i < m_numRegions; i++) {
		BPRegion *region = &m_regions[i];
		if (region->m_statics == 0) continue;
		set_quad_order(region, AP_F4(p1->direction.m_Vector));
		region->m_lineParams = p1;
		region->m_lineResult = p2;
		memcpy(region->m_lineMin[0], p3, 16);
		memcpy(region->m_lineMax[0], p4, 16);
		if (region->LineInterceptThisAndKids(dpl_ptr32<BPNode>(region->m_statics->_anon0.m_pStaticsQuadTree), p5) & 0xff) return;
	}
	float *mn = AP_F4(p3->m_Vector);
	float *mx = AP_F4(p4->m_Vector);
	CoordWalk w;
	w.best = FLT_MAX_BITS;
	w.fwd = 0;
	w.coord = 0;
	w.limit = 0.0f;
	if (!pick_start(&field_0xc.m_xCoords, mn[0], mx[0], &w)) return;
	if (!pick_start(&field_0xc.m_zCoords, mn[2], mx[2], &w)) return;
	BPDynamicObject *objects = field_0xc.field_0x8.m_objects;
	BPCoord *c = w.coord;
	if (w.fwd) {
		// up the list from the low end: the objects' min coordinates
		if (c == 0 || !(c->m_value < w.limit)) return;
		for (;;) {
			if (!(c->m_kind & 1) && line_vs_object(&objects[c->m_object], p1, p2, mn, mx, p5)) return;
			c = c->m_next;
			if (c == 0 || !(c->m_value < w.limit)) return;
		}
	} else {
		// down the list from the high end: the max coordinates
		if (c == 0 || !(w.limit < c->m_value)) return;
		for (;;) {
			if ((c->m_kind & 1) && line_vs_object(&objects[c->m_object], p1, p2, mn, mx, p5)) return;
			c = c->m_prev;
			if (c == 0 || !(w.limit < c->m_value)) return;
		}
	}
}

// 0x3520e0 BPBroadphase::LineInterceptCheckMultiple
void BPBroadphase::LineInterceptCheckMultiple(struct PHLineCollisionParameters *p1, struct PHLineCollisionResult *p2, struct MAv3 *p3, struct MAv3 *p4, int p5) {
	unsigned char regionLive[16];
	for (unsigned int r = 0; r < m_numRegions; r++) {
		BPRegion *region = &m_regions[r];
		if (region->m_statics == 0) continue;
		region->m_lineParams = p1;
		region->m_numLines = p5;
		region->m_lineResult = p2;
		for (int i = 0; i < p5; i++) {
			memcpy(region->m_lineMin[i], &p3[i], 16);
			memcpy(region->m_lineMax[i], &p4[i], 16);
			regionLive[i] = 1;
		}
		set_quad_order(region, AP_F4(p1->direction.m_Vector));
		region->LineInterceptThisAndKidsMultiple(dpl_ptr32<BPNode>(region->m_statics->_anon0.m_pStaticsQuadTree), regionLive);
	}
	// the union of the line bounds (x / z)
	float bmin[4], bmax[4];
	memcpy(bmin, &p3[0], 16);
	memcpy(bmax, &p4[0], 16);
	unsigned char live[16];
	for (int i = 0; i < p5; i++) {
		live[i] = 1;
		const float *a = AP_F4(p3[i].m_Vector);
		const float *b = AP_F4(p4[i].m_Vector);
		if (a[0] < bmin[0]) bmin[0] = a[0];
		if (a[2] < bmin[2]) bmin[2] = a[2];
		if (bmax[0] < b[0]) bmax[0] = b[0];
		if (bmax[2] < b[2]) bmax[2] = b[2];
	}
	CoordWalk w;
	w.best = FLT_MAX_BITS;
	w.fwd = 0;
	w.coord = 0;
	w.limit = 0.0f;
	if (!pick_start(&field_0xc.m_xCoords, bmin[0], bmax[0], &w)) return;
	if (!pick_start(&field_0xc.m_zCoords, bmin[2], bmax[2], &w)) return;
	BPCoord *c = w.coord;
	if (w.fwd) {
		if (c == 0 || !(c->m_value < w.limit)) return;
		for (;;) {
			if (!(c->m_kind & 1)) {
				for (int i = 0; i < p5; i++) {
					if (live[i] == 0) continue;
					BPDynamicObject *rec = &field_0xc.field_0x8.m_objects[c->m_object];
					if (line_vs_object(rec, &p1[i], &p2[i], AP_F4(p3[i].m_Vector), AP_F4(p4[i].m_Vector), 0.0f)) live[i] = 0;
				}
			}
			c = c->m_next;
			if (c == 0 || !(c->m_value < w.limit)) return;
		}
	} else {
		if (c == 0 || !(w.limit < c->m_value)) return;
		for (;;) {
			if (c->m_kind & 1) {
				for (int i = 0; i < p5; i++) {
					if (live[i] == 0) continue;
					BPDynamicObject *rec = &field_0xc.field_0x8.m_objects[c->m_object];
					if (line_vs_object(rec, &p1[i], &p2[i], AP_F4(p3[i].m_Vector), AP_F4(p4[i].m_Vector), 0.0f)) live[i] = 0;
				}
			}
			c = c->m_prev;
			if (c == 0 || !(w.limit < c->m_value)) return;
		}
	}
}

// 0x352d18 BPBroadphase::GetNextSOCLPair
unsigned int BPBroadphase::GetNextSOCLPair(struct BPObjectPair **p1, struct BPStaticOverlaps *p2, struct BPStaticOverlaps *p3) {
	switch (m_pairPhase) {
	case 1:
		if (m_pairIndex != m_numStaticPairs) {
			*p1 = &m_staticPairs[m_pairIndex];
			m_pairIndex = m_pairIndex + 1;
			return 1;
		}
		m_pairPhase = 2;
		m_pairIndex = 0;
		/* fall through */
	case 2:
		if (p2 != 0 && overlap_pair_at(p2, m_pairIndex, p1)) {
			m_pairIndex = m_pairIndex + 1;
			return 1;
		}
		m_pairIndex = 0;
		m_pairPhase = 3;
		/* fall through */
	case 3:
		if (p3 != 0 && overlap_pair_at(p3, m_pairIndex, p1)) {
			m_pairIndex = m_pairIndex + 1;
			return 1;
		}
		field_0xc.m_soclIndex = 0;
		if (field_0xc.GetNextSOCLPair(p1) & 0xff) {
			m_pairIndex = 0;
			m_pairPhase = 4;
			return 1;
		}
		break;
	case 4:
		// BPDynamics::GetNextSOCLPair, inlined
		if (field_0xc.m_soclIndex < field_0xc.m_soclCount) {
			*p1 = &field_0xc.m_soclPairs[field_0xc.m_soclIndex];
			field_0xc.m_soclIndex = field_0xc.m_soclIndex + 1;
			return 1;
		}
		*p1 = 0;
		break;
	default:
		break;
	}
	m_pairPhase = 0;
	*p1 = 0;
	return 0;
}

// 0x353130 BPBroadphase::AddStaticInteriorCollisions
void BPBroadphase::AddStaticInteriorCollisions(PHbaseObj *p1, struct MAv3 *p2, struct MAv3 *p3, EPhysicsObjectTypes p4) {
	if (p1 != 0) {
		if (p1->field_0xc == 0) return;
		if (!collides_with_statics(p1->field_0x70)) return;
	}
	for (unsigned int i = 0; i < m_numRegions; i++) {
		BPRegion *region = &m_regions[i];
		BPstatics *st = region->m_statics;
		if (st == 0) continue;
		if (region_key(st) != 0xfffdfffdu) continue;   // interiors only
		region->m_object = p1;
		memcpy(region->m_objMin, p2, 16);
		region->m_typeMask = (unsigned int)p4;
		memcpy(region->m_objMax, p3, 16);
		region->ObjectCollisionCheckThisAndKids(dpl_ptr32<BPNode>(st->_anon0.m_pStaticsQuadTree));
	}
}

// 0x353268 BPBroadphase::UpdateStaticCollisions
void BPBroadphase::UpdateStaticCollisions(PHbaseObj *p1, struct MAv3 *p2, struct MAv3 *p3, struct BPStaticOverlaps *p4, EPhysicsObjectTypes p5, int p6) {
	BPStaticOverlaps *so = p4;
	const float *mn = AP_F4(p2->m_Vector);
	const float *mx = AP_F4(p3->m_Vector);
	if (p1->field_0xc == 0 || !collides_with_statics(p1->field_0x70)) {
		so->m_HighestActiveLevel = -1;
		so->m_FirstFreeOverlapAtLevel[0] = 0;
		so->m_FirstFreeNodeAtLevel[0] = 0;
		so->m_LowestParentAtThisLevel[0] = 0;
		free_elements(so, 0);
		return;
	}
	if (g_ResetRegisterCounter != so->m_LastResetRegisterCounter) {
		so->m_LastResetRegisterCounter = g_ResetRegisterCounter;
		for (int l = 0; l < 0x10; l++) so->ResetLevel(l);
		so->m_HighestActiveLevel = -1;
	}
	// the deepest level whose safe area still holds the bounds: restart below its lowest parent
	int h = so->m_HighestActiveLevel;
	int start = 0;
	for (int l = h; l >= 0; l--) {
		SafeArea *sa = &so->SafeAreaAtLevel[l];
		bool outside = mn[0] < sa->m_MinX || mn[2] < sa->m_MinZ || sa->m_MaxX < mx[0] || sa->m_MaxZ < mx[2];
		if (outside) continue;
		start = h + 1;
		for (int j = l + 1; j <= h; j++) {
			int v = so->m_LowestParentAtThisLevel[j];
			if (v + 1 < start) {
				start = v + 1;
				j = v;
			}
		}
		break;
	}
	if (start > 0 && h < start) return;
	BPNodeStore store;
	store.m_head = 0;
	store.m_tail = 0;
	store.m_nodes = store.m_store;
	float size = field_0x32ac;
	float x0 = field_0x32a4;
	float z0 = field_0x32a8;
	if (p6 != 0) {
		size = field_0x32b8;
		x0 = field_0x32b0;
		z0 = field_0x32b4;
	}
	if (start == 0) {
		so->m_HighestActiveLevel = -1;
		so->m_FirstFreeOverlapAtLevel[0] = 0;
		so->m_FirstFreeNodeAtLevel[0] = 0;
		so->m_LowestParentAtThisLevel[0] = 0;
		free_elements(so, 0);
		int total = 0;
		for (unsigned int i = 0; i < m_numRegions; i++) {
			BPRegion *region = &m_regions[i];
			BPstatics *st = region->m_statics;
			if (st == 0) continue;
			bool interior = region_key(st) == 0xfffdfffdu;
			if (interior ? p6 == 0 : p6 != 0) continue;
			total += region->AddOverlapNodeChildren(-1, 0, p1, p2, p3, so, &store, p5);
		}
		if (total == 0) return;
		start = 1;
		safe_area(&so->SafeAreaAtLevel[0], mn, mx, size, x0, z0);
	}
	int keepGoing = 1;
	for (int k = start; k > 0; k--) size = size * 0.5f;
	int level = start;
	do {
		int added = 0;
		so->m_HighestActiveLevel = level;
		int prev;
		if (level == 0) {
			so->m_FirstFreeOverlapAtLevel[0] = 0;
			prev = -1;
			so->m_FirstFreeNodeAtLevel[0] = 0;
			so->m_LowestParentAtThisLevel[0] = 0;
			so->m_HighestActiveLevel = -1;
		} else {
			prev = level - 1;
			so->m_FirstFreeOverlapAtLevel[level] = so->m_FirstFreeOverlapAtLevel[prev];
			so->m_FirstFreeNodeAtLevel[level] = so->m_FirstFreeNodeAtLevel[prev];
			so->m_LowestParentAtThisLevel[level] = prev;
		}
		int next = level + 1;
		int n = so->m_FirstFreeOverlapAtLevel[level];
		free_elements(so, (n >> 5) + ((n & 31) != 0 ? 1 : 0));
		// expand the nodes the previous level kept (PS2 reads m_FirstFreeNodeAtLevel[-2] at level 0, then runs
		// no iteration: its loop limit is 0)
		int ni = 0;
		if (prev > 0) ni = so->m_FirstFreeNodeAtLevel[level - 2];
		for (;;) {
			int lim = level != 0 ? so->m_FirstFreeNodeAtLevel[prev] : 0;
			if (!(ni < lim)) break;
			BPOverlapNode *node = &so->m_NodeArray[ni];
			added += node->m_Region->AddOverlapNodeChildren(node->m_Index, level, p1, p2, p3, so, &store, p5);
			ni++;
		}
		// and the deeper nodes queued in the store
		int cnt = store.m_tail - store.m_head;
		if (cnt < 0) cnt += 0x20;
		for (int k = 0; k < cnt; k++) {
			added++;
			int idx = store.m_head + k;
			if (!(idx < 0x20)) idx -= 0x20;
			int *ff = &so->m_FirstFreeNodeAtLevel[level];
			so->m_NodeArray[*ff] = store.m_nodes[idx];
			*ff = *ff + 1;
		}
		while ((store.m_head == store.m_tail ? -1 : store.m_level[store.m_head]) == next) {
			store.m_head = store.increment(store.m_head);
		}
		if (added == 0) {
			int v = store.m_head == store.m_tail ? -1 : store.m_level[store.m_head];
			if (v == -1) keepGoing = 0;
		}
		SafeArea *sa = &so->SafeAreaAtLevel[level];
		safe_area(sa, mn, mx, size, x0, z0);
		if (level > 0) {
			SafeArea *up = &so->SafeAreaAtLevel[level - 1];
			if (up->m_MaxX < sa->m_MaxX) sa->m_MaxX = up->m_MaxX;
			if (up->m_MaxZ < sa->m_MaxZ) sa->m_MaxZ = up->m_MaxZ;
			if (sa->m_MinX < up->m_MinX) sa->m_MinX = up->m_MinX;
			if (sa->m_MinZ < up->m_MinZ) sa->m_MinZ = up->m_MinZ;
		}
		size = size * 0.5f;
		level = next;
	} while (keepGoing != 0);
}

// 0x353d98 bpBroadPhaseCreate
unsigned int bpBroadPhaseCreate(UTmemoryBlock *p1, PHengine *p2, unsigned int p3, BPBroadphase **p4) {
	// PC: sizeof(BPBroadphase) (PS2: 0x13800)
	utMemAllocate(p1, (unsigned int)sizeof(BPBroadphase), (char **)p4);
	(*p4)->InitialiseInPlace(p1, p2, p3);
	return 2;
}

// 0x353e08 BPBroadphase::SizeOf
int BPBroadphase::SizeOf(unsigned int p1, unsigned int p2) {
	// PC sizes (PS2: 0x13800, n * 0x1e0, 0x7d00, 0x64e8)
	unsigned int a = utMemAlign((unsigned int)sizeof(BPBroadphase));
	unsigned int b = utMemAlign(p1 * (unsigned int)sizeof(BPRegion));
	unsigned int c = utMemAlign((unsigned int)BPDynamics::SizeOf(p2));
	unsigned int d = utMemAlign(0x7d0 * (unsigned int)sizeof(BPObjectPair));
	unsigned int e = utMemAlign(utMemAlign((unsigned int)sizeof(CObjectCache)));
	return (int)(a + b + c + d + e);
}

// 0x353ea8 BPBroadphase::Kill
void BPBroadphase::Kill() {
	utMemFree(m_block, (char *)m_staticPairs);
	m_staticPairs = 0;
	utMemFree(m_block, (char *)m_objectCache);
	m_objectCache = 0;
	field_0xc.Kill();
	utMemFree(m_block, (char *)m_regions);
	m_regions = 0;
	utMemFree(m_block, (char *)this);
	g_theObjectCache = 0;
}

// 0x353f18 BPBroadphase::DeleteRegion
unsigned int BPBroadphase::DeleteRegion(struct BPstatics *p1) {
	for (unsigned int i = 0; i < m_numRegions; i++) {
		BPRegion *region = &m_regions[i];
		if (region->m_statics == p1) {
			g_ResetRegisterCounter = g_ResetRegisterCounter + 1;
			region->m_statics = 0;
			return 2;
		}
	}
	return 1;
}

// 0x353f78 BPBroadphase::RegisterModelList
unsigned int BPBroadphase::RegisterModelList(MMmodelList *p1, unsigned int p2) {
	m_modelLists[p2] = p1;
	return 2;
}

// 0x353f90 BPBroadphase::UnregisterModelList
unsigned int BPBroadphase::UnregisterModelList(MMmodelList *p1, unsigned int p2) {
	(void)p1;
	m_modelLists[p2] = 0;
	return 2;
}

// 0x353fa8 BPBroadphase::ResetStaticOverlaps
void BPBroadphase::ResetStaticOverlaps(OBobject *p1) {
	for (BPDynamicObject *d = field_0xc.field_0x8.m_activeHead; d != 0; d = d->m_next) {
		if (d->m_object == p1) reset_overlaps(d->m_staticOverlaps);
	}
}

// 0x354050 BPBroadphase::SynchroniseDynamicCollisions
void BPBroadphase::SynchroniseDynamicCollisions() {
	field_0xc.UpdateAllCollisionDecisions();
}

// 0x354070 BPBroadphase::GetFirstPair
void BPBroadphase::GetFirstPair(struct BPObjectPair **p1) {
	*p1 = 0;
	m_pairPhase = 1;
	m_pairIndex = 0;
	GetNextPair(p1);
}

// 0x3540a0 BPBroadphase::GetNextPair
unsigned int BPBroadphase::GetNextPair(struct BPObjectPair **p1) {
	while (GetNextPairInternal(p1) != 0) {
		BPObjectPair *pair = *p1;
		unsigned short delay = pair->m_collision_delay;
		if (delay == 0) return 1;
		pair->m_collision_delay = (unsigned short)(delay - 1);
	}
	return 0;
}

// 0x354108 BPBroadphase::AddAdditionalOverlapPair
void BPBroadphase::AddAdditionalOverlapPair(struct BPObjectPair &p1) {
	if (m_numAdditionalPairs < 10) {
		m_additionalPairs[m_numAdditionalPairs] = p1;
		m_numAdditionalPairs = m_numAdditionalPairs + 1;
	}
}

// 0x354150 BPBroadphase::RemoveFromAdditionalOverlaps
void BPBroadphase::RemoveFromAdditionalOverlaps(PHbaseObj *p1) {
	int i = m_pairPhase == 5 ? m_pairIndex : 0;
	for (; i < m_numAdditionalPairs; i++) {
		BPObjectPair *pair = &m_additionalPairs[i];
		if (pair->m_objA == p1 || GetObjectB(pair) == p1) {
			// PS2 quirk: i still advances, so the pair moved into slot i is not looked at
			memmove(pair, pair + 1, (size_t)(m_numAdditionalPairs - 1 - i) * sizeof(BPObjectPair));
			m_numAdditionalPairs = m_numAdditionalPairs - 1;
		}
	}
}

// 0x354228 BPBroadphase::GetSingleObjectCollisionList
void BPBroadphase::GetSingleObjectCollisionList(PHbaseObj *p1, EPhysicsObjectTypes p2, struct MAv3 *p3, struct MAv3 *p4, struct BPStaticOverlaps *p5, struct BPStaticOverlaps *p6, bool p7) {
	unsigned int types = (unsigned int)p2;
	m_numStaticPairs = 0;
	if ((types & 1) || (types & 2)) {
		if (p5 == 0) {
			AddStaticCollisions(0, p3, p4, p2);
		} else {
			if (!p7) UpdateStaticCollisions(p1, p3, p4, p5, p2, 0);
			if (p6 == 0) {
				AddStaticInteriorCollisions(p1, p3, p4, (EPhysicsObjectTypes)7);
			} else if (!p7) {
				UpdateStaticCollisions(p1, p3, p4, p6, p2, 1);
			}
		}
	} else {
		if (p5 != 0) reset_overlaps(p5);
		if (p6 != 0) reset_overlaps(p6);
	}
	field_0xc.m_soclCount = 0;
	if (types & 4) field_0xc.GetSingleObjectCollisionList(p3, p4);
}

// 0x3543f8 BPBroadphase::GetFirstSOCLPair
void BPBroadphase::GetFirstSOCLPair(struct BPObjectPair **p1, struct BPStaticOverlaps *p2, struct BPStaticOverlaps *p3) {
	*p1 = 0;
	m_pairPhase = 1;
	m_pairIndex = 0;
	GetNextSOCLPair(p1, p2, p3);
}

// 0x354428 BPBroadphase::GetObjectB
PHbaseObj *BPBroadphase::GetObjectB(struct BPObjectPair *p1) {
	unsigned int flags = p1->m_pairFlags;
	if ((flags & 3) == 2) {
		return m_objectCache->GetObject(p1->_anon4.m_objB_static, p1->m_region, this, (flags >> 2) & 1);
	}
	return p1->_anon4.m_objB;
}

// 0x354470 BPBroadphase::GetExportedInstanceObjectB
struct static_inst__Instance *BPBroadphase::GetExportedInstanceObjectB(struct BPObjectPair *p1) {
	return &dpl_ptr32<static_inst__Instance>(p1->m_region->m_instanceState->m_instance_data->m_instances)[p1->_anon4.m_objB_static->m_graphic_instance_ref];
}

// 0x354498 BPBroadphase::GetCollisionModel
struct PHcollisionModel *BPBroadphase::GetCollisionModel(struct PHmodelReference p1) {
	MMmodelList *list = m_modelLists[(p1.data & 0xf800) >> 11];
	if (list == 0) return 0;
	return phGetModel(list, p1.data & 0x7ff);
}

// 0x3544d8 BPBroadphase::AddStaticCollisions
void BPBroadphase::AddStaticCollisions(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3, EPhysicsObjectTypes p4) {
	if (p1 != 0) {
		if (p1->field_0xc == 0) return;
		if (!collides_with_statics((unsigned int)p1->field_0x70)) return;
	}
	for (unsigned int i = 0; i < m_numRegions; i++) {
		BPRegion *region = &m_regions[i];
		BPstatics *st = region->m_statics;
		if (st == 0) continue;
		region->m_object = (PHbaseObj *)p1;
		memcpy(region->m_objMin, p2, 16);
		region->m_typeMask = (unsigned int)p4;
		memcpy(region->m_objMax, p3, 16);
		region->ObjectCollisionCheckThisAndKids(dpl_ptr32<BPNode>(st->_anon0.m_pStaticsQuadTree));
	}
}

// BPBroadphase::CreateRegion (PS2 0x3510d8; no skeleton marker): set the grid origin / node size from the statics
// (the interiors keep their own set), then take the first free region
BPRegion *BPBroadphase::CreateRegion(struct BPstatics *p1, struct InstanceState *p2) {
	if (p1->m_WorldEdgeLength != 1) {
		float rs = p1->m_RegionSize;
		float origin = -(rs * 0.5f) * (float)p1->m_WorldEdgeLength - rs;
		field_0x32a4 = origin;
		field_0x32a8 = origin;
		field_0x32ac = p1->m_RegionSize;
	} else if (region_key(p1) == 0xfffdfffdu) {
		float rs = p1->m_RegionSize;
		field_0x32b8 = rs;
		float margin = rs * 10.0f;
		field_0x32b0 = p1->m_MinX - margin;
		field_0x32b4 = p1->m_MinZ - margin;
	}
	for (unsigned int i = 0; i < m_numRegions; i++) {
		if (m_regions[i].m_statics == 0) {
			g_ResetRegisterCounter = g_ResetRegisterCounter + 1;
			m_regions[i].InitialiseAs(p1, p2, this);
			return &m_regions[i];
		}
	}
	return 0;
}
