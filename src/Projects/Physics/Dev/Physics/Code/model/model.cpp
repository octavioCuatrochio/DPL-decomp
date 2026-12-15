// STATUS: PORTED
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/model/model.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/model/model.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_matrix.h"
#include "ps2_scratchpad.h"
#include <string.h>

static inline void copy4(float *d, const float *s) {
	for (int i = 0; i < 4; i++) d[i] = s[i];
}

static inline float *mcol(struct MAm4 *m, int i) {
	return AP_F4(m->m_Matrix.col[i]);
}

// x + y + z of a * b (vmul, vaddy.x, vaddz.x)
static inline float dot3(const float *a, const float *b) {
	return vu0_add(vu0_add(vu0_mul(a[0], b[0]), vu0_mul(a[1], b[1])), vu0_mul(a[2], b[2]));
}

// out = m * prim.transform, column by column (vmulax / vmadday / vmaddaz / vmaddw, all lanes)
static void prim_world_transform(struct MAm4 *out, struct MAm4 *m, struct PHprimitive *prim) {
	for (int j = 0; j < 4; j++) {
		float c[4];
		copy4(c, AP_F4(prim->transform.m_Matrix.col[j]));
		vu0_m4_apply(mcol(out, j), mcol(m, 0), mcol(m, 1), mcol(m, 2), mcol(m, 3), c);
	}
}

// the empty bounds the builders start from: min = g_staticBigInitialiser, max = -it (w = 0: the upper half of
// the GPR the -1.0 went through is 0)
static void empty_bounds(struct MAv3 *p2, struct MAv3 *p3) {
	const float *g = g_staticBigInitialiser;
	copy4(AP_F4(p2->m_Vector), g);
	float *mx = AP_F4(p3->m_Vector);
	for (int i = 0; i < 3; i++) mx[i] = vu0_mul(g[i], -1.0f);
	mx[3] = 0.0f;
}

// n in world space: M.col0 * n.x + M.col1 * n.y + M.col2 * n.z, w = 0
static void rotate_normal(float *out, struct MAm4 *m, const float *n) {
	float r[4];
	vu0_m3_apply(r, mcol(m, 0), mcol(m, 1), mcol(m, 2), n);
	r[3] = 0.0f;
	copy4(out, r);
}

// The model scratchpad (gModelScratchpadAddress = 0x70000000, never changed; box.cpp / mixcollision.cpp read
// the same bytes as BoxInfo / BoxPenetration). Every member is 4 bytes wide, so the PC layout is the PS2 one.
struct ModelScratch {
	float worldA[4][4];              // 0x0: primitive A in world space (BoxInfo a: axes, centre)
	float pad0[3][4];                // 0x40
	float sizeA[4];                  // 0x70: primitive A's size (BoxInfo a.m_extent)
	float worldB[4][4];              // 0x80
	float pad1[3][4];                // 0xc0
	float sizeB[4];                  // 0xf0
	float matA[4][4];                // 0x100: object A's transform
	float matB[4][4];                // 0x140
	float posA[4];                   // 0x180: object A's position (subtracted from the contact points)
	float posB[4];                   // 0x190
	uint32_t modelA[4];              // 0x1a0: copy of A's PHcollisionModel (PS2 16 bytes: count, primitives, ...)
	uint32_t modelB[4];              // 0x1b0
	int typeA;                       // 0x1c0: primitive kinds (0 box, 1 cylinder, 2 sphere)
	int typeB;                       // 0x1c4
	unsigned char other[0xb8];       // 0x1c8: the penetration tests' own data
	PHclosestPoints best;            // 0x280
	PHclosestPoints cur;             // 0x2e0
};
static_assert(offsetof(ModelScratch, typeB) == 0x1c4 && offsetof(ModelScratch, best) == 0x280 &&
              offsetof(ModelScratch, cur) == 0x2e0, "PS2 scratchpad layout");

static inline ModelScratch *model_scratch() {
	return (ModelScratch *)PS2_SPR(0);
}

static inline unsigned int prim_kind(const struct PHprimitive *p) { return p->flag & 0xffu; }      // lbu 0x50
static inline unsigned int prim_id(const struct PHprimitive *p) { return (p->flag >> 8) & 0xffu; }  // lbu 0x51
static inline bool prim_disabled(const struct PHprimitive *p) { return (int32_t)p->flag < 0; }   // lw 0x50, srl 31

static inline uint32_t cp_word(const PHclosestPoints *c, const float *f) {
	(void)c;
	uint32_t w;
	memcpy(&w, f, 4);
	return w;
}

// the object's 4x4 transform (PS2 +0x10..0x4f: 16 four-byte fields, contiguous on the PC too)
static void obj_matrix(float out[4][4], PHbaseObj *o) {
	memcpy(out, &o->field_0x10, 64);
}

// PS2: lq +0x40 (the translation) for a static object (word 0 != 0), lq +0x80 (the dynamics' position) otherwise
static void obj_position(float out[4], PHbaseObj *o) {
	if (o->field_0x0 != 0)
		memcpy(out, &o->field_0x40, 16);
	else
		memcpy(out, &o->m_dynamics.field_0x0, 16);
}

// the 16 PS2 bytes the asm copies (ldl / ldr / sdl / sdr) from the model
static void copy_model(uint32_t out[4], const struct PHcollisionModel *m) {
	out[0] = (uint32_t)m->count;
	out[1] = m->primitives;
	memcpy(&out[2], &m->boundingRadius, 4);
	out[3] = m->flag;
}

// VU0 microprogram 6 (vcallmsr, CMSAR0 = 6): vf25..vf28 = (vf21..vf24) * (vf25..vf28), column by column
// (MULAx / MADDAy / MADDAz / MADDw, all lanes); the asm stores vf21..vf24 to 'keep' first
static void world_of(float out[4][4], float keep[4][4], const float m[4][4], struct PHprimitive *prim) {
	float a[4][4];
	memcpy(a, m, sizeof(a));
	memcpy(keep, a, sizeof(a));
	for (int j = 0; j < 4; j++) {
		float c[4];
		copy4(c, AP_F4(prim->transform.m_Matrix.col[j]));
		vu0_m4_apply(out[j], a[0], a[1], a[2], a[3], c);
	}
}

static void set_prim_a(ModelScratch *S, const float m[4][4], struct PHprimitive *prim) {
	float w[4][4];
	world_of(w, S->matA, m, prim);
	copy4(S->sizeA, prim->as.primitivebox.boxSize);
	S->typeA = (int)prim_kind(prim);
	memcpy(S->worldA, w, sizeof(w));
}

static void set_prim_b(ModelScratch *S, const float m[4][4], struct PHprimitive *prim) {
	float w[4][4];
	world_of(w, S->matB, m, prim);
	copy4(S->sizeB, prim->as.primitivebox.boxSize);
	S->typeB = (int)prim_kind(prim);
	memcpy(S->worldB, w, sizeof(w));
}

static void set_hit_word(PHclosestPoints *c, uint32_t w) {
	memcpy(&c->field_0x34, &w, 4);
}

// a found contact into the caller's record: hit word, depth, normal, primitive ids, points relative to the objects
static void store_contact(PHclosestPoints *out, ModelScratch *S, const PHclosestPoints *c, struct PHprimitive *pa,
                          struct PHprimitive *pb) {
	set_hit_word(out, cp_word(c, &c->field_0x34));
	out->field_0x30 = c->field_0x30;
	memcpy(&out->field_0x20, &c->field_0x20, 16);
	out->field_0x40 = prim_id(pa);
	out->field_0x44 = prim_id(pb);
	float *o0 = &out->field_0x0, *o1 = &out->field_0x10;
	const float *c0 = &c->field_0x0, *c1 = &c->field_0x10;
	for (int i = 0; i < 4; i++) o0[i] = vu0_sub(c0[i], S->posA[i]);
	for (int i = 0; i < 4; i++) o1[i] = vu0_sub(c1[i], S->posB[i]);
}

// 0x340968 mmCollisionDetection
unsigned int mmCollisionDetection(PHbaseObj *p1, PHbaseObj *p2, PHclosestPoints *p3, int p4, int *p5) {
	*p5 = 0;
	if (p1->field_0xc == nullptr || p2->field_0xc == nullptr) {
		set_hit_word(p3, 0);
		return 0xffffffffu;
	}
	ModelScratch *S = model_scratch();
	struct PHcollisionModel ma = *p1->field_0xc, mb = *p2->field_0xc;
	copy_model(S->modelA, &ma);
	copy_model(S->modelB, &mb);
	PHclosestPoints *cp = &S->best;
	if (ma.count == 0 || mb.count == 0) {
		set_hit_word(p3, 0);
		return 1;
	}
	if (ma.count == 1 && prim_disabled(&dpl_ptr32<struct PHprimitive>(ma.primitives)[0])) {
		set_hit_word(p3, 0);
		return 1;
	}
	if (mb.count == 1 && prim_disabled(&dpl_ptr32<struct PHprimitive>(mb.primitives)[0])) {
		set_hit_word(p3, 0);
		return 1;
	}
	float m[4][4];
	obj_matrix(m, p1);
	set_prim_a(S, m, &dpl_ptr32<struct PHprimitive>(ma.primitives)[0]);
	obj_matrix(m, p2);
	set_prim_b(S, m, &dpl_ptr32<struct PHprimitive>(mb.primitives)[0]);
	mmPrimitiveDetection(&dpl_ptr32<struct PHprimitive>(ma.primitives)[0], &dpl_ptr32<struct PHprimitive>(mb.primitives)[0], cp);
	if (cp_word(cp, &cp->field_0x34) == 0) {
		set_hit_word(p3, 0);
		return 0xffffffffu;
	}
	obj_position(S->posA, p1);
	obj_position(S->posB, p2);
	if (ma.count == 1 && mb.count == 1) {
		// one primitive each: the test above is the answer
		store_contact(p3, S, cp, &dpl_ptr32<struct PHprimitive>(ma.primitives)[0], &dpl_ptr32<struct PHprimitive>(mb.primitives)[0]);
		*p5 = mb.count;
		return 0xffffffffu;
	}
	// several primitives: primitive 0 is the bounding one, test the others pairwise (up to p4 contacts)
	PHclosestPoints *out = p3;
	for (int i = ma.count >= 2 ? 1 : 0; i < ma.count; i++) {
		struct PHprimitive *pa = &dpl_ptr32<struct PHprimitive>(ma.primitives)[i];
		if (prim_disabled(pa))
			continue;
		float mA[4][4];
		memcpy(mA, S->matA, sizeof(mA));
		set_prim_a(S, mA, pa);
		for (int j = mb.count >= 2 ? 1 : 0; j < mb.count; j++) {
			struct PHprimitive *pb = &dpl_ptr32<struct PHprimitive>(mb.primitives)[j];
			if (prim_disabled(pb))
				continue;
			float mB[4][4];
			memcpy(mB, S->matB, sizeof(mB));
			set_prim_b(S, mB, pb);
			mmPrimitiveDetection(pa, pb, cp);
			if (cp_word(cp, &cp->field_0x34) != 0) {
				store_contact(out, S, cp, pa, pb);
				out++;
				*p5 = *p5 + 1;
			}
			if (*p5 == p4)
				return 0xffffffffu;
		}
		if (*p5 == p4)
			return 0xffffffffu;
	}
	return 0xffffffffu;
}

// the result record handed out: the best contact copied into _closestPoints
static PHclosestPoints *publish(PHclosestPoints *from) {
	memcpy(&_closestPoints, from, sizeof(PHclosestPoints));
	return &_closestPoints;
}

// 0x340ef0 mmCollisionDetection
unsigned int mmCollisionDetection(PHbaseObj *p1, PHbaseObj *p2, PHclosestPoints **p3) {
	ModelScratch *S = model_scratch();
	PHclosestPoints *cur = &S->best;
	if (p1->field_0xc == nullptr || p2->field_0xc == nullptr) {
		set_hit_word(cur, 0);
		*p3 = publish(cur);
		return 0xffffffffu;
	}
	struct PHcollisionModel ma = *p1->field_0xc, mb = *p2->field_0xc;
	copy_model(S->modelA, &ma);
	copy_model(S->modelB, &mb);
	if (ma.count == 0 || mb.count == 0 || (prim_disabled(&dpl_ptr32<struct PHprimitive>(ma.primitives)[0]) && ma.count == 1) ||
	    (prim_disabled(&dpl_ptr32<struct PHprimitive>(mb.primitives)[0]) && mb.count == 1)) {
		set_hit_word(cur, 0);
		*p3 = publish(cur);
		return 1;
	}
	float m[4][4];
	obj_matrix(m, p1);
	set_prim_a(S, m, &dpl_ptr32<struct PHprimitive>(ma.primitives)[0]);
	obj_matrix(m, p2);
	set_prim_b(S, m, &dpl_ptr32<struct PHprimitive>(mb.primitives)[0]);
	mmPrimitiveDetection(&dpl_ptr32<struct PHprimitive>(ma.primitives)[0], &dpl_ptr32<struct PHprimitive>(mb.primitives)[0], cur);
	if (cp_word(cur, &cur->field_0x34) == 0) {
		*p3 = publish(cur);
		return 0xffffffffu;
	}
	obj_position(S->posA, p1);
	obj_position(S->posB, p2);
	PHclosestPoints *res;
	if (ma.count == 1 && mb.count == 1) {
		res = publish(cur);
		*p3 = res;
		res->field_0x40 = prim_id(&dpl_ptr32<struct PHprimitive>(ma.primitives)[0]);
		res->field_0x44 = prim_id(&dpl_ptr32<struct PHprimitive>(mb.primitives)[0]);
	} else {
		// several primitives: the deepest contact of the pairs (primitive 0 bounds the others); the bounding
		// test's own record stays the best while there is only one primitive on that side
		PHclosestPoints *best = &S->best;
		int startA = 0, startB = 0;
		cur = &S->cur;
		if (ma.count >= 2) {
			cur = best;
			startA = 1;
		}
		if (mb.count >= 2) {
			startB = 1;
			cur = best;
		}
		for (int i = startA; i < ma.count; i++) {
			struct PHprimitive *pa = &dpl_ptr32<struct PHprimitive>(ma.primitives)[i];
			if (prim_disabled(pa))
				continue;
			float mA[4][4];
			memcpy(mA, S->matA, sizeof(mA));
			set_prim_a(S, mA, pa);
			for (int j = startB; j < mb.count; j++) {
				struct PHprimitive *pb = &dpl_ptr32<struct PHprimitive>(mb.primitives)[j];
				if (prim_disabled(pb))
					continue;
				float mB[4][4];
				memcpy(mB, S->matB, sizeof(mB));
				set_prim_b(S, mB, pb);
				mmPrimitiveDetection(pa, pb, cur);
				if (cp_word(cur, &cur->field_0x34) != 0) {
					if (cur == best) {
						best->field_0x40 = prim_id(pa);
						best->field_0x44 = prim_id(pb);
					} else if (cp_word(best, &best->field_0x34) == 0 || best->field_0x30 < cur->field_0x30) {
						memcpy(best, cur, sizeof(PHclosestPoints));
						best->field_0x40 = prim_id(pa);
						best->field_0x44 = prim_id(pb);
					}
				}
				cur = &S->cur;
			}
		}
		res = publish(best);
		*p3 = res;
	}
	float *r0 = &res->field_0x0, *r1 = &res->field_0x10;
	for (int i = 0; i < 4; i++) r0[i] = vu0_sub(r0[i], S->posA[i]);
	for (int i = 0; i < 4; i++) r1[i] = vu0_sub(r1[i], S->posB[i]);
	return 0xffffffffu;
}

// 0x341620 mmPrimitiveDetection (same PS2 file: runs for real in mmCollisionDetection)
// the A / B roles of a test run the other way round swapped back: points, the two 0x38 / 0x48 / 0x50 pairs,
// the normal negated (w = 0)
static void swap_closest_points(PHclosestPoints *c) {
	float f38 = c->field_0x38, f3c = c->field_0x3c, f48 = c->field_0x48, f4c = c->field_0x4c;
	float f50 = c->field_0x50, f54 = c->field_0x54;
	float p0[4], p1[4], n[4];
	memcpy(p0, &c->field_0x0, 16);
	memcpy(p1, &c->field_0x10, 16);
	memcpy(n, &c->field_0x20, 16);
	for (int i = 0; i < 4; i++) n[i] = vu0_sub(0.0f, n[i]);
	n[3] = 0.0f;
	c->field_0x3c = f38;
	c->field_0x4c = f48;
	memcpy(&c->field_0x10, p0, 16);
	memcpy(&c->field_0x20, n, 16);
	c->field_0x38 = f3c;
	c->field_0x48 = f4c;
	c->field_0x50 = f54;
	c->field_0x54 = f50;
	memcpy(&c->field_0x0, p1, 16);
}

int mmPrimitiveDetection(struct PHprimitive *p1, struct PHprimitive *p2, PHclosestPoints *p3) {
	ModelScratch *S = model_scratch();
	struct MAm4 *wa = (struct MAm4 *)S->worldA, *wb = (struct MAm4 *)S->worldB;
	int r;
	switch (S->typeA) {
	case 0:
		switch (S->typeB) {
		case 0:
			return (int)GetBoxPenetration(p3);
		case 1:
			return (int)GetBoxCylinderPenetration(p1, p2, wa, wb, p3);
		case 2:
			return GetBoxSpherePenetration(p1, p2, wa, wb, p3);
		}
		return 0;
	case 1:
		switch (S->typeB) {
		case 0:
			r = (int)GetBoxCylinderPenetration(p2, p1, wb, wa, p3);
			swap_closest_points(p3);
			return r;
		case 1:
			return (int)GetCylinderPenetration(p1, p2, wa, wb, p3);
		case 2:
			return GetCylinderSpherePenetration(p1, p2, wa, wb, p3);
		}
		return 0;
	case 2:
		switch (S->typeB) {
		case 0:
			r = GetBoxSpherePenetration(p2, p1, wb, wa, p3);
			swap_closest_points(p3);
			return r;
		case 1:
			r = GetCylinderSpherePenetration(p2, p1, wb, wa, p3);
			swap_closest_points(p3);
			return r;
		case 2:
			return GetSpherePenetration(p1, p2, wa, wb, p3);
		}
		return 0;
	}
	return 0;
}

// 0x341870 mmLineSegmentIntercept
float mmLineSegmentIntercept(struct PHcollisionModel *p1, struct MAm4 *p2, struct MAv3 *p3, struct MAv3 *p4, float p5, int *p6, struct MAv3 *p7, float p8) {
	iModelLastIntersected = 0;
	float best = p5;
	for (int i = 0; i < p1->count; i++) {
		struct PHprimitive *prim = &dpl_ptr32<struct PHprimitive>(p1->primitives)[i];
		// the primitive's world transform and its rigid inverse
		struct MAm4 world;
		prim_world_transform(&world, p2, prim);
		float inv[4][4];
		vu0_rigid_inverse(inv, mcol(&world, 0), mcol(&world, 1), mcol(&world, 2), mcol(&world, 3));
		// the segment in primitive space
		struct MAv3 org, dir, normal;
		float v[4];
		copy4(v, AP_F4(p3->m_Vector));
		v[3] = 1.0f;
		float *o = AP_F4(org.m_Vector);
		vu0_m4_apply(o, inv[0], inv[1], inv[2], inv[3], v);
		o[3] = 0.0f;
		float *d = AP_F4(dir.m_Vector);
		copy4(d, AP_F4(p4->m_Vector));
		vu0_m3_apply(d, inv[0], inv[1], inv[2], d);
		d[3] = 0.0f;
		float tmin = 0.0f, tmax = 0.0f;   // PS2: stack slots the clip writes
		for (int k = 0; k < 4; k++) AP_F4(normal.m_Vector)[k] = 0.0f;
		int hit = mmClipLineToPrim(prim, &org, &dir, &tmin, &tmax, &normal, p8);
		if (i == 0) {
			// the first primitive bounds the others: a miss there is a miss for the model
			if (hit == 0 || p5 < tmin || tmax < 0.0f)
				return p5;
			if (p1->count != 1)
				continue;
			*p6 = (int)((prim->flag >> 8) & 0xffu);
			rotate_normal(AP_F4(p7->m_Vector), &world, AP_F4(normal.m_Vector));
			if (!(tmin <= 0.0f))
				return tmin;
			// the start is inside: the normal of the nearest face
			struct MAv3 face = mmNormalOfClosestFace(prim, &org);
			rotate_normal(AP_F4(p7->m_Vector), &world, AP_F4(face.m_Vector));
			return 0.0f;
		}
		if (hit == 0 || p5 < tmin || tmax < 0.0f)
			continue;
		if (tmin < 0.0f) {
			struct MAv3 face = mmNormalOfClosestFace(prim, &org);
			*p6 = (int)((prim->flag >> 8) & 0xffu);
			rotate_normal(AP_F4(p7->m_Vector), &world, AP_F4(face.m_Vector));
			iModelLastIntersected = i;
			return 0.0f;
		}
		if (tmin < best) {
			best = tmin;
			*p6 = (int)((prim->flag >> 8) & 0xffu);
			rotate_normal(AP_F4(p7->m_Vector), &world, AP_F4(normal.m_Vector));
			iModelLastIntersected = i;
		}
	}
	return best;
}

// 0x341d00 mmNormalOfClosestFace
struct MAv3 mmNormalOfClosestFace(struct PHprimitive *p1, struct MAv3 *p2) {
	struct MAv3 res;
	float *r = AP_F4(res.m_Vector);
	const float *p = AP_F4(p2->m_Vector);
	for (int i = 0; i < 4; i++) r[i] = 0.0f;
	unsigned int type = p1->flag & 0xffu;
	if (type == 0) {
		// box: the face whose plane is nearest (a negative distance counts as the full half extent)
		const float *b = p1->as.primitivebox.boxSize;
		float dx = b[0] - __builtin_fabsf(p[0]);
		float dy = b[1] - __builtin_fabsf(p[1]);
		float dz = b[2] - __builtin_fabsf(p[2]);
		if (dx < 0.0f)
			dx = b[0];
		if (dy < 0.0f)
			dy = b[1];
		if (dz < 0.0f)
			dz = b[2];
		int axis;
		if (dx < dy)
			axis = dx < dz ? 0 : 2;
		else
			axis = dy < dz ? 1 : 2;
		r[axis] = 0.0f < p[axis] ? 1.0f : -1.0f;
	} else if (type == 1) {
		// cylinder: the curved side or an end
		float radius = p1->as.cylinder.radius, height = p1->as.cylinder.height;
		float dr = radius - __builtin_sqrtf(p[0] * p[0] + p[2] * p[2]);
		if (dr < 0.0f)
			dr = radius;
		float dy = height - __builtin_fabsf(p[1]);
		if (dy < 0.0f)
			dy = height;
		if (dr < dy) {
			copy4(r, p);
			r[1] = 0.0f;
			if (!(dr == radius)) {
				float q = 1.0f / __builtin_sqrtf(dot3(r, r));
				for (int i = 0; i < 4; i++) r[i] = vu0_mul(r[i], q);
			}
		} else {
			r[1] = 0.0f < p[1] ? 1.0f : -1.0f;
		}
	} else if (type == 2) {
		// sphere: the direction of the point
		copy4(r, p);
		float len = __builtin_sqrtf(dot3(p, p));
		if (!(len == 0.0f)) {
			float k = 1.0f / len;
			for (int i = 0; i < 3; i++) r[i] = vu0_mul(p[i], k);
			// w: p.w (the lq in the branch delay slot left p in the GPR the 1 / len went through)
		}
	}
	return res;
}

// 0x341f40 mmBuildPrimBounds
void mmBuildPrimBounds(struct PHprimitive *p1, struct MAv3 *p2, struct MAv3 *p3, struct MAm4 *p4) {
	unsigned int type = p1->flag & 0xffu;
	float *mn = AP_F4(p2->m_Vector), *mx = AP_F4(p3->m_Vector);
	if (type == 0 || type == 1) {
		// box / cylinder: half extents through |rotation| (vabs, vmula / vmadda / vmadd)
		const float *s = p1->as.primitivebox.boxSize;
		float k2 = type == 0 ? s[2] : s[0];   // a cylinder is as wide along z as along x
		const float *c3 = mcol(p4, 3);
		for (int i = 0; i < 3; i++) {
			float a0 = __builtin_fabsf(mcol(p4, 0)[i]);
			float a1 = __builtin_fabsf(mcol(p4, 1)[i]);
			float a2 = __builtin_fabsf(mcol(p4, 2)[i]);
			float e = vu0_add(vu0_add(vu0_mul(a0, s[0]), vu0_mul(a1, s[1])), vu0_mul(a2, k2));
			float hi = vu0_add(e, c3[i]);
			float lo = vu0_sub(c3[i], e);
			if (mx[i] < hi)   // vmax
				mx[i] = hi;
			if (lo < mn[i])   // vmini
				mn[i] = lo;
		}
	} else if (type == 2) {
		// sphere: centre +- radius
		float r = p1->as.sphere.radius;
		const float *c3 = mcol(p4, 3);
		for (int i = 0; i < 3; i++) {
			float c = vu0_add0(c3[i]);
			float hi = vu0_add(c, r);
			float lo = vu0_sub(c, r);
			if (mx[i] < hi)
				mx[i] = hi;
			if (lo < mn[i])
				mn[i] = lo;
		}
	}
}

// 0x3420b0 mmBuildLooseBounds
void mmBuildLooseBounds(struct PHprimitive *p1, struct MAv3 *p2, struct MAv3 *p3, struct MAm4 *p4) {
	empty_bounds(p2, p3);
	struct MAm4 world;
	prim_world_transform(&world, p4, p1);
	mmBuildPrimBounds(p1, p2, p3, &world);
}

// 0x342188 mmBuildTightBounds
void mmBuildTightBounds(struct PHcollisionModel *p1, struct MAv3 *p2, struct MAv3 *p3, struct MAm4 *p4) {
	if (p1 == nullptr) {
		// no model: a point at the translation
		const float *t = mcol(p4, 3);
		float v[4] = {vu0_add0(t[0]), vu0_add0(t[1]), vu0_add0(t[2]), 0.0f};
		copy4(AP_F4(p2->m_Vector), v);
		copy4(AP_F4(p3->m_Vector), v);
		return;
	}
	if (p1->count == 0)
		return;
	empty_bounds(p2, p3);
	// primitive 0 bounds the others when there are several
	for (int i = p1->count != 1 ? 1 : 0; i < p1->count; i++) {
		struct MAm4 world;
		prim_world_transform(&world, p4, &dpl_ptr32<struct PHprimitive>(p1->primitives)[i]);
		mmBuildPrimBounds(&dpl_ptr32<struct PHprimitive>(p1->primitives)[i], p2, p3, &world);
	}
}

// 0x342360 phResolveModels
// the model list chunk as the PS2 loads it: offsets from the chunk start, then 16-byte model records whose
// primitive offset is relative to the record (relocated to 32-bit addresses in place)
struct MMmodelListChunk {
	int32_t count;
	uint32_t pad;
	uint32_t models;
	uint32_t extra;
	char version[16];
};
struct MMmodelChunkRecord {
	int32_t count;
	uint32_t primitives;
	float boundingRadius;
	uint32_t flag;
};

unsigned int phResolveModels(char *p1, MMmodelList **p2) {
	static const char HVersion[16] = "PDL001.002.003a";   // 0x44dc60
	char resolved[9];
	memcpy(resolved, "resolved", 9);
	MMmodelListChunk *hdr = (MMmodelListChunk *)p1;
	if (strcmp(hdr->version, resolved) == 0) {
		*p2 = (MMmodelList *)p1;
		return 1;
	}
	*p2 = nullptr;
	for (int i = 0; i < 16; i++)
		if (HVersion[i] != hdr->version[i])
			return 0;
	uint32_t off = hdr->models;
	hdr->models = dpl_reloc32(p1, off);
	hdr->extra = dpl_reloc32(p1, hdr->extra);
	MMmodelChunkRecord *models = dpl_reloc<MMmodelChunkRecord>(p1, off);
	for (int j = hdr->count - 1; j != -1; j--) {
		MMmodelChunkRecord *rec = &models[j];
		rec->primitives = dpl_reloc32(rec, rec->primitives);
	}
	*p2 = (MMmodelList *)p1;
	strcpy(hdr->version, resolved);
	return 1;
}

// 0x342488 mmGetLongAxis
unsigned int mmGetLongAxis(struct PHcollisionModel *p1, struct MAv3 *p2) {
  char cVar1;
  PHprimitive *primitives2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  if (p1 == nullptr) {
    return 0;
  }
  primitives2 = dpl_ptr32<struct PHprimitive>(p1->primitives);
  cVar1 = (char)primitives2->flag;
  if (cVar1 == '\0') {
    fVar5 = (primitives2->as).primitivebox.boxSize[0];
    fVar3 = (primitives2->as).primitivebox.boxSize[1];
    fVar4 = (primitives2->as).primitivebox.boxSize[2];
    if (fVar3 < fVar5) {
      if (fVar4 < fVar5) {
        fVar3 = AP_F4((primitives2->transform).m_Matrix.col[0])[0];
        fVar4 = AP_F4((primitives2->transform).m_Matrix.col[0])[1];
        fVar5 = AP_F4((primitives2->transform).m_Matrix.col[0])[2];
        fVar6 = AP_F4((primitives2->transform).m_Matrix.col[0])[3];
      }
      else {
        fVar3 = AP_F4((primitives2->transform).m_Matrix.col[2])[0];
        fVar4 = AP_F4((primitives2->transform).m_Matrix.col[2])[1];
        fVar5 = AP_F4((primitives2->transform).m_Matrix.col[2])[2];
        fVar6 = AP_F4((primitives2->transform).m_Matrix.col[2])[3];
      }
    }
    else if (fVar4 < fVar3) {
      fVar3 = AP_F4((primitives2->transform).m_Matrix.col[1])[0];
      fVar4 = AP_F4((primitives2->transform).m_Matrix.col[1])[1];
      fVar5 = AP_F4((primitives2->transform).m_Matrix.col[1])[2];
      fVar6 = AP_F4((primitives2->transform).m_Matrix.col[1])[3];
    }
    else {
      fVar3 = AP_F4((primitives2->transform).m_Matrix.col[2])[0];
      fVar4 = AP_F4((primitives2->transform).m_Matrix.col[2])[1];
      fVar5 = AP_F4((primitives2->transform).m_Matrix.col[2])[2];
      fVar6 = AP_F4((primitives2->transform).m_Matrix.col[2])[3];
    }
  }
  else {
    if ((cVar1 != '\x01') || ((primitives2->as).primitivebox.boxSize[1] <= (primitives2->as).primitivebox.boxSize[0])) {
      return 0;
    }
    fVar3 = AP_F4((primitives2->transform).m_Matrix.col[0])[0];
    fVar4 = AP_F4((primitives2->transform).m_Matrix.col[0])[1];
    fVar5 = AP_F4((primitives2->transform).m_Matrix.col[0])[2];
    fVar6 = AP_F4((primitives2->transform).m_Matrix.col[0])[3];
  }
  AP_SET4(p2->m_Vector, fVar3, fVar4, fVar5, fVar6);
  return 1;
}

// 0x342570 mmLineSegmentGetLastInterceptModel
unsigned int mmLineSegmentGetLastInterceptModel() {
	return (unsigned int)iModelLastIntersected;
}

// 0x3425f8 phGetModel
struct PHcollisionModel *phGetModel(MMmodelList *p1, int p2) {
  if ((p2 < 0) || (p1->field_0x0 <= p2)) {
    return 0;
  }
  // field_0x8: the relocated 32-bit address of the models (16 bytes each on the PS2)
  return dpl_ptr32<struct PHcollisionModel>((uint32_t)p1->field_0x8 + (uint32_t)p2 * 0x10u);
}


// 0x342580 mmClipLineToPrim (same PS2 file: runs for real in mmLineSegmentIntercept)
int mmClipLineToPrim(struct PHprimitive *p1, struct MAv3 *p2, struct MAv3 *p3, float *p4, float *p5, struct MAv3 *p6, float p7) {
	switch (prim_kind(p1)) {
	case 0:
		return (int)ClipLineToBox((PHbox *)p1, p2, p3, p4, p5, p6, p7);
	case 1:
		return ClipLineToCylinder(&p1->as.cylinder, p2, p3, p4, p5, p6, p7);
	case 2:
		return ClipLineToSphere(&p1->as.sphere, p2, p3, p4, p5, p6, p7);
	}
	return 0;
}
