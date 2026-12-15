// STATUS: PORTED (retest 2026-12-11: RESULT OK; earlier tester-gap notes resolved)
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/Common/CFrustrum_new.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/Common/CFrustrum_new.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// rsqrt.s fd = fs / sqrt(|ft|): as PCSX2, the root rounded to a float first, then the quotient (both toward zero)
static inline float ps2_rsqrt(float num, float x) {
	double root = __builtin_sqrt(__builtin_fabs((double)x));
	float rf = (float)root;
	if ((double)rf > root) rf = __builtin_nextafterf(rf, 0.0f);
	if (rf == 0.0f) return __builtin_copysignf(3.40282347e38f, num);   // the EE's division by zero: +-max
	double r = (double)num / (double)rf;
	float f = (float)r;
	if (__builtin_fabs((double)f) > __builtin_fabs(r)) f = __builtin_nextafterf(f, 0.0f);
	return f;
}

// The inlined classify: VU0 matrix * corner (vmulax/vmadday/vmaddaz/vmaddw), the MAC sign flags of the four
// lanes (x 0x80, y 0x40, z 0x20, w 0x10), and 8 when the near-clip plane distance is < 0.
static inline float frustumNearDistance(const MAv4 &plane, const MAv4 &p) {
	const float *n = AP_F4(plane.m_Vector), *c = AP_F4(p.m_Vector);
	return ((n[0] * c[0] + n[1] * c[1]) + n[2] * c[2]) + n[3] * c[3];
}
static inline uint8 frustumEdgeSigns(const MAm4 &m, const MAv4 &p) {
	const float *c = AP_F4(p.m_Vector);
	uint8 r = 0;
	for (int lane = 0; lane < 4; lane++) {
		float v = ((AP_F4(m.m_Matrix.col[0])[lane] * c[0] + AP_F4(m.m_Matrix.col[1])[lane] * c[1]) +
		           AP_F4(m.m_Matrix.col[2])[lane] * c[2]) + AP_F4(m.m_Matrix.col[3])[lane] * c[3];
		if (__builtin_signbit(v)) r |= (uint8)(0x80 >> lane);
	}
	return r;
}
static inline uint8 frustumClassify(const SFrustra &f, const MAv4 &p) {
	uint8 r = frustumEdgeSigns(f.mtxEdges, p);
	if (frustumNearDistance(f.vecNearClip, p) < 0.0f) r |= 8;
	return r;
}

// 0x2c2478 CFrustrum::buildPlane
struct MAv4 CFrustrum::buildPlane(struct MAv4 a, struct MAv4 b, struct MAv4 c) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 result;
	// MAreal result;
	// MAreal dummy;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAv4 MVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  MAv4 result;
  
  fVar8 = AP_F4(a.m_Vector)[0];
                    /* end of inlined section */
  fVar7 = AP_F4(b.m_Vector)[0] - fVar8;
  fVar9 = AP_F4(a.m_Vector)[1];
  fVar2 = AP_F4(b.m_Vector)[1] - fVar9;
  fVar10 = AP_F4(a.m_Vector)[2];
  fVar4 = AP_F4(b.m_Vector)[2] - fVar10;
  fVar1 = AP_F4(c.m_Vector)[0] - fVar8;
  fVar3 = AP_F4(c.m_Vector)[1] - fVar9;
  fVar5 = AP_F4(c.m_Vector)[2] - fVar10;
  AP_F4(result.m_Vector)[0] = fVar2 * fVar5 - fVar3 * fVar4;
  AP_F4(result.m_Vector)[1] = fVar4 * fVar1 - fVar5 * fVar7;
  AP_F4(result.m_Vector)[2] = fVar7 * fVar3 - fVar1 * fVar2;
  fVar7 = AP_F4(result.m_Vector)[0] * AP_F4(result.m_Vector)[0] + AP_F4(result.m_Vector)[1] * AP_F4(result.m_Vector)[1] +
          AP_F4(result.m_Vector)[2] * AP_F4(result.m_Vector)[2];
  if (0.01f < fVar7) {
    fVar7 = ps2_rsqrt(1.0f, fVar7);   // rsqrt.s
    AP_F4(result.m_Vector)[0] = AP_F4(result.m_Vector)[0] * fVar7;
    AP_F4(result.m_Vector)[1] = AP_F4(result.m_Vector)[1] * fVar7;
    AP_F4(result.m_Vector)[2] = AP_F4(result.m_Vector)[2] * fVar7;
  }
  AP_F4(MVar6.m_Vector)[0] = AP_F4(result.m_Vector)[0];
  AP_F4(MVar6.m_Vector)[1] = AP_F4(result.m_Vector)[1];
  AP_F4(MVar6.m_Vector)[2] = AP_F4(result.m_Vector)[2];
  AP_F4(MVar6.m_Vector)[3] =
       -(AP_F4(result.m_Vector)[0] * fVar8 + AP_F4(result.m_Vector)[1] * fVar9 + AP_F4(result.m_Vector)[2] * fVar10);
  return AP_VEC<MAv4>(MVar6.m_Vector);
}

// 0x2c2530 CFrustrum::extrudePoints
void CFrustrum::extrudePoints(struct MAv4 &pointA, struct MAv4 &pointB, struct MAv4 V, struct SFrustra &rFrustrum) {
	// locals in the PS2 build (incl. inlined callees):
	// float tA;
	// float tB;
	// struct MAv4 vDot;
	// struct MAv4 aDot;
	// struct MAv4 bDot;
	// float vDot0;
	// float vDot1;
	// float vDotNear;
	// struct MAv4 &v0;
	// float tempTA;
	// float tempTB;
	// MAreal y;
	// MAreal result;
	// MAreal dummy;
  float fVar1;
  float tempTA2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float V_x;
  float V_y;
  float V_z;
  float V_w;
  
  fVar9 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[1])[0];
  fVar10 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[1])[1];
  fVar8 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[2])[0];
  fVar5 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[2])[1];
  tempTA2 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[3])[0];
  fVar7 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[3])[1];
  fVar11 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[0])[0];
  fVar1 = AP_F4((rFrustrum.mtxEdges).m_Matrix.col[0])[1];
  V_y = AP_F4(V.m_Vector)[1];
  V_z = AP_F4(V.m_Vector)[2];
  V_w = AP_F4(V.m_Vector)[3];
  V_x = AP_F4(V.m_Vector)[0];
  fVar3 = 0.0f;
  fVar6 = 0.0f;
  fVar4 = -(fVar11 * V_x + fVar9 * V_y + fVar8 * V_z + tempTA2 * V_w);
  if (fVar4 != 0.0f) {
    fVar6 = (fVar11 * AP_F4(pointA.m_Vector)[0] + fVar9 * AP_F4(pointA.m_Vector)[1] + fVar8 * AP_F4(pointA.m_Vector)[2] + tempTA2 * AP_F4(pointA.m_Vector)[3]) / fVar4;
    fVar3 = (fVar11 * AP_F4(pointB.m_Vector)[0] + fVar9 * AP_F4(pointB.m_Vector)[1] + fVar8 * AP_F4(pointB.m_Vector)[2] + tempTA2 * AP_F4(pointB.m_Vector)[3]) / fVar4;
  }
  fVar4 = -(fVar1 * V_x + fVar10 * V_y + fVar5 * V_z + fVar7 * V_w);
  if (fVar4 == 0.0f) {
    fVar4 = AP_F4((rFrustrum.vecNearClip).m_Vector)[0];
    tempTA2 = AP_F4((rFrustrum.vecNearClip).m_Vector)[1];
    fVar7 = AP_F4((rFrustrum.vecNearClip).m_Vector)[2];
    fVar8 = AP_F4((rFrustrum.vecNearClip).m_Vector)[3];
  }
  else {
    tempTA2 = (fVar1 * AP_F4(pointA.m_Vector)[0] + fVar10 * AP_F4(pointA.m_Vector)[1] + fVar5 * AP_F4(pointA.m_Vector)[2] + fVar7 * AP_F4(pointA.m_Vector)[3]) / fVar4;
    fVar4 = (fVar1 * AP_F4(pointB.m_Vector)[0] + fVar10 * AP_F4(pointB.m_Vector)[1] + fVar5 * AP_F4(pointB.m_Vector)[2] + fVar7 * AP_F4(pointB.m_Vector)[3]) / fVar4;
    if (0.0f < tempTA2) {
      fVar6 = BITCAST(float,BITCAST(int,tempTA2) * (uint)(tempTA2 < fVar6) | BITCAST(int,fVar6) * (uint)(tempTA2 >= fVar6));
    }
    if (0.0f < fVar4) {
      fVar3 = BITCAST(float,BITCAST(int,fVar4) * (uint)(fVar4 < fVar3) | BITCAST(int,fVar3) * (uint)(fVar4 >= fVar3));
    }
    fVar4 = AP_F4((rFrustrum.vecNearClip).m_Vector)[0];
    tempTA2 = AP_F4((rFrustrum.vecNearClip).m_Vector)[1];
    fVar7 = AP_F4((rFrustrum.vecNearClip).m_Vector)[2];
    fVar8 = AP_F4((rFrustrum.vecNearClip).m_Vector)[3];
  }
  fVar9 = AP_F4(pointA.m_Vector)[1];
  fVar10 = AP_F4(pointA.m_Vector)[2];
  fVar11 = AP_F4(pointA.m_Vector)[3];
  fVar5 = -(V_x * fVar4 + V_y * tempTA2 + V_z * fVar7 + V_w * fVar8);
  if (fVar5 != 0.0f) {
    fVar1 = (AP_F4(pointA.m_Vector)[0] * fVar4 + fVar9 * tempTA2 + fVar10 * fVar7 + fVar11 * fVar8) / fVar5;
    fVar5 = (AP_F4(pointB.m_Vector)[0] * fVar4 + AP_F4(pointB.m_Vector)[1] * tempTA2 + AP_F4(pointB.m_Vector)[2] * fVar7 + AP_F4(pointB.m_Vector)[3] * fVar8) / fVar5;
    if (0.0f < fVar1) {
      fVar6 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < fVar6) | BITCAST(int,fVar6) * (uint)(fVar1 >= fVar6));
    }
    if (0.0f < fVar5) {
      fVar3 = BITCAST(float,BITCAST(int,fVar5) * (uint)(fVar5 < fVar3) | BITCAST(int,fVar3) * (uint)(fVar5 >= fVar3));
    }
  }
  fVar6 = BITCAST(float,BITCAST(int,fVar6) * (uint)(0.0f < fVar6));
  fVar3 = BITCAST(float,BITCAST(int,fVar3) * (uint)(0.0f < fVar3));
  AP_SET4(pointA.m_Vector, AP_F4(pointA.m_Vector)[0] + V_x * fVar6, fVar9 + V_y * fVar6, fVar10 + V_z * fVar6, fVar11 + V_w * fVar6);
  fVar6 = AP_F4(pointB.m_Vector)[1];
  fVar4 = AP_F4(pointB.m_Vector)[2];
  tempTA2 = AP_F4(pointB.m_Vector)[3];
  AP_SET4(pointB.m_Vector, AP_F4(pointB.m_Vector)[0] + V_x * fVar3, fVar6 + V_y * fVar3, fVar4 + V_z * fVar3, tempTA2 + V_w * fVar3);
  return;
}

// 0x2c2718 CFrustrum::SetViewFrustrumPresent
void CFrustrum::SetViewFrustrumPresent(bool bPresent) {
	// locals in the PS2 build (incl. inlined callees):
	// float solidAngle;
	// MAreal result;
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
  
  this->m_bViewFrustrumPresent = bPresent;
  if (bPresent) {
    fVar8 = AP_F4((this->m_vecCameraPos).m_Vector)[0];
    fVar9 = AP_F4((this->m_vecCameraPos).m_Vector)[1];
    fVar10 = AP_F4((this->m_vecCameraPos).m_Vector)[2];
    fVar1 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[0])[0] - fVar8;
    fVar3 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[0])[1] - fVar9;
    fVar5 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[0])[2] - fVar10;
    fVar2 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[3])[0] - fVar8;
    fVar4 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[3])[1] - fVar9;
    fVar6 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[3])[2] - fVar10;
    fVar8 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[1])[0] - fVar8;
    fVar9 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[1])[1] - fVar9;
    fVar10 = AP_F4(this->m_QuadFrustra[0].quadPoints.m_Matrix.col[1])[2] - fVar10;
    fVar7 = ps2_rsqrt(1.0f, fVar1 * fVar1 + fVar3 * fVar3 + fVar5 * fVar5);
    this->m_fSolidAngleCullValue =
         (1.0f - fVar7 * (ps2_rsqrt(1.0f, fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10)) * ABS(fVar1 * fVar8 + fVar3 * fVar9 + fVar5 * fVar10)) *
         (1.0f - fVar7 * (ps2_rsqrt(1.0f, fVar2 * fVar2 + fVar4 * fVar4 + fVar6 * fVar6)) * ABS(fVar1 * fVar2 + fVar3 * fVar4 + fVar5 * fVar6)) * g_fOccluderSolidAngleValue;
  }
  return;
}

// 0x2c27f0 CFrustrum::AddQuadOccluder
void CFrustrum::AddQuadOccluder(struct MAv4 topLeft, struct MAv4 topRight, struct MAv4 bottomRight, struct MAv4 bottomLeft) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int destQuadFrustra;
	// uint8 r;
	// float solidAngle;
	// struct SFrustra &rFrustrum;
	// uint8 result;
	// MAreal result;
	// uint8 rl;
	// uint8 rr;
	// Hand-written from the asm (0x2c27f0)
	MAv4 quad[4];   // topLeft, topRight, bottomRight, bottomLeft (the PS2 stack copies extrudePoints edits)
	quad[0] = topLeft;
	quad[1] = topRight;
	quad[2] = bottomRight;
	quad[3] = bottomLeft;
	if (!(this->m_nNumUsedQuadFrustra < 0x14)) return;
	int i = 0;
	if (this->m_bViewFrustrumPresent) {
		// quad entirely outside the view frustum?
		uint8 r = frustumClassify(this->m_QuadFrustra[0], quad[0]);
		r &= frustumClassify(this->m_QuadFrustra[0], quad[1]);
		r &= frustumClassify(this->m_QuadFrustra[0], quad[2]);
		r &= frustumClassify(this->m_QuadFrustra[0], quad[3]);
		if (r != 0) return;
		i = 1;
		// solid angle
		const float *cam = AP_F4(this->m_vecCameraPos.m_Vector);
		float tl[3], tr[3], bl[3];
		for (int l = 0; l < 3; l++) {
			tl[l] = AP_F4(quad[0].m_Vector)[l] - cam[l];
			tr[l] = AP_F4(quad[1].m_Vector)[l] - cam[l];
			bl[l] = AP_F4(quad[3].m_Vector)[l] - cam[l];
		}
		float trLen2 = (tr[0] * tr[0] + tr[1] * tr[1]) + tr[2] * tr[2];
		float tlLen2 = (tl[0] * tl[0] + tl[1] * tl[1]) + tl[2] * tl[2];
		float blLen2 = (bl[0] * bl[0] + bl[1] * bl[1]) + bl[2] * bl[2];
		float tlDotBl = (tl[0] * bl[0] + tl[1] * bl[1]) + tl[2] * bl[2];
		float tlDotTr = (tl[0] * tr[0] + tl[1] * tr[1]) + tl[2] * tr[2];
		float rTl = ps2_rsqrt(1.0f, tlLen2);
		float rBl = ps2_rsqrt(1.0f, blLen2);
		float rTr = ps2_rsqrt(1.0f, trLen2);
		float bTerm = (rTl * rBl) * __builtin_fabsf(tlDotBl);
		float tTerm = (rTl * rTr) * __builtin_fabsf(tlDotTr);
		float solidAngle = (1.0f - tTerm) * (1.0f - bTerm);
		if (solidAngle < this->m_fSolidAngleCullValue) return;
	}
	// clip / extend against the existing occluders
	for (; i < this->m_nNumUsedQuadFrustra; i++) {
		SFrustra &rFrustrum = this->m_QuadFrustra[i];
		if (!rFrustrum.bInFrustrum) continue;
		uint8 rl = frustumClassify(rFrustrum, quad[0]);
		rl |= frustumClassify(rFrustrum, quad[3]);
		uint8 rr = frustumClassify(rFrustrum, quad[1]);
		rr |= frustumClassify(rFrustrum, quad[2]);
		if (g_bExtendOccluders) {
			if (rl != 0) {
				if (rr != 0) continue;
				MAv4 V;
				AP_SUB4(V.m_Vector, quad[1].m_Vector, quad[0].m_Vector);
				this->extrudePoints(quad[1], quad[2], V, rFrustrum);
			} else {
				if (rr == 0) return;   // already hidden
				MAv4 V;
				AP_SUB4(V.m_Vector, quad[0].m_Vector, quad[1].m_Vector);
				this->extrudePoints(quad[0], quad[3], V, rFrustrum);
			}
		} else {
			if ((rr | rl) == 0) return;
		}
	}
	// face the camera
	{
		MAv4 e1, e2;
		AP_SUB4(e1.m_Vector, quad[1].m_Vector, quad[0].m_Vector);
		AP_SUB4(e2.m_Vector, quad[2].m_Vector, quad[0].m_Vector);
		const float *a = AP_F4(e1.m_Vector), *b = AP_F4(e2.m_Vector);
		float n[4] = {a[1] * b[2] - b[1] * a[2], a[2] * b[0] - b[2] * a[0], a[0] * b[1] - b[0] * a[1], 0.0f};
		float toCam[4];
		for (int l = 0; l < 4; l++) toCam[l] = AP_F4(this->m_vecCameraPos.m_Vector)[l] - AP_F4(quad[0].m_Vector)[l];
		float d = ((n[0] * toCam[0] + n[1] * toCam[1]) + n[2] * toCam[2]) + n[3] * toCam[3];
		if (0.0f < d) {
			MAv4 oldTL = quad[0], oldTR = quad[1], oldBR = quad[2], oldBL = quad[3];
			quad[1] = oldBR;
			quad[2] = oldTR;
			quad[3] = oldTL;
			quad[0] = oldBL;
		}
	}
	int destQuadFrustra;
	if (this->m_nFreeListLength > 0) {
		int len = this->m_nFreeListLength - 1;
		destQuadFrustra = this->m_pFreeList[len];
		this->m_nFreeListLength = len;
	} else {
		destQuadFrustra = this->m_nNumUsedQuadFrustra;
		this->m_nNumUsedQuadFrustra = destQuadFrustra + 1;
	}
	SFrustra &rNew = this->m_QuadFrustra[destQuadFrustra];
	rNew.bInFrustrum = true;
	rNew.vecNearClip = this->buildPlane(quad[0], quad[1], quad[2]);
	rNew.mtxEdges.m_Matrix.col[0] = this->buildPlane(quad[0], this->m_vecCameraPos, quad[3]).m_Vector;
	rNew.mtxEdges.m_Matrix.col[1] = this->buildPlane(this->m_vecCameraPos, quad[1], quad[2]).m_Vector;
	rNew.mtxEdges.m_Matrix.col[2] = this->buildPlane(quad[0], quad[1], this->m_vecCameraPos).m_Vector;
	rNew.mtxEdges.m_Matrix.col[3] = this->buildPlane(this->m_vecCameraPos, quad[2], quad[3]).m_Vector;
	rNew.mtxEdges.getTranspose(rNew.mtxEdges);
	for (int l = 0; l < 4; l++) rNew.quadPoints.m_Matrix.col[l] = quad[l].m_Vector;
	// the new occluder clips / hides the others
	for (int j = this->m_bViewFrustrumPresent ? 1 : 0; j < this->m_nNumUsedQuadFrustra; j++) {
		SFrustra &rOther = this->m_QuadFrustra[j];
		if (!rOther.bInFrustrum) continue;
		if (j == destQuadFrustra) continue;
		MAv4 *q = reinterpret_cast<MAv4 *>(rOther.quadPoints.m_Matrix.col);
		uint8 rl = frustumClassify(rNew, q[0]);
		rl |= frustumClassify(rNew, q[3]);
		uint8 rr = frustumClassify(rNew, q[1]);
		rr |= frustumClassify(rNew, q[2]);
		bool hidden;
		if (g_bExtendOccluders) {
			if (rl != 0) {
				if (rr != 0) continue;
				MAv4 V;
				AP_SUB4(V.m_Vector, q[1].m_Vector, q[0].m_Vector);
				this->extrudePoints(q[1], q[2], V, rNew);
				hidden = false;
			} else if (rr == 0) {
				hidden = true;
			} else {
				MAv4 V;
				AP_SUB4(V.m_Vector, q[0].m_Vector, q[1].m_Vector);
				this->extrudePoints(q[0], q[3], V, rNew);
				hidden = false;
			}
			if (!hidden) {
				rOther.vecNearClip = this->buildPlane(q[0], q[1], q[2]);
				rOther.mtxEdges.m_Matrix.col[0] = this->buildPlane(q[0], this->m_vecCameraPos, q[3]).m_Vector;
				rOther.mtxEdges.m_Matrix.col[1] = this->buildPlane(this->m_vecCameraPos, q[1], q[2]).m_Vector;
				rOther.mtxEdges.m_Matrix.col[2] = this->buildPlane(q[0], q[1], this->m_vecCameraPos).m_Vector;
				rOther.mtxEdges.m_Matrix.col[3] = this->buildPlane(this->m_vecCameraPos, q[2], q[3]).m_Vector;
				rOther.mtxEdges.getTranspose(rOther.mtxEdges);
				continue;
			}
		} else {
			if ((rr | rl) != 0) continue;
		}
		// fully hidden behind the new occluder: free it
		rOther.bInFrustrum = false;
		this->m_pFreeList[this->m_nFreeListLength] = j;
		this->m_nFreeListLength = this->m_nFreeListLength + 1;
	}
}

// 0x2c3340 CFrustrum::AddQuadAntiOccluder
void CFrustrum::AddQuadAntiOccluder(struct MAv4 topLeft, struct MAv4 topRight, struct MAv4 bottomRight, struct MAv4 bottomLeft, uint32 roomMask) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  int iVar1;
  MAv4 b;
  MAv4 b_00;
  MAv4 a;
  MAv4 a_00;
  MAv4 a_01;
  MAv4 c;
  MAv4 c_00;
  MAv4 b_01;
  unsigned __int128 auVar2;
  MAv4 MVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  
  auVar2 = (unsigned __int128)0x0;
  fStack_70 = AP_F4(topLeft.m_Vector)[0];
  fStack_6c = AP_F4(topLeft.m_Vector)[1];
  fStack_68 = AP_F4(topLeft.m_Vector)[2];
  fStack_64 = AP_F4(topLeft.m_Vector)[3];
  fVar4 = AP_F4(topRight.m_Vector)[0];
  fVar5 = AP_F4(topRight.m_Vector)[1];
  fVar6 = AP_F4(topRight.m_Vector)[2];
  fStack_60 = AP_F4(bottomRight.m_Vector)[0];
  fStack_5c = AP_F4(bottomRight.m_Vector)[1];
  fStack_58 = AP_F4(bottomRight.m_Vector)[2];
  fStack_54 = AP_F4(bottomRight.m_Vector)[3];
  if (this->m_nNumUsedAntiOccluders < 0x1e) {
    fStack_80 = fVar4;
    fStack_7c = fVar5;
    fStack_78 = fVar6;
    fStack_74 = AP_F4(topRight.m_Vector)[3];
    if (0.0f < ((fVar5 - fStack_6c) * (fStack_58 - fStack_68) - (fStack_5c - fStack_6c) * (fVar6 - fStack_68)) * (AP_F4((this->m_vecCameraPos).m_Vector)[0] - fStack_70) + ((fVar6 - fStack_68) * (fStack_60 - fStack_70) - (fStack_58 - fStack_68) * (fVar4 - fStack_70)) * (AP_F4((this->m_vecCameraPos).m_Vector)[1] - fStack_6c) + ((fVar4 - fStack_70) * (fStack_5c - fStack_6c) - (fStack_60 - fStack_70) * (fVar5 - fStack_6c)) * (AP_F4((this->m_vecCameraPos).m_Vector)[2] - fStack_68) + (AP_F4((this->m_vecCameraPos).m_Vector)[3] - fStack_64) * 0.0f) {
      fStack_70 = AP_F4(bottomLeft.m_Vector)[0];
      fStack_6c = AP_F4(bottomLeft.m_Vector)[1];
      fStack_68 = AP_F4(bottomLeft.m_Vector)[2];
      fStack_64 = AP_F4(bottomLeft.m_Vector)[3];
      bottomLeft.m_Vector = topLeft.m_Vector;
      fStack_80 = fStack_60;
      fStack_7c = fStack_5c;
      fStack_78 = fStack_58;
      fStack_74 = fStack_54;
      fStack_60 = fVar4;
      fStack_5c = fVar5;
      fStack_58 = fVar6;
      fStack_54 = AP_F4(topRight.m_Vector)[3];
    }
    AP_F4(MVar3.m_Vector)[1] = fStack_7c;
    AP_F4(MVar3.m_Vector)[0] = fStack_80;
    AP_F4(MVar3.m_Vector)[2] = fStack_78;
    AP_F4(MVar3.m_Vector)[3] = fStack_74;
    AP_F4(c.m_Vector)[1] = fStack_5c;
    AP_F4(c.m_Vector)[0] = fStack_60;
    AP_F4(c.m_Vector)[2] = fStack_58;
    AP_F4(c.m_Vector)[3] = fStack_54;
    AP_F4(a.m_Vector)[1] = fStack_6c;
    AP_F4(a.m_Vector)[0] = fStack_70;
    AP_F4(a.m_Vector)[2] = fStack_68;
    AP_F4(a.m_Vector)[3] = fStack_64;
    this->m_AntiOccluders[this->m_nNumUsedAntiOccluders].bInFrustrum = true;
    iVar1 = this->m_nNumUsedAntiOccluders;
    MVar3 = this->buildPlane(a, MVar3, c);
    AP_F4(a_00.m_Vector)[1] = fStack_6c;
    AP_F4(a_00.m_Vector)[0] = fStack_70;
    AP_F4(a_00.m_Vector)[2] = fStack_68;
    AP_F4(a_00.m_Vector)[3] = fStack_64;
    AP_F4(this->m_AntiOccluders[iVar1].vecNearClip.m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
    AP_F4(this->m_AntiOccluders[iVar1].vecNearClip.m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
    AP_F4(this->m_AntiOccluders[iVar1].vecNearClip.m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
    AP_F4(this->m_AntiOccluders[iVar1].vecNearClip.m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
    AP_F4(this->m_AntiOccluders[this->m_nNumUsedAntiOccluders].vecNearClip.m_Vector)[3] =
         AP_F4(this->m_AntiOccluders[this->m_nNumUsedAntiOccluders].vecNearClip.m_Vector)[3] + 1.0f;
    iVar1 = this->m_nNumUsedAntiOccluders;
    MVar3 = this->buildPlane(a_00, AP_VEC<MAv4>(*&(this->m_vecCameraPos).m_Vector), AP_VEC<MAv4>((auVar2 | (unsigned __int128)bottomLeft.m_Vector)));
    AP_F4(b.m_Vector)[1] = fStack_7c;
    AP_F4(b.m_Vector)[0] = fStack_80;
    AP_F4(b.m_Vector)[2] = fStack_78;
    AP_F4(b.m_Vector)[3] = fStack_74;
    AP_F4(c_00.m_Vector)[1] = fStack_5c;
    AP_F4(c_00.m_Vector)[0] = fStack_60;
    AP_F4(c_00.m_Vector)[2] = fStack_58;
    AP_F4(c_00.m_Vector)[3] = fStack_54;
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[0])[0] = AP_F4(MVar3.m_Vector)[0];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[0])[1] = AP_F4(MVar3.m_Vector)[1];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[0])[2] = AP_F4(MVar3.m_Vector)[2];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[0])[3] = AP_F4(MVar3.m_Vector)[3];
    iVar1 = this->m_nNumUsedAntiOccluders;
    MVar3 = this->buildPlane(AP_VEC<MAv4>(*&(this->m_vecCameraPos).m_Vector), b, c_00);
    AP_F4(a_01.m_Vector)[1] = fStack_6c;
    AP_F4(a_01.m_Vector)[0] = fStack_70;
    AP_F4(a_01.m_Vector)[2] = fStack_68;
    AP_F4(a_01.m_Vector)[3] = fStack_64;
    AP_F4(b_00.m_Vector)[1] = fStack_7c;
    AP_F4(b_00.m_Vector)[0] = fStack_80;
    AP_F4(b_00.m_Vector)[2] = fStack_78;
    AP_F4(b_00.m_Vector)[3] = fStack_74;
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[1])[0] = AP_F4(MVar3.m_Vector)[0];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[1])[1] = AP_F4(MVar3.m_Vector)[1];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[1])[2] = AP_F4(MVar3.m_Vector)[2];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[1])[3] = AP_F4(MVar3.m_Vector)[3];
    iVar1 = this->m_nNumUsedAntiOccluders;
    MVar3 = this->buildPlane(a_01, b_00, AP_VEC<MAv4>(*&(this->m_vecCameraPos).m_Vector));
    AP_F4(b_01.m_Vector)[1] = fStack_5c;
    AP_F4(b_01.m_Vector)[0] = fStack_60;
    AP_F4(b_01.m_Vector)[2] = fStack_58;
    AP_F4(b_01.m_Vector)[3] = fStack_54;
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[2])[0] = AP_F4(MVar3.m_Vector)[0];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[2])[1] = AP_F4(MVar3.m_Vector)[1];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[2])[2] = AP_F4(MVar3.m_Vector)[2];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[2])[3] = AP_F4(MVar3.m_Vector)[3];
    iVar1 = this->m_nNumUsedAntiOccluders;
    MVar3 = this->buildPlane(AP_VEC<MAv4>(*&(this->m_vecCameraPos).m_Vector), b_01, AP_VEC<MAv4>((auVar2 | (unsigned __int128)bottomLeft.m_Vector)));
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[3])[0] = AP_F4(MVar3.m_Vector)[0];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[3])[1] = AP_F4(MVar3.m_Vector)[1];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[3])[2] = AP_F4(MVar3.m_Vector)[2];
    AP_F4(this->m_AntiOccluders[iVar1].mtxEdges.m_Matrix.col[3])[3] = AP_F4(MVar3.m_Vector)[3];
    ((MAm4 *)(&this->m_AntiOccluders[this->m_nNumUsedAntiOccluders].mtxEdges))->MAm4::getTranspose(this->m_AntiOccluders[this->m_nNumUsedAntiOccluders].mtxEdges);
    iVar1 = this->m_nNumUsedAntiOccluders;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[0])[0] = fStack_70;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[0])[1] = fStack_6c;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[0])[2] = fStack_68;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[0])[3] = fStack_64;
    iVar1 = this->m_nNumUsedAntiOccluders;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[1])[0] = fStack_80;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[1])[1] = fStack_7c;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[1])[2] = fStack_78;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[1])[3] = fStack_74;
    iVar1 = this->m_nNumUsedAntiOccluders;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[2])[0] = fStack_60;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[2])[1] = fStack_5c;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[2])[2] = fStack_58;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[2])[3] = fStack_54;
    iVar1 = this->m_nNumUsedAntiOccluders;
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[3])[0] = AP_F4(bottomLeft.m_Vector)[0];
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[3])[1] = AP_F4(bottomLeft.m_Vector)[1];
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[3])[2] = AP_F4(bottomLeft.m_Vector)[2];
    AP_F4(this->m_AntiOccluders[iVar1].quadPoints.m_Matrix.col[3])[3] = AP_F4(bottomLeft.m_Vector)[3];
    this->m_AntiOccluders[this->m_nNumUsedAntiOccluders].roomMask = roomMask;
    this->m_nNumUsedAntiOccluders = this->m_nNumUsedAntiOccluders + 1;
  }
  return;
}

// 0x2c35a8 CFrustrum::IsBoxFullyOccluded
bool CFrustrum::IsBoxFullyOccluded(struct MAv4 *corners) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 r;
	// struct SFrustra &rFrustrum;
	// uint8 result;
	// MAreal result;
	// int i;
	// Hand-written from the asm (0x2c35a8)
	if (this->m_bViewFrustrumPresent) {
		// fully outside the view frustum (one plane has every corner behind it)?
		uint8 r = frustumClassify(this->m_QuadFrustra[0], corners[0]);
		if (r == 0) return false;
		for (int i = 1; i < 8; i++) {
			r &= frustumClassify(this->m_QuadFrustra[0], corners[i]);
			if (r == 0) return false;
		}
	}
	int count = this->m_nNumUsedQuadFrustra;
	for (int i = 1; i < count; i++) {
		SFrustra &rFrustrum = this->m_QuadFrustra[i];
		if (!rFrustrum.bInFrustrum) continue;
		uint8 r = frustumClassify(rFrustrum, corners[0]);
		if (r == 0) return true;   // the PS2 returns at once here
		bool occluded = true;
		for (int k = 1; k < 8; k++) {
			r |= frustumClassify(rFrustrum, corners[k]);
			if (r != 0) { occluded = false; break; }
		}
		if (occluded) return true;
	}
	return false;
}

// 0x2c3880 CFrustrum::IsBoxAntiOccluded
bool CFrustrum::IsBoxAntiOccluded(struct MAv4 *corners, uint32 roomMask) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 r;
	// int nAO;
	// struct SFrustra &rFrustrum;
	// uint8 result;
	// MAreal result;
	// Hand-written from the asm (0x2c3880)
	if ((roomMask & this->m_currentCameraRoomMask) != 0) return false;
	if (!g_bUseAntiOccluders) return false;
	int nAO = this->m_nNumUsedAntiOccluders;
	uint8 result = 0xff;   // not reset per anti-occluder
	for (int i = 0; i < nAO; i++) {
		SFrustra &rFrustrum = this->m_AntiOccluders[i];
		if ((roomMask & rFrustrum.roomMask) == 0) continue;
		for (int k = 0; k < 8; k++) {
			result &= frustumClassify(rFrustrum, corners[k]);
			if (result == 0) return false;
		}
	}
	return true;
}

// 0x2c39f0 CFrustrum::IsBoxInFrustrum
bool CFrustrum::IsBoxInFrustrum(struct MAv4 *corners) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 r;
	// struct SFrustra &rFrustrum;
	// uint8 result;
	// MAreal result;
	// Hand-written from the asm (0x2c39f0)
	if (!this->m_bViewFrustrumPresent) return false;
	uint8 result = frustumClassify(this->m_QuadFrustra[0], corners[0]);
	if (result == 0) return true;
	for (int k = 1; k < 8; k++) {
		result &= frustumClassify(this->m_QuadFrustra[0], corners[k]);
		if (result == 0) return true;
	}
	return false;
}

// 0x2c5558 CFrustrum::IsBoxOccluded
bool CFrustrum::IsBoxOccluded(struct MAv4 *corners) {
	// Hand-written from the asm (0x2c5558, hand-written VU0 asm in the original too)
	// the PS2 reads m_bViewFrustrumPresent and bInFrustrum as 32-bit words (with the bytes after them)
	int first = this->m_bViewFrustrumPresent ? 1 : 0;
	int count = this->m_nNumUsedQuadFrustra;
	for (int i = first; i < count; i++) {
		SFrustra &rFrustrum = this->m_QuadFrustra[i];
		if (!(rFrustrum.bInFrustrum || rFrustrum.pad1[0] || rFrustrum.pad1[1] || rFrustrum.pad1[2])) continue;
		const float *n = AP_F4(rFrustrum.vecNearClip.m_Vector);
		float v7x = 0.0f + n[0], v7y = 0.0f - n[2], v7z = 0.0f + n[1], v7w = n[3] * 1.0f;
		bool occluded = true;
		for (int k = 0; k < 8; k++) {
			const float *c = AP_F4(corners[k].m_Vector);
			float acc = c[1] * v7z;
			acc = acc + c[0] * v7x;
			acc = acc + 1.0f * v7w;
			float nearDistance = acc - v7y * c[2];
			uint32 r = 0;
			if (frustumEdgeSigns(rFrustrum.mtxEdges, corners[k]) != 0) r = 1;
			if (__builtin_signbit(nearDistance)) r |= 8;
			if (r != 0) { occluded = false; break; }
		}
		if (occluded) return true;
	}
	return false;
}

