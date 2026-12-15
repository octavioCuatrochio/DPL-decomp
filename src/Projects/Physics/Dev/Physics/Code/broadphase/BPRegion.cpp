// STATUS: PORTED untested: 0x357130(PS2 crashes: random node index) 0x3575d0(PS2 crashes: random node index) | untested asm-reviewed line by line 2026-12-12
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPRegion.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPRegion.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// Shared by the region walks (inlined on the PS2).

// world-space bounds of a quad-tree node, half a node of margin on every side
struct NodeRect {
	float minX, maxX, minZ, maxZ;
};

static inline NodeRect node_rect(BPstatics *statics, BPNode *node) {
	NodeRect r;
	float size = statics->m_RegionSize / (float)(1 << (node->m_level & 31));
	r.minX = ((float)(int)node->m_indexX - 0.5f) * size + statics->m_MinX;
	r.maxX = ((float)(int)(node->m_indexX + 1) + 0.5f) * size + statics->m_MinX;
	r.minZ = ((float)(int)node->m_indexZ - 0.5f) * size + statics->m_MinZ;
	r.maxZ = ((float)(int)(node->m_indexZ + 1) + 0.5f) * size + statics->m_MinZ;
	return r;
}

// min.x <= maxX, min.z <= maxZ, ... (c.ole.s: false on NaN)
static inline bool rect_overlaps(const NodeRect &r, const float *mn, const float *mx) {
	return r.minX <= mx[0] && r.minZ <= mx[2] && mn[0] <= r.maxX && mn[2] <= r.maxZ;
}

// does the line (point, direction) cross the node rectangle in x / z: the four corners are not all on the same
// side of it (a direction shorter than 0.001 in both x and z counts as a hit)
static inline bool line_crosses(const NodeRect &r, const float *pt, const float *dir) {
	const float eps = 0.001f;   // 0x3a83126f
	if (fabsf(dir[0]) < eps && fabsf(dir[2]) < eps) return true;
	float px = pt[0], pz = pt[2], dx = dir[0], dz = dir[2];
	float a = dx * (r.minZ - pz);
	float b = dz * (r.minX - px);
	bool s1 = 0.0f < b - a;
	float c = dz * (r.maxX - px);
	if (s1 != (0.0f < c - a)) return true;
	float d = dx * (r.maxZ - pz);
	if (s1 != (0.0f < b - d)) return true;
	if (s1 != (0.0f < c - d)) return true;
	return false;
}

// animated statics (the instance ranges [0, anim_static) and [non_physical, anim_non_physical))
static inline bool instance_is_anim(InstanceState *st, unsigned int idx) {
	InstanceDataHeader *h = st->m_instance_data;
	if (idx < h->m_anim_static) return true;
	if (idx < h->m_non_physical) return false;
	return idx < h->m_anim_non_physical;
}

static inline bool instance_disabled(InstanceState *st, unsigned int idx) {
	return ((st->m_disabled.m_bits[idx >> 5] >> (idx & 31)) & 1) != 0;
}

// the collision groups of the object against statics (word 0: animated, word 6: others)
static inline bool engine_collides(PHbaseObj *obj, bool isAnim) {
	unsigned int k = isAnim ? 0u : 6u;
	return BPBroadphase__m_engine->field_0x21c[obj->field_0x70 * 16u + k] != 0;
}

// the masks of the line checks the model answers (phCMGetFlags bit 0: not 0x80, bit 1: not 0x2)
static inline unsigned int model_line_mask(PHcollisionModel *model) {
	unsigned int mask = 0x1ff;
	if (phCMGetFlags(model) & 1) mask = 0x17f;
	if (phCMGetFlags(model) & 2) mask &= 0x1fd;
	return mask;
}

static inline void instance_transform(struct MAm4 *m, static_inst__Instance *inst) {
	if ((int)inst->m_position_x < 0) {
		*m = inst->GetRotationOnlyTransform();
	} else {
		memcpy(m, phInstanceTransform(inst), sizeof(*m));
	}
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

// 0x3575d0 (inlined twice): insert (region, index) at the level-sorted place of the node store, unless the same
// (level, region, index) is already queued; returns false if it was
static inline bool store_insert(BPNodeStore *st, BPRegion *region, int level, int dupIndex, int index, int parentLevel) {
	int i = st->m_head;
	while (i != st->m_tail) {
		if (level < st->m_level[i]) break;
		if (st->m_level[i] == level && st->m_nodes[i].m_Region == region && st->m_nodes[i].m_Index == dupIndex)
			return false;
		i = st->increment(i);
	}
	int j = st->m_tail;
	while (j != i) {
		int pj = st->decrement(j);
		st->m_nodes[j] = st->m_nodes[pj];
		st->m_level[j] = st->m_level[pj];
		st->m_parentLevel[j] = st->m_parentLevel[pj];
		j = pj;
	}
	st->m_nodes[i].m_Region = region;
	st->m_nodes[i].m_Index = index;
	st->m_level[i] = level;
	st->m_parentLevel[i] = parentLevel;
	st->m_tail = st->increment(st->m_tail);
	return true;
}


// 0x356240 BPRegion::ObjectCollisionCheckThisAndKids
void BPRegion::ObjectCollisionCheckThisAndKids(struct BPNode *p1) {
	NodeRect r = node_rect(m_statics, p1);
	if (!rect_overlaps(r, m_objMin, m_objMax)) return;
	BPNode *tree = dpl_ptr32<BPNode>(m_statics->_anon0.m_pStaticsQuadTree);
	int count = p1->m_instance_sublist.m_listbase_and_length >> 12;
	for (int i = 0; i < count; i++) {
		PHstaticObject *entry =
		    &dpl_ptr32<PHstaticObject>(m_statics->_anon8.m_pStaticInstance)[(p1->m_instance_sublist.m_listbase_and_length & 0xfff) + i];
		unsigned int idx = entry->m_graphic_instance_ref;
		PHbaseObj *obj = m_object;
		if (obj != 0 && !engine_collides(obj, instance_is_anim(m_instanceState, idx))) continue;
		if (instance_disabled(m_instanceState, idx)) continue;
		bool isStatic = !instance_is_anim(m_instanceState, idx);
		if (isStatic) {
			if (!(m_typeMask & 2)) continue;
		} else {
			if (!(m_typeMask & 1)) continue;
		}
		BPObjectPair pair;
		pair.m_objA = obj;
		pair._anon4.m_objB_static = entry;
		pair.m_region = this;
		pair.m_pairFlags = isStatic ? 6 : 2;
		pair.m_collision_delay = 0;
		BPBroadphase *bp = m_broadphase;
		if (bp->m_numStaticPairs < 0x7d0) {
			bp->m_staticPairs[bp->m_numStaticPairs] = pair;
			bp->m_numStaticPairs = bp->m_numStaticPairs + 1;
		}
	}
	for (int k = 0; k < 4; k++) {
		unsigned short q = p1->m_quad[k];
		if (q != 0) ObjectCollisionCheckThisAndKids(&tree[q]);
	}
}

// 0x356560 BPRegion::LineInterceptThisAndKids
unsigned int BPRegion::LineInterceptThisAndKids(struct BPNode *p1, float p2) {
	NodeRect r = node_rect(m_statics, p1);
	PHLineCollisionParameters *params = m_lineParams;
	if (!rect_overlaps(r, m_lineMin[0], m_lineMax[0])) return 0;
	if (!line_crosses(r, AP_F4(params->point.m_Vector), AP_F4(params->direction.m_Vector))) return 0;
	int count = p1->m_instance_sublist.m_listbase_and_length >> 12;
	int first = p1->m_instance_sublist.m_listbase_and_length & 0xfff;
	for (int i = 0; i < count; i++) {
		PHstaticObject *entry = &dpl_ptr32<PHstaticObject>(m_statics->_anon8.m_pStaticInstance)[first + i];
		unsigned int idx = entry->m_graphic_instance_ref;
		if (instance_disabled(m_instanceState, idx)) continue;
		PHcollisionModel *model = m_broadphase->GetCollisionModel(entry->m_collision_model_ref);
		if (model == 0) continue;
		unsigned int mask = model_line_mask(model);
		if ((m_lineParams->lineCheck & mask) == 0) continue;
		struct MAm4 m;
		instance_transform(&m, &dpl_ptr32<static_inst__Instance>(m_instanceState->m_instance_data->m_instances)[idx]);
		params = m_lineParams;
		int material;
		struct MAv3 normal;
		float t = mmLineSegmentIntercept(model, &m, &params->point, &params->direction, m_lineResult->intercept,
		                                 &material, &normal, p2);
		PHLineCollisionResult *res = m_lineResult;
		if (!(t < res->intercept)) continue;
		if (material == g_ThePhysicsEngine->field_0x218) {
			res->water_intercept = t;
			continue;
		}
		res->intercept = t;
		m_lineResult->hitObj = 0;
		m_lineResult->hitStatic = &dpl_ptr32<static_inst__Instance>(m_instanceState->m_instance_data->m_instances)[idx];
		m_lineResult->material = material;
		m_lineResult->normal = normal;
		m_lineResult->result = 2;
		m_lineResult->model = model;
		m_lineResult->imodelPrimitive = (PHint)mmLineSegmentGetLastInterceptModel();
		res = m_lineResult;
		if (res->intercept < res->water_intercept) res->water_intercept = -1.0f;
		if (t <= 0.0f) return 1;
		params = m_lineParams;
		clip_line_bounds(m_lineMin[0], m_lineMax[0], AP_F4(params->point.m_Vector), AP_F4(params->direction.m_Vector), t);
	}
	BPNode *tree = dpl_ptr32<BPNode>(m_statics->_anon0.m_pStaticsQuadTree);
	for (int k = 0; k < 4; k++) {
		unsigned short q = p1->m_quad[m_quadOrder[k]];
		if (q != 0 && LineInterceptThisAndKids(&tree[q], p2) != 0) return 1;
	}
	return 0;
}

// 0x356aa8 BPRegion::LineInterceptThisAndKidsMultiple
void BPRegion::LineInterceptThisAndKidsMultiple(struct BPNode *p1, unsigned char *p2) {
	unsigned char live[16];   // the lines still crossing this node (stack bytes 0..15)
	int hits = 0;
	int last = 0;
	for (int i = 0; i < m_numLines; i++) {
		if (p2[i] == 0) {
			live[i] = 0;
			continue;
		}
		NodeRect r = node_rect(m_statics, p1);
		PHLineCollisionParameters *params = &m_lineParams[i];
		if (rect_overlaps(r, m_lineMin[i], m_lineMax[i]) &&
		    line_crosses(r, AP_F4(params->point.m_Vector), AP_F4(params->direction.m_Vector))) {
			hits++;
			live[i] = 1;
			if (hits == 1) last = i;
		} else {
			live[i] = 0;
		}
	}
	if (hits == 0) return;
	if (hits == 1) {
		// one line left: run the single-line walk on it, swapped into slot 0
		float saveMin[4], saveMax[4];
		memcpy(saveMin, m_lineMin[0], sizeof(saveMin));
		memcpy(saveMax, m_lineMax[0], sizeof(saveMax));
		m_lineParams = m_lineParams + last;
		m_lineResult = m_lineResult + last;
		memcpy(m_lineMin[0], m_lineMin[last], sizeof(saveMin));
		memcpy(m_lineMax[0], m_lineMax[last], sizeof(saveMax));
		LineInterceptThisAndKids(p1, 0.0f);
		m_lineParams = m_lineParams - last;
		m_lineResult = m_lineResult - last;
		memcpy(m_lineMin[last], m_lineMin[0], sizeof(saveMin));
		memcpy(m_lineMax[last], m_lineMax[0], sizeof(saveMax));
		memcpy(m_lineMax[0], saveMax, sizeof(saveMax));
		memcpy(m_lineMin[0], saveMin, sizeof(saveMin));
		return;
	}
	int count = p1->m_instance_sublist.m_listbase_and_length >> 12;
	int first = p1->m_instance_sublist.m_listbase_and_length & 0xfff;
	for (int j = 0; j < count; j++) {
		PHstaticObject *entry = &dpl_ptr32<PHstaticObject>(m_statics->_anon8.m_pStaticInstance)[first + j];
		unsigned int idx = entry->m_graphic_instance_ref;
		if (instance_disabled(m_instanceState, idx)) continue;
		PHcollisionModel *model = m_broadphase->GetCollisionModel(entry->m_collision_model_ref);
		if (model == 0) continue;
		unsigned int mask = model_line_mask(model);
		if ((m_lineParams->lineCheck & mask) == 0) continue;   // the first line's mask
		struct MAm4 m;
		instance_transform(&m, &dpl_ptr32<static_inst__Instance>(m_instanceState->m_instance_data->m_instances)[idx]);
		PHLineCollisionParameters *params = m_lineParams;
		PHLineCollisionResult *res = m_lineResult;
		for (int k = 0; k < m_numLines; k++, params++, res++) {
			if (live[k] == 0) continue;
			int material;
			struct MAv3 normal;
			float t = mmLineSegmentIntercept(model, &m, &params->point, &params->direction, res->intercept,
			                                 &material, &normal, 0.0f);
			if (!(t < res->intercept)) continue;
			if (material == g_ThePhysicsEngine->field_0x218) {
				res->water_intercept = t;
				continue;
			}
			res->intercept = t;
			res->hitObj = 0;
			res->hitStatic = &dpl_ptr32<static_inst__Instance>(m_instanceState->m_instance_data->m_instances)[idx];
			res->material = material;
			res->result = 2;
			res->normal = normal;
			// PS2 quirk: clears the flag indexed by the instance number j, not the line k
			if (t <= 0.0f) live[j] = 0;
			clip_line_bounds(m_lineMin[k], m_lineMax[k], AP_F4(params->point.m_Vector), AP_F4(params->direction.m_Vector), t);
		}
	}
	BPNode *tree = dpl_ptr32<BPNode>(m_statics->_anon0.m_pStaticsQuadTree);
	for (int k = 0; k < 4; k++) {
		unsigned short q = p1->m_quad[m_quadOrder[k]];
		if (q != 0) LineInterceptThisAndKidsMultiple(&tree[q], live);
	}
}

// 0x357130 BPRegion::AddOverlapNode
unsigned int BPRegion::AddOverlapNode(int p1, int p2, PHbaseObj *p3, struct MAv3 *p4, struct MAv3 *p5, struct BPStaticOverlaps *p6, EPhysicsObjectTypes p7) {
	BPNode *node = &dpl_ptr32<BPNode>(m_statics->_anon0.m_pStaticsQuadTree)[p1];
	int *lowest = &p6->m_LowestParentAtThisLevel[node->m_level];
	if (p2 < *lowest) *lowest = p2;
	NodeRect r = node_rect(m_statics, node);
	if (!rect_overlaps(r, AP_F4(p4->m_Vector), AP_F4(p5->m_Vector))) return 0;
	{
		int *ff = &p6->m_FirstFreeNodeAtLevel[node->m_level];
		p6->m_NodeArray[*ff].m_Region = this;
		p6->m_NodeArray[*ff].m_Index = p1;
		*ff = *ff + 1;
	}
	unsigned int types = (unsigned int)p7;
	int count = node->m_instance_sublist.m_listbase_and_length >> 12;
	for (int i = 0; i < count; i++) {
		PHstaticObject *entry =
		    &dpl_ptr32<PHstaticObject>(m_statics->_anon8.m_pStaticInstance)[(node->m_instance_sublist.m_listbase_and_length & 0xfff) + i];
		unsigned int idx = entry->m_graphic_instance_ref;
		if (p3 != 0 && !engine_collides(p3, instance_is_anim(m_instanceState, idx))) continue;
		if (instance_disabled(m_instanceState, idx)) continue;
		bool isStatic = !instance_is_anim(m_instanceState, idx);
		if (isStatic) {
			if (!(types & 2)) continue;
		} else {
			if (!(types & 1)) continue;
		}
		BPObjectPair pair;
		pair.m_objA = p3;
		pair._anon4.m_objB_static = entry;
		pair.m_region = this;
		pair.m_pairFlags = isStatic ? 6 : 2;
		pair.m_collision_delay = 0;
		int level = node->m_level;
		int n = p6->m_FirstFreeOverlapAtLevel[level];
		BPPairListElement **slot = &p6->m_OverlapArray.m_Elements[n >> 5];
		BPObjectPair *dest = 0;
		if (*slot == 0) {
			// BPPairListElementPool: take the first free element, put it on the used list
			BPPairListElementPool *pool = g_pOverlapPairsPool;
			int e = pool->m_FirstFree;
			BPPairListElement *elem = 0;
			if (e != -1) {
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
				elem = &pool->m_ElementPool[e];
			}
			*slot = elem;
			if (elem != 0) dest = &elem->m_Pairs[n & 31];
		} else {
			dest = &(*slot)->m_Pairs[n & 31];
		}
		if (dest != 0) {
			*dest = pair;
			p6->m_FirstFreeOverlapAtLevel[level] = p6->m_FirstFreeOverlapAtLevel[level] + 1;
		}
	}
	return 1;
}

// 0x3575d0 BPRegion::AddOverlapNodeChildren
int BPRegion::AddOverlapNodeChildren(int p1, int p2, PHbaseObj *p3, struct MAv3 *p4, struct MAv3 *p5, struct BPStaticOverlaps *p6, BPNodeStore *p7, EPhysicsObjectTypes p8) {
	BPNode *tree = dpl_ptr32<BPNode>(m_statics->_anon0.m_pStaticsQuadTree);
	int result = 0;
	if (p1 == -1) {
		if (tree[0].m_level == 0) return (int)AddOverlapNode(0, 0, p3, p4, p5, p6, p8);
		store_insert(p7, this, tree[0].m_level, 0, 0, 0);
		return result;
	}
	BPNode *node = &tree[p1];
	for (int k = 0; k < 4; k++) {
		unsigned short q = node->m_quad[k];
		if (q == 0) continue;
		int level = tree[q].m_level;
		if (level == p2) {
			result += (int)AddOverlapNode(q, level - 1, p3, p4, p5, p6, p8);
		} else if (p2 < level) {
			// queued as (this, p1) at the child's level (the PS2 stores the parent index)
			store_insert(p7, this, level, p1, p1, node->m_level);
		}
	}
	return result;
}

// 0x3579f8 BPRegion::Initialise
void BPRegion::Initialise() {
	m_instanceState = 0;
	m_broadphase = 0;
	m_statics = 0;
}

// BPRegion::InitialiseAs (PS2 0x357a08; no skeleton marker): the region's statics, instance state and owner
void BPRegion::InitialiseAs(struct BPstatics *p1, struct InstanceState *p2, BPBroadphase *p3) {
	m_instanceState = p2;
	m_broadphase = p3;
	m_statics = p1;
}
