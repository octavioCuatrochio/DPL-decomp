// STATUS: PORTED (2026-12-11: added the 4 functions the skeleton lacked + static _mmTerrainToVerticalCylinderCD/_mmTerrainToSphereCD) untested: 0x345a28 0x345b18 0x346568 0x346650(PS2 crashes: random callback/indices; reviewed vs asm)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/model/terraincollision.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/model/terraincollision.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 4-lane VU0 helpers for _mmCalcCylinderCorners
static void v4add(float *d, const float *a, const float *b) { for (int i = 0; i < 4; i++) d[i] = vu0_add(a[i], b[i]); }
static void v4sub(float *d, const float *a, const float *b) { for (int i = 0; i < 4; i++) d[i] = vu0_sub(a[i], b[i]); }
// vopmula ACC, a, b ; vopmsub d, b, a  ->  d.xyz = a x b (d.w unchanged)
static void v3cross(float *d, const float *a, const float *b) {
	float x = vu0_sub(vu0_mul(a[1], b[2]), vu0_mul(b[1], a[2]));
	float y = vu0_sub(vu0_mul(a[2], b[0]), vu0_mul(b[2], a[0]));
	float z = vu0_sub(vu0_mul(a[0], b[1]), vu0_mul(b[0], a[1]));
	d[0] = x; d[1] = y; d[2] = z;
}
static void v4normalize(float *v) {
	float sum = vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(v[2], v[2]));
	float q = vu0_rsqrt(1.0f, sum); // vrsqrt Q, vf0w
	for (int i = 0; i < 4; i++) v[i] = vu0_mul(v[i], q);
}
static void v4store(struct MAv3 *out, const float *v) { for (int i = 0; i < 4; i++) AP_F4(out->m_Vector)[i] = v[i]; }

// 0x345a28 _mmCalcBoxCorners
void _mmCalcBoxCorners(PHbox *p1, struct MAm4 *p2, struct MAv3 *p3) {
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  
  fVar17 = p1->field_0x0;
  fVar16 = p1->field_0x4;
  fVar18 = p1->field_0x8;
  fVar1 = AP_F4((p2->m_Matrix).col[0])[0] * fVar17 + 0.0f;
  fVar2 = AP_F4((p2->m_Matrix).col[0])[1] * fVar17 + 0.0f;
  fVar5 = AP_F4((p2->m_Matrix).col[0])[2] * fVar17 + 0.0f;
  fVar17 = AP_F4((p2->m_Matrix).col[1])[0] * fVar16 + 0.0f;
  fVar3 = AP_F4((p2->m_Matrix).col[1])[1] * fVar16 + 0.0f;
  fVar6 = AP_F4((p2->m_Matrix).col[1])[2] * fVar16 + 0.0f;
  fVar19 = AP_F4((p2->m_Matrix).col[3])[0];
  fVar20 = AP_F4((p2->m_Matrix).col[3])[1];
  fVar21 = AP_F4((p2->m_Matrix).col[3])[2];
  fVar22 = AP_F4((p2->m_Matrix).col[3])[3];
  fVar16 = AP_F4((p2->m_Matrix).col[2])[0] * fVar18 + 0.0f;
  fVar4 = AP_F4((p2->m_Matrix).col[2])[1] * fVar18 + 0.0f;
  fVar7 = AP_F4((p2->m_Matrix).col[2])[2] * fVar18 + 0.0f;
  fVar18 = fVar19 - fVar1;
  fVar9 = fVar20 - fVar2;
  fVar11 = fVar21 - fVar5;
  fVar13 = fVar22 - 0.0f;
  fVar8 = fVar18 - fVar17;
  fVar10 = fVar9 - fVar3;
  fVar12 = fVar11 - fVar6;
  fVar14 = fVar13 - 0.0f;
  fVar19 = fVar19 + fVar1;
  fVar20 = fVar20 + fVar2;
  fVar21 = fVar21 + fVar5;
  fVar22 = fVar22 + 0.0f;
  fVar1 = fVar19 - fVar17;
  fVar2 = fVar20 - fVar3;
  fVar5 = fVar21 - fVar6;
  fVar15 = fVar22 - 0.0f;
  fVar18 = fVar18 + fVar17;
  fVar9 = fVar9 + fVar3;
  fVar11 = fVar11 + fVar6;
  fVar13 = fVar13 + 0.0f;
  fVar19 = fVar19 + fVar17;
  fVar20 = fVar20 + fVar3;
  fVar21 = fVar21 + fVar6;
  fVar22 = fVar22 + 0.0f;
  AP_SET4(p3[7].m_Vector, fVar8 - fVar16, fVar10 - fVar4, fVar12 - fVar7, fVar14 - 0.0f);
  AP_SET4(p3[1].m_Vector, fVar19 - fVar16, fVar20 - fVar4, fVar21 - fVar7, fVar22 - 0.0f);
  AP_SET4(p3[2].m_Vector, fVar1 + fVar16, fVar2 + fVar4, fVar5 + fVar7, fVar15 + 0.0f);
  AP_SET4(p3[3].m_Vector, fVar1 - fVar16, fVar2 - fVar4, fVar5 - fVar7, fVar15 - 0.0f);
  AP_SET4(p3[4].m_Vector, fVar18 + fVar16, fVar9 + fVar4, fVar11 + fVar7, fVar13 + 0.0f);
  AP_SET4(p3[5].m_Vector, fVar18 - fVar16, fVar9 - fVar4, fVar11 - fVar7, fVar13 - 0.0f);
  AP_SET4(p3[6].m_Vector, fVar8 + fVar16, fVar10 + fVar4, fVar12 + fVar7, fVar14 + 0.0f);
  AP_SET4(p3->m_Vector, fVar19 + fVar16, fVar20 + fVar4, fVar21 + fVar7, fVar22 + 0.0f);
  return;
}

// 0x345b18 _mmCalcCylinderCorners
void _mmCalcCylinderCorners(struct PHcylinder *p1, struct MAm4 *p2, struct MAv3 *p3) {
	// The w lanes the PS2 takes from the upper bits of a GPR moved with qmtc2 are 0 here.
	float col0[4], col1[4], col2[4], col3[4];
	for (int i = 0; i < 4; i++) {
		col0[i] = AP_F4(p2->m_Matrix.col[0])[i];
		col1[i] = AP_F4(p2->m_Matrix.col[1])[i];
		col2[i] = AP_F4(p2->m_Matrix.col[2])[i];
		col3[i] = AP_F4(p2->m_Matrix.col[3])[i];
	}
	// half axis along col1
	float axis[4] = {vu0_mul(col1[0], p1->height), vu0_mul(col1[1], p1->height), vu0_mul(col1[2], p1->height), 0.0f};
	float top[4], bottom[4]; // vf13, vf7
	if (0.0f < col1[1]) {
		v4sub(top, col3, axis);
		v4add(bottom, col3, axis);
	}
	else {
		v4sub(bottom, col3, axis);
		v4add(top, col3, axis);
	}
	float r = p1->radius;
	float out[8][4];
	if (0.9f < __builtin_fabsf(col1[1])) {
		// near vertical: cap directions from col0 / col2
		float a[4], c[4];
		for (int i = 0; i < 4; i++) {
			a[i] = vu0_mul(col0[i], r);
			c[i] = vu0_mul(col2[i], r);
		}
		for (int i = 0; i < 3; i++) {
			a[i] = vu0_add(0.0f, a[i]);
			c[i] = vu0_add(0.0f, c[i]);
		}
		a[3] = 0.0f; // vsub.w vf11, vf0, vf0
		c[3] = 0.0f;
		float d1[4], d2[4];
		v4add(d1, a, c);
		v4sub(d2, c, a);
		v4normalize(d1);
		v4normalize(d2);
		float e1[4] = {vu0_mul(d1[0], r), vu0_mul(d1[1], r), vu0_mul(d1[2], r), 0.0f};
		float e2[4] = {vu0_mul(d2[0], r), vu0_mul(d2[1], r), vu0_mul(d2[2], r), 0.0f};
		v4sub(out[7], top, e2);
		v4sub(out[1], top, a);
		v4add(out[2], top, c);
		v4sub(out[3], top, c);
		v4add(out[4], top, e1);
		v4sub(out[5], top, e1);
		v4add(out[6], top, e2);
		v4add(out[0], top, a);
	}
	else {
		// cap directions from col1 x Y and col1 x (col1 x Y), not normalised
		const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		float u[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		v3cross(u, col1, up);
		float w[4] = {0.0f, 0.0f, 0.0f, col1[3]};
		v3cross(w, col1, u);
		float eu[4] = {vu0_mul(u[0], r), vu0_mul(u[1], r), vu0_mul(u[2], r), 0.0f};
		float ew[4] = {vu0_mul(w[0], r), vu0_mul(w[1], r), vu0_mul(w[2], r), 0.0f};
		v4sub(out[7], bottom, ew);
		v4sub(out[1], top, eu);
		v4add(out[2], top, ew);
		v4sub(out[3], top, ew);
		v4add(out[4], bottom, eu);
		v4sub(out[5], bottom, eu);
		v4add(out[6], bottom, ew);
		v4add(out[0], top, eu);
	}
	for (int i = 0; i < 8; i++) {
		v4store(&p3[i], out[i]);
	}
}


// ---- added 2026-12-11: functions of this PS2 file the skeleton generator left out ----------------------------
// _terrainCollisionData is only forward-declared in STABS (dpl.h: an opaque enum); its PS2 layout from the asm of
// 0x345e78 / 0x346068 / 0x3462a8: depth (+0x0), the PHterrainData the callback fills (+0x10, height at +0x20),
// the colliding primitive (+0x30), the contact point (+0x40).
struct TerrainCollisionDataLayout {
	float depth;
	float pad0[3];
	PHterrainData terrain;
	PHprimitive *primitive;
	alignas(16) MAv3 contact;
};
static inline TerrainCollisionDataLayout *tcd(_terrainCollisionData *p) { return reinterpret_cast<TerrainCollisionDataLayout *>(p); }

// d = m * v (vmulax / vmadday / vmaddaz / vmaddw: ACC chain over the 4 columns)
static void tc_mul_m4v4(float *d, const MAm4 *m, const float *v) {
	const float *c0 = AP_F4(m->m_Matrix.col[0]), *c1 = AP_F4(m->m_Matrix.col[1]);
	const float *c2 = AP_F4(m->m_Matrix.col[2]), *c3 = AP_F4(m->m_Matrix.col[3]);
	for (int i = 0; i < 4; i++)
		d[i] = vu0_add(vu0_add(vu0_add(vu0_mul(c0[i], v[0]), vu0_mul(c1[i], v[1])), vu0_mul(c2[i], v[2])), vu0_mul(c3[i], v[3]));
}
// world = p3 * primitive->transform, column by column
static void tc_world_matrix(MAm4 *out, PHprimitive *prim, const MAm4 *p3) {
	float col[4][4];
	for (int c = 0; c < 4; c++) tc_mul_m4v4(col[c], p3, AP_F4(prim->transform.m_Matrix.col[c]));
	for (int c = 0; c < 4; c++)
		for (int i = 0; i < 4; i++) AP_F4(out->m_Matrix.col[c])[i] = col[c][i];
}
// a deeper corner becomes the best contact: the two result slots swap (*p5 = *p4, *p4 = node), the new *p5 keeps the depth
static void tc_take_contact(_terrainCollisionData **p4, _terrainCollisionData **p5, TerrainCollisionDataLayout *&node,
		float depth, const MAv3 *corner) {
	node->depth = depth;
	for (int i = 0; i < 4; i++) AP_F4(node->contact.m_Vector)[i] = AP_F4(corner->m_Vector)[i];
	*p5 = *p4;
	*p4 = reinterpret_cast<_terrainCollisionData *>(node);
	node = tcd(*p5);
	node->depth = depth;
}

// 0x345e78 _mmTerrainToVerticalCylinderCD (no dpl.h prototype: static here, PS2 runs its own copy)
static long _mmTerrainToVerticalCylinderCD(PHcylinder *cyl, void (*cb)(struct MAv3 *, struct PHterrainData *), MAm4 *m,
		_terrainCollisionData **p4, _terrainCollisionData **p5) {
	const float r = cyl->radius;
	float a[4], b[4], n1[4], n2[4], pos[4], corners[8][4];
	for (int i = 0; i < 3; i++) {
		a[i] = vu0_add(0.0f, vu0_mul(AP_F4(m->m_Matrix.col[0])[i], r));   // vmulx + vadd.xyz vf0
		b[i] = vu0_add(0.0f, vu0_mul(AP_F4(m->m_Matrix.col[2])[i], r));
	}
	a[3] = 0.0f;   // vsub.w vf0, vf0
	b[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		n1[i] = vu0_add(a[i], b[i]);
		n2[i] = vu0_sub(b[i], a[i]);
	}
	v4normalize(n1);   // vrsqrt Q, vf0w, |n|^2 ; vmulq.xyzw
	v4normalize(n2);
	float w3 = AP_F4(m->m_Matrix.col[3])[3];   // the w lane of the radius GPR is col3.w (lq $2, 48($6) before mfc1)
	float s1[4] = {vu0_mul(n1[0], r), vu0_mul(n1[1], r), vu0_mul(n1[2], r), w3};
	float s2[4] = {vu0_mul(n2[0], r), vu0_mul(n2[1], r), vu0_mul(n2[2], r), w3};
	const float h = cyl->height;
	const float twoH = h + h;
	for (int i = 0; i < 4; i++) pos[i] = AP_F4(m->m_Matrix.col[3])[i];
	pos[1] = pos[1] + h;
	for (int i = 0; i < 4; i++) {
		corners[0][i] = vu0_add(pos[i], a[i]);
		corners[1][i] = vu0_sub(pos[i], a[i]);
		corners[2][i] = vu0_add(pos[i], b[i]);
		corners[3][i] = vu0_sub(pos[i], b[i]);
		corners[4][i] = vu0_add(pos[i], s1[i]);
		corners[5][i] = vu0_sub(pos[i], s1[i]);
		corners[6][i] = vu0_add(pos[i], s2[i]);
		corners[7][i] = vu0_sub(pos[i], s2[i]);
	}
	TerrainCollisionDataLayout *node = tcd(*p5);
	float best = node->depth;
	for (int k = 0; k < 8; k++) {
		MAv3 *corner = reinterpret_cast<MAv3 *>(corners[k]);
		cb(corner, &node->terrain);
		float y = AP_F4(corner->m_Vector)[1] - twoH;
		AP_F4(corner->m_Vector)[1] = y;
		float depth = node->terrain.height - y;
		if (best < depth) {
			best = depth;
			tc_take_contact(p4, p5, node, depth, corner);
		}
	}
	return 0.0f < best ? 5 : 6;
}

// 0x346068 _mmTerrainToSphereCD (no dpl.h prototype: static here)
static long _mmTerrainToSphereCD(PHsphere *sph, void (*cb)(struct MAv3 *, struct PHterrainData *), MAm4 *m,
		_terrainCollisionData **p4, _terrainCollisionData **p5) {
	const float r = sph->radius;
	const float r866 = r * 0.8660254f;   // 0x3f5db37d
	const float rHalf = r * -0.5f;
	float c[4] = {AP_F4(m->m_Matrix.col[3])[0], AP_F4(m->m_Matrix.col[3])[1], AP_F4(m->m_Matrix.col[3])[2], 0.0f};
	for (int i = 0; i < 3; i++) c[i] = vu0_add(0.0f, c[i]);
	const float o0[4] = {r, 0.0f, 0.0f, 0.0f};
	const float o1[4] = {rHalf, 0.0f, -r866, 0.0f};
	const float o2[4] = {rHalf, 0.0f, r866, 0.0f};
	float pts[3][4];
	for (int i = 0; i < 4; i++) {
		pts[0][i] = vu0_add(c[i], o0[i]);
		pts[1][i] = vu0_add(c[i], o1[i]);
		pts[2][i] = vu0_add(c[i], o2[i]);
	}
	TerrainCollisionDataLayout *node = tcd(*p5);
	float best = node->depth;
	for (int k = 0; k < 3; k++) {
		cb(reinterpret_cast<MAv3 *>(pts[k]), &node->terrain);
		pts[k][1] = node->terrain.height;
	}
	float e1[4], e2[4], n[4];
	for (int i = 0; i < 4; i++) {
		e1[i] = vu0_sub(pts[1][i], pts[0][i]);
		e2[i] = vu0_sub(pts[2][i], pts[0][i]);
	}
	v3cross(n, e1, e2);   // vopmula / vopmsub: n.xyz = e1 x e2
	n[3] = e1[3];
	float sum = vu0_add(vu0_add(vu0_mul(n[0], n[0]), vu0_mul(n[1], n[1])), vu0_mul(n[2], n[2]));
	float inv = 1.0f / sqrtf(sum);   // rsqrt.s (FPU)
	float nn[4] = {vu0_mul(n[0], inv), vu0_mul(n[1], inv), vu0_mul(n[2], inv), 0.0f};
	float dP = vu0_add(vu0_add(vu0_mul(nn[0], pts[0][0]), vu0_mul(nn[1], pts[0][1])), vu0_mul(nn[2], pts[0][2]));
	float dC = vu0_add(vu0_add(vu0_mul(nn[0], c[0]), vu0_mul(nn[1], c[1])), vu0_mul(nn[2], c[2]));
	float depth = (r + dP) - dC;
	if (best < depth) {
		best = depth;
		node->depth = depth;
		for (int i = 0; i < 3; i++) AP_F4(node->contact.m_Vector)[i] = vu0_sub(c[i], vu0_mul(nn[i], r));
		AP_F4(node->contact.m_Vector)[3] = 0.0f;
		cb(&node->contact, &node->terrain);
		*p5 = *p4;
		*p4 = reinterpret_cast<_terrainCollisionData *>(node);
		node = tcd(*p5);
		node->depth = best;
	}
	return 0.0f < best ? 5 : 6;
}

// 0x345d08 _mmTerrainToPrimitiveCD (no skeleton marker: added 2026-12-11)
unsigned int _mmTerrainToPrimitiveCD(struct PHprimitive *p1, void (*p2)(struct MAv3 *, struct PHterrainData *), struct MAm4 *p3) {
	MAm4 world;
	tc_world_matrix(&world, p1, p3);
	unsigned char flag = (unsigned char)p1->flag;   // lbu 0x50
	MAv3 corners[8];
	PHterrainData terrain;
	if (flag == 0) {
		_mmCalcBoxCorners(reinterpret_cast<PHbox *>(p1), &world, corners);
	} else if (flag == 1) {
		_mmCalcCylinderCorners(reinterpret_cast<PHcylinder *>(p1), &world, corners);
	} else {
		return 6;
	}
	for (int k = 0; k < 8; k++) {
		p2(&corners[k], &terrain);
		if (AP_F4(corners[k].m_Vector)[1] < terrain.height) {
			return 5;
		}
	}
	return 6;
}

// 0x3462a8 _mmTerrainToPrimitiveCD (no skeleton marker: added 2026-12-11)
long _mmTerrainToPrimitiveCD(struct PHprimitive *p1, void (*p2)(struct MAv3 *, struct PHterrainData *), struct MAm4 *p3,
		_terrainCollisionData **p4, _terrainCollisionData **p5) {
	MAm4 world;
	tc_world_matrix(&world, p1, p3);
	unsigned char flag = (unsigned char)p1->flag;   // lbu 0x50
	long result;
	if (flag == 2) {
		result = _mmTerrainToSphereCD(reinterpret_cast<PHsphere *>(p1), p2, &world, p4, p5);
	} else if (flag > 2) {
		return 6;
	} else if (flag == 1 && fabsf(AP_F4(world.m_Matrix.col[1])[1] - 1.0f) < 1e-05f) {   // 0x3727c5ac
		result = _mmTerrainToVerticalCylinderCD(reinterpret_cast<PHcylinder *>(p1), p2, &world, p4, p5);
	} else {
		MAv3 corners[8];
		TerrainCollisionDataLayout *node = tcd(*p5);
		if (flag == 0) {
			_mmCalcBoxCorners(reinterpret_cast<PHbox *>(p1), &world, corners);
		} else {
			_mmCalcCylinderCorners(reinterpret_cast<PHcylinder *>(p1), &world, corners);
		}
		float best = node->depth;
		for (int k = 0; k < 8; k++) {
			p2(&corners[k], &node->terrain);
			float depth = node->terrain.height - AP_F4(corners[k].m_Vector)[1];
			if (best < depth) {
				best = depth;
				tc_take_contact(p4, p5, node, depth, &corners[k]);
			}
		}
		result = 0.0f < best ? 5 : 6;
	}
	if (result == 5) {
		tcd(*p4)->primitive = p1;
	}
	return result;
}

// 0x346568 mmBoundingBoxToTerrainCollisionDetection (no skeleton marker: added 2026-12-11)
// probes four top corners of the bounding box (y = max.y); 5 as soon as the terrain is above min.y
unsigned int mmBoundingBoxToTerrainCollisionDetection(PHbaseObj *p1, void (*p2)(struct MAv3 *, struct PHterrainData *)) {
	const float minY = p1->m_boundsMin[1];
	alignas(16) float point[4] = {p1->m_boundsMax[0], p1->m_boundsMax[1], p1->m_boundsMax[2], p1->m_boundsMax[3]};
	PHterrainData terrain;
	p2(reinterpret_cast<MAv3 *>(point), &terrain);
	if (minY < terrain.height) return 5;
	point[0] = p1->m_boundsMin[0];
	p2(reinterpret_cast<MAv3 *>(point), &terrain);
	if (minY < terrain.height) return 5;
	point[2] = p1->m_boundsMin[2];
	p2(reinterpret_cast<MAv3 *>(point), &terrain);
	if (minY < terrain.height) return 5;
	point[0] = p1->m_boundsMax[0];
	p2(reinterpret_cast<MAv3 *>(point), &terrain);
	if (minY < terrain.height) return 5;
	return 6;
}

// 0x346650 mmObjectToTerrainCollisionDetection (no skeleton marker: added 2026-12-11)
long mmObjectToTerrainCollisionDetection(PHbaseObj *p1, void (*p2)(struct MAv3 *, struct PHterrainData *), PHclosestPoints *p3) {
	PHcollisionModel *model = p1->field_0xc;
	TerrainCollisionDataLayout nodeA, nodeB;   // the two result slots (PS2 stack +0x0 / +0x50)
	_terrainCollisionData *slotA = reinterpret_cast<_terrainCollisionData *>(&nodeA);
	_terrainCollisionData *slotB = reinterpret_cast<_terrainCollisionData *>(&nodeB);
	if (mmBoundingBoxToTerrainCollisionDetection(p1, p2) == 6) {
		return 6;
	}
	tcd(slotB)->depth = 0.0f;
	MAm4 objMatrix;   // the object's matrix (PS2 +0x10; copied: not 16-byte aligned in the PC PHbaseObj)
	memcpy(&objMatrix, &p1->field_0x10, sizeof(objMatrix));
	long result;
	if (model->count == 1) {
		result = _mmTerrainToPrimitiveCD(dpl_ptr32<struct PHprimitive>(model->primitives), p2, &objMatrix, &slotA, &slotB);
	} else {
		result = (long)_mmTerrainToPrimitiveCD(dpl_ptr32<struct PHprimitive>(model->primitives), p2, &objMatrix);
		if (result != 5) {
			return result;
		}
		result = 6;
		for (int i = 1; i < model->count; i++) {   // the PS2 loop starts at primitive 1
			result = _mmTerrainToPrimitiveCD(&dpl_ptr32<struct PHprimitive>(model->primitives)[i], p2, &objMatrix, &slotA, &slotB);
		}
	}
	if (result != 5) {
		return result;
	}
	TerrainCollisionDataLayout *best = tcd(slotA);
	float *out = &p3->field_0x0;
	for (int i = 0; i < 4; i++) out[i] = vu0_sub(AP_F4(best->contact.m_Vector)[i], AP_F4(objMatrix.m_Matrix.col[3])[i]);
	p3->field_0x10 = AP_F4(best->contact.m_Vector)[0];
	p3->field_0x14 = best->terrain.height;
	p3->field_0x18 = AP_F4(best->contact.m_Vector)[2];
	p3->field_0x1c = 0.0f;
	memcpy(&p3->field_0x20, &best->terrain.normal, 16);
	uint32_t one = 1;
	memcpy(&p3->field_0x34, &one, 4);   // sw 1 (an int in a float slot)
	p3->field_0x30 = best->depth;
	p3->field_0x40 = ((unsigned char *)&best->primitive->flag)[1];   // lbu 0x51
	p3->field_0x44 = (unsigned int)best->terrain.materialIndex;
	p3->field_0x5c = 0xffffffffu;
	p3->field_0x58 = (int)(best->primitive - dpl_ptr32<struct PHprimitive>(model->primitives));   // (diff * 0xaaaaaaab) >> 5 = index of the 0x60-byte primitive
	return result;
}
