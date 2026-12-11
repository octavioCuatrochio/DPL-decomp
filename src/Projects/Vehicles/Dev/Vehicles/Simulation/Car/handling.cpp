// STATUS: PORTED (retest 2026-12-11: RESULT OK; earlier tester-gap notes resolved) untested: 0x2dc0e8 0x2dc1d0 0x2dc5d8 0x2df720 (reviewed vs asm)
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Car/handling.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Car/handling.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cfloat>

// defined in this file in the original (handling.cpp:38): an alias of the physics engine pointer
PHengine *&g_pEngine = g_physics_engine;

// PS2 min.s
static inline float HAMin(float a, float b) {
	return a < b ? a : b;
}
// PS2 max.s
static inline float HAMax(float a, float b) {
	return a > b ? a : b;
}

// 0x2db870 normalOr0
struct MAv3 normalOr0(struct MAv3 src) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 res;
	// float ll;
	// struct MAv3 dummy;
	// MAreal dummy;
	// float a;
	// float b;
	// float c;
	// MAreal x;
	// MAreal y;
	// uint128_t t1;
	// uint128_t t2;
	// VU0: |src|^2 from xyz only; three cases by size (normalise, prescale tiny vectors, or min-component rescale)
	float s[4];
	memcpy(s, &src.m_Vector, sizeof(s));
	float len2 = (s[0] * s[0] + s[1] * s[1]) + s[2] * s[2];
	float v[4];
	if (0.25f < len2) {
		v[0] = s[0]; v[1] = s[1]; v[2] = s[2]; v[3] = s[3];
	} else if (BITCAST(float, 0x0da24260u) < len2) {   // 1e-30f
		const float k = BITCAST(float, 0x5a0e1bcau);   // 1e16f
		// w lane: the upper bits of the scalar's GPR (zero on entry)
		v[0] = s[0] * k; v[1] = s[1] * k; v[2] = s[2] * k; v[3] = 0.0f;
	} else {
		float m = HAMin(s[2], HAMin(s[1], s[0]));
		if (!(0.0f < m)) {
			struct MAv3 zero;
			const float z[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			memcpy(&zero.m_Vector, z, sizeof(z));
			return zero;
		}
		float rz = s[2] / m;
		float rx = s[0] / m;
		float ry = s[1] / m;
		v[0] = rx; v[1] = ry; v[2] = rz; v[3] = 0.0f;
	}
	float q = 1.0f / sqrtf((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]);
	for (int k = 0; k < 4; ++k) {
		v[k] = v[k] * q;
	}
	struct MAv3 res;
	memcpy(&res.m_Vector, v, sizeof(v));
	return res;
}

// 0x2db9a8 GetFakeBumpinessForSurface
float GetFakeBumpinessForSurface(int32 material, MAv4ref where) {
	// locals in the PS2 build (incl. inlined callees):
	// int qx;
	// int qz;
	// int xcell;
	// int zcell;
	// struct Randy mcRand;
	// float fX;
	// float fZ;
	// float tI1;
	// float tI2;
	// float sH;
	// MAreal result;
	// uint seed;
	// MAreal resultReal;
	// MAreal y;
	if (material == -1) {
		return 0.0f;
	}
	float bumpiness = g_PhysicsMaterial[material].bumpiness;
	if (bumpiness == 0.0f) {
		return 0.0f;
	}
	float w[4];
	memcpy(w, &where.m_Vector, sizeof(w));
	float fX = w[0];
	float fZ = w[2];
	int qx = -1;
	if (0.0f <= fX) {
		qx = 1;
	}
	int qz = -1;
	if (0.0f <= fZ) {
		qz = 1;
	}
	const float third = BITCAST(float, 0x3eaaaaabu);   // 1/3
	int xcell = (int)floorf(fX * third);
	int zcell = (int)floorf(fZ * third);
	struct Randy mcRand;
	mcRand.Reset();
	const uint32 K = 0x2bc0u;
	uint32 seed11 = ((uint32)(xcell + qx) * K + (uint32)(zcell + qz)) * 0x19660du + 0x3c6ef35fu;
	uint32 seed00 = ((uint32)xcell * K + (uint32)zcell) * 0x19660du + 0x3c6ef35fu;
	uint32 seed01 = ((uint32)xcell * K + (uint32)(zcell + qz)) * 0x19660du + 0x3c6ef35fu;
	uint32 seed10 = ((uint32)(xcell + qx) * K + (uint32)zcell) * 0x19660du + 0x3c6ef35fu;
	mcRand.idum = seed11;   // the inlined Randy::asReal: only the last seed lands in the object
	float tI1 = (fX - (float)xcell * 3.0f) * third;
	float tI2 = (fZ - (float)zcell * 3.0f) * third;
	float r11 = BITCAST(float, mcRand.jflone | (mcRand.jflmsk & seed11)) - 1.0f;
	float r00 = BITCAST(float, mcRand.jflone | (mcRand.jflmsk & seed00)) - 1.0f;
	float r01 = BITCAST(float, mcRand.jflone | (mcRand.jflmsk & seed01)) - 1.0f;
	float r10 = BITCAST(float, mcRand.jflone | (mcRand.jflmsk & seed10)) - 1.0f;
	float sH = (r00 * tI1 + r10 * (1.0f - tI1)) * tI2 + (r01 * tI1 + r11 * (1.0f - tI1)) * (1.0f - tI2);
	sH = HAMax(HAMin(sH, 1.0f), 0.0f);
	return (sH - 0.5f) * bumpiness * g_FakeBumpyScale;
}

// FindSurfaceSetup with the hidden input made explicit: point.w also gets the w lane of the
// caller's $2 upper bits (haAddTyreForces leaves GetWheelContactPosition's result there).
static void HAFindSurfaceSetup(struct CAR_DATA_D3P *cp, struct MAv3 *nearPoint, float length, float hiddenW) {
	float up[4], np[4];
	memcpy(up, &cp->where.m_Matrix.col[1], sizeof(up));
	memcpy(np, &nearPoint->m_Vector, sizeof(np));
	int i = g_iNextWheel;
	struct PHLineCollisionParameters &p = stuff[i];
	p.exclude = cp->body;
	float ux = 0.0f + up[0], uy = 0.0f + up[1], uz = 0.0f + up[2];
	// point.w: + the scalar GPR's upper bits (zero on entry)
	float pt[4] = {np[0] + ux * 0.5f, np[1] + uy * 0.5f, np[2] + uz * 0.5f, np[3] + hiddenW};
	memcpy(&p.point, pt, sizeof(pt));
	p.length = length + 0.5f;
	float dir[4] = {0.0f - ux, 0.0f - uy, 0.0f - uz, 0.0f};
	memcpy(&p.direction, dir, sizeof(dir));
	g_iNextWheel = i + 1;
	p.lineCheck = (PHushort)cp->m_iSuspensionCheckFlag;
	g_wiNextWheel = g_wiNextWheel + 1;
}

// 0x2dbc80 FindSurfaceSetup
void FindSurfaceSetup(struct CAR_DATA_D3P *cp, struct MAv3 *nearPoint, float length) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
	HAFindSurfaceSetup(cp, nearPoint, length, 0.0f);
}

// 0x2dbd20 FindSurfaceResult
void FindSurfaceResult(struct CAR_DATA_D3P *cp, struct MAv3 *nearPoint, struct MAv3 *surfaceNormal, struct MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, float &waterIntercept) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dist;
	// MAreal wdist;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	float up[4];
	memcpy(up, &cp->where.m_Matrix.col[1], sizeof(up));
	up[0] = 0.0f + up[0]; up[1] = 0.0f + up[1]; up[2] = 0.0f + up[2]; up[3] = 0.0f;
	int i = g_iNextWheel;
	float pt[4];
	memcpy(pt, &stuff[i].point, sizeof(pt));
	{
		// w lane: - the scalar GPR's upper bits (zero on entry)
		float n[4] = {pt[0] - up[0] * 0.5f, pt[1] - up[1] * 0.5f, pt[2] - up[2] * 0.5f, pt[3] - 0.0f};
		memcpy(&nearPoint->m_Vector, n, sizeof(n));
	}
	struct PHLineCollisionResult &r = result[i];
	float dist = r.intercept;
	float wdist = r.water_intercept;
	struct MAv4 where;
	{
		float w[4] = {pt[0] * 1.0f, pt[1] * 1.0f, pt[2] * 1.0f, 0.0f};
		memcpy(&where.m_Vector, w, sizeof(w));
	}
	dist = dist - GetFakeBumpinessForSurface(r.material, where);
	i = g_iNextWheel;
	if (result[i].result == 2) {
		waterIntercept = wdist;
		float k = -dist;
		*surfaceType = result[i].material;
		memcpy(&surfaceNormal->m_Vector, &result[i].normal, sizeof(surfaceNormal->m_Vector));
		memcpy(pt, &stuff[i].point, sizeof(pt));
		float sp[4] = {pt[0] + up[0] * k, pt[1] + up[1] * k, pt[2] + up[2] * k, pt[3] + 0.0f};
		memcpy(&surfacePoint->m_Vector, sp, sizeof(sp));
		*phitobj = result[i].hitObj;
	} else {
		waterIntercept = -1.0f;
		*surfaceType = -1;
		const float n[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		memcpy(&surfaceNormal->m_Vector, n, sizeof(n));
		memcpy(pt, &stuff[i].point, sizeof(pt));
		float sp[4] = {pt[0] + up[0] * -3.0f, pt[1] + up[1] * -3.0f, pt[2] + up[2] * -3.0f, pt[3] + 0.0f};
		memcpy(&surfacePoint->m_Vector, sp, sizeof(sp));
		*phitobj = nullptr;
	}
	g_iNextWheel = g_iNextWheel + 1;
	g_wiNextWheel = g_wiNextWheel + 1;
}

// 0x2dbf40 FindSurfaceGuessResult
void FindSurfaceGuessResult(struct CAR_DATA_D3P *cp, struct MAv3 *nearPoint, struct MAv3 *surfaceNormal, struct MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, struct HAwheel *pwheel) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
	// struct MAv3 dummy;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	float up[4];
	memcpy(up, &cp->where.m_Matrix.col[1], sizeof(up));
	up[0] = 0.0f + up[0]; up[1] = 0.0f + up[1]; up[2] = 0.0f + up[2]; up[3] = 0.0f;
	float pt[4];
	memcpy(pt, &stuff[g_iNextWheel].point, sizeof(pt));
	{
		// w lane: - the scalar GPR's upper bits (zero on entry)
		float n[4] = {pt[0] - up[0] * 0.5f, pt[1] - up[1] * 0.5f, pt[2] - up[2] * 0.5f, pt[3] - 0.0f};
		memcpy(&nearPoint->m_Vector, n, sizeof(n));
	}
	if (pwheel != nullptr && BITCAST(float, 0x3727c5acu) < pwheel->susCompression) {   // 1e-5f
		*surfaceType = pwheel->surfaceType;
		float c2[4], c3[4];
		memcpy(c2, &pwheel->m_contactFrame.m_Matrix.col[2], sizeof(c2));
		{
			float n[4] = {0.0f + (0.0f - c2[0]), 0.0f + (0.0f - c2[1]), 0.0f + (0.0f - c2[2]), 0.0f};
			memcpy(&surfaceNormal->m_Vector, n, sizeof(n));
		}
		memcpy(c3, &pwheel->m_contactFrame.m_Matrix.col[3], sizeof(c3));
		memcpy(c2, &pwheel->m_contactFrame.m_Matrix.col[2], sizeof(c2));
		float nrm[3] = {0.0f - (0.0f + c2[0]), 0.0f - (0.0f + c2[1]), 0.0f - (0.0f + c2[2])};
		memcpy(pt, &stuff[g_iNextWheel].point, sizeof(pt));
		float d[3] = {pt[0] - (0.0f + c3[0]), pt[1] - (0.0f + c3[1]), pt[2] - (0.0f + c3[2])};
		float dot = (d[0] * nrm[0] + d[1] * nrm[1]) + d[2] * nrm[2];
		float k = -dot;
		float sp[4] = {pt[0] + up[0] * k, pt[1] + up[1] * k, pt[2] + up[2] * k, pt[3] + 0.0f};
		memcpy(&surfacePoint->m_Vector, sp, sizeof(sp));
	} else {
		*surfaceType = -1;
		const float n[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		memcpy(&surfaceNormal->m_Vector, n, sizeof(n));
		memcpy(pt, &stuff[g_iNextWheel].point, sizeof(pt));
		float sp[4] = {pt[0] + up[0] * -3.0f, pt[1] + up[1] * -3.0f, pt[2] + up[2] * -3.0f, pt[3] + 0.0f};
		memcpy(&surfacePoint->m_Vector, sp, sizeof(sp));
	}
	*phitobj = nullptr;
	g_iNextWheel = g_iNextWheel + 1;
	g_wiNextWheel = g_wiNextWheel + 1;
}

// 0x2dc0e8 FindSurfaceFakeResult
void FindSurfaceFakeResult(struct CAR_DATA_D3P *cp, struct MAv3 *nearPoint, struct MAv3 *surfaceNormal, struct MAv3 *surfacePoint, PHobject **phitobj, int32 *surfaceType, float *pCompressions, struct MAv4 *pNormals, int *pMaterials) {
	// locals in the PS2 build (incl. inlined callees):
	// int *pMaterials;
	// int wiNextWheel;
	// MAreal dummy;
	// struct MAv4 &rhs;
	float up[4];
	memcpy(up, &cp->where.m_Matrix.col[1], sizeof(up));
	up[0] = 0.0f + up[0]; up[1] = 0.0f + up[1]; up[2] = 0.0f + up[2]; up[3] = 0.0f;
	float pt[4];
	memcpy(pt, &stuff[g_iNextWheel].point, sizeof(pt));
	{
		// w lane: - the scalar GPR's upper bits (zero on entry)
		float n[4] = {pt[0] - up[0] * 0.5f, pt[1] - up[1] * 0.5f, pt[2] - up[2] * 0.5f, pt[3] - 0.0f};
		memcpy(&nearPoint->m_Vector, n, sizeof(n));
	}
	int wi = 7 - g_wiNextWheel;
	*surfaceType = pMaterials[wi];
	{
		float n[4];
		memcpy(n, &pNormals[wi].m_Vector, sizeof(n));
		n[0] = 0.0f + n[0]; n[1] = 0.0f + n[1]; n[2] = 0.0f + n[2]; n[3] = 0.0f;
		memcpy(&surfaceNormal->m_Vector, n, sizeof(n));
	}
	float k = 0.5f - pCompressions[wi];
	memcpy(pt, &stuff[g_iNextWheel].point, sizeof(pt));
	float sp[4] = {pt[0] - up[0] * k, pt[1] - up[1] * k, pt[2] - up[2] * k, pt[3] - 0.0f};
	memcpy(&surfacePoint->m_Vector, sp, sizeof(sp));
	*phitobj = nullptr;
	g_iNextWheel = g_iNextWheel + 1;
	g_wiNextWheel = g_wiNextWheel + 1;
}

// 0x2dc1d0 haInitCar
bool haInitCar(struct CAR_DATA_D3P *cp, struct CAutoPtr_const_IVehicleSpecification_int_ pSpec, struct sPhysicsObjectPositionCreationState &PPdata, struct sPhysicsObjectVelocityCreationState &VPdata, struct PHcollisionModel *pColModel, PHengine *pEngine) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 zero;
	// int32 i;
	// struct cVehicleProperties *pParams;
	// struct MAv3 massTensor;
	// struct SEngineAndGearBoxConfig gc;
	// float maxForwardSpeed;
	// float maxForwardSpeed2;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 pos;
	// struct MAq ori;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// MAreal w;
	// long long dummy;
	// struct MAq Q;
	// struct MAv3 P;
	// MAreal dummy;
	// MAreal result;
	// struct MAv3 dummy;
	const float *pp = PPdata.position, *po = PPdata.orientation;
	struct MAv3 zero;
	AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	struct MAv3 pos;
	AP_SET4(pos.m_Vector, pp[0], pp[1], pp[2], 0.0f);
	struct MAq ori;
	AP_SET4(ori.m_Quaternion, po[0], 0.0f + po[1], 0.0f + po[2], 1.0f * po[3]);
	doneonce = 1;
	phObjectCreate(pEngine, pColModel, &pos, &ori, &cp->body);
	if (cp->body == nullptr) {
		return false;
	}
	phSynchroniseEngine(pEngine);
	if (cp->body != nullptr) {
		struct MAv3 P;
		AP_SET4(P.m_Vector, pp[0], pp[1], pp[2], 0.0f);
		struct MAq Q;
		AP_SET4(Q.m_Quaternion, po[0], 0.0f + po[1], 0.0f + po[2], 1.0f * po[3]);
		phObjectPositionAndOrientationSet((PHbaseObj *)cp->body, &P, &Q);
		VPdata.Set(cp->body);
	}
	phObjectCollisionGroupSet((PHbaseObj *)cp->body, 7);
	g_pCar = cp->body;
	CVehicleSpecification *spec = (CVehicleSpecification *)pSpec.m_pPointer;
	for (int i = 7; i != -1; --i) {
		if (cp->pwheel[i] != nullptr) {
			float rest = spec->GetRestSuspensionCompression(true);
			cp->pwheel[i]->susCompression = rest;
		}
	}
	struct cVehicleProperties *pParams = &spec->m_HandlingMagicVals;
#define HA_T(n) BITCAST(float, pParams->m_TweakVals[n].data)
	struct MAv3 massTensor;
	{
		float sc = HA_T(0x1a);
		// w lane: the scalar GPR's upper bits (zero on entry)
		AP_SET4(massTensor.m_Vector, HA_T(0xf) * sc, HA_T(0x10) * sc, HA_T(0x11) * sc, 0.0f);
	}
	phObjectMassSet(cp->body, HA_T(0));
	phObjectMassTensorSet(cp->body, &massTensor);
	phObjectGravitySet(cp->body, &zero);
	cp->framesInTheAir = 0;
	struct SEngineAndGearBoxConfig gc;
	const float k04 = BITCAST(float, 0x3d23d70au);   // 0.04f
	gc.m_idleRpm = HA_T(0x28);
	gc.m_redlineRpm = HA_T(0x2a);
	gc.m_impulseScale = HA_T(0x2b);
	gc.m_revUpFactor = HA_T(0x2c) * k04;
	gc.m_revUpFactor2 = HA_T(0x2d) * k04;
	gc.m_revDownFactor = HA_T(0x2e) * k04;
	gc.m_revDownFactor2 = HA_T(0x2f) * k04;
	gc.m_numGears = (int)HA_T(0x11a);   // cvt.w.s
	for (int g = 0; g < 7; ++g) {
		gc.m_ratios[g] = HA_T(0x113 + g);
	}
	gc.m_hasReverse = true;
	gc.m_isBike = false;
	gc.m_changeDownFactor = HA_T(0xb8);
	gc.m_changeUpFactor = BITCAST(float, 0x3f733333u);   // 0.95f
	gc.m_kickDownFactor = HA_T(0xb9);
	gc.m_blipFactor = HA_T(0xba);
	const float *vel = VPdata.velocity;
	float maxSpeed = (HA_T(0x12) + HA_T(0x12)) / HA_T(0xd);
	float topSpeed = HA_T(0xa0) * BITCAST(float, 0x3ee4dfb6u);   // 0.44701928f (mph -> m/s)
	float wheelSpeed = sqrtf((vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2]);
	float reverse = HA_T(0xbb) * BITCAST(float, 0x3ee38e3au);   // 0.44444448f
	cp->m_gearBox.Initialise(&gc, wheelSpeed, reverse, HAMin(topSpeed, maxSpeed));
	cp->m_sinking.Initialise(cp->body, pSpec);
#undef HA_T
	return true;
}

// VU0 vrsqrt / FPU rsqrt.s: PS2 FPU: 1/sqrt(0) gives +FLT_MAX (no inf), so 0 * it stays 0
static inline float HARsqrt(float x) {
	if (x == 0.0f) {
		return FLT_MAX;
	}
	return 1.0f / sqrtf(x);
}
#define HA_ZERO(v) memset(&(v).m_Vector, 0, sizeof((v).m_Vector))
// lane-wise ((c0*x + c1*y) + c2*z) + c3*w, as the VU0 vmula/vmadda chain
static void HAXform(float out[4], const struct MAm4 &m, const float in[4]) {
	float c[4][4], r[4];
	memcpy(c, &m.m_Matrix.col, sizeof(c));
	for (int k = 0; k < 4; ++k) {
		r[k] = ((c[0][k] * in[0] + c[1][k] * in[1]) + c[2][k] * in[2]) + c[3][k] * in[3];
	}
	memcpy(out, r, sizeof(r));
}
static inline bool HASideRight(int i) {
	return i == 3 || i == 5 || i == 2 || i == 6;
}
// vopmula/vopmsub: out.xyz = a x b; out[3] is left for the caller
static void HACross(float out[4], const float a[4], const float b[4]) {
	float x = a[1] * b[2] - a[2] * b[1];
	float y = a[2] * b[0] - a[0] * b[2];
	float z = a[0] * b[1] - a[1] * b[0];
	out[0] = x;
	out[1] = y;
	out[2] = z;
}
// haAddTyreForces 0x2dee3c..0x2defe8 (inlined): tell the engine the wheel pushed a dynamic object.
static void HAPostCollision(struct HAwheel *w, PHobject *phitobj, struct MAv3 *react, struct MAv3 *hop) {
	PHcollisionFrameInfo ffinfo;
	memset(&ffinfo, 0, sizeof(ffinfo));   // fields the PS2 leaves as stack garbage
	ffinfo.flags = 0;
	float c0[4], c1[4], c2[4];
	memcpy(c0, &w->m_contactFrame.m_Matrix.col[0], sizeof(c0));
	memcpy(c1, &w->m_contactFrame.m_Matrix.col[1], sizeof(c1));
	memcpy(c2, &w->m_contactFrame.m_Matrix.col[2], sizeof(c2));
	float rv[4];
	memcpy(rv, &react->m_Vector, sizeof(rv));
	float ww = rv[3] * rv[3];   // w lane left over from the |react|^2 register
	float f0[4] = {(0.0f + c0[0]) * -1.0f, (0.0f + c0[1]) * -1.0f, (0.0f + c0[2]) * -1.0f, ww};
	float f1[4] = {0.0f + c1[0], 0.0f + c1[1], 0.0f + c1[2], 0.0f};
	float f2[4] = {(0.0f + c2[0]) * -1.0f, (0.0f + c2[1]) * -1.0f, (0.0f + c2[2]) * -1.0f, ww};
	float r0[4] = {f0[0], f1[0], f2[0], ww};
	float r1[4] = {f0[1], f1[1], f2[1], 0.0f};
	float r2[4] = {f0[2], f1[2], f2[2], ww};
	memcpy(&ffinfo.frame.frameToWorld.m_Matrix.col[0], f0, sizeof(f0));
	memcpy(&ffinfo.frame.frameToWorld.m_Matrix.col[1], f1, sizeof(f1));
	memcpy(&ffinfo.frame.frameToWorld.m_Matrix.col[2], f2, sizeof(f2));
	memcpy(&ffinfo.frame.worldToFrame.m_Matrix.col[0], r0, sizeof(r0));
	memcpy(&ffinfo.frame.worldToFrame.m_Matrix.col[1], r1, sizeof(r1));
	memcpy(&ffinfo.frame.worldToFrame.m_Matrix.col[2], r2, sizeof(r2));
	float h[4];
	memcpy(h, &hop->m_Vector, sizeof(h));
	float ip[4];
	for (int k = 0; k < 3; ++k) {
		ip[k] = ((0.0f + r0[k] * h[0]) + r1[k] * h[1]) + r2[k] * h[2];
	}
	ip[3] = h[3];
	memset(&ffinfo.object[0].velocity, 0, sizeof(ffinfo.object[0].velocity));
	memset(&ffinfo.object[0].angularVelocity, 0, sizeof(ffinfo.object[0].angularVelocity));
	memcpy(&ffinfo.object[0].impactPoint.m_Vector, ip, sizeof(ip));
	ffinfo.object[0].materialIndex = 0;
	struct PHcollisionModel *model = phObjectModelGet(phitobj);
	if (model != nullptr) {
		PHint count = phCMGetCount(model);
		if (0 < count) {
			struct PHprimitive *prim = phCMGetPrimitive(model, count < 2 ? 0 : 1);
			ffinfo.object[0].materialIndex = phCMPrimitiveGetMaterial(prim);
		}
	}
	memset(&ffinfo.uInit, 0, sizeof(ffinfo.uInit));
	memset(&ffinfo.object[1].velocity, 0, sizeof(ffinfo.object[1].velocity));
	memset(&ffinfo.object[1].angularVelocity, 0, sizeof(ffinfo.object[1].angularVelocity));
	memset(&ffinfo.object[1].impactPoint, 0, sizeof(ffinfo.object[1].impactPoint));
	ffinfo.object[0].materialIndex = 10;
	ffinfo.movingApart = 0;
	ffinfo.microCollision = 0;
	ffinfo.object[0].primitive = -1;
	ffinfo.object[1].primitive = -1;
	ffinfo.flags = 2;
	_func_void_PHbaseObj_ptr_PHbaseObj_ptr_sPHcollisionFrameInfo_ptr_MAv3_ptr *cb = phEnginePostCollisionCallBack(g_pEngine);
	typedef void (*PostCollisionFn)(PHbaseObj *, PHbaseObj *, sPHcollisionFrameInfo *, MAv3 *);
	((PostCollisionFn)cb)((PHbaseObj *)phitobj, nullptr, &ffinfo, react);   // called without a null check, as on the PS2
}

// 0x2dc5d8 haAddTyreForces
void haAddTyreForces(struct CAR_DATA_D3P *cp, struct cVehicleProperties *pParams, struct CAutoPtr_const_IVehicleSpecification_int_ piSpec, struct CAutoPtr_const_IVehicle_int_ piVehicle, bool bDPWS, bool bCheatWheelTest, float *pUseTheseCompressions, struct MAv4 *pUseTheseNormals, int *pUseTheseMaterials) {
	// locals in the PS2 build (incl. inlined callees):
	// bool counterSteering;
	// struct MAv3 linearVelocity;
	// struct MAv3 angularVelocity;
	// int32 i;
	// float frictionScale;
	// float frictionScaleTimesFrictionBase;
	// bool doPoolWaterTest;
	// uint wheelOnGroundCount;
	// struct MAv3 torquemada;
	// uint128_t t1;
	// uint128_t t2;
	// float &FS;
	// float &FSxFB;
	// struct cVehicleProperties *pParams;
	// MAreal speed;
	// struct MAv3 dummy;
	// MAreal result;
	// float forwardVel;
	// bool engineRunning;
	// MAreal frontFS;
	// MAreal rearFS;
	// MAreal LVdotFacingDirection;
	// MAreal LS;
	// float topspeedlimiter;
	// float lvslip;
	// float lvslipadjustLF;
	// float lvslipadjustFS;
	// float flimfric;
	// float rlimfric;
	// float frontFStemp;
	// uint numforcingwheelsattached;
	// MAreal wallcrawloffset;
	// struct MAv3 carY;
	// MAreal bumpscale;
	// MAreal sf;
	// int windex;
	// MAreal s1;
	// MAreal y;
	// MAreal dummy;
	// MAreal x;
	// MAreal cosine;
	// MAreal fResult;
	// float lvslipLF;
	// float lvslipFS;
	// struct HAwheel *pwheel;
	// int i;
	// MAreal fsus;
	// MAreal requiredImpulsePerFrame;
	// MAreal requiredForce;
	// struct MAv3 wheelPos;
	// struct CAR_DATA_D3P *cp;
	// eWheelIndex i;
	// struct MAv4 result;
	// struct MAv4 temp;
	// struct MAv3 result;
	// MAreal oldCompression;
	// MAreal newCompression;
	// struct MAv3 surfacePoint;
	// struct MAv3 normalDirection;
	// struct MAv3 lateralDirection;
	// MAreal friction_coef;
	// MAreal wetness;
	// PHobject *phitobj;
	// float teflon;
	// struct MAv3 susdir;
	// float waterIntercept;
	// struct MAv4 wheelAxisDirection;
	// float sn;
	// float cs;
	// float th;
	// float crap;
	// MAreal &sine2;
	// MAreal in1;
	// MAreal in2;
	// long128 dummyVec;
	// long128 vec1;
	// MAreal &out3;
	// struct MAv4 forwards;
	// ePhysicsMaterials matt;
	// MAreal s;
	// struct MAv3 pointVel;
	// struct MAv3 force;
	// struct MAv3 rearLateralDirection;
	// MAreal lateralForce;
	// MAreal susForce;
	// struct MAv3 pointVelN;
	// float pointVelL;
	// float latlimit;
	// float fclutch;
	// float drivingforce;
	// float brakingforce;
	// float rf;
	// float result;
	// int128_t vec1;
	// struct MAv3 hop;
	// struct MAv3 hov;
	// struct MAv3 hoav;
	// MAreal LVdotLFD;
	// MAreal f;
	// MAreal guess_longitudinal_traction;
	// MAreal hack;
	// eVehicleControl pri;
	// float f;
	// struct MAv3 temp;
	// MAreal ratio;
	// float fForwardComponantOfVelocity;
	// struct MAv3 m_rubberDeformation;
	// struct MAv3 velOfGroundRelativeToTyreSurface;
	// float decay;
	// MAreal carYdot;
	// MAreal a;
	// struct MAv3 reactforce;
	// MAreal massdiff;
	// struct MAv3 &rhs;
	// PHcollisionFrameInfo ffinfo;
	// struct PHcollisionModel *pCol;
	// MAint prims;
	// MAreal amt;
	// struct MAv3 inertiaTensor;
	// MAreal zd;
	// float angularDamping;
	// MAreal z;
	// struct MAv3 zero;
	// float c;
	// float d;
	// struct MAv3 gravity;
	// struct MAv3 TLV;
	// struct MAv3 TLA;
	CVehicleSpecification *spec = (CVehicleSpecification *)piSpec.m_pPointer;
#define HA_T(n) BITCAST(float, pParams->m_TweakVals[n].data)
	if (cp->framesInTheAir == 1) {
		haNoseDown(cp);
	}
	{
		const float z[4] = {0.0f, 0.0f, 0.0f, 0.0f};
		memcpy(&cp->twist.m_Vector, z, sizeof(z));
		memcpy(&cp->impulse.m_Vector, z, sizeof(z));
	}
	{
		struct MAm4 *transform = (struct MAm4 *)phObjectTransform((PHbaseObj *)cp->body);
		cp->where = *transform;
	}
	struct MAv3 linearVelocity;
	struct MAv3 angularVelocity;
	HA_ZERO(linearVelocity);   // out-params: zeroed so a mocked callee reads the same on both sides
	HA_ZERO(angularVelocity);
	phObjectGetVelocity(cp->body, &linearVelocity);
	phObjectGetAngularVelocity(cp->body, &angularVelocity);
	float lv[4];
	memcpy(lv, &linearVelocity.m_Vector, sizeof(lv));
	float speed = sqrtf((lv[0] * lv[0] + lv[1] * lv[1]) + lv[2] * lv[2]);
	float frictionScale;
	{
		float base, div;
		if (speed < HA_T(6)) {
			base = BITCAST(float, 0x3f670000u);   // 0.90234375f
			div = HA_T(7);
		} else {
			base = BITCAST(float, 0x3eb20000u);   // 0.34765625f
			div = HA_T(8);
		}
		frictionScale = base - speed / div;
		if (BITCAST(float, 0x3f4e4000u) < frictionScale) {   // 0.8056640625f
			frictionScale = BITCAST(float, 0x3f4e4000u);
		}
	}
	float frictionScaleTimesFrictionBase = frictionScale * HA_T(0xa);
	cp->speed = speed;
	if (!cp->firstFrame) {
		float wheelSpeed = cp->wheelSpeedF;
		bool wheelsAreLocked = false;
		if (cp->pwheel[3]->locked) {
			wheelsAreLocked = cp->pwheel[1]->locked != 0;
		}
		bool inAir = false;
		if (cp->pwheel[3]->susCompression <= 0.0f && cp->pwheel[1]->susCompression <= 0.0f) {
			inAir = true;
		}
		bool hasDriver = true;
		if (!cp->m_hasEverHadDriver) {
			hasDriver = false;
		} else if (piVehicle.m_pPointer->QueryVehicleDamage(true) == 1.0f) {   // vtable[35]
			hasDriver = false;
		}
		if (cp->m_burnOutInput) {
			cp->m_gearBox.Step(wheelSpeed, cp->m_thrustInput, true, wheelsAreLocked, hasDriver);
		} else {
			cp->m_gearBox.Step(wheelSpeed, cp->m_thrustInput, inAir, wheelsAreLocked, hasDriver);
		}
	}
	unsigned int wheelOnGroundCount = 0;   // sp+0x294
	int groundFlag298 = 0;                 // sp+0x298
	cp->firstFrame = false;
	float f28;
	if (0.0f <= cp->acceleration) {
		f28 = BITCAST(float, 0x3e6a4000u);   // 0.228759765625f
		if (0.0f < cp->acceleration) {
			f28 = BITCAST(float, 0x3e4d0000u);   // 0.2001953125f
		}
	} else {
		f28 = BITCAST(float, 0x3eb5a000u);   // 0.354736328125f
	}
	float autobrake = cp->autobrake;
	debug_ab = autobrake;
	if (0.0f < autobrake && 0.0f < cp->wheelSpeedR) {
		f28 = f28 + autobrake * ((1.0f - cp->fwheelspin) * BITCAST(float, 0x3e158106u));   // 0.146f
	}
	{
		bool lock = false;
		if (cp->acceleration < 0.0f && cp->fwheelspin == 0.0f && HA_T(0x18) < cp->wheelSpeedR) {
			lock = cp->aggressiveBraking != 0;
		}
		for (int i = 7; i != -1; --i) {
			if (cp->pwheel[i] != nullptr) {
				cp->pwheel[i]->locked = lock ? 1 : 0;
			}
		}
	}
	if (cp->handbrake != 0) {
		if (0.0f <= cp->acceleration) {
			cp->acceleration = 0.0f;
		}
		float hb = HA_T(0x3b);
		if (0.0f < cp->wheelSpeedR) {
			f28 = f28 + hb * BITCAST(float, 0x3e240000u);   // 0.16015625f
		} else {
			f28 = f28 - hb * BITCAST(float, 0x3dbb8000u);   // 0.091552734375f
		}
		for (int i = 7; i != -1; --i) {
			if (cp->pwheel[i] != nullptr && i != 0 && i != 2) {
				cp->pwheel[i]->locked = 1;
			}
		}
		cp->fwheelspin = 0.0f;
	} else {
		float spin = cp->fwheelspin;
		if (0.0f < spin) {
			f28 = f28 + spin * (HA_T(0xf7) * BITCAST(float, 0x3e160000u));   // 0.146484375f
		}
	}
	float gripF, gripR;   // f28, f30
	{
		float wsr = cp->wheelSpeedR;
		float acc = cp->acceleration;
		if (wsr < 0.0f && 0.0f <= acc && cp->handbrake == 0) {
			f28 = f28 - BITCAST(float, 0x3dc80000u);   // 0.09765625f
		}
		float f30 = BITCAST(float, 0x3ef00000u) - f28;   // 0.46875f
		float scale;
		if (acc < 0.0f && HA_T(0x18) < wsr && cp->aggressiveBraking != 0) {
			f30 = f30 * 1.25f;
			scale = 1.25f;
		} else {
			scale = BITCAST(float, 0x3f8c0000u);   // 1.09375f
		}
		f28 = f28 * scale;
		gripF = f28;
		gripR = f30;
	}
	float speed2 = sqrtf((lv[0] * lv[0] + lv[1] * lv[1]) + lv[2] * lv[2]);
	float fwd[4];
	memcpy(fwd, &cp->where.m_Matrix.col[2], sizeof(fwd));
	fwd[0] = 0.0f + fwd[0]; fwd[1] = 0.0f + fwd[1]; fwd[2] = 0.0f + fwd[2]; fwd[3] = 0.0f;
	float fwdDot = 1.0f;   // f29: forward component of the velocity direction
	{
		float m = HAMax(fabsf(speed2 + speed2), 1.0f) * BITCAST(float, 0x36a7c5acu);
		if (!(fabsf(speed2) < m)) {
			fwdDot = ((lv[0] * fwd[0] + lv[1] * fwd[1]) + lv[2] * fwd[2]) / speed2;
		}
	}
	fwdDot = HAMax(HAMin(fwdDot, 1.0f), -1.0f);
	float topSpeedFactor = 0.0f;   // f25
	if (!cp->bcheat) {
		if (0.0f <= fwdDot) {
			topSpeedFactor = HA_T(0xa0);
		} else {
			topSpeedFactor = HA_T(0xbb);
		}
		if (cp->nitro) {
			topSpeedFactor = topSpeedFactor * GetNitroBoost();
		}
		float accelNormal = cp->m_accel_normal;
		float r = fabsf(speed2 / (topSpeedFactor * BITCAST(float, 0x3ee4dfb6u)));   // mph -> m/s
		topSpeedFactor = HAMax((r * fwdDot) * accelNormal, 0.0f);
		if (topSpeedFactor < 1.0f) {
			float t = topSpeedFactor;
			float a = (t * t) * t;
			t = t * a;
			a = (t * t) * t;
			t = t * a;
			a = (t * t) * t;
			topSpeedFactor = t * a;
		} else {
			float mass = phObjectMass(cp->body);
			float k0 = HAMax(HAMin(topSpeedFactor - 1.0f, 1.0f), 0.0f);
			float k1 = HAMin(topSpeedFactor * topSpeedFactor - 1.0f, 1.0f);
			float imp[4];
			memcpy(imp, &cp->impulse.m_Vector, sizeof(imp));
			for (int k = 0; k < 3; ++k) {
				imp[k] = imp[k] - ((lv[k] * mass) * k0) * k1;
			}
			imp[3] = imp[3] - lv[3] * lv[3];   // w lane: the GPR still holds linearVelocity^2 there
			memcpy(&cp->impulse.m_Vector, imp, sizeof(imp));
		}
	}
	float limA, limB;   // sp+0x2a0, sp+0x29c
	{
		float x = fabsf(fwdDot);
		float ang;   // inlined acos(|fwdDot|)
		if (x < 0.0f) {
			float nx = -x;
			ang = 3.1415927f - (((nx * BITCAST(float, 0xbc996e30u) + BITCAST(float, 0x3d981627u)) * nx - BITCAST(float, 0x3e593484u)) * nx +
			                    BITCAST(float, 0x3fc90da4u)) * sqrtf(1.0f - nx);
		} else {
			ang = (((x * BITCAST(float, 0xbc996e30u) + BITCAST(float, 0x3d981627u)) * x - BITCAST(float, 0x3e593484u)) * x +
			       BITCAST(float, 0x3fc90da4u)) * sqrtf(1.0f - x);
		}
		float a = ang * BITCAST(float, 0x3f22f983u);   // 2/pi
		float t9 = HA_T(9), t1b = HA_T(0x1b);
		float f9, f10;
		if (t1b < t9) {
			float b1 = 1.0f - a * HA_T(0x39);
			float b0 = 1.0f - a * HA_T(0x3a);
			f10 = ((b1 * b1) * b1) * b1;
			f9 = ((b0 * b0) * b0) * b0;
		} else {
			f9 = 1.0f;
			f10 = 1.0f;
		}
		limA = t1b * f10 + t9 * (1.0f - f10);
		limB = t9 * f10 + t1b * (1.0f - f10);
		float g28 = gripF, g30 = gripR;
		gripF = g28 * f9 + g30 * (1.0f - f9);
		gripR = g28 * (1.0f - f9) + g30 * f9;
	}
	{
		float spin = cp->fwheelspin;
		float v;
		if (0.0f < spin) {
			v = HA_T(0xb) * spin;
		} else if (0.0f < cp->acceleration) {
			v = HA_T(0xb);
		} else if (cp->acceleration < 0.0f) {
			v = -HA_T(0xc);
		} else {
			v = cp->wheelSpeedR * BITCAST(float, 0x3f59999au);   // 0.85f
		}
		cp->wheelSpeedR = v;
	}
	cp->wheelSpeedF = cp->wheelSpeedF * BITCAST(float, 0x3f59999au);
	if (cp->framesInTheAir < 100) {
		cp->framesInTheAir = cp->framesInTheAir + 1;
	}
	unsigned int numforcingwheelsattached = 0;   // sp+0x2a4
	for (int i = 7; i != -1; --i) {
		struct HAwheel *w = cp->pwheel[i];
		if (w != nullptr && w->isforcing && !w->isdetached) {
			numforcingwheelsattached = numforcingwheelsattached + 1;
		}
	}
	float wallcrawloffset = 0.5f;
	if (spec->VehicleHasWallcrawlingProblems()) {
		wallcrawloffset = 1.0f;
	}
	cp->RHdiff = 0.0f;
	{
		unsigned int pri = (unsigned int)cp->mypri;
		bool lowPri = pri < 3 && pri != 0;
		if (!lowPri) {
			float d = ((HA_T(0) * -HA_T(0x8c)) * BITCAST(float, 0x3c23d70au)) / HA_T(1);   // 0.01f
			d = HAMax(HAMin(d, 1.0f), cp->RHdiff);
			cp->RHdiff = d - spec->GetRestSuspensionCompression(false);
		}
	}
	g_iNextWheel = 0;
	g_wiNextWheel = 0;
	// pass 1: queue a suspension line test per present wheel
	for (int i = 7; i != -1; --i) {
		struct HAwheel *w = cp->pwheel[i];
		if (!(w != nullptr && w->ispresent && !w->isdetached)) {
			g_wiNextWheel = g_wiNextWheel + 1;
			continue;
		}
		w->contactspeed = 0.0f;
		w->skiddingAmount = 0.0f;
		w->smoking = 0;
		w->skidding = 0;
		struct MAv4 contact = piVehicle.m_pPointer->GetWheelContactPosition((eWheelIndex)i);   // vtable[42]
		float c[4];
		memcpy(c, &contact.m_Vector, sizeof(c));
		float local[4] = {0.0f + c[0], 0.0f + c[1], 0.0f + c[2], 1.0f * 1.0f};
		float wp[4];
		HAXform(wp, cp->where, local);
		wp[3] = 0.0f;
		float width = spec->m_WheelWidth[i];
		float side = HASideRight(i) ? -wallcrawloffset : wallcrawloffset;
		float r[4];
		memcpy(r, &cp->where.m_Matrix.col[0], sizeof(r));
		for (int k = 0; k < 3; ++k) {
			wp[k] = wp[k] + (0.0f + (r[k] * width) * side);
		}
		struct MAv3 wheelPos;
		memcpy(&wheelPos.m_Vector, wp, sizeof(wp));
		HAFindSurfaceSetup(cp, &wheelPos, HA_T(3) * 1.25f, c[3]);   // inlined call: see HAFindSurfaceSetup
	}
	if (pUseTheseCompressions == nullptr && !bCheatWheelTest) {
		float carY[4];
		memcpy(carY, &cp->where.m_Matrix.col[1], sizeof(carY));
		OBobject *exclude = nullptr;
		if (BITCAST(float, 0x3f774bc7u) <= carY[1]) {   // 0.966f
			exclude = cp->body;
		}
		phLineCollisionMultiple(g_pEngine, stuff, result, g_iNextWheel, 1, exclude, 0.0f, 4);
	}
	float bumpscale = HAMax(HAMin(cp->speed * BITCAST(float, 0x3c37195fu) + 0.5f, 1.0f), 0.5f);
	float up[4];
	memcpy(up, &cp->where.m_Matrix.col[1], sizeof(up));
	up[0] = 0.0f + up[0]; up[1] = 0.0f + up[1]; up[2] = 0.0f + up[2]; up[3] = 0.0f;   // sp+0x1c0
	unsigned int forcingFlag = (numforcingwheelsattached & 1u) | (numforcingwheelsattached >> 1);   // sp+0x338
	g_iNextWheel = 0;
	g_wiNextWheel = 0;
	// pass 2: read the line test results and apply suspension + tyre forces per wheel
	bool counterSteering = false;   // $21 (0 here)
	for (int i = 7; i != -1; --i) {
		struct HAwheel *w = cp->pwheel[i];
		if (!(w != nullptr && w->ispresent && !w->isdetached)) {
			g_wiNextWheel = g_wiNextWheel + 1;
			continue;
		}
		g_FakeBumpyScale = bumpscale;
		struct MAv3 nearPoint, normalDirection, surfacePoint;
		HA_ZERO(nearPoint);
		HA_ZERO(normalDirection);
		HA_ZERO(surfacePoint);
		PHobject *phitobj = nullptr;
		if (pUseTheseCompressions != nullptr) {
			FindSurfaceFakeResult(cp, &nearPoint, &normalDirection, &surfacePoint, &phitobj, &w->surfaceType, pUseTheseCompressions,
			                      pUseTheseNormals, pUseTheseMaterials);
		} else if (bCheatWheelTest) {
			FindSurfaceGuessResult(cp, &nearPoint, &normalDirection, &surfacePoint, &phitobj, &w->surfaceType, w);
		} else {
			float waterIntercept = -1.0f;
			FindSurfaceResult(cp, &nearPoint, &normalDirection, &surfacePoint, &phitobj, &w->surfaceType, waterIntercept);
			if (0.0f <= waterIntercept) {
				w->waterdetected = 1;
				if (waterIntercept == 0.0f) {
					wheelOnGroundCount = 1;
				}
			}
		}
		g_FakeBumpyScale = 1.0f;
		float np[4], sp[4], nrmIn[4];
		memcpy(np, &nearPoint.m_Vector, sizeof(np));
		memcpy(sp, &surfacePoint.m_Vector, sizeof(sp));
		{
			float width = spec->m_WheelWidth[i];
			float side = HASideRight(i) ? wallcrawloffset : -wallcrawloffset;
			float r[4];
			memcpy(r, &cp->where.m_Matrix.col[0], sizeof(r));
			for (int k = 0; k < 3; ++k) {
				float o = 0.0f + (r[k] * width) * side;
				np[k] = np[k] + o;
				sp[k] = sp[k] + o;
			}
			np[3] = np[3] + 0.0f;
			sp[3] = sp[3] + 0.0f;
		}
		w->hitdynamic = phitobj != nullptr ? 1 : 0;
		float negFwd[4], negRight[4];   // vf5, vf3: 0 - col, w lane (1 - w) - 1
		{
			float f[4], r[4];
			memcpy(f, &cp->where.m_Matrix.col[2], sizeof(f));
			memcpy(r, &cp->where.m_Matrix.col[0], sizeof(r));
			for (int k = 0; k < 3; ++k) {
				negFwd[k] = 0.0f - f[k];
				negRight[k] = 0.0f - r[k];
			}
			negFwd[3] = (1.0f - f[3]) - 1.0f;
			negRight[3] = (1.0f - r[3]) - 1.0f;
		}
		float dir[4];
		if (i == 0 || i == 2) {
			// steered wheel: vcallmsr 4 (two sin/cos pairs), lanes {sin a, cos a, sin 0, cos 0}
			float vf21[4] = {cp->wheelAngle * BITCAST(float, 0x3ac90fdbu), 0.0f, 0.0f, 0.0f};
			vf21[2] = 0.0f + 0.0f;
			vu0_micro_sincos2(vf21);
			float sn = vf21[0], cs = vf21[1];
			for (int k = 0; k < 4; ++k) {
				dir[k] = negRight[k] * cs + negFwd[k] * sn;
			}
		} else {
			memcpy(dir, negRight, sizeof(dir));
		}
		memcpy(nrmIn, &normalDirection.m_Vector, sizeof(nrmIn));
		float nrm[4] = {0.0f - nrmIn[0] * 1.0f, 0.0f - nrmIn[1] * 1.0f, 0.0f - nrmIn[2] * 1.0f, 0.0f};   // -normal, w 0
		float lat[4];
		HACross(lat, dir, nrm);
		lat[3] = 0.0f;
		if (((lat[0] * lat[0] + lat[1] * lat[1]) + lat[2] * lat[2]) + lat[3] * lat[3] < BITCAST(float, 0x3c23d70au)) {   // 0.01f
			float d = ((nrm[0] * negFwd[0] + nrm[1] * negFwd[1]) + nrm[2] * negFwd[2]) + nrm[3] * negFwd[3];
			for (int k = 0; k < 4; ++k) {
				lat[k] = negFwd[k] - nrm[k] * d;
			}
		}
		{
			float q = HARsqrt(((lat[0] * lat[0] + lat[1] * lat[1]) + lat[2] * lat[2]) + lat[3] * lat[3]);
			for (int k = 0; k < 4; ++k) {
				lat[k] = lat[k] * q;
			}
		}
		{
			float c1[4];
			HACross(c1, nrm, lat);
			c1[3] = 0.0f;
			float c3[4] = {sp[0] * 1.0f, sp[1] * 1.0f, sp[2] * 1.0f, 1.0f * 1.0f};
			memcpy(&w->m_contactFrame.m_Matrix.col[2], nrm, sizeof(nrm));
			memcpy(&w->m_contactFrame.m_Matrix.col[0], lat, sizeof(lat));
			memcpy(&w->m_contactFrame.m_Matrix.col[1], c1, sizeof(c1));
			memcpy(&w->m_contactFrame.m_Matrix.col[3], c3, sizeof(c3));
		}
		float traction;   // f22
		{
			unsigned int st = (unsigned int)w->surfaceType;
			if (st < 0x42) {
				traction = g_PhysicsMaterial[st].traction;
			} else {
				traction = 1.0f;
			}
			traction = (traction * (BITCAST(float, 0x46fd2000u) - ghaWetness * BITCAST(float, 0x45dac000u))) * BITCAST(float, 0x38000000u) +
			           BITCAST(float, 0x3dfa0000u);   // * (32400 - 7000 * wetness) / 32768 + 0.1220703125
		}
		float slopeFactor = 1.0f;   // f27
		{
			int st = w->surfaceType;
			if (!(st == 0 || st == 5 || st == 0x15)) {
				float ny = fabsf(nrmIn[1]);
				if (ny <= BITCAST(float, 0x3f5db22du)) {   // 0.866f
					slopeFactor = (ny * ny) * ny;
				}
			}
		}
		float susdir[4];   // sp+0x2f0
		memcpy(susdir, up, sizeof(susdir));
		if (cp->handbrake != 0) {
			float a = 1.0f - slopeFactor;
			for (int k = 0; k < 3; ++k) {
				const float yAxis[3] = {0.0f, 1.0f, 0.0f};
				susdir[k] = yAxis[k] * slopeFactor + nrmIn[k] * a;
			}
			susdir[3] = 0.0f;   // upper GPR bits
			if (BITCAST(float, 0x3727c5acu) < fabsf(slopeFactor - 1.0f)) {   // 1e-5f
				float q = HARsqrt((susdir[0] * susdir[0] + susdir[1] * susdir[1]) + susdir[2] * susdir[2]);
				for (int k = 0; k < 4; ++k) {
					susdir[k] = susdir[k] * q;
				}
			}
		}
		{
			unsigned int pri = (unsigned int)cp->mypri;
			bool lowPri = pri <= 2 && pri != 0;
			if (!lowPri) {
				float rh = cp->RHdiff;
				for (int k = 0; k < 3; ++k) {
					sp[k] = sp[k] + susdir[k] * rh;
				}
			}
		}
		w->onGrass = 0;
		float compression = HA_T(4) + (((sp[0] - np[0]) * up[0] + (sp[1] - np[1]) * up[1]) + (sp[2] - np[2]) * up[2]);   // f23
		float oldCompression = w->susCompression;   // f5
		if (compression <= 0.0f) {
			if (BITCAST(float, 0xbe99999au) < compression) {   // -0.3f
				compression = BITCAST(float, 0x1e3ce508u);   // 1e-20f
			} else {
				compression = 0.0f;
			}
		}
		if (HA_T(3) < compression) {
			compression = HA_T(3);
		}
		if (!(0.0f < compression) && !(0.0f < oldCompression)) {
			w->skiddingVelocity = 0.0f;
			goto LABEL_NOT_IN_CONTACT;
		}
		{
		// ---- wheel in contact ----
		const bool isFront = (i == 0 || i == 2);
		bool forcing = cp->pwheel[i] != nullptr && cp->pwheel[i]->isforcing;
		cp->framesInTheAir = 0;
		groundFlag298 = groundFlag298 + (forcing ? 1 : 0);
		float fwdv[4];
		memcpy(fwdv, &cp->where.m_Matrix.col[2], sizeof(fwdv));
		fwdv[0] = 0.0f + fwdv[0]; fwdv[1] = 0.0f + fwdv[1]; fwdv[2] = 0.0f + fwdv[2]; fwdv[3] = 0.0f;
		float v[4];
		HACross(v, nrmIn, fwdv);
		v[3] = nrmIn[3];
		float lat2[4], long2[4];
		bool tiny = ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) < BITCAST(float, 0x2edbe6feu);   // 1e-10f
		if (tiny) {
			lat2[0] = 1.0f; lat2[1] = 0.0f; lat2[2] = 0.0f; lat2[3] = 0.0f;
		} else {
			float q = HARsqrt((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]);
			for (int k = 0; k < 4; ++k) {
				lat2[k] = v[k] * q;
			}
		}
		HACross(long2, lat2, nrmIn);
		long2[3] = tiny ? v[3] * v[3] : lat2[3];   // the register's previous w lane
		float driveDir[4];   // sp+0x320
		{
			float angle = cp->wheelAngle * BITCAST(float, 0x3ac90fdbu);
			float sn = vu0_sin(angle);
			float cs = vu0_cos(angle);
			for (int k = 0; k < 3; ++k) {
				driveDir[k] = long2[k] * sn + lat2[k] * cs;
			}
			driveDir[3] = 0.0f;
		}
		float susForce;   // f21
		{
			float t1 = HA_T(1), t2 = HA_T(2);
			float upDotN = (up[0] * nrmIn[0] + up[1] * nrmIn[1]) + up[2] * nrmIn[2];
			susForce = (compression * (t1 + t2) - oldCompression * t2) * HAMax(fabsf(up[1]), upDotN);
			susForce = HAMax(0.0f, susForce);
			if (t1 < susForce) {
				susForce = t1;
			}
		}
		float pv[4];   // vf6: contact point velocity
		{
			float cpos[4];
			memcpy(cpos, &cp->where.m_Matrix.col[3], sizeof(cpos));
			for (int k = 0; k < 3; ++k) {
				np[k] = np[k] - (0.0f + cpos[k]);
			}
			np[3] = np[3] - 0.0f;
			float av[4];
			memcpy(av, &angularVelocity.m_Vector, sizeof(av));
			float t[4];
			HACross(t, av, np);
			t[3] = av[3];
			for (int k = 0; k < 4; ++k) {
				pv[k] = t[k] + lv[k];
			}
		}
		if (phitobj != nullptr) {
			float P[4];
			memcpy(P, phObjectPosition((PHbaseObj *)phitobj), sizeof(P));
			struct MAv3 hov, hoav;
			HA_ZERO(hov);
			HA_ZERO(hoav);
			phObjectGetVelocity(phitobj, &hov);
			phObjectGetAngularVelocity(phitobj, &hoav);
			float ov[4], oav[4], rr[4];
			memcpy(ov, &hov.m_Vector, sizeof(ov));
			memcpy(oav, &hoav.m_Vector, sizeof(oav));
			for (int k = 0; k < 4; ++k) {
				rr[k] = sp[k] - P[k];
			}
			float hvW;
			if (!(((oav[0] * oav[0] + oav[1] * oav[1]) + oav[2] * oav[2]) < BITCAST(float, 0x2edbe6feu))) {
				float q = HARsqrt((oav[0] * oav[0] + oav[1] * oav[1]) + oav[2] * oav[2]);
				float n[4];
				for (int k = 0; k < 4; ++k) {
					n[k] = oav[k] * q;
				}
				float d = (n[0] * rr[0] + n[1] * rr[1]) + n[2] * rr[2];
				float dw = n[3] * rr[3];   // w lane of the dot register
				for (int k = 0; k < 3; ++k) {
					rr[k] = rr[k] - n[k] * d;
				}
				rr[3] = rr[3] - dw;
				hvW = n[3];
			} else {
				hvW = sp[3];
			}
			float hv[4];
			HACross(hv, oav, rr);
			hv[3] = hvW;
			for (int k = 0; k < 4; ++k) {
				ov[k] = ov[k] + hv[k];
				pv[k] = pv[k] - ov[k];
			}
		}
		float velDir[4];   // vf7
		{
			float s = sqrtf((pv[0] * pv[0] + pv[1] * pv[1]) + pv[2] * pv[2]);
			if (BITCAST(float, 0x3727c5acu) < fabsf(s)) {
				float inv = 1.0f / s;
				for (int k = 0; k < 3; ++k) {
					velDir[k] = pv[k] * inv;
				}
				velDir[3] = 0.0f;   // upper GPR bits
			} else {
				for (int k = 0; k < 4; ++k) {
					pv[k] = 0.0f;
					velDir[k] = 0.0f;
				}
			}
		}
		{
			float pvel[4] = {pv[0] * 1.0f, pv[1] * 1.0f, pv[2] * 1.0f, 0.0f};
			memcpy(&w->m_pointVelocity.m_Vector, pvel, sizeof(pvel));
		}
		float acc4[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // vf4: force on the body
		float fd[4];   // sp+0x2d0: friction direction
		if (w->locked) {
			float cz[4];
			memcpy(cz, &w->m_contactFrame.m_Matrix.col[2], sizeof(cz));
			cz[0] = 0.0f + cz[0]; cz[1] = 0.0f + cz[1]; cz[2] = 0.0f + cz[2]; cz[3] = 0.0f;
			float t[4], u[4];
			HACross(t, pv, cz);
			HACross(u, cz, t);
			u[3] = 0.0f;
			struct MAv3 src;
			memcpy(&src.m_Vector, u, sizeof(u));
			struct MAv3 res = normalOr0(src);
			memcpy(fd, &res.m_Vector, sizeof(fd));
		} else if (isFront) {
			memcpy(fd, driveDir, sizeof(fd));
		} else {
			memcpy(fd, lat2, sizeof(fd));
		}
		{
			float s = sqrtf((pv[0] * pv[0] + pv[1] * pv[1]) + pv[2] * pv[2]);
			float fs;
			if (s < HA_T(6)) {
				fs = BITCAST(float, 0x3f670000u) - s / HA_T(7);
			} else {
				fs = BITCAST(float, 0x3eb20000u) - s / HA_T(8);
			}
			frictionScale = fs;
			if (BITCAST(float, 0x3f4e4000u) < fs) {
				frictionScale = BITCAST(float, 0x3f4e4000u);
			}
		}
		float latForce;   // f20
		{
			float d = (pv[0] * fd[0] + pv[1] * fd[1]) + pv[2] * fd[2];
			frictionScaleTimesFrictionBase = frictionScale * HA_T(0xa);
			w->skiddingVelocity = frictionScale * d;
			latForce = frictionScaleTimesFrictionBase * d;
			w->LF = fabsf(latForce) / (isFront ? HA_T(9) : HA_T(0x1b));
			w->skiddingAmount = 0.0f;
			if (1.0f < w->LF) {
				float a = (w->LF - 1.0f) * BITCAST(float, 0x3e124925u);   // 1/7
				w->skiddingAmount = a;
				if (1.0f < a) {
					w->skiddingAmount = 1.0f;
				}
			}
		}
		bool brakingFwd = 0.0f < speed2 && 0.0f <= fwdDot && cp->acceleration < 0.0f;
		float lim;
		if (isFront) {
			lim = limB;
			if (cp->brakeLock) {
				lim = lim * ghaBrakeLock;
			}
		} else {
			lim = limA;
		}
		if (w->locked) {
			unsigned int pri = (unsigned int)cp->mypri;
			if (pri <= 2 && pri != 0) {
				float dotv = (fd[0] * lv[0] + fd[1] * lv[1]) + fd[2] * lv[2];
				float m = HAMax(fabsf(speed2 + speed2), 1.0f) * BITCAST(float, 0x36a7c5acu);
				if (!(fabsf(speed2) < m)) {
					float c = HAMax(HAMin(dotv / -speed2, 1.0f), -1.0f);
					float ang;
					if (c < 0.0f) {
						float nx = -c;
						ang = 3.1415927f - (((nx * BITCAST(float, 0xbc996e30u) + BITCAST(float, 0x3d981627u)) * nx - BITCAST(float, 0x3e593484u)) * nx +
						                    BITCAST(float, 0x3fc90da4u)) * sqrtf(1.0f - nx);
					} else {
						ang = (((c * BITCAST(float, 0xbc996e30u) + BITCAST(float, 0x3d981627u)) * c - BITCAST(float, 0x3e593484u)) * c +
						       BITCAST(float, 0x3fc90da4u)) * sqrtf(1.0f - c);
					}
					float t = (ang - BITCAST(float, 0x3fc90fdbu)) * BITCAST(float, 0x3f22f983u);
					float t5 = t * (((t * t) * t) * t);
					lim = t5 * ((limB + limA) * 0.5f) + (1.0f - t5) * lim;
				}
			}
		}
		lim = lim * cp->TractionTweak;
		if (lim < latForce) {
			latForce = lim;
		} else if (latForce < -lim) {
			latForce = -lim;
		}
		float clutch;
		if (cp->bcheat) {
			clutch = 1.0f;
		} else {
			clutch = cp->m_gearBox.GetClutch();
		}
		float acc = cp->acceleration;
		float driveForce = ((acc * clutch) * cp->EngineTweak) * HAMax(1.0f - topSpeedFactor, 0.0f);   // f3
		float brakeForce = 0.0f;   // f4
		if (brakingFwd) {
			float b = driveForce * HA_T(0xdd);
			if (cp->brakeLock) {
				brakeForce = (b * ghaBrakeLock) * fwdDot;
			} else {
				brakeForce = b * fwdDot;
			}
			driveForce = 0.0f;
		}
		if (0.0f < acc && traction != 0.0f) {
			driveForce = driveForce * (BITCAST(float, 0x3f8e3000u) / traction);   // 1.1108398f
		}
		w->contactspeed = (pv[0] * long2[0] + pv[1] * long2[1]) + pv[2] * long2[2];
		if (isFront) {
			latForce = latForce * gripF;
			if (w->locked) {
				latForce = latForce * 0.75f;
				float d = (fd[0] * driveDir[0] + fd[1] * driveDir[1]) + fd[2] * driveDir[2];
				float k = -latForce * d;
				k = k + k;
				for (int q = 0; q < 3; ++q) {
					acc4[q] = 0.0f + driveDir[q] * k;
				}
				acc4[3] = 0.0f;
			}
			cp->wheelSpeedF = w->contactspeed;
		} else {
			if (w->locked) {
				latForce = (gripF * latForce) * 0.25f;
			} else {
				latForce = latForce * gripR;
				debug_wa = cp->wheelAngle;
				debug_lf = latForce;
				if (cp->forceautobrake * latForce < 0.0f) {
					counterSteering = true;
				}
				float k;
				int st = w->surfaceType;
				if (st == 2) {
					k = 0.75f;
				} else if (st == 0x1c || st == 0x1f) {
					k = 0.5f;
				} else {
					k = 1.0f;
				}
				for (int q = 0; q < 3; ++q) {
					acc4[q] = ((acc4[q] + long2[q] * driveForce) + velDir[q] * brakeForce) * k;
				}
			}
			if (cp->fwheelspin == 0.0f) {
				cp->wheelSpeedR = w->contactspeed;
			}
		}
		{
			unsigned int pri = (unsigned int)cp->mypri;
			bool lowPri = pri <= 2 && pri != 0;
			if ((lowPri || pri == 3) && !w->locked) {
				float d = (fd[0] * long2[0] + fd[1] * long2[1]) + fd[2] * long2[2];
				float k = HA_T(0x109);
				for (int q = 0; q < 3; ++q) {
					fd[q] = fd[q] - (long2[q] * d) * k;
				}
				if (0.0f < cp->acceleration && cp->pwheel[i] != nullptr && cp->pwheel[i]->isforcing) {
					float f = (cp->speed / (HA_T(0x12) * BITCAST(float, 0x3e0ac13au))) * HA_T(0x10a);
					latForce = latForce * (HAMin(f, 1.0f) + 1.0f);
				}
			}
		}
		for (int q = 0; q < 3; ++q) {
			acc4[q] = acc4[q] + fd[q] * -latForce;
		}
		{
			float k = w->isshot ? 0.5f : 1.0f;
			for (int q = 0; q < 3; ++q) {
				acc4[q] = acc4[q] * k;
			}
		}
		{
			float nF = (float)numforcingwheelsattached;
			float eb;
			if (nF != 0.0f) {
				eb = -HA_T(0xd) / nF;
			} else {
				// PS2 FPU: x / 0 gives +-FLT_MAX instead of +-inf (no forcing wheels, e.g. a trailer)
				eb = (BITCAST(uint32_t, -HA_T(0xd)) & 0x80000000u) ? -FLT_MAX : FLT_MAX;
			}
			float lo = w->isshot ? BITCAST(float, 0x3dcccccdu) : 0.0f;   // 0.1f
			float m = HAMax(1.0f - topSpeedFactor, lo);
			if (w->isshot) {
				m = m * 1.25f;
			}
			float rolling = eb * m;
			float cx[4];
			memcpy(cx, &w->m_contactFrame.m_Matrix.col[0], sizeof(cx));
			cx[0] = 0.0f + cx[0]; cx[1] = 0.0f + cx[1]; cx[2] = 0.0f + cx[2];
			float d = (velDir[0] * cx[0] + velDir[1] * cx[1]) + velDir[2] * cx[2];
			rolling = rolling * HAMin(fabsf(d), 1.0f);
			for (int q = 0; q < 3; ++q) {
				acc4[q] = (acc4[q] + pv[q] * rolling) * traction;
			}
			if (0.0f < cp->acceleration && cp->pwheel[i] != nullptr && cp->pwheel[i]->isforcing) {
				float t = rolling * (BITCAST(float, 0x3f8e3000u) - traction);
				t = t * ((long2[0] * pv[0] + long2[1] * pv[1]) + long2[2] * pv[2]);
				for (int q = 0; q < 3; ++q) {
					acc4[q] = acc4[q] + long2[q] * t;
				}
			}
		}
		float reactforce[4];   // sp+0x1f0
		for (int q = 0; q < 3; ++q) {
			acc4[q] = acc4[q] * slopeFactor;
			reactforce[q] = susdir[q] * susForce;
		}
		reactforce[3] = 0.0f;   // upper GPR bits
		{
			float d = (reactforce[0] * fd[0] + reactforce[1] * fd[1]) + reactforce[2] * fd[2];
			if (BITCAST(float, 0x3c23d70au) < fabsf(d)) {
				float e = ((acc4[0] * fd[0] + acc4[1] * fd[1]) + acc4[2] * fd[2]) / d;
				if (e < 0.0f && -1.0f < e) {
					reactforce[0] = reactforce[0] * -e;
					reactforce[2] = reactforce[2] * -e;
				}
			}
		}
		float total[4];   // sp+0x340
		for (int q = 0; q < 4; ++q) {
			total[q] = acc4[q] + reactforce[q];
		}
		float dl = (pv[0] * long2[0] + pv[1] * long2[1]) + pv[2] * long2[2];
		// rubber deformation (sp+0x350 is a zero vector)
		float rub[4];   // vf4
		memcpy(rub, &w->m_rubberDeformation.m_Vector, sizeof(rub));
		bool rubberReset = false;
		if (BITCAST(float, 0x3b03126fu) < fabsf(driveForce) && isFront && !w->locked) {   // 0.002f
			rub[0] = 0.0f; rub[1] = 0.0f; rub[2] = 0.0f; rub[3] = 0.0f;
			rubberReset = true;
		}
		if (!rubberReset) {
			float relax = fabsf(dl) * RubberParameters.relaxation;
			float c0[4], c2[4];
			memcpy(c0, &w->m_contactFrame.m_Matrix.col[0], sizeof(c0));
			memcpy(c2, &w->m_contactFrame.m_Matrix.col[2], sizeof(c2));
			c0[0] = 0.0f + c0[0]; c0[1] = 0.0f + c0[1]; c0[2] = 0.0f + c0[2]; c0[3] = 0.0f;
			c2[0] = 0.0f + c2[0]; c2[1] = 0.0f + c2[1]; c2[2] = 0.0f + c2[2]; c2[3] = 0.0f;
			relax = relax * BITCAST(float, 0x3d23d70au);   // 0.04f
			float d3[4];   // vf3
			memcpy(d3, pv, sizeof(d3));
			if (!w->locked) {
				float d = (c0[0] * d3[0] + c0[1] * d3[1]) + c0[2] * d3[2];
				for (int k = 0; k < 3; ++k) {
					d3[k] = d3[k] - c0[k] * d;
				}
				// d3[3] -= GPR upper bits (assumed 0)
			} else {
				relax = (sqrtf((d3[0] * d3[0] + d3[1] * d3[1]) + d3[2] * d3[2]) * RubberParameters.relaxation2) * BITCAST(float, 0x3d23d70au);
			}
			float w2 = d3[3] * d3[3];   // vf1.w comes from the length register's w lane
			{
				float len = sqrtf((d3[0] * d3[0] + d3[1] * d3[1]) + d3[2] * d3[2]);
				if (RubberParameters.maxdef < len) {
					float s = RubberParameters.maxdef / len;
					for (int k = 0; k < 3; ++k) {
						d3[k] = d3[k] * s;
					}
				}
			}
			for (int k = 0; k < 3; ++k) {
				rub[k] = rub[k] + d3[k] * BITCAST(float, 0x3d23d70au);
			}
			rub[3] = rub[3] + w2;
			if (relax < 2.0f) {
				float e = maExp(-relax);
				for (int k = 0; k < 3; ++k) {
					rub[k] = rub[k] * e;
				}
				rub[3] = 0.0f;   // w: upper lanes of $2 after maExp (the exp microprogram leaves 0 there)
			} else {
				rub[0] = 0.0f; rub[1] = 0.0f; rub[2] = 0.0f; rub[3] = 0.0f;
			}
			{
				float len = sqrtf((rub[0] * rub[0] + rub[1] * rub[1]) + rub[2] * rub[2]);
				if (RubberParameters.maxdef < len) {
					float s = RubberParameters.maxdef / len;
					for (int k = 0; k < 3; ++k) {
						rub[k] = rub[k] * s;
					}
				}
			}
			if (!w->locked) {
				float d = (c0[0] * rub[0] + c0[1] * rub[1]) + c0[2] * rub[2];
				for (int k = 0; k < 3; ++k) {
					rub[k] = rub[k] - c0[k] * d;
				}
			}
			{
				float d = (c2[0] * rub[0] + c2[1] * rub[1]) + c2[2] * rub[2];
				for (int k = 0; k < 3; ++k) {
					rub[k] = rub[k] - c2[k] * d;
				}
			}
		}
		memcpy(&w->m_rubberDeformation.m_Vector, rub, sizeof(rub));
		float force[4];   // vf4
		{
			float k = -HA_T(0) * BITCAST(float, 0x3d23d70au);
			for (int q = 0; q < 3; ++q) {
				force[q] = total[q] + ((rub[q] * RubberParameters.K) * k) * traction;
			}
			force[3] = total[3];   // + GPR upper bits (assumed 0)
		}
		{
			float c1v[4];
			memcpy(c1v, &cp->where.m_Matrix.col[1], sizeof(c1v));
			float cy = c1v[1];
			float s = 1.0f;
			bool scale = false;
			if (g_bNewSlippy) {
				s = (cy < 0.0f) ? 0.0f : cy;
				scale = true;
			} else if (cy < 0.5f) {
				float a = 1.0f - cy;
				s = (a <= 1.0f) ? 1.0f - a * a : 0.0f;
				scale = true;
			}
			if (scale) {
				for (int q = 0; q < 3; ++q) {
					force[q] = force[q] * s;
				}
			}
		}
		{
			// nearPoint (sp+0x170, already relative to the car) becomes the lever arm
			float negUp[4] = {0.0f - up[0], 0.0f - up[1], 0.0f - up[2], 0.0f};   // sp+0x2b0
			float d = ((np[0] * negUp[0] + np[1] * negUp[1]) + np[2] * negUp[2]) - HA_T(0x1e);
			float t20 = HA_T(0x20);
			float c2[4];
			memcpy(c2, &cp->where.m_Matrix.col[2], sizeof(c2));
			float wp[4];
			for (int k = 0; k < 3; ++k) {
				wp[k] = (np[k] - negUp[k] * d) - (0.0f + c2[k] * t20);
			}
			wp[3] = np[3];   // - GPR upper bits (assumed 0)
			memcpy(np, wp, sizeof(wp));
			if (cp->pwheel[i] != nullptr && cp->pwheel[i]->isforcing) {
				if (bDPWS) {
					float dd = (force[0] * up[0] + force[1] * up[1]) + force[2] * up[2];
					for (int q = 0; q < 3; ++q) {
						force[q] = up[q] * dd;
					}
				}
				float tq[4];
				HACross(tq, wp, force);
				float tw[4], im[4];
				memcpy(tw, &cp->twist.m_Vector, sizeof(tw));
				memcpy(im, &cp->impulse.m_Vector, sizeof(im));
				for (int q = 0; q < 3; ++q) {
					tw[q] = tw[q] + tq[q];
				}
				for (int q = 0; q < 4; ++q) {
					im[q] = im[q] + force[q];
				}
				memcpy(&cp->twist.m_Vector, tw, sizeof(tw));
				memcpy(&cp->impulse.m_Vector, im, sizeof(im));
			}
		}
		w->susCompression = compression;
		if (phitobj != nullptr) {
			float zero = 0.0f;
			if (zero < phObjectMass(cp->body)) {
				float P[4];
				memcpy(P, phObjectPosition((PHbaseObj *)phitobj), sizeof(P));
				float react[4], hop[4];
				for (int q = 0; q < 3; ++q) {
					react[q] = 0.0f - force[q];
				}
				react[3] = 0.0f;   // GPR upper bits on the PS2 (not reproducible)
				for (int q = 0; q < 4; ++q) {
					hop[q] = sp[q] - P[q];
				}
				float ratio = phObjectMass(phitobj);
				ratio = ratio / phObjectMass(cp->body);
				float a = HAMin(HAMax(1.0f - ratio, zero), 1.0f);
				a = HAMax((a * a) * 4.0f, 1.0f);
				float s = a * HAMin(ratio, 1.0f);
				for (int q = 0; q < 3; ++q) {
					react[q] = react[q] * s;
				}
				struct MAv3 reactforce, hopv;
				memcpy(&reactforce.m_Vector, react, sizeof(react));
				memcpy(&hopv.m_Vector, hop, sizeof(hop));
				phObjectApplyImpulse(phitobj, &reactforce, &hopv);
				memcpy(react, &reactforce.m_Vector, sizeof(react));
				if (!(((react[0] * react[0] + react[1] * react[1]) + react[2] * react[2]) < BITCAST(float, 0x2edbe6feu))) {
					HAPostCollision(w, phitobj, &reactforce, &hopv);
				}
			}
		}
		continue;
		}
	LABEL_NOT_IN_CONTACT:
		w->susCompression = 0.0f;
	}
	// ---- after the wheels ----
	{
		float fab = cp->forceautobrake;
		float afab = fabsf(fab);
		unsigned int pri = (unsigned int)cp->mypri;
		bool aiPri = (pri < 3 && pri != 0) || pri == 3;
		bool engage = false;
		bool overThreshold = aiPri ? (HA_T(0xf4) < afab) : (3.0f < afab);
		if (overThreshold && !counterSteering && (pParams->m_TweakVals[0x1d].data & 0xffu) != 0) {
			engage = true;
		}
		if (engage) {
			float target = fabsf(fab) * BITCAST(float, 0x3b72b9d6u);   // 1/270
			if (1.0f < target) {
				target = 1.0f;
			}
			float ab = cp->autobrake + target * BITCAST(float, 0x3d9d89d9u);   // 1/13
			cp->autobrake = ab;
			if (target < ab) {
				cp->autobrake = target;
			}
			pri = (unsigned int)cp->mypri;
			bool aiPri2 = (pri < 3 && pri != 0) || pri == 3;
			float v = cp->autobrake;
			if (aiPri2) {
				v = v * HA_T(0xde);
			}
			cp->autobrake = v;
		} else {
			cp->autobrake = 0.0f;
		}
	}
	{
		struct HAwheel *w2 = cp->pwheel[2];
		struct HAwheel *w0 = cp->pwheel[0];
		if (w2 != nullptr && w2->ispresent && !w2->isdetached && w0 != nullptr && w0->ispresent && !w0->isdetached &&
		    w2->contactspeed != 0.0f && w0->contactspeed != 0.0f) {
			cp->wheelSpeedF = (w2->contactspeed + w0->contactspeed) * 0.5f;
		}
		struct HAwheel *w3 = cp->pwheel[3];
		struct HAwheel *w1 = cp->pwheel[1];
		if (w3 != nullptr && w3->ispresent && !w3->isdetached && w1 != nullptr && w1->ispresent && !w1->isdetached &&
		    w3->contactspeed != 0.0f && w1->contactspeed != 0.0f) {
			cp->wheelSpeedR = (w3->contactspeed + w1->contactspeed) * 0.5f;
		}
	}
	{
		float fws = cp->fwheelspin;
		if (0.0f < fws) {
			float f = HAMax(HAMin(fws, 1.0f), 0.0f);
			cp->wheelSpeedR = cp->wheelSpeedR * (1.0f - f) + HA_T(0xb) * f;
		}
	}
	float inertia[4];   // sp+0x220
	{
		float *tensor = phObjectMassTensor(cp->body);
		float r = 1.0f / HA_T(0x1a);
		for (int k = 0; k < 3; ++k) {
			inertia[k] = tensor[k] * r;
		}
		inertia[3] = tensor[3];
	}
	{
		float k = ((unsigned int)groundFlag298 < 3) ? 0.0f : HA_T(0xe);
		k = -k;
		float wc[4][4];
		memcpy(wc, &cp->where.m_Matrix.col, sizeof(wc));
		float colZ[4] = {wc[0][2], wc[1][2], wc[2][2], 0.0f};
		float av[4];
		memcpy(av, &angularVelocity.m_Vector, sizeof(av));
		float ky = k * inertia[1];
		float kx = k * inertia[0];
		float d = (colZ[0] * av[0] + colZ[1] * av[1]) + colZ[2] * av[2];
		float s = (kx - ky) * d;
		float tw[4];
		memcpy(tw, &cp->twist.m_Vector, sizeof(tw));
		for (int q = 0; q < 3; ++q) {
			tw[q] = tw[q] + (av[q] * ky + colZ[q] * s);
		}
		tw[3] = tw[3] + 0.0f;   // GPR upper bits (assumed 0)
		memcpy(&cp->twist.m_Vector, tw, sizeof(tw));
	}
	if (groundFlag298 != 0) {
		struct MAv3 zeroG;
		HA_ZERO(zeroG);
		phObjectGravitySet(cp->body, &zeroG);
		float g = HA_T(0x8c);
		g = g * phObjectMass(cp->body);
		g = g * BITCAST(float, 0x3d23d70au);   // 0.04f
		float im[4];
		memcpy(im, &cp->impulse.m_Vector, sizeof(im));
		im[1] = im[1] + g;
		memcpy(&cp->impulse.m_Vector, im, sizeof(im));
	} else {
		struct MAv3 gravity;
		float g4[4] = {0.0f, HA_T(0x8d), 0.0f, 0.0f};
		memcpy(&gravity.m_Vector, g4, sizeof(g4));
		phObjectGravitySet(cp->body, &gravity);
	}
	cp->wheelsincontact = (uint8)groundFlag298;
	{
		float lvFlat[4];   // sp+0x250
		memcpy(lvFlat, &linearVelocity.m_Vector, sizeof(lvFlat));
		float inv = 1.0f / phObjectMass(cp->body);
		float im[4], acc[4];   // acc: sp+0x260
		memcpy(im, &cp->impulse.m_Vector, sizeof(im));
		for (int k = 0; k < 3; ++k) {
			acc[k] = im[k] * inv;
		}
		acc[3] = 0.0f;
		lvFlat[1] = 0.0f;
		acc[1] = 0.0f;
		const float eps = BITCAST(float, 0x38d1b717u);   // 1e-4f
		if ((lvFlat[0] * lvFlat[0] + lvFlat[1] * lvFlat[1]) + lvFlat[2] * lvFlat[2] < eps &&
		    (acc[0] * acc[0] + acc[1] * acc[1]) + acc[2] * acc[2] < eps) {
			float m = phObjectMass(cp->body);
			im[0] = -lvFlat[0] * m;
			memcpy(&cp->impulse.m_Vector, im, sizeof(im));
			m = phObjectMass(cp->body);
			im[2] = -lvFlat[2] * m;
			memcpy(&cp->impulse.m_Vector, im, sizeof(im));
		}
	}
	{
		float k = HA_T(0x1a);
		cp->m_wheelsInWaterCount = 0;
		struct MAv3 torquemada;   // sp+0x270
		float tw[4], tq[4];
		memcpy(tw, &cp->twist.m_Vector, sizeof(tw));
		for (int q = 0; q < 3; ++q) {
			tq[q] = tw[q] * k;
		}
		tq[3] = 0.0f;   // GPR upper bits (assumed 0)
		memcpy(&torquemada.m_Vector, tq, sizeof(tq));
		float sunk = cp->m_sinking.Step(cp->impulse, torquemada, wheelOnGroundCount != 0, cp->m_wheelsInWaterCount);
		if (BITCAST(float, 0x3f733333u) < sunk) {   // 0.95f
			cp->m_sunk = true;
		}
		phObjectApplyImpulseAtCOG(cp->body, &cp->impulse, &torquemada);
	}
	gHackDisplayAutobrake = cp->autobrake;
}

// 0x2df720 haNoseDown
void haNoseDown(struct CAR_DATA_D3P *cp) {
	// locals in the PS2 build (incl. inlined callees):
	// float emmuch;
	// float *where;
	// float *massTensor;
	// float deltaAV[3];
	// struct MAv3 twist;
	// struct MAv3 zero;
	// eVehicleControl pri;
	// struct MAv3 cav;
	// MAreal dot;
	// struct MAv3 dummy;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
  eVehiclePriority pri;
  bool bVar2;
  float *pfVar3;
  float *t22;
  float *t23;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float deltaAV [3];
  MAv3 cav;
  MAv3 zero;
  MAv3 twist;
  
  fVar6 = 0.0f;
  fVar9 = 0.0f;
  fVar10 = 0.0f;
  fVar11 = 0.0f;
  pfVar3 = (float *)phObjectToWorldMatrix(cp->body);
  t22 = (float *)phObjectMassTensor(cp->body);
  pri = cp->mypri;
  if (((uint)pri < 3 && pri != eVehicleControlHighestPriority) || (bVar2 = false, pri == eVehicleControlRaceAI)) {
    bVar2 = true;
  }
  if (bVar2) {
    fVar8 = pfVar3[9];
    if (fVar8 < 0.3f) {
      fVar8 = fVar8 + 0.1f;
      fVar8 = BITCAST(float,BITCAST(int,fVar8) * (uint)(fVar8 < 0.3f) | (uint)(fVar8 >= 0.3f) * 0x3e99999a);
    }
    fVar8 = BITCAST(float,BITCAST(int,fVar8 * 0.88235295f) * (uint)(0.0f < fVar8 * 0.88235295f));
  }
  else {
    fVar8 = BITCAST(float,BITCAST(int,pfVar3[9] * 0.88235295f) * (uint)(0.0f < pfVar3[9] * 0.88235295f) );
  }
  pri = cp->mypri;
  if (((uint)pri < 3 && pri != eVehicleControlHighestPriority) || (bVar2 = false, pri == eVehicleControlRaceAI)) {
    bVar2 = true;
  }
  if (bVar2) {
    phObjectGetAngularVelocity(cp->body,&cav);
    t23 = (float *)phObjectToWorldMatrix(cp->body);
    fVar7 = -(AP_F4(cav.m_Vector)[0] * *t23 + AP_F4(cav.m_Vector)[1] * t23[1] + AP_F4(cav.m_Vector)[2] * t23[2])
            * 1.5f;
    fVar8 = fVar8 * (BITCAST(float,BITCAST(int,fVar7) * (uint)(0.0f < fVar7)) + 0.5f);
    fVar7 = *pfVar3;
  }
  else {
    fVar7 = *pfVar3;
  }
  AP_SET4(zero.m_Vector, fVar6 - fVar6, fVar9 - fVar9, fVar10 - fVar10, fVar11 - fVar11);
  fVar6 = *t22;
  AP_SET4(twist.m_Vector, fVar7 * fVar8 * fVar6, pfVar3[1] * fVar8 * fVar6, pfVar3[2] * fVar8 * fVar6, 0.0f);
  phObjectApplyImpulseAtCOG(cp->body,&zero,&twist);
  return;
}

// 0x2df9b0 GetRestSuspensionCompression
float GetRestSuspensionCompression(struct cVehicleProperties *pParams) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal requiredForce;
	// MAreal requiredImpulsePerFrame;
	// MAreal fsus;
  float fVar1;
  
  fVar1 = (BITCAST(float,pParams->m_TweakVals[0].data) * -BITCAST(float,pParams->m_TweakVals[0x8c].data) * 0.01f) /
          BITCAST(float,pParams->m_TweakVals[1].data);
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000 );
  return BITCAST(float,BITCAST(int,fVar1) * (uint)(0.0f < fVar1));
}

// 0x2dfa20 haHeading
MAreal haHeading(struct CAR_DATA_D3P *cp) {
	struct MAm4 *transform = (struct MAm4 *)phObjectTransform((PHbaseObj *)cp->body);
	float z[4];
	memcpy(z, &transform->m_Matrix.col[2], sizeof(z));
	return maATan2(z[0], z[2]);
}

// 0x2dfa60 SurfaceIsTeflonImmune
bool SurfaceIsTeflonImmune(ePhysicsMaterials matt) {
  bool bVar1;
  
  bVar1 = false;
  if (((matt == pmDefault) || (matt == pmTarmac)) || (matt == pmCobbles)) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x2dfa88 GetSandTrapFactor
float GetSandTrapFactor(ePhysicsMaterials matt) {
  if (matt == pmSand) {
    return 0.75f;
  }
  if ((matt == pmLaGuardia_Sand) || (matt == pmRailtrack)) {
    return 0.5f;
  }
  return 1.0f;
}

// 0x3d28c8 Randy::Reset
void Randy::Reset() {
  this->jflone = 0x3f800000;
  this->jflmsk = 0x7fffff;
  this->idum = 0;
  return;
}

