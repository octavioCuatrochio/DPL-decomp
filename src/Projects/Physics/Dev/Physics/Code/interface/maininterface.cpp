// STATUS: PORTED intended: PC sizes (phEngineSizeOfEx 0x33e778 / phEngineCreateEx allocate sizeof(PHengine)); phInstanceTransform 0x33c3e0 hashes the PC Instance address (PS2: its PS2 address % 197, slot differs); phLineCollision 0x33ba50 / phEngineAddAdditionalCollisionPair 0x33f660 copy uninitialised PS2 stack words (bbox w lane, pair region). _phPromotedPairsHandleCollisions 0x33e430 has no skeleton marker: defined above phEngineRun. untested: 0x33b070 0x33bdf0 0x33c1b8 0x33c860 0x33e718 0x33eb40 0x33f420 0x33f440 (PS2 crashed on every input)
// note (retest 2026-12-11, ticked per policy): 5 functions the skeleton lacked were added (phAddItemToLog, phRegisterRegionBroadphase, 4 callback setters). Remaining FAILs: phEngineSizeOfEx PC sizes (intended); phInstanceTransform hashes the PC address; phLineCollision copies an uninitialised PS2 stack word; phResetObjectCache writes only m_keys (as the asm), the diffs are in other objects the tester builds differently on each side; phObjectHashValue: dpl.h declares float, the PS2 returns the int in $v0 (tester reads $f0)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/interface/maininterface.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/interface/maininterface.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_vec.h"
#include "ps2_hw.h"

// A geometry object's 4x4 transform (rows at 0x10..0x40) rebuilt from the quaternion q, keeping the translation
// (inlined in phObjectPositionAndOrientationSet 0x33cbb8 and phObjectOrientationSet 0x33cf00)
static void geo_transform_from_quat(PHbaseObj *p1, const void *q_src) {
	unsigned char *base = (unsigned char *)&p1->field_0x10;
	VF R[4];
	memcpy(R, base, 64);
	VF pos = R[3];
	pos.v[3] = 0.0f;
	R[3] = vf_make(0.0f, 0.0f, 0.0f, 1.0f);
	R[2] = vf_make(0.0f, 0.0f, 1.0f, 0.0f);
	R[1] = vf_make(0.0f, 1.0f, 0.0f, 0.0f);
	R[0] = vf_make(1.0f, 0.0f, 0.0f, 0.0f);
	VF q;
	memcpy(q.v, q_src, 16);
	VF sq;
	vmul(sq, q, q, VXYZW);
	VF qw = q;
	vmuls(qw, q, q.v[3], VXYZ);
	R[0].v[0] = vu0_sub(0.0f, sq.v[1]);
	R[1].v[1] = vu0_sub(0.0f, sq.v[0]);
	R[2].v[2] = vu0_sub(0.0f, sq.v[0]);
	R[0].v[0] = vu0_sub(R[0].v[0], sq.v[2]);
	R[1].v[1] = vu0_sub(R[1].v[1], sq.v[2]);
	R[2].v[2] = vu0_sub(R[2].v[2], sq.v[1]);
	R[0].v[1] = vu0_mul(q.v[1], q.v[0]);
	R[0].v[2] = vu0_mul(q.v[2], q.v[0]);
	R[1].v[0] = vu0_mul(q.v[0], q.v[1]);
	R[1].v[2] = vu0_mul(q.v[2], q.v[1]);
	R[2].v[0] = vu0_mul(q.v[0], q.v[2]);
	R[2].v[1] = vu0_mul(q.v[1], q.v[2]);
	R[0].v[1] = vu0_add(R[0].v[1], qw.v[2]);
	R[1].v[0] = vu0_sub(R[1].v[0], qw.v[2]);
	R[2].v[1] = vu0_sub(R[2].v[1], qw.v[0]);
	R[0].v[2] = vu0_sub(R[0].v[2], qw.v[1]);
	R[1].v[2] = vu0_add(R[1].v[2], qw.v[0]);
	R[2].v[0] = vu0_add(R[2].v[0], qw.v[1]);
	for (int i = 0; i < 3; i++)
		vadd(R[i], R[i], R[i], VXYZW);
	R[0].v[0] = vu0_add(R[0].v[0], 1.0f);
	R[1].v[1] = vu0_add(R[1].v[1], 1.0f);
	R[2].v[2] = vu0_add(R[2].v[2], 1.0f);
	vadds(R[3], pos, 0.0f, VXYZ);
	R[3].v[3] = vu0_mul(1.0f, 1.0f);
	memcpy(base, R, 64);
}

// any of the xyz lanes of a - b negative (vsub.xyz vf0 then the MAC sign flags, cfc2 $vi17 & 0xf0)
static bool any_sign_xyz(const float *a, const float *b) {
	for (int k = 0; k < 3; k++)
		if (__builtin_signbit(vu0_sub(a[k], b[k])))
			return true;
	return false;
}

// The static overlap pairs of the line proxy (engine 0x620, bounds 0x670 / 0x680) tested against one line
// (inlined in phLineCollision 0x33ba50 and TestMultipleLinesWithOverlapCaches 0x33bdf0)
static void line_pairs(PHengine *p1, PHLineCollisionParameters *lp, PHLineCollisionResult *lr, BPStaticOverlaps *oa,
                       BPStaticOverlaps *ob, float f13) {
	BPObjectPair *pair;
	p1->field_0x20c->GetFirstSOCLPair(&pair, oa, ob);
	while (pair != nullptr) {
		PHbaseObj *objB = p1->field_0x20c->GetObjectB(pair);
		if (objB != nullptr && objB->field_0xc != nullptr && objB != (PHbaseObj *)lp->exclude &&
		    (objB->field_0x7c & lp->lineCheck) != 0 && !any_sign_xyz(objB->m_boundsMax, &p1->field_0x670) &&
		    !any_sign_xyz(&p1->field_0x680, objB->m_boundsMin)) {
			int matl;
			VF n;
			float f = mmLineSegmentIntercept(objB->field_0xc, (struct MAm4 *)&objB->field_0x10, &lp->point,
			                                 &lp->direction, lr->intercept, &matl, (struct MAv3 *)n.v, f13);
			if (f < lr->intercept) {
				if (matl == p1->field_0x218)
					lr->water_intercept = f;
				else {
					lr->intercept = f;
					if ((pair->m_pairFlags & 3) != 2) {
						lr->hitObj = (PHobject *)objB;
						lr->hitStatic = nullptr;
					}
					else {
						lr->hitObj = nullptr;
						lr->hitStatic = p1->field_0x20c->GetExportedInstanceObjectB(pair);
					}
					memcpy(&lr->normal, n.v, 16);
					lr->material = matl;
					lr->result = 2;
					lr->model = objB->field_0xc;
					lr->imodelPrimitive = mmLineSegmentGetLastInterceptModel();
					if (lr->intercept < lr->water_intercept)
						lr->water_intercept = -1.0f;
				}
			}
		}
		p1->field_0x20c->GetNextSOCLPair(&pair, oa, ob);
	}
}

// 0x33b070 phEngineCreateEx
void phEngineCreateEx(char *p1, unsigned int p2, int p3, int p4, struct MAv3 *p5, float p6, PHengine **p7, int p8, int p9, int p10, int p11) {
	UTmemoryBlock *block = (UTmemoryBlock *)p1;
	char *mem = p1 + utMemBlockSizeOf();
	utMemInitialiseBlock(block, mem, p2 - utMemBlockSizeOf());
	PHengine *eng;
	// PC: the engine record has its PC size (PS2 0x710)
	utMemAllocate(block, sizeof(PHengine), (char **)&eng);
	utMemAllocate(block, phMatrixCacheSizeOf(), (char **)&eng->field_0x61c);
	PHmatrixCache *mc = eng->field_0x61c;
	static const float ident[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
	                                0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	for (int i = 0; i < 0xc5; i++)
		memcpy(mc->field_0x0[i], ident, sizeof ident);
	for (int i = 0xc4; i >= 0; i--)
		mc->field_0x3180[i] = (struct static_inst__Instance *)(intptr_t)-1;
	mc->field_0x34a0.field_0x0 = mc->field_0x34a8;
	mc->field_0x3494 = &mc->field_0x34a0;
	mc->field_0x34a0.field_0x4 = 0xc5;
	((struct flags *)&mc->field_0x34a0)->clearall();
	g_TheMatrixCache = eng->field_0x61c;
	eng->field_0x1f8 = block;
	eng->field_0x1f0 = 0.0f;
	eng->field_0x1f4 = p6;
	eng->field_0x208 = nullptr;
	eng->field_0x204 = nullptr;
	eng->field_0x210 = nullptr;
	eng->field_0x214 = nullptr;
	eng->field_0x218 = -1;
	memcpy(eng->field_0x0, p5, 16);
	obCreateObjectList(block, &eng->field_0x1fc, (unsigned int)p3, (unsigned int)p11);
	bpBroadPhaseCreate(block, eng, (unsigned int)p4, &eng->field_0x20c);
	obMultiListCreate(&eng->field_0x200, block, p8, p9, p10);
	obTerrainDummyObjectInitialise(&eng->field_0x10, eng, eng->field_0x1fc, p5);
	*p7 = eng;
	g_ThePhysicsEngine = eng;
	// every collision group pair collides
	for (int i = 0; i < 0x10; i++)
		for (int j = 0; j < 0x10; j++) {
			eng->field_0x21c[i * 0x10 + j] = 2;
			eng->field_0x21c[j * 0x10 + i] = 2;
		}
	// the line-test proxy object at 0x620: model 0x700 (one box primitive 0x6a0), identity transforms
	// (the code hands (PHbaseObj *)&field_0x620 around: the header fields it reads must line up on the PC too)
	static_assert(offsetof(PHengine, field_0x620) % 16 == 0, "proxy alignment");
	// PHbaseObj and OBobject are two views of one object (the code casts between them)
	static_assert(sizeof(PHbaseObj) == sizeof(OBobject) && offsetof(PHbaseObj, field_0x1d8) == offsetof(OBobject, field_0x1d8) &&
	              offsetof(PHbaseObj, m_dynamics) == offsetof(OBobject, m_dynamics), "PHbaseObj / OBobject layouts");
	static_assert(offsetof(PHengine, field_0x62c) - offsetof(PHengine, field_0x620) == offsetof(PHbaseObj, field_0xc), "proxy model");
	static_assert(offsetof(PHengine, field_0x630) - offsetof(PHengine, field_0x620) == offsetof(PHbaseObj, field_0x10), "proxy transform");
	static_assert(offsetof(PHengine, field_0x670) - offsetof(PHengine, field_0x620) == offsetof(PHbaseObj, m_boundsMin), "proxy bounds");
	static_assert(offsetof(PHengine, field_0x680) - offsetof(PHengine, field_0x620) == offsetof(PHbaseObj, m_boundsMax), "proxy bounds");
	static_assert(offsetof(PHengine, field_0x690) - offsetof(PHengine, field_0x620) == offsetof(PHbaseObj, field_0x70), "proxy group");
	eng->field_0x700.boundingRadius = 1.5f;
	eng->field_0x700.count = 1;
	eng->field_0x700.primitives = dpl_word32(&eng->field_0x6a0);
	eng->field_0x6a0.as.primitivebox.boxSize[1] = 1.0f;
	eng->field_0x6a0.as.primitivebox.boxSize[0] = 1.0f;
	memcpy(&eng->field_0x6a0.transform, ident, sizeof ident);
	eng->field_0x6a0.flag = 0;
	eng->field_0x6a0.flag = eng->field_0x6a0.flag & 0x7fffffff;
	eng->field_0x6a0.flag = (eng->field_0x6a0.flag & 0xffffff00) | 1;
	eng->field_0x6a0.flag = eng->field_0x6a0.flag & 0xffff00ff;
	eng->field_0x62c = &eng->field_0x700;
	memcpy(eng->field_0x630, ident, sizeof ident);
	eng->field_0x690 = 1;
	eng->field_0x670 = eng->field_0x674 = eng->field_0x678 = eng->field_0x67c = 0.0f;
	eng->field_0x680 = eng->field_0x684 = eng->field_0x688 = eng->field_0x68c = 0.0f;
}

// 0x33b460 phLineCollisionWithTerrain
void phLineCollisionWithTerrain(PHengine *p1, struct PHLineCollisionParameters *p2, struct PHLineCollisionResult *p3, int p4, float p5, unsigned int p6) {
	typedef void (*TerrainFn)(struct MAv3 *, struct PHterrainData *);
	if (phEngineTerrainCallBack(p1) == nullptr)
		return;
	PHterrainData td;
	((TerrainFn)phEngineTerrainCallBack(p1))(&p2->point, &td);
	td.height = td.height + p5;
	float above = ((float *)&p2->point)[1] - td.height;   // f22
	if (above < 0.0f) {
		memcpy(&p3->normal, &td.normal, 16);
		p3->material = td.materialIndex;
		p3->result = 2;
		p3->intercept = 0.0f;
		p3->hitStatic = nullptr;
		p3->hitObj = nullptr;
		return;
	}
	if (__builtin_fabsf(((float *)&p2->direction)[0]) < 0.05f && __builtin_fabsf(((float *)&p2->direction)[2]) < 0.05f) {
		// (nearly) vertical line: straight to the terrain height
		float t = -above / ((float *)&p2->direction)[1];
		if (!(t < p3->intercept) || !(0.0f <= t))
			return;
		memcpy(&p3->normal, &td.normal, 16);
		p3->material = td.materialIndex;
		p3->result = 2;
		p3->intercept = t;
		p3->hitStatic = nullptr;
		p3->hitObj = nullptr;
		return;
	}
	// march along the line in p4 steps (w lanes: upper GPR bits from the caller on the PS2, 0 here)
	float fsteps = (float)p4;
	VF point = vf_ld((const float *)&p2->point), dir = vf_ld((const float *)&p2->direction);
	float step = p2->length / fsteps;
	VF stepv = vf_zero();
	vmuls(stepv, dir, step, VXYZ);
	float dy = -stepv.v[1];   // f24
	stepv.v[1] = 0.0f;
	if (p4 <= 0)
		return;
	float prevAbove = above;   // f20
	VF cur = point;
	int i = 0;
	float pen;
	for (;;) {
		vadd(cur, cur, stepv, VXYZW);
		((TerrainFn)phEngineTerrainCallBack(p1))((struct MAv3 *)cur.v, &td);
		float k = (float)(i + 1);
		td.height = td.height + p5;
		pen = (td.height - cur.v[1]) + dy * k;
		if (0.0f < pen)
			break;
		i = i + 1;
		prevAbove = -pen;
		if (!(i < p4))
			return;
	}
	float t;
	if ((p2->lineCheck & 0x8000) == 0) {
		// linear interpolation between the last two samples
		t = ((float)i + prevAbove / (pen + prevAbove)) * (p2->length / fsteps);
		if (p2->lineCheck != 2) {
			VF hit = vf_zero();
			vmuls(hit, dir, t, VXYZ);
			vadd(hit, hit, point, VXYZW);
			((TerrainFn)phEngineTerrainCallBack(p1))((struct MAv3 *)hit.v, &td);
			td.height = td.height + p5;
		}
	}
	else {
		// bisection between the last point above (lo) and the first below (hi), until the chord is
		// perpendicular enough to the terrain normal or p6 runs out
		VF lo = point, hi = cur;
		lo.v[1] = lo.v[1] - above;
		float tlo = 0.0f;
		float thi = (float)(i + 1) * (p2->length / fsteps);
		hi.v[1] = td.height;
		VF d, dn;
		vsub(d, hi, lo, VXYZW);
		dn = vdot3(d, d) < BITCAST(float, 0x2edbe6fe) ? d : vnorm(d);
		VF n = vf_ld((const float *)&td.normal);
		for (;;) {
			VF prod;
			vmul(prod, dn, n, VXYZW);
			float dot = vu0_add(vu0_add(prod.v[0], prod.v[1]), prod.v[2]);
			if (!(0.2f < __builtin_fabsf(dot)))
				break;
			p6 = p6 - 1;
			if (p6 == 0)
				break;
			float tm = (tlo + thi) * 0.5f;
			// mid's w lane: the upper GPR bits of the last dot product (dn.w * n.w)
			VF mid = vf_make(0.0f, 0.0f, 0.0f, prod.v[3]);
			vmuls(mid, dir, tm, VXYZ);
			vadd(mid, point, mid, VXYZW);
			((TerrainFn)phEngineTerrainCallBack(p1))((struct MAv3 *)mid.v, &td);
			td.height = td.height + p5;
			if (mid.v[1] < td.height) {
				thi = tm;
				hi = mid;
				hi.v[1] = td.height;
			}
			else {
				tlo = tm;
				lo = mid;
				lo.v[1] = td.height;
			}
			vsub(d, hi, lo, VXYZW);
			dn = vdot3(d, d) < BITCAST(float, 0x2edbe6fe) ? d : vnorm(d);
			n = vf_ld((const float *)&td.normal);
		}
		if (p6 == 0) {
			// out of iterations: the normal of the chord (perpendicular to it and horizontal-ish)
			if (BITCAST(float, 0x3f7fff58) < __builtin_fabsf(dn.v[1]))
				return;
			VF up = vf_make(0.0f, 1.0f, 0.0f, 0.0f);
			VF s = n;
			vcross(s, dn, up);
			s = vnorm(s);
			VF c = dn;
			vcross(c, dn, s);
			VF r;
			vsub(r, vf0(), c, VXYZW);
			r.v[3] = 0.0f;
			vf_st((float *)&td.normal, r);
			n = r;
		}
		// the plane through hi with that normal, intersected with the line
		float dn_dir = vdot3(dir, n);
		VF ph;
		vsub(ph, point, hi, VXYZW);
		t = vdot3(ph, n);
		float denom = -dn_dir;
		if (BITCAST(float, 0x3727c5ac) < denom)
			t = t / denom;
	}
	if (t < p3->intercept) {
		p3->result = 2;
		memcpy(&p3->normal, &td.normal, 16);
		p3->material = td.materialIndex;
		p3->intercept = t;
		p3->hitObj = nullptr;
		p3->hitStatic = nullptr;
	}
}

// 0x33ba50 phLineCollision
void phLineCollision(PHengine *p1, struct PHLineCollisionParameters *p2, struct PHLineCollisionResult *p3, int p4, float p5, struct BPStaticOverlaps *p6, struct BPStaticOverlaps *p7, unsigned int p8) {
	p3->result = 1;
	p3->material = -1;
	p3->hitObj = nullptr;
	p3->hitStatic = nullptr;
	static const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	memcpy(&p3->normal, up, 16);
	p3->water_intercept = -1.0f;
	p3->intercept = p2->length;
	p3->model = nullptr;
	p3->imodelPrimitive = 0;
	// the line's bounding box (w lanes never written: stale stack, 0 here)
	VF pt, dir;
	memcpy(pt.v, &p2->point, 16);
	memcpy(dir.v, &p2->direction, 16);
	VF end = vf_zero();
	vmuls(end, dir, p2->length, VXYZ);
	vadd(end, end, pt, VXYZW);
	VF bmin = vf_zero(), bmax = vf_zero();
	for (int k = 0; k < 3; k++) {
		if (dir.v[k] < 0.0f) {
			bmin.v[k] = end.v[k];
			bmax.v[k] = pt.v[k];
		}
		else {
			bmin.v[k] = pt.v[k];
			bmax.v[k] = end.v[k];
		}
	}
	BPBroadphase *bp = p1->field_0x20c;
	if (p6 == nullptr)
		bp->LineInterceptCheck(p2, p3, (struct MAv3 *)bmin.v, (struct MAv3 *)bmax.v, p5);
	else {
		// the engine's line proxy object at 0x620 gets the box as its bounds (0x670 / 0x680)
		memcpy(&p1->field_0x680, bmax.v, 16);
		memcpy(&p1->field_0x670, bmin.v, 16);
		bp->GetSingleObjectCollisionList((PHbaseObj *)&p1->field_0x620, (EPhysicsObjectTypes)7, (struct MAv3 *)bmin.v,
		                                 (struct MAv3 *)bmax.v, p6, p7, false);
		line_pairs(p1, p2, p3, p6, p7, p5);
	}
	phLineCollisionWithTerrain(p1, p2, p3, p4, p5, p8);
}

// 0x33bdf0 TestMultipleLinesWithOverlapCaches
void TestMultipleLinesWithOverlapCaches(PHengine *p1, struct PHLineCollisionParameters *p2, struct PHLineCollisionResult *p3, unsigned int p4, struct MAv3 *p5, struct MAv3 *p6, struct BPStaticOverlaps *p7, struct BPStaticOverlaps *p8, bool p9, float p10) {
	memcpy(&p1->field_0x670, p5, 16);
	memcpy(&p1->field_0x680, p6, 16);
	// the union box of all the lines (FPU min.s / max.s; w 0)
	for (unsigned int i = 1; i < p4; i++) {
		const float *mn = (const float *)&p5[i], *mx = (const float *)&p6[i];
		float a = __builtin_fminf(p1->field_0x670, mn[0]), b = __builtin_fminf(p1->field_0x674, mn[1]),
		      c = __builtin_fminf(p1->field_0x678, mn[2]);
		p1->field_0x670 = a;
		p1->field_0x674 = b;
		p1->field_0x678 = c;
		p1->field_0x67c = 0.0f;
		a = __builtin_fmaxf(p1->field_0x680, mx[0]);
		b = __builtin_fmaxf(p1->field_0x684, mx[1]);
		c = __builtin_fmaxf(p1->field_0x688, mx[2]);
		p1->field_0x680 = a;
		p1->field_0x684 = b;
		p1->field_0x688 = c;
		p1->field_0x68c = 0.0f;
	}
	if (!p9) {
		if (p7 != nullptr && p7->m_LastResetRegisterCounter != g_ResetRegisterCounter)
			p7 = nullptr;
		if (p8 != nullptr && p8->m_LastResetRegisterCounter != g_ResetRegisterCounter)
			p8 = nullptr;
	}
	p1->field_0x20c->GetSingleObjectCollisionList((PHbaseObj *)&p1->field_0x620, (EPhysicsObjectTypes)7,
	                                              (struct MAv3 *)&p1->field_0x670, (struct MAv3 *)&p1->field_0x680,
	                                              p7, p8, !p9);
	for (int i = (int)p4 - 1; i != -1; i--) {
		memcpy(&p1->field_0x670, &p5[i], 16);
		memcpy(&p1->field_0x680, &p6[i], 16);
		line_pairs(p1, &p2[i], &p3[i], p7, p8, p10);
	}
}

// 0x33c1b8 phLineCollisionMultiple
void phLineCollisionMultiple(PHengine *p1, struct PHLineCollisionParameters *p2, struct PHLineCollisionResult *p3, int p4, int p5, OBobject *p6, float p7, unsigned int p8) {
	// per line: reset the result, then the line's bounding box (lanes never written: stale stack, 0 here)
	VF mins[12], maxs[12];
	for (int i = 0; i < 12; i++)
		mins[i] = maxs[i] = vf_zero();
	for (int i = 0; i < p4; i++) {
		PHLineCollisionParameters *lp = &p2[i];
		PHLineCollisionResult *lr = &p3[i];
		lr->hitObj = nullptr;
		lr->result = 1;
		lr->hitStatic = nullptr;
		static const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		memcpy(&lr->normal, up, 16);
		lr->material = -1;
		lr->water_intercept = -1.0f;
		lr->intercept = lp->length;
		VF pt, dir;
		memcpy(pt.v, &lp->point, 16);
		memcpy(dir.v, &lp->direction, 16);
		VF end = vf_zero();
		vmuls(end, dir, lp->length, VXYZ);
		vadd(end, end, pt, VXYZW);
		for (int k = 0; k < 3; k++) {
			if (dir.v[k] < 0.0f) {
				mins[i].v[k] = end.v[k];
				maxs[i].v[k] = pt.v[k];
			}
			else {
				mins[i].v[k] = pt.v[k];
				maxs[i].v[k] = end.v[k];
			}
		}
	}
	if (p6 == nullptr)
		p1->field_0x20c->LineInterceptCheckMultiple(p2, p3, (struct MAv3 *)mins, (struct MAv3 *)maxs, p4);
	else
		TestMultipleLinesWithOverlapCaches(p1, p2, p3, p4, (struct MAv3 *)mins, (struct MAv3 *)maxs,
		                                   p6->field_0x8->m_staticOverlaps, nullptr, false, p7);
	if (phEngineTerrainCallBack(p1) == nullptr)
		return;
	for (int i = 0; i < p4; i++)
		phLineCollisionWithTerrain(p1, &p2[i], &p3[i], p5, 0.0f, p8);
}

// 0x33c3e0 phInstanceTransform
float *phInstanceTransform(struct static_inst__Instance *p1) {
	PHmatrixCache *mc = g_TheMatrixCache;
	// PS2: the slot is the Instance address (divu) % 197; the PC hashes its own address
	unsigned int h = (unsigned int)(uintptr_t)p1 % 0xc5u;
	if (mc->field_0x3180[h] == p1) {
		mc->field_0x3494->field_0x0[h >> 5] |= 1u << (h & 0x1f);
		return mc->field_0x0[h];
	}
	float *dest = mc->field_0x3140;
	if (((mc->field_0x3494->field_0x0[h >> 5] >> (h & 0x1f)) & 1) == 0) {
		mc->field_0x3180[h] = p1;
		dest = mc->field_0x0[h];
		mc->field_0x3494->field_0x0[h >> 5] |= 1u << (h & 0x1f);
	}
	float m[16];
	if ((int)p1->m_position_x < 0) {
		// rotation about y only: cos / sin packed as two 16-bit values
		float c = (float)(int)((p1->m_orientation >> 16) - 0x7fff) * BITCAST(float, 0x38000100);
		float s = (float)(int)((p1->m_orientation & 0xffff) - 0x7fff) * BITCAST(float, 0x38000100);
		if (BITCAST(float, 0x3f7fff58) < c) {
			c = 1.0f;
			s = 0.0f;
		}
		float x = (float)(int)((p1->m_position_x & 0xfffff) - 0x5a000) * 0.015625f;
		float y = (float)(int)((p1->m_position_y & 0xffff) - 0x3200) * 0.0078125f;
		float z = (float)(int)((p1->m_position_z & 0xfffff) - 0x5a000) * 0.015625f;
		const float r[16] = {c, 0.0f, s, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -s, 0.0f, c, 0.0f, x, y, z, 1.0f};
		memcpy(m, r, sizeof m);
	}
	else {
		MAq mq = DecompressQuat32(p1->m_orientation);
		float q[4];
		memcpy(q, &mq.m_Quaternion, 16);
		float x = (float)(int)((p1->m_position_x & 0xfffff) - 0x5a000) * 0.015625f;
		float y = (float)(int)((p1->m_position_y & 0xffff) - 0x3200) * 0.0078125f;
		float z = (float)(int)((p1->m_position_z & 0xfffff) - 0x5a000) * 0.015625f;
		// quaternion to matrix (VU0, inlined)
		float qq[4], qw[3];
		for (int k = 0; k < 4; k++)
			qq[k] = vu0_mul(q[k], q[k]);
		for (int k = 0; k < 3; k++)
			qw[k] = vu0_mul(q[k], q[3]);
		float r0[4] = {vu0_sub(vu0_sub(0.0f, qq[1]), qq[2]), vu0_mul(q[1], q[0]), vu0_mul(q[2], q[0]), 0.0f};
		float r1[4] = {vu0_mul(q[0], q[1]), vu0_sub(vu0_sub(0.0f, qq[0]), qq[2]), vu0_mul(q[2], q[1]), 0.0f};
		float r2[4] = {vu0_mul(q[0], q[2]), vu0_mul(q[1], q[2]), vu0_sub(vu0_sub(0.0f, qq[0]), qq[1]), 0.0f};
		r0[1] = vu0_add(r0[1], qw[2]);
		r1[0] = vu0_sub(r1[0], qw[2]);
		r2[1] = vu0_sub(r2[1], qw[0]);
		r0[2] = vu0_sub(r0[2], qw[1]);
		r1[2] = vu0_add(r1[2], qw[0]);
		r2[0] = vu0_add(r2[0], qw[1]);
		for (int k = 0; k < 4; k++) {
			r0[k] = vu0_add(r0[k], r0[k]);
			r1[k] = vu0_add(r1[k], r1[k]);
			r2[k] = vu0_add(r2[k], r2[k]);
		}
		r0[0] = vu0_add(r0[0], 1.0f);
		r1[1] = vu0_add(r1[1], 1.0f);
		r2[2] = vu0_add(r2[2], 1.0f);
		const float r[16] = {r0[0], r0[1], r0[2], r0[3], r1[0], r1[1], r1[2], r1[3],
		                     r2[0], r2[1], r2[2], r2[3], x, y, z, 1.0f};
		memcpy(m, r, sizeof m);
	}
	memcpy(dest, m, sizeof m);
	return dest;
}

// _phPromotedPairsHandleCollisions 0x33e430 (maininterface.cpp, no skeleton marker; called by phEngineRun):
// every promoted broadphase pair either collides (boxes overlap: obObjToObjCollision when the collision groups
// allow it) or, for a static pair whose object moves slower than 60 / s, gets a re-test delay from the gap
void _phPromotedPairsHandleCollisions(PHengine *p1, BPBroadphase *p2, OBobject *p3,
                                      void (*p4)(struct MAv3 *, struct PHterrainData *)) {
	BPObjectPair *pair;
	p2->GetFirstPair(&pair);
	while (pair != nullptr) {
		PHbaseObj *objB = p2->GetObjectB(pair);
		PHbaseObj *objA = pair->m_objA;
		if (objB == nullptr || objA == nullptr) {
			p2->GetNextPair(&pair);
			continue;
		}
		// two links of the same multibody never collide
		if (objA->field_0x0 != 1 && objA->field_0x1d8 != nullptr && objB->field_0x0 != 1 &&
		    objB->field_0x1d8 != nullptr && objA->field_0x1d8->field_0x324 == objB->field_0x1d8->field_0x324) {
			p2->GetNextPair(&pair);
			continue;
		}
		if (!any_sign_xyz(objA->m_boundsMax, objB->m_boundsMin) && !any_sign_xyz(objB->m_boundsMax, objA->m_boundsMin)) {
			unsigned int g = p1->field_0x21c[objA->field_0x70 * 0x10 + objB->field_0x70];
			if (g != 0)
				obObjToObjCollision(objA, objB, (void (*)(int, struct PHmaterialData *))p1->field_0x214,
				                    (unsigned char)(g == 2));
			p2->GetNextPair(&pair);
			continue;
		}
		const float *v = &objA->m_dynamics.field_0x10;
		if (objA->field_0x0 != 1 && objA->field_0x1d8 != nullptr && objA->field_0x1d8->field_0x330 != 0) {
			// a joint link: its velocity in the body frame (into phObjectVelocity's static vel)
			DYdynamics *d = &objA->m_dynamics;
			VF r0 = vf_ld(&d->field_0x70), r1 = vf_ld(&d->field_0x80), r2 = vf_ld(&d->field_0x90);
			VF vv = vf_ld(&d->field_0x10);
			VF acc = vf_zero(), r = r0;
			vmulabc(acc, r0, vv, 0, VXYZ);
			vmaddabc(acc, r1, vv, 1, VXYZ);
			vmaddbc(r, acc, r2, vv, 2, VXYZ);
			vf_st(vel, r);
			v = vel;
		}
		if ((pair->m_pairFlags & 3) == 2 && vdot3(vf_ld(v), vf_ld(v)) < 3600.0f) {
			// the gap between the boxes along the axis of largest separation
			float gap = 0.0f;
			for (int k = 0; k < 3; k++) {
				float dk = vu0_sub(objB->m_boundsMin[k], objA->m_boundsMin[k]);
				float s = 0.0f < dk ? objB->m_boundsMin[k] - objA->m_boundsMax[k]
				                    : objA->m_boundsMin[k] - objB->m_boundsMax[k];
				gap = __builtin_fmaxf(s, gap);
			}
			float f = gap / (p1->field_0x1f4 * 60.0f);
			// cvt.w.s truncates (PS2 FPU: out-of-range values clamp)
			int n = f >= 2147483648.0f ? 0x7fffffff : f <= -2147483648.0f ? (int)0x80000000 : (int)f;
			pair->m_collision_delay = (PHushort)n;
		}
		else
			pair->m_collision_delay = 0;
		p2->GetNextPair(&pair);
	}
}

// 0x33c860 phEngineRun
void phEngineRun(PHengine *p1, float p2) {
	CObjectCache *cache = p1->field_0x20c->m_objectCache;
	struct flags *usedA = cache->m_usedA;
	unsigned int nwords = (usedA->m_numBits >> 5) + 1;
	for (unsigned int i = 0; i < nwords; i++)
		usedA->m_words[i] = 0;
	// cvt.w.s truncates (PS2 FPU: out-of-range values clamp)
	float steps_f = p2 / p1->field_0x1f4 + 0.5f;
	int steps = steps_f >= 2147483648.0f ? 0x7fffffff : steps_f <= -2147483648.0f ? (int)0x80000000 : (int)steps_f;
	float dt = p2 / (float)steps;
	OBobject *terrain = &p1->field_0x10;
	for (int k = steps; k > 0; k--) {
		cache = p1->field_0x20c->m_objectCache;
		struct flags *usedB = cache->m_usedB;
		cache->m_useAlt = 1;
		nwords = (usedB->m_numBits >> 5) + 1;
		for (unsigned int i = 0; i < nwords; i++)
			usedB->m_words[i] = 0;
		// DMA the cache's first 0x310 quadwords (records 0..0x61, 0x80 bytes each on the PS2) into the scratchpad copy
		// (SPR channel 9: MADR, SADR, QWC, CHCR)
#ifdef DPL_PC_BUILD
		memcpy((void *)cache->m_altObjects, (const void *)cache->m_objects, 0x62 * sizeof(PHbaseObj));   // PC-sized records
#else
		dpl_hw_w32(0x1000d410, (uint32_t)(uintptr_t)cache);
		dpl_hw_w32(0x1000d480, (uint32_t)(uintptr_t)cache->m_altObjects);
		dpl_hw_w32(0x1000d420, 0x310);
		dpl_hw_w32(0x1000d400, 0x101);
		dpl_hw_sync();
#endif
		p1->field_0x20c->UpdateAllCollisionDecisions();
		_phPromotedPairsHandleCollisions(p1, p1->field_0x20c, terrain,
		                                 (void (*)(struct MAv3 *, struct PHterrainData *))p1->field_0x210);
		void (*terrainCb)(struct MAv3 *, struct PHterrainData *) =
		    (void (*)(struct MAv3 *, struct PHterrainData *))p1->field_0x210;
		if (terrainCb != nullptr) {
			void (*materialCb)(int, struct PHmaterialData *) = (void (*)(int, struct PHmaterialData *))p1->field_0x214;
			if (materialCb != nullptr) {
				UTallocationStack *as = p1->field_0x1fc->field_0x8;
				UTasIterator *it = (UTasIterator *)utStackPopItem(as->m_stack);
				it->m_owner = as;
				it->m_item = as->m_begin;
				while (it->m_item != it->m_owner->m_used.m_item) {
					obObjectToTerrainCollision((OBobject *)*it->m_item, terrain, terrainCb, materialCb);
					it->m_item = it->m_item + 1;
				}
				utStackPushItem(it->m_owner->m_stack, (char *)it);
			}
		}
		cache = p1->field_0x20c->m_objectCache;
		usedB = cache->m_usedB;
		cache->m_useAlt = 0;
		// the records created in the scratchpad copy this step go back to the cache
		unsigned int *words = usedB->m_words;
		for (int start = 0; start < 0x61; start += 0x20) {
			if (words[(unsigned int)start >> 5] == 0)
				continue;
			int end = start + 0x20 < 0xc3 ? start + 0x20 : 0xc2;
			for (int i = start; i < end; i++)
				if ((usedB->m_words[(unsigned int)i >> 5] >> (i & 0x1f)) & 1)
					cache->m_objects[i] = cache->m_altObjects[i];
		}
		obEvolveAll(p1->field_0x1fc, p1->field_0x200, dt);
		p1->field_0x1f0 = p1->field_0x1f0 + dt;
	}
}

// 0x33cbb8 phObjectPositionAndOrientationSet
void phObjectPositionAndOrientationSet(PHbaseObj *p1, struct MAv3 *p2, struct MAq *p3) {
	if (p1->field_0x0 != 0) {
		geoObjectPositionSet((PHgeoObject *)p1, p2);
		geo_transform_from_quat(p1, p3);
		return;
	}
	OBobject *obj = (OBobject *)p1;
	if (p1->field_0x1d8 != nullptr && p1->field_0x1d8->field_0x330 != 0)
		return;
	DYdynamics *d = &p1->m_dynamics;
	memcpy(&d->field_0x0, p2, 16);
	_dyWakeUp(d);
	obUpdateTransMatrix(obj);
	memcpy(&d->field_0x20, p3, 16);
	dyUpdateState(d);
	_dyWakeUp(d);
	obUpdateTransMatrix(obj);
	obBoundsBuild(obj, nullptr);
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(obj);
}

// 0x33cde0 phObjectAngularVelocitySet
void phObjectAngularVelocitySet(OBobject *p1, struct MAv3 *p2) {
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float field_0x1202;
  float field_0x1242;
  float field_0x1282;
  float field_0x1402;
  float field_0x1442;
  float field_0x1482;
  float p2_x;
  float p2_y;
  float p2_z;
  float p2_w;
  float field_0x1302;
  float field_0x1342;
  float field_0x1382;
  
  // the inertia matrix rows at OBobject 0x120 / 0x130 / 0x140 = m_dynamics +0xa0 / +0xb0 / +0xc0
  field_0x1202 = p1->m_dynamics.field_0xa0;
  field_0x1242 = p1->m_dynamics.field_0xa4;
  field_0x1282 = p1->m_dynamics.field_0xa8;
  field_0x1302 = p1->m_dynamics.field_0xb0;
  field_0x1342 = p1->m_dynamics.field_0xb4;
  field_0x1382 = p1->m_dynamics.field_0xb8;
  field_0x1402 = p1->m_dynamics.field_0xc0;
  field_0x1442 = p1->m_dynamics.field_0xc4;
  field_0x1482 = p1->m_dynamics.field_0xc8;
  fVar1 = field_0x1242 * field_0x1382 - field_0x1342 * field_0x1282;
  fVar2 = field_0x1282 * field_0x1302 - field_0x1382 * field_0x1202;
  fVar3 = field_0x1202 * field_0x1342 - field_0x1302 * field_0x1242;
  fVar4 = 1.0f / (field_0x1402 * fVar1 + field_0x1442 * fVar2 + field_0x1482 * fVar3);
  p2_x = AP_F4(p2->m_Vector)[0];
  p2_y = AP_F4(p2->m_Vector)[1];
  p2_z = AP_F4(p2->m_Vector)[2];
  p2_w = AP_F4(p2->m_Vector)[3];
  p1->m_dynamics.field_0x30 =
       (field_0x1342 * field_0x1482 - field_0x1442 * field_0x1382) * fVar4 * p2_x +
       ((field_0x1382 * field_0x1402 - field_0x1482 * field_0x1302) * fVar4 + 0.0f + 0.0f) * p2_y +
       ((field_0x1302 * field_0x1442 - field_0x1402 * field_0x1342) * fVar4 + 0.0f + 0.0f) * p2_z;
  p1->m_dynamics.field_0x34 =
       ((field_0x1442 * field_0x1282 - field_0x1242 * field_0x1482) * fVar4 + 0.0f) * p2_x +
       (field_0x1482 * field_0x1202 - field_0x1282 * field_0x1402) * fVar4 * p2_y +
       ((field_0x1402 * field_0x1242 - field_0x1202 * field_0x1442) * fVar4 + 0.0f) * p2_z;
  p1->m_dynamics.field_0x38 =
       (fVar1 * fVar4 + 0.0f) * p2_x + (fVar2 * fVar4 + 0.0f + 0.0f) * p2_y +
       fVar3 * fVar4 * p2_z;
  p1->m_dynamics.field_0x3c = p2_w;
  dyDeriveOrientationChange(&p1->m_dynamics);
  _dyWakeUp(&p1->m_dynamics);
  return;
}

// 0x33cf00 phObjectOrientationSet
void phObjectOrientationSet(PHbaseObj *p1, struct MAq *p2) {
	if (p1->field_0x0 != 0) {
		geo_transform_from_quat(p1, p2);
		return;
	}
	OBobject *obj = (OBobject *)p1;
	if (p1->field_0x1d8 != nullptr && p1->field_0x1d8->field_0x330 != 0)
		return;
	DYdynamics *d = &p1->m_dynamics;
	memcpy(&d->field_0x20, p2, 16);
	dyUpdateState(d);
	_dyWakeUp(d);
	obUpdateTransMatrix(obj);
	obBoundsBuild(obj, nullptr);
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(obj);
}

// 0x33d100 phObjectVelocityAt
unsigned int *phObjectVelocityAt(OBobject *p1, struct MAv3 *p2) {
	// the velocity at the point p2 (relative to the centre): v + w x p2, in the static vel (w in 0x4bbb90)
	static float s_angular[4];               // 0x4bbb90
	DYdynamics *d = &p1->m_dynamics;
	if (p1->field_0x0 != 1 && p1->field_0x1d8 != nullptr && p1->field_0x1d8->field_0x330 != 0) {
		VF r0 = vf_ld(&d->field_0x70), r1 = vf_ld(&d->field_0x80), r2 = vf_ld(&d->field_0x90);
		VF v = vf_ld(&d->field_0x10), acc = v, r = r0;
		vmulabc(acc, r0, v, 0, VXYZ);
		vmaddabc(acc, r1, v, 1, VXYZ);
		vmaddbc(r, acc, r2, v, 2, VXYZ);
		vf_st(vel, r);
		VF w = vf_ld(&d->field_0xd0);
		acc = w;
		r = r0;
		vmulabc(acc, r0, w, 0, VXYZ);
		vmaddabc(acc, r1, w, 1, VXYZ);
		vmaddbc(r, acc, r2, w, 2, VXYZ);
		vf_st(s_angular, r);
	}
	else {
		memcpy(vel, &d->field_0x10, 16);
		memcpy(s_angular, &d->field_0xd0, 16);
	}
	VF w = vf_ld(s_angular), pt;
	memcpy(pt.v, p2, 16);
	VF c = w;
	vcross(c, w, pt);
	VF v = vf_ld(vel);
	vadd(v, v, c, VXYZW);
	vf_st(vel, v);
	return (unsigned int *)vel;
}

// 0x33d1e8 phObjectGetVelocity
void phObjectGetVelocity(OBobject *p1, struct MAv3 *p2) {
  bool bVar1;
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
  float field_0xa02;
  float field_0xa42;
  float field_0xa82;
  float field_0xac2;
  
  if (p1->field_0x0 == 1) {
    bVar1 = false;
  }
  else {
    bVar1 = p1->field_0x1d8 != 0;
  }
  if (bVar1) {
    if (p1->field_0x1d8->field_0x330 != 0) {
      // OBobject 0x90 (velocity) / 0xa0 (orientation) = m_dynamics +0x10 / +0x20
      fVar2 = p1->m_dynamics.field_0x10 * 1.0f;
      fVar3 = p1->m_dynamics.field_0x14 * 1.0f;
      fVar4 = p1->m_dynamics.field_0x18 * 1.0f;
      field_0xa02 = p1->m_dynamics.field_0x20;
      field_0xa42 = p1->m_dynamics.field_0x24;
      field_0xa82 = p1->m_dynamics.field_0x28;
      field_0xac2 = p1->m_dynamics.field_0x2c;
      fVar5 = 0.0f - field_0xa02;
      fVar6 = 0.0f - field_0xa42;
      fVar7 = 0.0f - field_0xa82;
      fVar11 = field_0xac2 * 1.0f;
      fVar8 = fVar2 * field_0xac2 + field_0xa02 * 0.0f + (field_0xa42 * fVar4 - fVar3 * field_0xa82);
      fVar9 = fVar3 * field_0xac2 + field_0xa42 * 0.0f + (field_0xa82 * fVar2 - fVar4 * field_0xa02);
      fVar10 = fVar4 * field_0xac2 + field_0xa82 * 0.0f + (field_0xa02 * fVar3 - fVar2 * field_0xa42);
      fVar2 = field_0xac2 * 0.0f - (field_0xa02 * fVar2 + field_0xa42 * fVar3 + field_0xa82 * fVar4) * 1.0f;
      AP_SET4(p2->m_Vector, fVar5 * fVar2 + fVar8 * fVar11 + (fVar9 * fVar7 - fVar6 * fVar10), fVar6 * fVar2 + fVar9 * fVar11 + (fVar10 * fVar5 - fVar7 * fVar8), fVar7 * fVar2 + fVar10 * fVar11 + (fVar8 * fVar6 - fVar5 * fVar9), 0.0f);
      return;
    }
    fVar8 = p1->m_dynamics.field_0x10;
    fVar9 = p1->m_dynamics.field_0x14;
    fVar10 = p1->m_dynamics.field_0x18;
    fVar11 = p1->m_dynamics.field_0x1c;
  }
  else {
    fVar8 = p1->m_dynamics.field_0x10;
    fVar9 = p1->m_dynamics.field_0x14;
    fVar10 = p1->m_dynamics.field_0x18;
    fVar11 = p1->m_dynamics.field_0x1c;
  }
  AP_SET4(p2->m_Vector, fVar8, fVar9, fVar10, fVar11);
  return;
}

// 0x33d2c8 phObjectGetAngularVelocity
void phObjectGetAngularVelocity(OBobject *p1, struct MAv3 *p2) {
  bool bVar1;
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
  float field_0xa02;
  float field_0xa42;
  float field_0xa82;
  float field_0xac2;
  
  if (p1->field_0x0 == 1) {
    bVar1 = false;
  }
  else {
    bVar1 = p1->field_0x1d8 != 0;
  }
  if (bVar1) {
    if (p1->field_0x1d8->field_0x330 != 0) {
      fVar2 = p1->m_dynamics.field_0xd0 * 1.0f;
      fVar3 = p1->m_dynamics.field_0xd4 * 1.0f;
      fVar4 = p1->m_dynamics.field_0xd8 * 1.0f;
      field_0xa02 = p1->m_dynamics.field_0x20;
      field_0xa42 = p1->m_dynamics.field_0x24;
      field_0xa82 = p1->m_dynamics.field_0x28;
      field_0xac2 = p1->m_dynamics.field_0x2c;
      fVar5 = 0.0f - field_0xa02;
      fVar6 = 0.0f - field_0xa42;
      fVar7 = 0.0f - field_0xa82;
      fVar11 = field_0xac2 * 1.0f;
      fVar8 = fVar2 * field_0xac2 + field_0xa02 * 0.0f + (field_0xa42 * fVar4 - fVar3 * field_0xa82);
      fVar9 = fVar3 * field_0xac2 + field_0xa42 * 0.0f + (field_0xa82 * fVar2 - fVar4 * field_0xa02);
      fVar10 = fVar4 * field_0xac2 + field_0xa82 * 0.0f + (field_0xa02 * fVar3 - fVar2 * field_0xa42);
      fVar2 = field_0xac2 * 0.0f - (field_0xa02 * fVar2 + field_0xa42 * fVar3 + field_0xa82 * fVar4) * 1.0f;
      AP_SET4(p2->m_Vector, fVar5 * fVar2 + fVar8 * fVar11 + (fVar9 * fVar7 - fVar6 * fVar10), fVar6 * fVar2 + fVar9 * fVar11 + (fVar10 * fVar5 - fVar7 * fVar8), fVar7 * fVar2 + fVar10 * fVar11 + (fVar8 * fVar6 - fVar5 * fVar9), 0.0f);
      return;
    }
    fVar8 = p1->m_dynamics.field_0xd0;
    fVar9 = p1->m_dynamics.field_0xd4;
    fVar10 = p1->m_dynamics.field_0xd8;
    fVar11 = p1->m_dynamics.field_0xdc;
  }
  else {
    fVar8 = p1->m_dynamics.field_0xd0;
    fVar9 = p1->m_dynamics.field_0xd4;
    fVar10 = p1->m_dynamics.field_0xd8;
    fVar11 = p1->m_dynamics.field_0xdc;
  }
  AP_SET4(p2->m_Vector, fVar8, fVar9, fVar10, fVar11);
  return;
}

// 0x33d3a8 phCharacterCollisionWithWorld
void phCharacterCollisionWithWorld(PHengine *p1, struct PHCharacterWorldCollisionParams *p2, struct PHCharacterWorldCollisionResult *p3, struct BPStaticOverlaps *p4, struct BPStaticOverlaps *p5) {
	PHbaseObj *proxy = (PHbaseObj *)&p1->field_0x620;
	// the engine's proxy object (0x620) becomes the character's cylinder
	float h = p2->m_height, r = p2->m_radius;
	p1->field_0x700.boundingRadius = __builtin_sqrtf(h * (h * 0.25f) + r * r);
	p1->field_0x6a0.as.primitivebox.boxSize[1] = p2->m_height * 0.5f;
	p1->field_0x6a0.as.primitivebox.boxSize[0] = p2->m_radius;
	VF pos = vf_ld((const float *)&p2->m_position);
	VF t;
	vmuls(t, pos, 1.0f, VXYZW);
	t.v[3] = 0.0f;
	vf_st(&p1->field_0x630[12], t);
	p1->field_0x630[15] = 1.0f;
	// the line's box (w: upper GPR bits on the PS2, 0 here)
	VF lpoint = vf_ld((const float *)&p2->m_in.point), ldir = vf_ld((const float *)&p2->m_in.direction);
	VF lend = vf_zero();
	vmuls(lend, ldir, p2->m_in.length, VXYZ);
	vadd(lend, lpoint, lend, VXYZW);
	VF lmin = lpoint, lmax = lend;
	VF ext = vf_make(p2->m_radius, p2->m_height * 0.5f, p2->m_radius, 0.0f);
	VF bmin, bmax;
	vadd(bmax, pos, ext, VXYZW);
	vsub(bmin, pos, ext, VXYZW);
	PHLineCollisionParameters line;
	memcpy(&line, &p2->m_in, sizeof line);
	vf_st(&p1->field_0x670, bmin);
	vf_st(&p1->field_0x680, bmax);
	for (int k = 0; k < 3; k++)
		if (lmax.v[k] < lmin.v[k]) {
			float a = lmin.v[k];
			lmin.v[k] = lmax.v[k];
			lmax.v[k] = a;
		}
	p3->m_out.result = 1;
	static const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	memcpy(&p3->m_out.normal, up, 16);
	p3->m_out.material = -1;
	p3->m_collision_result = 1;
	p3->m_out.hitObj = nullptr;
	p3->m_out.hitStatic = nullptr;
	p3->m_out.water_intercept = -1.0f;
	p3->m_out.intercept = p2->m_in.length;
	p3->m_iValidResults = 0;
	p1->field_0x20c->GetSingleObjectCollisionList(proxy, p2->m_object_types, (struct MAv3 *)bmin.v,
	                                              (struct MAv3 *)bmax.v, p4, p5, false);
	BPObjectPair *pair;
	p1->field_0x20c->GetFirstSOCLPair(&pair, p4, p5);
	PHclosestPoints cps[20];
	PHclosestPoints *cp;
	int n;
	while (pair != nullptr) {
		PHbaseObj *objB = p1->field_0x20c->GetObjectB(pair);
		if (objB == nullptr || objB->field_0xc == nullptr) {
			p1->field_0x20c->GetNextSOCLPair(&pair, p4, p5);
			continue;
		}
		// the cylinder against the object
		if (p3->m_iValidResults < p2->m_iMaxResults && objB != (PHbaseObj *)p2->m_exclude &&
		    !any_sign_xyz(objB->m_boundsMax, &p1->field_0x670) && !any_sign_xyz(&p1->field_0x680, objB->m_boundsMin)) {
			if (p2->m_iMaxResults == 1) {
				mmCollisionDetection(proxy, objB, &cp);
				if (*(const int *)&cp->field_0x34 != 0 && (int)cp->field_0x44 != p1->field_0x218) {
					p3->m_collision_result = 2;
					PHWorlCollisionResult *res = p3->m_wcResult;
					memcpy(&res->normal, &cp->field_0x20, 16);
					VF rp;
					vadd(rp, vf_ld((const float *)&p2->m_position), vf_ld(&cp->field_0x0), VXYZW);
					vf_st((float *)&res->position, rp);
					if ((pair->m_pairFlags & 3) != 2) {
						res->collisionObject = (PHobject *)objB;
						res->collisionStatic = nullptr;
					}
					else {
						res->collisionObject = nullptr;
						res->collisionStatic = p1->field_0x20c->GetExportedInstanceObjectB(pair);
					}
					p3->m_iValidResults = p3->m_iValidResults + 1;
				}
			}
			else {
				mmCollisionDetection(proxy, objB, cps, 0x14, &n);
				for (int i = 0; i < n && p3->m_iValidResults < p2->m_iMaxResults; i++) {
					if ((int)cps[i].field_0x44 == p1->field_0x218)
						continue;
					PHWorlCollisionResult *res = &p3->m_wcResult[p3->m_iValidResults];
					p3->m_collision_result = 2;
					memcpy(&res->normal, &cps[i].field_0x20, 16);
					VF rp;
					vadd(rp, vf_ld((const float *)&p2->m_position), vf_ld(&cps[i].field_0x0), VXYZW);
					vf_st((float *)&res->position, rp);
					if ((pair->m_pairFlags & 3) != 2) {
						res->collisionStatic = nullptr;
						res->collisionObject = (PHobject *)objB;
					}
					else {
						res->collisionObject = nullptr;
						res->collisionStatic = p1->field_0x20c->GetExportedInstanceObjectB(pair);
					}
					p3->m_iValidResults = p3->m_iValidResults + 1;
				}
			}
		}
		// the line against the object
		if (objB != (PHbaseObj *)p2->m_in.exclude && !any_sign_xyz(objB->m_boundsMax, lmin.v) &&
		    !any_sign_xyz(lmax.v, objB->m_boundsMin) && (objB->field_0x7c & p2->m_in.lineCheck) != 0) {
			int matl;
			VF nrm;
			float f = mmLineSegmentIntercept(objB->field_0xc, (struct MAm4 *)&objB->field_0x10, &p2->m_in.point,
			                                 &p2->m_in.direction, p3->m_out.intercept, &matl, (struct MAv3 *)nrm.v, 0.0f);
			if (f < p3->m_out.intercept) {
				if (matl == p1->field_0x218)
					p3->m_out.water_intercept = f;
				else {
					p3->m_out.intercept = f;
					if ((pair->m_pairFlags & 3) != 2) {
						p3->m_out.hitObj = (PHobject *)objB;
						p3->m_out.hitStatic = nullptr;
					}
					else {
						p3->m_out.hitObj = nullptr;
						p3->m_out.hitStatic = p1->field_0x20c->GetExportedInstanceObjectB(pair);
					}
					memcpy(&p3->m_out.normal, nrm.v, 16);
					p3->m_out.material = matl;
					p3->m_out.result = 2;
					p3->m_out.model = objB->field_0xc;
					p3->m_out.imodelPrimitive = mmLineSegmentGetLastInterceptModel();
					if (p3->m_out.intercept < p3->m_out.water_intercept)
						p3->m_out.water_intercept = -1.0f;
				}
			}
		}
		p1->field_0x20c->GetNextSOCLPair(&pair, p4, p5);
	}
	phLineCollisionWithTerrain(p1, &line, &p3->m_out, 1, 0.0f, 4);
	if (!(p3->m_iValidResults < p2->m_iMaxResults) || p1->field_0x210 == nullptr)
		return;
	if (mmObjectToTerrainCollisionDetection(proxy, (void (*)(struct MAv3 *, struct PHterrainData *))p1->field_0x210,
	                                        &cps[0]) != 5)
		return;
	PHWorlCollisionResult *res = &p3->m_wcResult[p3->m_iValidResults];
	p3->m_collision_result = 2;
	memcpy(&res->normal, &cps[0].field_0x20, 16);
	VF rp;
	vadd(rp, vf_ld((const float *)&p2->m_position), vf_ld(&cps[0].field_0x0), VXYZW);
	res->collisionStatic = nullptr;
	vf_st((float *)&res->position, rp);
	res->collisionObject = nullptr;
	p3->m_iValidResults = p3->m_iValidResults + 1;
}

// 0x33da38 phCylinderCollisionWithWorld
int phCylinderCollisionWithWorld(PHengine *p1, struct MAv3 *p2, float p3, float p4, struct PHWorlCollisionResult *p5, ECollisionQuality p6, EPhysicsObjectTypes p7, struct BPStaticOverlaps *p8, struct BPStaticOverlaps *p9) {
	// the engine's proxy object (0x620) becomes a cylinder of radius p4, height p3 at *p2
	float half = p3 * 0.5f;
	float brad = __builtin_sqrtf(p3 * (p3 * 0.25f) + p4 * p4);
	p1->field_0x6a0.as.primitivebox.boxSize[0] = p4;
	p1->field_0x6a0.as.primitivebox.boxSize[1] = half;
	p1->field_0x700.boundingRadius = brad;
	VF ext = vf_make(p4, half, p4, 0.0f);
	VF pos = vf_ld((const float *)p2);
	VF t;
	vmuls(t, pos, 1.0f, VXYZW);
	t.v[3] = 0.0f;
	vf_st(&p1->field_0x630[12], t);
	p1->field_0x630[15] = 1.0f;
	VF bmin, bmax;
	vsub(bmin, pos, ext, VXYZW);
	vadd(bmax, pos, ext, VXYZW);
	vf_st(&p1->field_0x670, bmin);
	vf_st(&p1->field_0x680, bmax);
	PHbaseObj *proxy = (PHbaseObj *)&p1->field_0x620;
	p1->field_0x20c->GetSingleObjectCollisionList(proxy, p7, (struct MAv3 *)bmin.v, (struct MAv3 *)bmax.v, p8, p9, false);
	BPObjectPair *pair;
	PHclosestPoints *cp;
	p1->field_0x20c->GetFirstSOCLPair(&pair, p8, p9);
	float best = 0.0f;
	int found = 0;
	while (pair != nullptr) {
		PHbaseObj *objB = p1->field_0x20c->GetObjectB(pair);
		if (objB != nullptr && objB->field_0xc != nullptr && !any_sign_xyz(objB->m_boundsMax, &p1->field_0x670) &&
		    !any_sign_xyz(&p1->field_0x680, objB->m_boundsMin)) {
			mmCollisionDetection(proxy, objB, &cp);
			if (*(const int *)&cp->field_0x34 != 0 && best < cp->field_0x30 && (int)cp->field_0x44 != p1->field_0x218) {
				best = cp->field_0x30;
				found = 1;
				memcpy(&p5->normal, &cp->field_0x20, 16);
				VF r;
				vadd(r, vf_ld((const float *)p2), vf_ld(&cp->field_0x0), VXYZW);
				vf_st((float *)&p5->position, r);
				if ((pair->m_pairFlags & 3) != 2) {
					p5->collisionObject = (PHobject *)objB;
					p5->collisionStatic = nullptr;
				}
				else {
					p5->collisionObject = nullptr;
					p5->collisionStatic = p1->field_0x20c->GetExportedInstanceObjectB(pair);
				}
				if (p6 == 0) {
					// first hit is enough at this quality
					p1->field_0x20c->m_pairPhase = 0;
					return 1;
				}
			}
		}
		p1->field_0x20c->GetNextSOCLPair(&pair, p8, p9);
	}
	if (found != 0)
		return 1;
	if (p1->field_0x210 == nullptr)
		return 0;
	PHclosestPoints tcp;
	if (mmObjectToTerrainCollisionDetection(proxy, (void (*)(struct MAv3 *, struct PHterrainData *))p1->field_0x210,
	                                        &tcp) != 5)
		return 0;
	memcpy(&p5->normal, &tcp.field_0x20, 16);
	VF r;
	vadd(r, vf_ld((const float *)p2), vf_ld(&tcp.field_0x0), VXYZW);
	p5->collisionStatic = nullptr;
	vf_st((float *)&p5->position, r);
	p5->collisionObject = nullptr;
	return 1;
}

// 0x33dd40 phCylinderCollisionWithWorld
void phCylinderCollisionWithWorld(PHengine *p1, struct PHCylinderCollisionParams *p2, struct PHCylinderCollisionResult *p3, struct BPStaticOverlaps *p4, struct BPStaticOverlaps *p5) {
	PHbaseObj *proxy = (PHbaseObj *)&p1->field_0x620;
	float h = p2->m_height, r = p2->m_radius;
	p1->field_0x700.boundingRadius = __builtin_sqrtf(h * (h * 0.25f) + r * r);
	p1->field_0x6a0.as.primitivebox.boxSize[1] = p2->m_height * 0.5f;
	p1->field_0x6a0.as.primitivebox.boxSize[0] = p2->m_radius;
	VF pos = vf_ld((const float *)&p2->m_position);
	VF t;
	vmuls(t, pos, 1.0f, VXYZW);
	t.v[3] = 0.0f;
	vf_st(&p1->field_0x630[12], t);
	p1->field_0x630[15] = 1.0f;
	p3->m_result = 1;
	p3->m_num_collisions = 0;
	p3->m_collision = p2->m_collision;
	VF ext = vf_make(p2->m_radius, p2->m_height * 0.5f, p2->m_radius, 0.0f);
	VF bmin, bmax;
	vsub(bmin, pos, ext, VXYZW);
	vadd(bmax, pos, ext, VXYZW);
	vf_st(&p1->field_0x670, bmin);
	vf_st(&p1->field_0x680, bmax);
	p1->field_0x20c->GetSingleObjectCollisionList(proxy, p2->m_objects_types, (struct MAv3 *)bmin.v,
	                                              (struct MAv3 *)bmax.v, p4, p5, false);
	BPObjectPair *pair;
	p1->field_0x20c->GetFirstSOCLPair(&pair, p4, p5);
	PHclosestPoints cps[20];
	int n;
	while (pair != nullptr) {
		PHbaseObj *objB = p1->field_0x20c->GetObjectB(pair);
		if (objB != nullptr && objB->field_0xc != nullptr && !any_sign_xyz(objB->m_boundsMax, &p1->field_0x670) &&
		    !any_sign_xyz(&p1->field_0x680, objB->m_boundsMin)) {
			mmCollisionDetection(proxy, objB, cps, 0x14, &n);
			for (int i = 0; i < n; i++) {
				if ((int)cps[i].field_0x44 == p1->field_0x218)
					continue;
				PHWorlCollisionResult *res = &p3->m_collision[p3->m_num_collisions];
				p3->m_result = 2;
				memcpy(&res->normal, &cps[i].field_0x20, 16);
				VF rp;
				vadd(rp, vf_ld((const float *)&p2->m_position), vf_ld(&cps[i].field_0x0), VXYZW);
				vf_st((float *)&res->position, rp);
				if ((pair->m_pairFlags & 3) != 2) {
					res->collisionStatic = nullptr;
					res->collisionObject = (PHobject *)objB;
				}
				else {
					res->collisionObject = nullptr;
					res->collisionStatic = p1->field_0x20c->GetExportedInstanceObjectB(pair);
				}
				p3->m_num_collisions = p3->m_num_collisions + 1;
				if (p3->m_num_collisions == p2->m_max_collisions) {
					p1->field_0x20c->m_pairPhase = 0;
					return;
				}
			}
		}
		p1->field_0x20c->GetNextSOCLPair(&pair, p4, p5);
	}
	if (p1->field_0x210 == nullptr)
		return;
	PHclosestPoints tcp;
	if (mmObjectToTerrainCollisionDetection(proxy, (void (*)(struct MAv3 *, struct PHterrainData *))p1->field_0x210,
	                                        &tcp) != 5)
		return;
	PHWorlCollisionResult *res = &p3->m_collision[p3->m_num_collisions];
	p3->m_result = 2;
	memcpy(&res->normal, &tcp.field_0x20, 16);
	VF rp;
	vadd(rp, vf_ld((const float *)&p2->m_position), vf_ld(&tcp.field_0x0), VXYZW);
	res->collisionStatic = nullptr;
	vf_st((float *)&res->position, rp);
	res->collisionObject = nullptr;
	p3->m_num_collisions = p3->m_num_collisions + 1;
}

// 0x33e0b0 phBoxPrimitiveCollisionWithWorld
int phBoxPrimitiveCollisionWithWorld(PHengine *p1, struct MAm4 *p2, PHbaseObj **p3, int p4, struct PHprimitive *p5, struct PHWorlCollisionResult *p6, int p7) {
	// a stand-alone object around the primitive: model {1 primitive}, transform p2, loose bounds
	PHcollisionModel model;
	model.count = 1;
	model.primitives = dpl_word32(p5);
	VF bs = vf_ld(p5->as.primitivebox.boxSize);
	bs.v[3] = 0.0f;
	model.boundingRadius = __builtin_sqrtf(vdot3(bs, bs));
	model.flag = 0;
	PHbaseObj obj;
	memset(&obj, 0, sizeof obj);   // PS2: the rest of the stack object is never written
	memcpy(&obj.field_0x10, p2, 64);
	obj.field_0xc = &model;
	mmBuildLooseBounds(p5, (struct MAv3 *)obj.m_boundsMin, (struct MAv3 *)obj.m_boundsMax, p2);
	int count = 0;
	p1->field_0x20c->GetSingleObjectCollisionList(&obj, (EPhysicsObjectTypes)7, (struct MAv3 *)obj.m_boundsMin,
	                                              (struct MAv3 *)obj.m_boundsMax, nullptr, nullptr, false);
	BPObjectPair *pair = nullptr;
	PHclosestPoints *cp = nullptr;
	p1->field_0x20c->GetFirstSOCLPair(&pair, nullptr, nullptr);
	const float *trans = (const float *)p2 + 12;
	PHWorlCollisionResult *res = p6;
	while (pair != nullptr) {
		PHbaseObj *objB = p1->field_0x20c->GetObjectB(pair);
		if (objB != nullptr && objB->field_0xc != nullptr) {
			bool test = true;
			if (p4 > 0) {
				if (objB == p3[0])
					test = false;
				else
					for (int i = 1; i < p4; i++)
						if (objB == p3[i]) {
							test = false;
							break;
						}
			}
			if (any_sign_xyz(obj.m_boundsMax, objB->m_boundsMin) || any_sign_xyz(objB->m_boundsMax, obj.m_boundsMin))
				test = false;
			if (test) {
				mmCollisionDetection(&obj, objB, &cp);
				if (*(const int *)&cp->field_0x34 != 0 && (int)cp->field_0x44 != p1->field_0x218) {
					memcpy(&res->normal, &cp->field_0x20, 16);
					// vadd vf0+ (asm 0x33e324)
					VF pos = vf_make(vu0_add(0.0f, trans[0]), vu0_add(0.0f, trans[1]), vu0_add(0.0f, trans[2]), 0.0f);
					vadd(pos, pos, vf_ld(&cp->field_0x0), VXYZW);
					vf_st((float *)&res->position, pos);
					if ((pair->m_pairFlags & 3) != 2) {
						res->collisionObject = (PHobject *)objB;
						res->collisionStatic = nullptr;
					}
					else {
						res->collisionObject = nullptr;
						res->collisionStatic = p1->field_0x20c->GetExportedInstanceObjectB(pair);
					}
					p7 = p7 - 1;
					count = count + 1;
					if (p7 <= 0) {
						p1->field_0x20c->m_pairPhase = 0;
						return count;
					}
					res = res + 1;
				}
			}
		}
		p1->field_0x20c->GetNextSOCLPair(&pair, nullptr, nullptr);
	}
	if (p1->field_0x210 == nullptr)
		return count;
	PHclosestPoints tcp;
	if (mmObjectToTerrainCollisionDetection(&obj, (void (*)(struct MAv3 *, struct PHterrainData *))p1->field_0x210,
	                                        &tcp) != 5)
		return count;
	memcpy(&res->normal, &tcp.field_0x20, 16);
	// vadd vf0+ (asm 0x33e3c8)
	VF pos = vf_make(vu0_add(0.0f, trans[0]), vu0_add(0.0f, trans[1]), vu0_add(0.0f, trans[2]), 0.0f);
	vadd(pos, pos, vf_ld(&tcp.field_0x0), VXYZW);
	res->collisionStatic = nullptr;
	res->collisionObject = nullptr;
	vf_st((float *)&res->position, pos);
	return count + 1;
}

// 0x33e718 phReInit
void phReInit(PHengine *p1) {
	obReInitObjectList(p1->field_0x1fc);
	obReInitMultiList(p1->field_0x200);
	BPDynamicObjectList *list = &p1->field_0x20c->field_0xc.field_0x8;
	list->Reset();
	list->ResetActiveStaticLists();
}

// 0x33e768 phEngineGravity
PHengine *phEngineGravity(PHengine *p1) {
  return p1;
}

// 0x33e778 phEngineSizeOfEx
int phEngineSizeOfEx(unsigned int p1, int p2, unsigned int p3, unsigned int p4, unsigned int p5, int p6) {
  int utMemAlign2;
  uint uVar2;
  int utMemAlign3;
  int utMemAlign4;
  int utMemAlign5;
  int utMemAlign6;
  int utMemAlign7;
  
  utMemAlign2 = utMemAlign(sizeof(PHengine));   // PC size (PS2 0x710)
  uVar2 = utMemBlockSizeOf();
  utMemAlign3 = utMemAlign(uVar2);
  uVar2 = obSizeOfObjectList(p1,p6);
  utMemAlign4 = utMemAlign(uVar2);
  uVar2 = obSizeOfMultiList(p3,p4,p5);
  utMemAlign5 = utMemAlign(uVar2);
  uVar2 = BPBroadphase::SizeOf(p2,p1);
  utMemAlign6 = utMemAlign(uVar2);
  uVar2 = phMatrixCacheSizeOf();
  utMemAlign7 = utMemAlign(uVar2);
  return utMemAlign2 + utMemAlign3 + utMemAlign4 + utMemAlign5 + utMemAlign6 + utMemAlign7;
}

// 0x33e878 phEngineKill
void phEngineKill(PHengine *p1) {
  obMultiListKill(p1->field_0x200);
  obObjectListKill(p1->field_0x1fc);
  ((BPBroadphase *)(p1->field_0x20c))->Kill();
  utMemFree(p1->field_0x1f8,(char *)p1);
  utMemTerminateBlock(p1->field_0x1f8);
  g_TheMatrixCache = 0;
  g_ThePhysicsEngine = 0;
  return;
}

// 0x33e900 phRegisterModelList
unsigned int phRegisterModelList(PHengine *p1, MMmodelList *p2, unsigned int p3) {
	unsigned int r = p1->field_0x20c->RegisterModelList(p2, p3);
	return r == 2 ? 2 : 1;
}

// 0x33e930 phUnregisterModelList
unsigned int phUnregisterModelList(PHengine *p1, MMmodelList *p2, unsigned int p3) {
	unsigned int r = p1->field_0x20c->UnregisterModelList(p2, p3);
	return r == 2 ? 2 : 1;
}

// 0x33e990 phUnRegisterRegionBroadphase
void phUnRegisterRegionBroadphase(PHengine *p1, struct BPstatics *p2) {
	p1->field_0x20c->DeleteRegion(p2);
}

// 0x33e9b0 phResetInstanceTransformCacheLock
void phResetInstanceTransformCacheLock() {
	if (g_TheMatrixCache != nullptr) {
		PHflags *fl = g_TheMatrixCache->field_0x3494;
		unsigned int nwords = (fl->field_0x4 >> 5) + 1;
		for (unsigned int i = 0; i < nwords; i++)
			fl->field_0x0[i] = 0;
	}
}

// 0x33ea00 phResetInstanceTransformCache
void phResetInstanceTransformCache() {
	if (g_TheMatrixCache != nullptr) {
		for (int i = 0xc4; i >= 0; i--)
			g_TheMatrixCache->field_0x3180[i] = (struct static_inst__Instance *)(intptr_t)-1;
		PHflags *fl = g_TheMatrixCache->field_0x3494;
		unsigned int nwords = (fl->field_0x4 >> 5) + 1;
		for (unsigned int i = 0; i < nwords; i++)
			fl->field_0x0[i] = 0;
	}
}

// 0x33ea80 phResetObjectCache
void phResetObjectCache() {
	if (g_theObjectCache != nullptr)
		for (int i = 0xc1; i >= 0; i--)
			g_theObjectCache->m_keys[i] = -1;
}

// 0x33eac8 phResetOverlapCaches
void phResetOverlapCaches() {
  g_ResetRegisterCounter = g_ResetRegisterCounter + 1;
  return;
}

// 0x33eae0 phSynchroniseEngine
void phSynchroniseEngine(PHengine *p1) {
  ((BPBroadphase *)(p1->field_0x20c))->SynchroniseDynamicCollisions();
  return;
}

// 0x33eb10 phEnginePreCollisionCallBack
_func_int_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr *phEnginePreCollisionCallBack(PHengine *p1) {
  return p1->field_0x204;
}

// 0x33eb18 phEnginePostCollisionCallBack
_func_void_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr_MAv3_ptr *phEnginePostCollisionCallBack(PHengine *p1) {
  return p1->field_0x208;
}

// 0x33eb28 phEngineTerrainCallBack
_func_void_MAv3_ptr_PHterrainData_ptr *phEngineTerrainCallBack(PHengine *p1) {
  return p1->field_0x210;
}

// 0x33eb38 phEngineWaterMaterialIndexSet
void phEngineWaterMaterialIndexSet(PHengine *p1, int p2) {
  p1->field_0x218 = p2;
  return;
}

// 0x33eb40 phObjectCreate
unsigned int phObjectCreate(PHengine *p1, struct PHcollisionModel *p2, struct MAv3 *p3, struct MAq *p4, OBobject **p5) {
	OBobject *obj = nullptr;
	// the engine's first quadword (gravity) is passed as the MAv3
	if (obCreateObject(p1, p1->field_0x1fc, p2, p3, p4, (struct MAv3 *)p1->field_0x0, &obj) != 0) {
		*p5 = nullptr;
		return 1;
	}
	p1->field_0x20c->field_0xc.AddObject(obj);
	*p5 = obj;
	return 2;
}

// 0x33ebc8 phObjectKill
void phObjectKill(PHbaseObj *p1) {
	if (p1 == nullptr)
		return;
	BPBroadphase *bp = g_ThePhysicsEngine->field_0x20c;
	bp->field_0xc.RemoveObject((OBobject *)p1);
	bp->RemoveFromAdditionalOverlaps(p1);
	if (p1->field_0x0 == 0)
		obDestroyObject((OBobject *)p1);
	else
		phGeoObjectKill((PHgeoObject *)p1);
}

// 0x33ec40 phObjectFindFree
unsigned int phObjectFindFree(PHengine *p1) {
  long obCheckForFreeObject2;
  uint32_t uVar2;
  
  obCheckForFreeObject2 = obCheckForFreeObject(p1,p1->field_0x1fc);
  uVar2 = 2;
  if (obCheckForFreeObject2 != 0) {
    uVar2 = 1;
  }
  return uVar2;
}

// 0x33ec70 phObjectPositionSet
void phObjectPositionSet(PHbaseObj *p1, struct MAv3 *p2) {
	if (p1->field_0x0 != 0) {
		geoObjectPositionSet((PHgeoObject *)p1, p2);
		return;
	}
	OBobject *obj = (OBobject *)p1;
	if (obj->field_0x1d8 != nullptr && obj->field_0x1d8->field_0x330 != 0)
		return;
	memcpy(&obj->m_dynamics.field_0x0, p2, 16);
	_dyWakeUp(&obj->m_dynamics);
	obUpdateTransMatrix(obj);
	obBoundsBuild(obj, nullptr);
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(obj);
}

// 0x33ed00 phObjectVelocitySet
void phObjectVelocitySet(OBobject *p1, struct MAv3 *p2) {
  float p2_y;
  float p2_z;
  float p2_w;
  
  p2_y = AP_F4(p2->m_Vector)[1];
  p2_z = AP_F4(p2->m_Vector)[2];
  p2_w = AP_F4(p2->m_Vector)[3];
  p1->m_dynamics.field_0x10= AP_F4(p2->m_Vector)[0];
  p1->m_dynamics.field_0x14= p2_y;
  p1->m_dynamics.field_0x18= p2_z;
  p1->m_dynamics.field_0x1c= p2_w;
  _dyWakeUp(&p1->m_dynamics);
  return;
}

// 0x33ed28 phObjectAngularMomentumSet
void phObjectAngularMomentumSet(OBobject *p1, struct MAv3 *p2) {
  float p2_y;
  float p2_z;
  float p2_w;
  
  p2_y = AP_F4(p2->m_Vector)[1];
  p2_z = AP_F4(p2->m_Vector)[2];
  p2_w = AP_F4(p2->m_Vector)[3];
  p1->m_dynamics.field_0x30= AP_F4(p2->m_Vector)[0];
  p1->m_dynamics.field_0x34= p2_y;
  p1->m_dynamics.field_0x38= p2_z;
  p1->m_dynamics.field_0x3c= p2_w;
  dyDeriveOrientationChange(&p1->m_dynamics);
  _dyWakeUp(&p1->m_dynamics);
  return;
}

// 0x33ed60 phObjectMassSet
void phObjectMassSet(OBobject *p1, float p2) {
  p1->m_dynamics.field_0x140 = p2;
  return;
}

// 0x33ed68 phObjectMassTensorSet
void phObjectMassTensorSet(OBobject *p1, struct MAv3 *p2) {
	memcpy(&p1->m_dynamics.field_0xf0, p2, 16);
	dyUpdateState(&p1->m_dynamics);
}

// 0x33ed90 phObjectGravitySet
void phObjectGravitySet(OBobject *p1, struct MAv3 *p2) {
  float p2_y;
  float p2_z;
  float p2_w;
  
  p2_y = AP_F4(p2->m_Vector)[1];
  p2_z = AP_F4(p2->m_Vector)[2];
  p2_w = AP_F4(p2->m_Vector)[3];
  p1->m_dynamics.field_0x60 = AP_F4(p2->m_Vector)[0];
  p1->m_dynamics.field_0x64 = p2_y;
  p1->m_dynamics.field_0x68 = p2_z;
  p1->m_dynamics.field_0x6c = p2_w;
  return;
}

// 0x33eda0 phObjectModelSet
void phObjectModelSet(OBobject *p1, struct PHcollisionModel *p2) {
	p1->field_0xc = p2;
	obBoundsBuild(p1, nullptr);
	g_ThePhysicsEngine->field_0x20c->field_0xc.UpdateObject(p1);
}

// 0x33ede8 phObjectModelGet
struct PHcollisionModel *phObjectModelGet(OBobject *p1) {
  return p1->field_0xc;
}

// 0x33edf0 phObjectPreCollisionCallBackDataSet
void phObjectPreCollisionCallBackDataSet(PHbaseObj *p1, void *p2) {
  p1->field_0x74 = p2;
  return;
}

// 0x33edf8 phObjectPostCollisionCallBackDataSet
void phObjectPostCollisionCallBackDataSet(PHbaseObj *p1, void *p2) {
  p1->field_0x78 = p2;
  return;
}

// 0x33ee10 phObjectHashValue
float phObjectHashValue(OBobject *p1) {
  // asm: lw $2, 0x4($4): the PS2 returns the int hash in $v0; dpl.h declares a float return (wrong type: the mangled
  // name has no return type). The value as a signed int, so the callers' "!= -1" test (VehicleCollisionCallbacks) holds.
  return (float)(int)p1->field_0x4;
}

// 0x33ee18 phObjectIsPHobject
bool phObjectIsPHobject(PHbaseObj *p1) {
  return p1->field_0x0 == 0;
}

// 0x33ee28 phObjectPosition
float *phObjectPosition(PHbaseObj *p1) {
  if (p1->field_0x0 == 0) {
    return &p1->m_dynamics.field_0x0;
  }
  return (float *)&p1->field_0x40;
}

// 0x33ee48 phObjectVelocity
float *phObjectVelocity(OBobject *p1) {
	if (p1->field_0x0 == 1 || p1->field_0x1d8 == nullptr || p1->field_0x1d8->field_0x330 == 0)
		return &p1->m_dynamics.field_0x10;
	// a joint link: the velocity into the body frame (rows at dynamics 0x70), into the static vel
	DYdynamics *d = &p1->m_dynamics;
	VF r0 = vf_ld(&d->field_0x70), r1 = vf_ld(&d->field_0x80), r2 = vf_ld(&d->field_0x90);
	VF v = vf_ld(&d->field_0x10);
	VF acc = v, r = r0;
	vmulabc(acc, r0, v, 0, VXYZ);
	vmaddabc(acc, r1, v, 1, VXYZ);
	vmaddbc(r, acc, r2, v, 2, VXYZ);
	vf_st(vel, r);
	return vel;
}

// 0x33eeb0 phObjectAngularMomentum
float *phObjectAngularMomentum(OBobject *p1) {
  return &p1->m_dynamics.field_0x30;
}

// 0x33eeb8 phObjectOrientation
float *phObjectOrientation(OBobject *p1) {
  return &p1->m_dynamics.field_0x20;
}

// 0x33eec0 phObjectMass
float phObjectMass(OBobject *p1) {
  return p1->m_dynamics.field_0x140;
}

// 0x33eec8 phObjectMassTensor
float *phObjectMassTensor(OBobject *p1) {
  return &p1->m_dynamics.field_0xf0;
}

// 0x33eed0 phObjectPreCollisionCallBackData
void *phObjectPreCollisionCallBackData(PHbaseObj *p1) {
  return p1->field_0x74;
}

// 0x33eed8 phObjectPostCollisionCallBackData
void *phObjectPostCollisionCallBackData(PHbaseObj *p1) {
  return p1->field_0x78;
}

// 0x33eee0 phObjectMotionType
int phObjectMotionType(OBobject *p1) {
  return p1->m_dynamics.field_0x144;
}

// 0x33eee8 phObjectToWorldMatrix
float *phObjectToWorldMatrix(OBobject *p1) {
  return &p1->m_dynamics.field_0x70;
}

// 0x33eef0 phObjectInverseMassMatrix
float *phObjectInverseMassMatrix(OBobject *p1) {
  return &p1->m_dynamics.field_0xa0;
}

// 0x33eef8 phObjectAngularVelocity
float *phObjectAngularVelocity(OBobject *p1) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  if (((p1->field_0x0 == 1) || (p1->field_0x1d8 == 0)) || (p1->field_0x1d8->field_0x330 == 0)) {
    return (float *)((uint8_t *)&p1->m_dynamics.field_0xd0);
  }
  fVar1 = p1->m_dynamics.field_0xd0;
  fVar2 = p1->m_dynamics.field_0xd4;
  fVar3 = p1->m_dynamics.field_0xd8;
  // OBobject 0xf0.. (to-world rotation rows) = m_dynamics +0x70..
  AP_LNSET<0,4>(angvel, p1->m_dynamics.field_0x70 * fVar1 + p1->m_dynamics.field_0x80 * fVar2 + p1->m_dynamics.field_0x90 * fVar3);
  AP_LNSET<4,4>(angvel, p1->m_dynamics.field_0x74 * fVar1 + p1->m_dynamics.field_0x84 * fVar2 + p1->m_dynamics.field_0x94 * fVar3);
  AP_LNSET<8,4>(angvel, p1->m_dynamics.field_0x78 * fVar1 + p1->m_dynamics.field_0x88 * fVar2 + p1->m_dynamics.field_0x98 * fVar3);
  AP_LNSET<12,4>(angvel, p1->m_dynamics.field_0x7c);
  return angvel;
}

// 0x33ef68 phObjectApplyTorqueAtCOG
void phObjectApplyTorqueAtCOG(OBobject *p1, struct MAv3 *p2) {
  obApplyTorqueCG(p1,p2);
  return;
}

// 0x33ef88 phObjectApplyImpulseAtCOG
void phObjectApplyImpulseAtCOG(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3) {
  obApplyImpulseAtCOG(p1,p2,p3);
  return;
}

// 0x33efa8 phObjectApplyImpulse
void phObjectApplyImpulse(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3) {
  obApplyImpulse(p1,p2,p3);
  return;
}

// 0x33efc8 phSetExplosion
void phSetExplosion(PHengine *p1, struct MAv3 *p2, float p3, float p4) {
  obSetExplosion(p1->field_0x1fc,p2,p3,p4);
  return;
}

// 0x33efe8 phObjectMakeBallistic
void phObjectMakeBallistic(OBobject *p1) {
  obChangeObjToBallistic(p1);
  p1->field_0x7c = p1->field_0x7c & 0xffffffdf;
  return;
}

// 0x33f020 phObjectMakeStatic
void phObjectMakeStatic(OBobject *p1) {
  obChangeObjToStatic(p1);
  p1->field_0x7c = p1->field_0x7c | 0x20;
  return;
}

// 0x33f050 phObjectMakeSleeping
void phObjectMakeSleeping(OBobject *p1) {
  obChangeObjToStatic(p1);
  p1->m_dynamics.field_0x144 = 0x78;
  p1->field_0x7c = p1->field_0x7c & 0xffffffdf;
  return;
}

// 0x33f090 phObjectMakeAnimated
void phObjectMakeAnimated(OBobject *p1) {
  obChangeObjToAnimated(p1);
  p1->field_0x7c = p1->field_0x7c | 0x20;
  return;
}

// 0x33f0c0 phObjectWakeUp
void phObjectWakeUp(PHbaseObj *p1) {
  if (p1->field_0x0 == 0) {
    obWakeUp((OBobject *)p1);
  }
  return;
}

// 0x33f0e8 phObjectMakeHackHeavyCar
void phObjectMakeHackHeavyCar(OBobject *p1) {
  p1->m_dynamics.field_0x144 = 0x96;
  p1->field_0x7c = p1->field_0x7c & 0xffffffdf;
  return;
}

// 0x33f108 phObjectMakeMulti
unsigned int phObjectMakeMulti(OBobject *p1, OBmulti **p2) {
  OBmultilist *pOVar1;
  uint32_t uVar2;
  OBmulti *apOStack_50 [4];
  
  pOVar1 = g_ThePhysicsEngine->field_0x200;
  if ((pOVar1->field_0x8->m_used.m_index < pOVar1->field_0x14) && (pOVar1->field_0x10->m_used.m_index < pOVar1->field_0x14 * pOVar1->field_0x18)) {
    obMultiCreate(pOVar1,apOStack_50);
    obLinkCreate(p1,pOVar1);
    obLinkBase(p1,apOStack_50[0]);
    uVar2 = 2;
    *p2 = apOStack_50[0];
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

// 0x33f1b0 phMultiKill
void phMultiKill(OBmulti *p1) {
  obMultiKill(p1);
  return;
}

// 0x33f1d8 phMultiBreak
void phMultiBreak(OBmulti *p1) {
  obMultiBreak(p1);
  return;
}

// 0x33f1f8 phMultiFixToWorld
void phMultiFixToWorld(OBmulti *p1, struct MAv3 *p2, struct MAv3 *p3, struct MAv3 *p4, struct MAv3 *p5, struct MAv3 *p6, struct MAv3 *p7, int p8) {
  obLinkGround(p1,p8,p2,p3,p4,p5,p6,p7);
  return;
}

// 0x33f248 phObjectMakeJoint
unsigned int phObjectMakeJoint(OBobject *p1, struct MAv3 *p2, struct MAv3 *p3, struct MAv3 *p4, OBobject *p5, struct MAv3 *p6, struct MAv3 *p7, struct MAv3 *p8, int p9) {
  uint32_t uVar1;
  long lVar2;
  
  lVar2 = obLinkCreate(p1,(*(OBmultilist **)&p5->field_0x1d8->field_0x320));
  if (lVar2 == 1) {
    uVar1 = 1;
  }
  else {
    obLinkJoin(p1,p2,p3,p4,p5,p6,p7,p8,p9);
    uVar1 = 2;
  }
  return uVar1;
}

// 0x33f308 phObjectBreakJoint
unsigned int phObjectBreakJoint(OBobject *p1) {
  uint32_t uVar1;
  long obLinkBreak2;
  
  obLinkBreak2 = obLinkBreak(p1);
  uVar1 = 1;
  if (obLinkBreak2 == 2) {
    uVar1 = 2;
  }
  return uVar1;
}

// 0x33f338 phObjectSetSpring
unsigned int phObjectSetSpring(OBobject *p1, float p2) {
  p1->field_0x1d8->field_0x350 = p2;
  return 2;
}

// 0x33f348 phObjectSetDamping
unsigned int phObjectSetDamping(OBobject *p1, float p2) {
  p1->field_0x1d8->field_0x354 = p2;
  return 2;
}

// 0x33f358 phObjectSetLowLimit
void phObjectSetLowLimit(OBobject *p1, float p2) {
  p1->field_0x1d8->field_0x358 = p2;
  return;
}

// 0x33f368 phObjectSetHighLimit
void phObjectSetHighLimit(OBobject *p1, float p2) {
  p1->field_0x1d8->field_0x35c = p2;
  return;
}

// 0x33f378 phObjectSetLimitRestitution
void phObjectSetLimitRestitution(OBobject *p1, float p2) {
  p1->field_0x1d8->field_0x364 = p2;
  return;
}

// 0x33f388 phObjectSetAirResistance
void phObjectSetAirResistance(OBobject *p1, float p2) {
  p1->field_0x1d8->field_0x368 = p2;
  return;
}

// 0x33f3b0 phObjectSetAnalyticController
void phObjectSetAnalyticController(OBobject *p1, float p2, float p3) {
	OBlink *L = p1->field_0x1d8;
	if (L->field_0x380 == 0)
		L->field_0x390 = 1.0f;
	p1->field_0x1d8->field_0x380 = 2;
	p1->field_0x1d8->field_0x388 = p2;
	p1->field_0x1d8->field_0x38c = p3;
}

// 0x33f3f8 phObjectSetAnalyticSetPoint
void phObjectSetAnalyticSetPoint(OBobject *p1, float p2) {
  p1->field_0x1d8->field_0x384 = p2;
  return;
}

// 0x33f408 phObjectDisableMultibodyParentImpulses
void phObjectDisableMultibodyParentImpulses(OBobject *p1) {
  (*(uint32_t *)&p1->field_0x1d8->field_0x36c) = 1;
  return;
}

// 0x33f420 phObjectSetJointPos
void phObjectSetJointPos(OBobject *p1, float p2) {
	OBlink *L = p1->field_0x1d8;
	L->field_0x324->field_0x20[L->field_0x328] = p2;
}

// 0x33f440 phObjectGetJointPos
float phObjectGetJointPos(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	return L->field_0x324->field_0x20[L->field_0x328];
}

// 0x33f460 phObjectGetMultiBase
OBobject *phObjectGetMultiBase(OBobject *p1) {
	OBlink *L = p1->field_0x1d8;
	if (L == nullptr)
		return nullptr;
	OBobject *base = L->field_0x324->field_0x28[0];
	return base->field_0x1d8->field_0x330 != 0 ? nullptr : base;
}

// 0x33f490 phObjectTransform
float *phObjectTransform(PHbaseObj *p1) {
  return &p1->field_0x10;
}

// 0x33f498 phObjectCollisionGroupSet
void phObjectCollisionGroupSet(PHbaseObj *p1, unsigned int p2) {
	p1->field_0x70 = p2;
	if (p1->field_0x0 == 0)
		g_ThePhysicsEngine->field_0x20c->ResetStaticOverlaps((OBobject *)p1);
}

// 0x33f4d0 phObjectCollisionGroupGet
unsigned int phObjectCollisionGroupGet(PHbaseObj *p1) {
  return p1->field_0x70;
}

// 0x33f4d8 phCollisionGroupsSet
void phCollisionGroupsSet(PHengine *p1, unsigned int p2, unsigned int p3, unsigned char p4) {
	p1->field_0x21c[p2 * 16 + p3] = p4;
	p1->field_0x21c[p3 * 16 + p2] = p4;
}

// 0x33f520 phCMGetFlags
PHuint phCMGetFlags(struct PHcollisionModel *p1) {
  return p1->flag;
}

// 0x33f528 phCMGetCount
PHint phCMGetCount(struct PHcollisionModel *p1) {
  return p1->count;
}

// 0x33f540 phCMGetPrimitive
struct PHprimitive *phCMGetPrimitive(struct PHcollisionModel *p1, int p2) {
  return dpl_ptr32<struct PHprimitive>(p1->primitives) + p2;
}

// 0x33f558 phCMPrimitiveGetTransform
void phCMPrimitiveGetTransform(struct PHprimitive *p1, struct MAm4 *p2) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((p1->transform).m_Matrix.col[0])[1];
  fVar2 = AP_F4((p1->transform).m_Matrix.col[0])[2];
  fVar3 = AP_F4((p1->transform).m_Matrix.col[0])[3];
  AP_SET4((p2->m_Matrix).col[0], AP_F4((p1->transform).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((p1->transform).m_Matrix.col[1])[1];
  fVar2 = AP_F4((p1->transform).m_Matrix.col[1])[2];
  fVar3 = AP_F4((p1->transform).m_Matrix.col[1])[3];
  AP_SET4((p2->m_Matrix).col[1], AP_F4((p1->transform).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((p1->transform).m_Matrix.col[2])[1];
  fVar2 = AP_F4((p1->transform).m_Matrix.col[2])[2];
  fVar3 = AP_F4((p1->transform).m_Matrix.col[2])[3];
  AP_SET4((p2->m_Matrix).col[2], AP_F4((p1->transform).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((p1->transform).m_Matrix.col[3])[1];
  fVar2 = AP_F4((p1->transform).m_Matrix.col[3])[2];
  fVar3 = AP_F4((p1->transform).m_Matrix.col[3])[3];
  AP_SET4((p2->m_Matrix).col[3], AP_F4((p1->transform).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return;
}

// 0x33f580 phCMPrimitiveGetBox
void phCMPrimitiveGetBox(struct PHprimitive *p1, struct MAv3 *p2) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = (p1->as).primitivebox.boxSize[1];
  fVar2 = (p1->as).primitivebox.boxSize[2];
  fVar3 = (p1->as).primitivebox.boxSize[3];
  AP_SET4(p2->m_Vector, (p1->as).primitivebox.boxSize[0], fVar1, fVar2, fVar3);
  return;
}

// 0x33f590 phCMPrimitiveGetCylinderRadius
float phCMPrimitiveGetCylinderRadius(struct PHprimitive *p1) {
  return (p1->as).primitivebox.boxSize[0];
}

// 0x33f598 phCMPrimitiveGetCylinderHeight
float phCMPrimitiveGetCylinderHeight(struct PHprimitive *p1) {
  return (p1->as).primitivebox.boxSize[1];
}

// 0x33f5a0 phCMPrimitiveGetMaterial
unsigned char phCMPrimitiveGetMaterial(struct PHprimitive *p1) {
	return (unsigned char)(p1->flag >> 8);
}

// 0x33f5a8 phCMPrimitiveGetType
unsigned char phCMPrimitiveGetType(struct PHprimitive *p1) {
  return (char)p1->flag;
}

// 0x33f5b0 phCMPrimitiveGetTransformPtr
PHm4 *phCMPrimitiveGetTransformPtr(struct PHprimitive *p1) {
  return &p1->transform;
}

// 0x33f5b8 phCMPrimitiveSetBox
void phCMPrimitiveSetBox(struct PHprimitive *p1, struct MAv3 *p2) {
  float p2_y;
  float p2_z;
  float p2_w;
  
  p2_y = AP_F4(p2->m_Vector)[1];
  p2_z = AP_F4(p2->m_Vector)[2];
  p2_w = AP_F4(p2->m_Vector)[3];
  (p1->as).primitivebox.boxSize[0] = AP_F4(p2->m_Vector)[0];
  (p1->as).primitivebox.boxSize[1] = p2_y;
  (p1->as).primitivebox.boxSize[2] = p2_z;
  (p1->as).primitivebox.boxSize[3] = p2_w;
  return;
}

// 0x33f5d0 phObjectSetLineCheck
void phObjectSetLineCheck(PHbaseObj *p1, unsigned int p2) {
  p1->field_0x7c = p2;
  return;
}

// 0x33f5d8 phObjectGetLineCheck
unsigned int phObjectGetLineCheck(PHbaseObj *p1) {
  return p1->field_0x7c;
}

// 0x33f5e0 phBoxCollisionWithWorld
int phBoxCollisionWithWorld(PHengine *p1, struct MAm4 *p2, PHbaseObj **p3, int p4, struct MAv3 *p5, struct PHWorlCollisionResult *p6, int p7) {
	// a box primitive of half-size p5 with an identity transform
	PHprimitive prim;
	memset(&prim, 0, sizeof(prim));          // elasticity / friction / eT: stale stack on the PS2
	float *mv = (float *)p5;
	prim.as.primitivebox.boxSize[0] = mv[0];
	prim.as.primitivebox.boxSize[1] = mv[1];
	prim.as.primitivebox.boxSize[2] = mv[2];
	prim.as.primitivebox.boxSize[3] = 1.0f;
	static const float ident[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
	                                0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	memcpy(&prim.transform, ident, 64);
	prim.flag = 0;
	return phBoxPrimitiveCollisionWithWorld(p1, p2, p3, p4, &prim, p6, p7);
}

// 0x33f660 phEngineAddAdditionalCollisionPair
void phEngineAddAdditionalCollisionPair(PHengine *p1, OBobject *p2, OBobject *p3) {
	BPObjectPair pair;
	pair.m_objA = (PHbaseObj *)p2;
	pair._anon4.m_objB = (PHbaseObj *)p3;
	pair.m_region = nullptr;                 // not written on the PS2 (stale stack)
	pair.m_pairFlags = 0;
	pair.m_collision_delay = 0;
	p1->field_0x20c->AddAdditionalOverlapPair(pair);
}


// 0x33e8f0 phAddItemToLog (no skeleton marker: added 2026-12-11)
int phAddItemToLog(char *p1, int p2) {
	(void)p1;
	(void)p2;
	return 0; // asm: jr $ra / move $2, $zero
}

// 0x33e960 phRegisterRegionBroadphase (no skeleton marker: added 2026-12-11)
unsigned int phRegisterRegionBroadphase(PHengine *p1, struct BPstatics *p2, struct InstanceState *p3) {
	BPRegion *region = p1->field_0x20c->CreateRegion(p2, p3);
	return region != nullptr ? 2 : 1;   // movn
}

// 0x33eb00 phEnginePreCollisionCallBackSet (no skeleton marker: added 2026-12-11)
void phEnginePreCollisionCallBackSet(PHengine *p1, int (*p2)(PHbaseObj *, PHbaseObj *, struct sPHcollisionFrameInfo *)) {
	p1->field_0x204 = (struct _func_int_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr *)p2;   // sw $5, 0x204($4)
}

// 0x33eb08 phEnginePostCollisionCallBackSet (no skeleton marker: added 2026-12-11)
void phEnginePostCollisionCallBackSet(PHengine *p1, void (*p2)(PHbaseObj *, PHbaseObj *, struct sPHcollisionFrameInfo *, struct MAv3 *)) {
	p1->field_0x208 = (struct _func_void_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr_MAv3_ptr *)p2;   // sw $5, 0x208($4)
}

// 0x33eb20 phEngineTerrainCallBackSet (no skeleton marker: added 2026-12-11)
void phEngineTerrainCallBackSet(PHengine *p1, void (*p2)(struct MAv3 *, struct PHterrainData *)) {
	p1->field_0x210 = (struct _func_void_MAv3_ptr_PHterrainData_ptr *)p2;   // sw $5, 0x210($4)
}

// 0x33eb30 phEngineMaterialCallBackSet (no skeleton marker: added 2026-12-11)
void phEngineMaterialCallBackSet(PHengine *p1, void (*p2)(int, struct PHmaterialData *)) {
	p1->field_0x214 = (void *)p2;   // sw $5, 0x214($4)
}
