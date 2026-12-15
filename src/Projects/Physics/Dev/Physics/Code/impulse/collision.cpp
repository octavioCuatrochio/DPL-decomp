// STATUS: PORTED
// note (retest 2026-12-11, ticked per policy): dyCollisionResolve differs ~2% in ~5% of trials, only when an object is a multibody link (dyLinkCollisionMatrix/dyLinkImpulseResponse chain in multiimpulse.cpp, run for real on random link chains); non-link path PASSes; port matches asm (K, K^-1, dyAlgebraic args rechecked). Unresolved: re-check if multibody physics misbehaves
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/impulse/collision.cpp
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/impulse/collision.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "vu0_matrix.h"

// 0x35a908 dyCollisionFrameGet
void dyCollisionFrameGet(struct PHframe *p1, struct MAv3 *p2) {
	// collision frame from a normal: rows u (perpendicular), c = n x u, n; worldToFrame = transpose
	static const int next[3] = {1, 2, 0}; // 0x44de30
	float *v = AP_F4(p2->m_Vector);
	float sum = vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(v[2], v[2]));
	float q = vu0_rsqrt(1.0f, sum); // vrsqrt Q, vf0w, vf1x
	float n[4];
	for (int k = 0; k < 4; k++) {
		n[k] = vu0_mul(v[k], q);
	}
	// largest |component| of n
	int i = 0;
	float big = __builtin_fabsf(n[0]);
	if (big < __builtin_fabsf(n[1])) {
		big = __builtin_fabsf(n[1]);
		i = 1;
	}
	if (big < __builtin_fabsf(n[2])) {
		i = 2;
	}
	int j = next[i];
	int k = next[j];
	// u.w is stack garbage on the PS2 (never written): 0 here
	float u[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	u[i] = -(n[j] + n[k]) / n[i]; // FPU add.s / neg.s / div.s
	u[j] = 1.0f;
	u[k] = 1.0f;
	sum = vu0_add(vu0_add(vu0_mul(u[0], u[0]), vu0_mul(u[1], u[1])), vu0_mul(u[2], u[2]));
	q = vu0_rsqrt(1.0f, sum);
	for (int m = 0; m < 4; m++) {
		u[m] = vu0_mul(u[m], q);
	}
	// vopmula / vopmsub: c = n x u; c.w is the stale vf7.w on the PS2: 0 here
	float c[4];
	c[0] = vu0_sub(vu0_mul(n[1], u[2]), vu0_mul(u[1], n[2]));
	c[1] = vu0_sub(vu0_mul(n[2], u[0]), vu0_mul(u[2], n[0]));
	c[2] = vu0_sub(vu0_mul(n[0], u[1]), vu0_mul(u[0], n[1]));
	c[3] = 0.0f;
	float (*w2f)[4] = p1->worldToFrame.m_Matrix.f;
	float (*f2w)[4] = p1->frameToWorld.m_Matrix.f;
	w2f[0][0] = u[0]; w2f[0][1] = vu0_add(0.0f, c[0]); w2f[0][2] = vu0_add(0.0f, n[0]); w2f[0][3] = u[3];
	w2f[1][0] = vu0_add(0.0f, u[1]); w2f[1][1] = c[1]; w2f[1][2] = vu0_add(0.0f, n[1]); w2f[1][3] = c[3];
	w2f[2][0] = vu0_add(0.0f, u[2]); w2f[2][1] = vu0_add(0.0f, c[2]); w2f[2][2] = n[2]; w2f[2][3] = n[3];
	for (int m = 0; m < 4; m++) {
		f2w[0][m] = u[m];
		f2w[1][m] = c[m];
		f2w[2][m] = n[m];
	}
}

// 0x35aa98 dyCollisionFrameInfoGet
void dyCollisionFrameInfoGet(struct sPHcollisionFrameInfo *p1, struct MAv3 *p2, struct MAv3 *p3, struct MAv3 *p4, struct MAv3 *p5, struct MAv3 *p6, struct MAv3 *p7, struct MAv3 *p8, float p9) {
  int iVar1;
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
  float angularVelocity_z;
  float angularVelocity_w;
  float angularVelocity_x;
  float angularVelocity_y;
  float angularVelocity_z2;
  float angularVelocity_w2;
  
  dyCollisionFrameGet(&p1->frame,p8);
  fVar2 = AP_F4(p2->m_Vector)[0];
  fVar3 = AP_F4(p2->m_Vector)[1];
  fVar4 = AP_F4(p2->m_Vector)[2];
  fVar6 = AP_F4(p2->m_Vector)[3];
  fVar5 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[0])[0];
  fVar7 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[0])[1];
  fVar8 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[0])[2];
  fVar9 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[0])[3];
  fVar13 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[1])[0];
  fVar14 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[1])[1];
  fVar15 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[1])[2];
  fVar10 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[2])[0];
  fVar11 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[2])[1];
  fVar12 = AP_F4((p1->frame).worldToFrame.m_Matrix.col[2])[2];
  AP_SET4(p1->object[0].velocity.m_Vector, fVar5 * fVar2 + fVar13 * fVar3 + fVar10 * fVar4, fVar7 * fVar2 + fVar14 * fVar3 + fVar11 * fVar4, fVar8 * fVar2 + fVar15 * fVar3 + fVar12 * fVar4, fVar6);
  fVar2 = AP_F4(p5->m_Vector)[0];
  fVar3 = AP_F4(p5->m_Vector)[1];
  fVar4 = AP_F4(p5->m_Vector)[2];
  fVar6 = AP_F4(p5->m_Vector)[3];
  AP_SET4(p1->object[1].velocity.m_Vector, fVar5 * fVar2 + fVar13 * fVar3 + fVar10 * fVar4, fVar7 * fVar2 + fVar14 * fVar3 + fVar11 * fVar4, fVar8 * fVar2 + fVar15 * fVar3 + fVar12 * fVar4, fVar6);
  fVar2 = AP_F4(p3->m_Vector)[0];
  fVar3 = AP_F4(p3->m_Vector)[1];
  fVar4 = AP_F4(p3->m_Vector)[2];
  fVar6 = AP_F4(p3->m_Vector)[3];
  AP_SET4(p1->object[0].angularVelocity.m_Vector, fVar5 * fVar2 + fVar13 * fVar3 + fVar10 * fVar4, fVar7 * fVar2 + fVar14 * fVar3 + fVar11 * fVar4, fVar8 * fVar2 + fVar15 * fVar3 + fVar12 * fVar4, fVar6);
  fVar2 = AP_F4(p6->m_Vector)[0];
  fVar3 = AP_F4(p6->m_Vector)[1];
  fVar4 = AP_F4(p6->m_Vector)[2];
  fVar6 = AP_F4(p6->m_Vector)[3];
  AP_SET4(p1->object[1].angularVelocity.m_Vector, fVar5 * fVar2 + fVar13 * fVar3 + fVar10 * fVar4, fVar7 * fVar2 + fVar14 * fVar3 + fVar11 * fVar4, fVar8 * fVar2 + fVar15 * fVar3 + fVar12 * fVar4, fVar6);
  fVar2 = AP_F4(p4->m_Vector)[0];
  fVar3 = AP_F4(p4->m_Vector)[1];
  fVar4 = AP_F4(p4->m_Vector)[2];
  fVar6 = AP_F4(p4->m_Vector)[3];
  AP_SET4(p1->object[0].impactPoint.m_Vector, fVar5 * fVar2 + fVar13 * fVar3 + fVar10 * fVar4, fVar7 * fVar2 + fVar14 * fVar3 + fVar11 * fVar4, fVar8 * fVar2 + fVar15 * fVar3 + fVar12 * fVar4, fVar6);
  fVar2 = AP_F4(p7->m_Vector)[0];
  fVar3 = AP_F4(p7->m_Vector)[1];
  fVar4 = AP_F4(p7->m_Vector)[2];
  AP_SET4(p1->object[1].impactPoint.m_Vector, fVar5 * fVar2 + fVar13 * fVar3 + fVar10 * fVar4, fVar7 * fVar2 + fVar14 * fVar3 + fVar11 * fVar4, fVar8 * fVar2 + fVar15 * fVar3 + fVar12 * fVar4, fVar9);
  for (iVar1 = 0; iVar1 != -1; iVar1 = iVar1 + -1) {
  }
  fVar8 = AP_F4(p1->object[0].impactPoint.m_Vector)[0];
  fVar9 = AP_F4(p1->object[0].impactPoint.m_Vector)[1];
  fVar11 = AP_F4(p1->object[0].impactPoint.m_Vector)[2];
  fVar2 = AP_F4(p1->object[1].impactPoint.m_Vector)[0];
  fVar3 = AP_F4(p1->object[1].impactPoint.m_Vector)[1];
  fVar6 = AP_F4(p1->object[1].impactPoint.m_Vector)[2];
  fVar14 = AP_F4(p1->object[0].angularVelocity.m_Vector)[0];
  fVar15 = AP_F4(p1->object[0].angularVelocity.m_Vector)[1];
  angularVelocity_z = AP_F4(p1->object[0].angularVelocity.m_Vector)[2];
  angularVelocity_w = AP_F4(p1->object[0].angularVelocity.m_Vector)[3];
  angularVelocity_x = AP_F4(p1->object[1].angularVelocity.m_Vector)[0];
  angularVelocity_y = AP_F4(p1->object[1].angularVelocity.m_Vector)[1];
  angularVelocity_z2 = AP_F4(p1->object[1].angularVelocity.m_Vector)[2];
  angularVelocity_w2 = AP_F4(p1->object[1].angularVelocity.m_Vector)[3];
  fVar10 = AP_F4(p1->object[0].velocity.m_Vector)[1];
  fVar12 = AP_F4(p1->object[0].velocity.m_Vector)[2];
  fVar13 = AP_F4(p1->object[0].velocity.m_Vector)[3];
  fVar4 = AP_F4(p1->object[1].velocity.m_Vector)[1];
  fVar5 = AP_F4(p1->object[1].velocity.m_Vector)[2];
  fVar7 = AP_F4(p1->object[1].velocity.m_Vector)[3];
  AP_F4((p1->uInit).m_Vector)[0] =
       (((fVar15 * fVar11 - fVar9 * angularVelocity_z) - (angularVelocity_y * fVar6 - fVar3 * angularVelocity_z2)) + AP_F4(p1->object[0].velocity.m_Vector)[0]) - AP_F4(p1->object[1].velocity.m_Vector)[0];
  AP_F4((p1->uInit).m_Vector)[1] =
       (((angularVelocity_z * fVar8 - fVar11 * fVar14) - (angularVelocity_z2 * fVar2 - fVar6 * angularVelocity_x)) + fVar10) - fVar4;
  AP_F4((p1->uInit).m_Vector)[2] =
       (((fVar14 * fVar9 - fVar8 * fVar15) - (angularVelocity_x * fVar3 - fVar2 * angularVelocity_y)) + fVar12) - fVar5;
  AP_F4((p1->uInit).m_Vector)[3] = ((angularVelocity_w - angularVelocity_w2) + fVar13) - fVar7;
  fVar2 = AP_F4((p1->uInit).m_Vector)[2];
  if (0.0f <= fVar2) {
    p1->microCollision = 0;
    p1->movingApart = 1;
  }
  else {
    p1->movingApart = 0;
    if (-p9 < fVar2) {
      p1->microCollision = 1;
    }
    else {
      p1->microCollision = 0;
    }
  }
  return;
}

// 0x35ac70 dyNoCollisionsBetween
unsigned int dyNoCollisionsBetween(DYdynamics *p1, DYdynamics *p2) {
  int iVar1;
  int iVar2;
  
  switch(p1->field_0x144) {
  case 0x65:
  case 0x96:
    goto switchD_0035ac94_caseD_65;
  default:
    return 0;
  case 0x6e:
  case 0x8c:
    iVar2 = p2->field_0x144;
    if (iVar2 == 0x65) {
      return 0;
    }
LAB_0035acb4:
    iVar1 = 0x96;
    break;
  case 0x78:
    iVar2 = p2->field_0x144;
    if (iVar2 == 0x96) {
      return 0;
    }
    iVar1 = 0x65;
    if (0x96 < iVar2) {
      iVar1 = 0xa0;
    }
    break;
  case 0xa0:
    iVar2 = p2->field_0x144;
    if (iVar2 == 0x78) {
      return 0;
    }
    iVar1 = 0x65;
    if (0x78 < iVar2) goto LAB_0035acb4;
  }
  if (iVar2 != iVar1) {
    return 1;
  }
switchD_0035ac94_caseD_65:
  return 0;
}

// 0x35ad10 _dyCollisionMassPropertiesGet
void _dyCollisionMassPropertiesGet(float *p1, struct MAm3 *p2, float *p3, struct MAm3 *p4, DYdynamics *p5, DYdynamics *p6, struct MAm3 *p7) {
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  switch(p5->field_0x144) {
  default:
    bVar1 = false;
    break;
  case 0x6e:
  case 0x78:
  case 0x8c:
  case 0xa0:
    bVar1 = true;
  }
  if (bVar1) {
    fVar3 = p6->field_0x140 * 1e+06f;
    fVar4 = 1.0f / fVar3;
    *p1 = fVar3;
    AP_SET4((p2->m_Matrix).col[2], 0.0f, 0.0f, 1.0f, 0.0f);
    AP_SET4((p2->m_Matrix).col[1], 0.0f, 1.0f, 0.0f, 0.0f);
    AP_SET4((p2->m_Matrix).col[0], 1.0f, 0.0f, 0.0f, 0.0f);
    AP_SET4((p2->m_Matrix).col[2], fVar4 * 0.0f, fVar4 * 0.0f, fVar4 * 1.0f, 0.0f);
    AP_SET4((p2->m_Matrix).col[0], fVar4 * 1.0f, fVar4 * 0.0f, fVar4 * 0.0f, 0.0f);
    AP_SET4((p2->m_Matrix).col[1], fVar4 * 0.0f, fVar4 * 1.0f, fVar4 * 0.0f, 0.0f);
  }
  else {
    *p1 = p5->field_0x140;
    fVar3 = p5->field_0xa4;
    fVar4 = p5->field_0xa8;
    fVar2 = p5->field_0xac;
    AP_SET4((p2->m_Matrix).col[0], p5->field_0xa0, fVar3, fVar4, fVar2);
    fVar3 = p5->field_0xb4;
    fVar4 = p5->field_0xb8;
    fVar2 = p5->field_0xbc;
    AP_SET4((p2->m_Matrix).col[1], p5->field_0xb0, fVar3, fVar4, fVar2);
    fVar3 = p5->field_0xc4;
    fVar4 = p5->field_0xc8;
    fVar2 = p5->field_0xcc;
    AP_SET4((p2->m_Matrix).col[2], p5->field_0xc0, fVar3, fVar4, fVar2);
  }
  if (p6 == nullptr) {
    fVar3 = p5->field_0x140;
  }
  else {
    switch(p6->field_0x144) {
    default:
      bVar1 = false;
      break;
    case 0x6e:
    case 0x78:
    case 0x8c:
    case 0xa0:
      bVar1 = true;
    }
    if (!bVar1) {
      *p3 = p6->field_0x140;
      fVar3 = p6->field_0xa4;
      fVar4 = p6->field_0xa8;
      fVar2 = p6->field_0xac;
      AP_SET4((p4->m_Matrix).col[0], p6->field_0xa0, fVar3, fVar4, fVar2);
      fVar3 = p6->field_0xb4;
      fVar4 = p6->field_0xb8;
      fVar2 = p6->field_0xbc;
      AP_SET4((p4->m_Matrix).col[1], p6->field_0xb0, fVar3, fVar4, fVar2);
      fVar3 = p6->field_0xc4;
      fVar4 = p6->field_0xc8;
      fVar2 = p6->field_0xcc;
      AP_SET4((p4->m_Matrix).col[2], p6->field_0xc0, fVar3, fVar4, fVar2);
      return;
    }
    fVar3 = p5->field_0x140;
  }
  *p3 = fVar3 * 1e+06f;
  AP_SET4((p4->m_Matrix).col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((p4->m_Matrix).col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((p4->m_Matrix).col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((p4->m_Matrix).col[2], 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((p4->m_Matrix).col[0], 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((p4->m_Matrix).col[1], 0.0f, 0.0f, 0.0f, 0.0f);
  return;
}

// dyCollisionResolve keeps its work in VU0 registers and a 0x4a0-byte stack frame; the w lanes of several
// results (and of the matrices handed to dyAlgebraic / dyMultiImpulseResponse) are whatever those registers
// held, so the port follows the registers and the frame one instruction at a time. VU registers the function
// reads before writing are taken as 0 (vf0 = 0, 0, 0, 1).
namespace {
struct DcrVu {
	float vf[32][4];
	float *S;   // the PS2 stack frame, indexed by byte offset / 4
	float *r(int n) { return vf[n]; }
	float *sp(int off) { return S + off / 4; }
	void lq(int d, const float *m) { for (int i = 0; i < 4; i++) vf[d][i] = m[i]; }
	void sq(float *m, int s) { for (int i = 0; i < 4; i++) m[i] = vf[s][i]; }
	void move(int d, int s) { for (int i = 0; i < 4; i++) vf[d][i] = vf[s][i]; }
	void zero(int d) { for (int i = 0; i < 4; i++) vf[d][i] = 0.0f; }   // vsub.xyzw d, vf0, vf0
	void add(int d, int a, int b) { for (int i = 0; i < 4; i++) vf[d][i] = vu0_add(vf[a][i], vf[b][i]); }
	void sub(int d, int a, int b) { for (int i = 0; i < 4; i++) vf[d][i] = vu0_sub(vf[a][i], vf[b][i]); }
	// d.xyz = a * v.x + b * v.y + c * v.z (vsuba ACC, vf0, vf0; vmulax.xyz; vmadday.xyz; vmaddz.xyz)
	void madd3(int d, int a, int b, int c, int v) {
		float t[3];
		for (int i = 0; i < 3; i++)
			t[i] = vu0_add(vu0_add(vu0_mul(vf[a][i], vf[v][0]), vu0_mul(vf[b][i], vf[v][1])), vu0_mul(vf[c][i], vf[v][2]));
		for (int i = 0; i < 3; i++) vf[d][i] = t[i];
	}
	// d.xyz = a x b (vopmula.xyz ACC, a, b; vopmsub.xyz d, b, a)
	void cross(int d, int a, int b) {
		float x = vu0_sub(vu0_mul(vf[a][1], vf[b][2]), vu0_mul(vf[b][1], vf[a][2]));
		float y = vu0_sub(vu0_mul(vf[a][2], vf[b][0]), vu0_mul(vf[b][2], vf[a][0]));
		float z = vu0_sub(vu0_mul(vf[a][0], vf[b][1]), vu0_mul(vf[b][0], vf[a][1]));
		vf[d][0] = x;
		vf[d][1] = y;
		vf[d][2] = z;
	}
	// d.xyz = s.xyz * k (vmulx.xyz with a scalar in lane x)
	void scale3(int d, int s, float k) { for (int i = 0; i < 3; i++) vf[d][i] = vu0_mul(vf[s][i], k); }
	// vmr32.xyzw d, s
	void mr32(int d, int s) {
		float t[4] = {vf[s][1], vf[s][2], vf[s][3], vf[s][0]};
		for (int i = 0; i < 4; i++) vf[d][i] = t[i];
	}
	// x + y + z of a * b (vmul, vaddy.x, vaddz.x)
	float dot3(int a, int b) {
		return vu0_add(vu0_add(vu0_mul(vf[a][0], vf[b][0]), vu0_mul(vf[a][1], vf[b][1])), vu0_mul(vf[a][2], vf[b][2]));
	}
};

// the inertia of one non-multibody object in the collision frame (0x35b20c / 0x35b410): rows go to
// sp + out, from the mass at sp + massOff, the world matrices at sp + inv (3 rows) and the impact point
static void dcr_object_matrix(DcrVu &v, int massOff, const float *impact, int inv, int out) {
	float mass = *v.sp(massOff);
	v.mr32(2, 0);
	v.mr32(3, 2);
	v.mr32(1, 3);
	v.sq(v.sp(0x3a0), 3);
	float k = 1.0f / mass;
	v.sq(v.sp(0x390), 1);
	v.sq(v.sp(out), 1);
	v.vf[4][0] = k;   // qmtc2 of the mfc1'd quotient: lane y = its sign extension, z / w = 0
	v.vf[4][1] = BITCAST(float, (uint32_t)(BITCAST(int32_t, k) >> 31));
	v.vf[4][2] = 0.0f;
	v.vf[4][3] = 0.0f;
	v.sq(v.sp(0x3b0), 2);
	v.scale3(1, 1, k);
	v.sq(v.sp(out + 0x20), 2);
	v.sq(v.sp(0x390), 1);
	v.zero(7);
	v.sq(v.sp(out + 0x10), 3);
	v.move(9, 7);
	v.lq(3, impact);
	v.lq(2, v.sp(0x3a0));
	v.vf[9][0] = vu0_sub(0.0f, v.vf[3][2]);
	v.lq(1, v.sp(0x3b0));
	v.scale3(2, 2, k);
	v.scale3(1, 1, k);
	v.sq(v.sp(0x3a0), 2);
	v.sq(v.sp(0x3b0), 1);
	v.move(8, 7);
	v.move(13, 7);
	v.vf[8][0] = vu0_add(0.0f, v.vf[3][1]);
	v.vf[13][1] = vu0_add(0.0f, v.vf[3][2]);
	v.lq(12, v.sp(0x390));
	v.lq(11, v.sp(0x3a0));
	v.lq(10, v.sp(0x3b0));
	v.move(6, 9);
	v.move(5, 8);
	v.vf[6][2] = vu0_add(0.0f, v.vf[3][0]);
	v.move(4, 13);
	v.vf[5][1] = vu0_sub(0.0f, v.vf[3][0]);
	v.vf[4][2] = vu0_sub(0.0f, v.vf[3][1]);
	v.sq(v.sp(0x2d0), 7);
	v.sq(v.sp(0x2e0), 7);
	v.sq(v.sp(0x2f0), 7);
	v.sq(v.sp(0x2e0), 9);
	v.sq(v.sp(0x2f0), 8);
	v.sq(v.sp(0x2d0), 13);
	v.lq(3, v.sp(inv));
	v.madd3(3, 4, 6, 5, 3);
	v.sq(v.sp(0x360), 12);
	v.sq(v.sp(0x370), 11);
	v.sq(v.sp(0x380), 10);
	v.sq(v.sp(out), 12);
	v.sq(v.sp(out + 0x10), 11);
	v.sq(v.sp(out + 0x20), 10);
	v.sq(v.sp(0x2f0), 5);
	v.sq(v.sp(0x2d0), 4);
	v.sq(v.sp(0x2e0), 6);
	v.sq(v.sp(0x0), 7);
	v.sq(v.sp(0x390), 3);
	v.lq(1, v.sp(inv + 0x10));
	v.lq(2, v.sp(inv + 0x20));
	v.madd3(1, 4, 6, 5, 1);
	v.madd3(2, 4, 6, 5, 2);
	v.sq(v.sp(0x3a0), 1);
	v.madd3(5, 3, 1, 2, 5);
	v.madd3(4, 3, 1, 2, 4);
	v.madd3(6, 3, 1, 2, 6);
	v.sq(v.sp(0x3b0), 2);
	v.sq(v.sp(0x360), 3);
	v.sub(12, 12, 4);
	v.sq(v.sp(0x370), 1);
	v.sub(11, 11, 6);
	v.sq(v.sp(0x380), 2);
	v.sub(10, 10, 5);
	v.sq(v.sp(0x390), 4);
	v.sq(v.sp(0x3a0), 6);
	v.sq(v.sp(0x3b0), 5);
	v.sq(v.sp(0x360), 4);
	v.sq(v.sp(0x370), 6);
	v.sq(v.sp(0x380), 5);
	v.sq(v.sp(out), 12);
	v.sq(v.sp(out + 0x10), 11);
	v.sq(v.sp(out + 0x20), 10);
	v.sq(v.sp(0x300), 3);
	v.sq(v.sp(0x310), 1);
	v.sq(v.sp(0x320), 2);
	v.sq(v.sp(0x330), 4);
	v.sq(v.sp(0x340), 6);
	v.sq(v.sp(0x350), 5);
	v.sq(v.sp(0x390), 12);
	v.sq(v.sp(0x3a0), 11);
	v.sq(v.sp(0x3b0), 10);
	v.sq(v.sp(0x360), 12);
	v.sq(v.sp(0x370), 11);
	v.sq(v.sp(0x380), 10);
}

static inline bool dcr_immune_type(int type) {
	return type == 0x6e || type == 0x78 || type == 0x8c || type == 0xa0;
}
} // namespace

// 0x35ae98 dyCollisionResolve
void dyCollisionResolve(struct sPHcollisionFrameInfo *p1, PHbaseObj *p2, PHbaseObj *p3, float p4, float p5, float p6, float p7, _DYcollisionOutput *p8) {
	(void)p6;   // $f14: not read on the PS2
	alignas(16) float frame[0x4a0 / 4];
	for (int i = 0; i < 0x4a0 / 4; i++) frame[i] = 0.0f;
	DcrVu v;
	for (int n = 0; n < 32; n++)
		for (int i = 0; i < 4; i++) v.vf[n][i] = 0.0f;
	v.vf[0][3] = 1.0f;
	v.S = frame;
	float *out = &p8->field_0x0;
	DYdynamics *dynA = &p2->m_dynamics;
	DYdynamics *dynB;
	if (p3->field_0x0 == 0) {
		dynB = &p3->m_dynamics;
	} else {
		dynB = nullptr;
		if (dcr_immune_type(dynA->field_0x144)) {
			v.zero(1);
			for (int k = 0; k < 5; k++) v.sq(out + 4 * k, 1);
			return;
		}
	}
	if (p1->microCollision == 0 || 1000.0f < dynA->field_0x140 || dynA->field_0x144 == 0xa0 ||
	    (dynB != nullptr && (1000.0f < dynB->field_0x140 || dynB->field_0x144 == 0xa0))) {
		obWakeUp((OBobject *)p2);
		if (dynB != nullptr)
			obWakeUp((OBobject *)p3);
	}
	_dyCollisionMassPropertiesGet(v.sp(0x40), (struct MAm3 *)v.sp(0x2d0), v.sp(0x80), (struct MAm3 *)v.sp(0x300), dynA, dynB, &p1->frame.frameToWorld);
	const float *W0 = AP_F4(p1->frame.worldToFrame.m_Matrix.col[0]);
	const float *W1 = AP_F4(p1->frame.worldToFrame.m_Matrix.col[1]);
	const float *W2 = AP_F4(p1->frame.worldToFrame.m_Matrix.col[2]);
	const float *F0 = AP_F4(p1->frame.frameToWorld.m_Matrix.col[0]);
	const float *F1 = AP_F4(p1->frame.frameToWorld.m_Matrix.col[1]);
	const float *F2 = AP_F4(p1->frame.frameToWorld.m_Matrix.col[2]);
	// both inverse inertias in the collision frame: W * (invI * F) (0x35b074)
	v.lq(5, F0);
	v.lq(8, F1);
	v.lq(2, v.sp(0x2e0));
	v.lq(1, v.sp(0x2f0));
	v.lq(6, v.sp(0x2d0));
	v.lq(3, F2);
	v.madd3(12, 6, 2, 1, 5);
	v.madd3(11, 6, 2, 1, 8);
	v.lq(10, W0);
	v.madd3(6, 6, 2, 1, 3);
	v.lq(9, W1);
	v.lq(7, W2);
	v.lq(2, v.sp(0x310));
	v.madd3(13, 10, 9, 7, 12);
	v.lq(1, v.sp(0x320));
	v.madd3(14, 10, 9, 7, 11);
	v.lq(4, v.sp(0x300));
	v.madd3(15, 10, 9, 7, 6);
	v.madd3(3, 4, 2, 1, 3);
	v.madd3(5, 4, 2, 1, 5);
	v.sq(v.sp(0x390), 12);
	v.madd3(4, 4, 2, 1, 8);
	v.sq(v.sp(0x3a0), 11);
	v.madd3(2, 10, 9, 7, 3);
	v.sq(v.sp(0x3b0), 6);
	v.madd3(1, 10, 9, 7, 5);
	v.sq(v.sp(0x360), 12);
	v.madd3(10, 10, 9, 7, 4);
	v.sq(v.sp(0x370), 11);
	v.sq(v.sp(0x380), 6);
	v.sq(v.sp(0x390), 13);
	v.sq(v.sp(0x3a0), 14);
	v.sq(v.sp(0x3b0), 15);
	v.sq(v.sp(0x10), 13);
	v.sq(v.sp(0x20), 14);
	v.sq(v.sp(0x30), 15);
	v.sq(v.sp(0x330), 12);
	v.sq(v.sp(0x340), 11);
	v.sq(v.sp(0x350), 6);
	v.sq(v.sp(0x360), 13);
	v.sq(v.sp(0x370), 14);
	v.sq(v.sp(0x380), 15);
	v.sq(v.sp(0x390), 5);
	v.sq(v.sp(0x3a0), 4);
	v.sq(v.sp(0x3b0), 3);
	v.sq(v.sp(0x360), 5);
	v.sq(v.sp(0x370), 4);
	v.sq(v.sp(0x380), 3);
	v.sq(v.sp(0x50), 1);
	v.sq(v.sp(0x60), 10);
	v.sq(v.sp(0x70), 2);
	v.sq(v.sp(0x330), 5);
	v.sq(v.sp(0x340), 4);
	v.sq(v.sp(0x350), 3);
	v.sq(v.sp(0x390), 1);
	v.sq(v.sp(0x3a0), 10);
	v.sq(v.sp(0x3b0), 2);
	v.sq(v.sp(0x360), 1);
	v.sq(v.sp(0x370), 10);
	v.sq(v.sp(0x380), 2);
	// object A's part of the collision matrix
	bool linkedA = p2->field_0x0 != 1 && p2->field_0x1d8 != nullptr;
	if (!linkedA)
		dcr_object_matrix(v, 0x40, AP_F4(p1->object[0].impactPoint.m_Vector), 0x10, 0xc0);
	else
		dyLinkCollisionMatrix((struct MAm3 *)v.sp(0xc0), (MAms *)v.sp(0x150), (OBobject *)p2, &p1->frame.worldToFrame, (struct MAm3 *)&dynA->field_0x70, &p1->object[0].impactPoint);
	// object B's part
	bool linkedB = p3->field_0x0 != 1 && p3->field_0x1d8 != nullptr;
	if (!linkedB)
		dcr_object_matrix(v, 0x80, AP_F4(p1->object[1].impactPoint.m_Vector), 0x50, 0xf0);
	else
		dyLinkCollisionMatrix((struct MAm3 *)v.sp(0xf0), (MAms *)v.sp(0x210), (OBobject *)p3, &p1->frame.worldToFrame, dynB != nullptr ? (struct MAm3 *)&dynB->field_0x70 : nullptr, &p1->object[1].impactPoint);
	// K = A + B, its determinant through the cross product of two rows (0x35b5f0)
	v.lq(4, v.sp(0xc0));
	v.lq(1, v.sp(0xf0));
	v.add(8, 4, 1);
	v.lq(5, v.sp(0xd0));
	v.lq(2, v.sp(0x100));
	v.add(6, 5, 2);
	v.lq(3, v.sp(0xe0));
	v.lq(1, v.sp(0x110));
	v.cross(10, 8, 6);
	v.add(2, 3, 1);
	for (int i = 0; i < 4; i++) v.vf[1][i] = vu0_mul(v.vf[2][i], v.vf[10][i]);
	float det = v.dot3(2, 10);
	float qz = v.vf[1][2], qw = v.vf[1][3];   // upper lanes of the qmfc2 into $2
	v.sq(v.sp(0x300), 4);
	v.sq(v.sp(0x310), 5);
	v.sq(v.sp(0x320), 3);
	v.sq(v.sp(0x300), 8);
	v.sq(v.sp(0x310), 6);
	v.sq(v.sp(0x320), 2);
	v.sq(v.sp(0x2d0), 8);
	v.sq(v.sp(0x2e0), 6);
	v.sq(v.sp(0x2f0), 2);
	v.sq(v.sp(0x90), 8);
	v.sq(v.sp(0xa0), 6);
	v.sq(v.sp(0xb0), 2);
	v.sq(v.sp(0x0), 10);
	if (BITCAST(float, 0x233877aau) < __builtin_fabsf(det) && BITCAST(float, 0x3727c5acu) < *v.sp(0xb8)) {
		// K inverse = adjugate / det; the impulse from dyAlgebraic
		float d2 = v.dot3(2, 10);
		v.cross(7, 6, 2);
		v.cross(9, 2, 8);
		v.sq(v.sp(0x140), 10);
		float k = 1.0f / d2;
		v.sq(v.sp(0x120), 7);
		v.sq(v.sp(0x130), 9);
		v.sq(v.sp(0x0), 7);
		v.vf[3][0] = k;
		v.vf[3][1] = BITCAST(float, (uint32_t)(BITCAST(int32_t, k) >> 31));
		v.vf[3][2] = qz;
		v.vf[3][3] = qw;
		v.move(1, 3);
		v.move(2, 3);
		v.scale3(1, 7, k);
		v.scale3(3, 10, k);
		v.scale3(2, 9, k);
		// transpose (vadd / vmove lane shuffles)
		float r0[4] = {v.vf[1][0], vu0_add0(v.vf[2][0]), vu0_add0(v.vf[3][0]), v.vf[1][3]};
		float r1[4] = {vu0_add0(v.vf[1][1]), v.vf[2][1], vu0_add0(v.vf[3][1]), v.vf[2][3]};
		float r2[4] = {vu0_add0(v.vf[1][2]), vu0_add0(v.vf[2][2]), v.vf[3][2], v.vf[3][3]};
		for (int i = 0; i < 4; i++) {
			v.sp(0x120)[i] = r0[i];
			v.sp(0x130)[i] = r1[i];
			v.sp(0x140)[i] = r2[i];
		}
		v.sq(v.sp(0x0), 9);
		dyAlgebraic((struct MAv3 *)v.sp(0x3c0), &p1->uInit, p4, p5, p7 /* $f15: $f14 (p6) is unused */, (struct MAm3 *)v.sp(0x90), (struct MAm3 *)v.sp(0x120));
	} else {
		v.zero(1);
		v.sq(v.sp(0x3c0), 1);
		v.sq(v.sp(0x0), 1);
	}
	// object A's response
	if (!linkedA) {
		if (dynA->field_0x144 == 0x65) {
			float k = 1.0f / *v.sp(0x40);
			v.lq(6, v.sp(0x3c0));
			v.lq(4, F2);
			v.lq(2, F0);
			v.lq(5, F1);
			v.scale3(1, 6, k);
			v.lq(3, AP_F4(p1->object[0].impactPoint.m_Vector));
			v.madd3(2, 2, 5, 4, 1);
			v.cross(3, 3, 6);
			v.sq(out + 0x0, 2);
			v.sq(v.sp(0x0), 3);
			v.lq(1, F0);
			v.lq(4, F1);
			v.lq(2, F2);
			v.madd3(1, 1, 4, 2, 3);
			v.sq(out + 0x4, 1);
		} else {
			v.zero(1);
			v.sq(out + 0x4, 1);
			v.sq(out + 0x0, 1);
			v.sq(v.sp(0x0), 1);
		}
	} else {
		v.lq(6, v.sp(0x3c0));
		v.zero(5);
		v.lq(2, v.sp(0x160));
		v.lq(1, v.sp(0x170));
		v.lq(7, v.sp(0x150));
		v.madd3(7, 7, 2, 1, 6);
		v.sq(v.sp(0x2d0), 6);
		v.sq(v.sp(0x2f0), 7);
		v.sq(v.sp(0x2e0), 5);
		v.lq(2, v.sp(0x180));
		v.lq(3, v.sp(0x1b0));
		v.lq(4, v.sp(0x1a0));
		v.lq(1, v.sp(0x190));
		v.madd3(2, 2, 1, 4, 5);
		v.sq(v.sp(0x0), 5);
		v.add(7, 7, 2);
		v.lq(4, v.sp(0x1e0));
		v.sq(v.sp(0x2f0), 7);
		v.lq(2, v.sp(0x1d0));
		v.lq(1, v.sp(0x1c0));
		v.madd3(3, 3, 1, 2, 6);
		v.sq(v.sp(0x300), 3);
		v.lq(2, v.sp(0x200));
		v.lq(1, v.sp(0x1f0));
		v.madd3(4, 4, 1, 2, 5);
		v.add(3, 3, 4);
		v.sq(v.sp(0x300), 3);
		dyMultiImpulseResponse((OBobject *)p2, (MAvs *)v.sp(0x2f0));
	}
	// object B's response
	if (!linkedB) {
		if (dynB != nullptr) {
			if (dynB->field_0x144 == 0x65) {
				float k = -1.0f / *v.sp(0x80);
				v.lq(3, v.sp(0x3c0));
				v.lq(4, F0);
				v.lq(6, F1);
				v.lq(5, F2);
				v.scale3(1, 3, k);
				v.lq(2, AP_F4(p1->object[1].impactPoint.m_Vector));
				v.madd3(4, 4, 6, 5, 1);
				v.cross(3, 3, 2);
				v.sq(out + 0x8, 4);
				v.sq(v.sp(0x0), 3);
				v.lq(1, F0);
				v.lq(4, F1);
				v.lq(2, F2);
				v.madd3(1, 1, 4, 2, 3);
				v.sq(out + 0xc, 1);
			} else {
				v.zero(1);
				v.sq(out + 0xc, 1);
				v.sq(out + 0x8, 1);
				v.sq(v.sp(0x0), 1);
			}
		}
	} else {
		v.zero(8);
		v.lq(4, v.sp(0x3c0));
		v.vf[5][0] = -1.0f;   // qmtc2 of -1.0: lane y = sign extension, z / w taken as 0
		v.vf[5][1] = BITCAST(float, 0xffffffffu);
		v.vf[5][2] = 0.0f;
		v.vf[5][3] = 0.0f;
		v.lq(2, v.sp(0x220));
		v.move(3, 5);
		v.scale3(3, 4, -1.0f);
		v.lq(1, v.sp(0x230));
		v.lq(7, v.sp(0x210));
		v.scale3(5, 8, -1.0f);
		v.sq(v.sp(0x2d0), 4);
		v.madd3(7, 7, 2, 1, 3);
		v.sq(v.sp(0x2e0), 8);
		v.sq(v.sp(0x2f0), 7);
		v.sq(v.sp(0x2d0), 3);
		v.sq(v.sp(0x2e0), 5);
		v.lq(2, v.sp(0x240));
		v.lq(4, v.sp(0x270));
		v.lq(6, v.sp(0x260));
		v.lq(1, v.sp(0x250));
		v.madd3(2, 2, 1, 6, 5);
		v.sq(v.sp(0x0), 8);
		v.add(7, 7, 2);
		v.lq(6, v.sp(0x2a0));
		v.sq(v.sp(0x2f0), 7);
		v.lq(2, v.sp(0x290));
		v.lq(1, v.sp(0x280));
		v.madd3(4, 4, 1, 2, 3);
		v.sq(v.sp(0x300), 4);
		v.lq(2, v.sp(0x2c0));
		v.lq(1, v.sp(0x2b0));
		v.madd3(6, 6, 1, 2, 5);
		v.add(4, 4, 6);
		v.sq(v.sp(0x300), 4);
		dyMultiImpulseResponse((OBobject *)p3, (MAvs *)v.sp(0x2f0));
	}
	// the impulse in world space
	v.lq(2, F0);
	v.lq(4, F2);
	v.lq(3, F1);
	v.lq(1, v.sp(0x3c0));
	v.madd3(2, 2, 3, 4, 1);
	v.sq(out + 0x10, 2);
}

// 0x35bad0 dyAlgebraic: the impulse that stops the normal approach velocity (restitution p4), blended by p5
// toward the full stop, then clipped to the friction cone (p3)
int dyAlgebraic(struct MAv3 *p1, struct MAv3 *p2, float p3, float p4, float p5, struct MAm3 *p6, struct MAm3 *p7) {
	const float *u = AP_F4(p2->m_Vector);
	float jn = -u[2] / AP_F4(p6->m_Matrix.col[2])[2];
	const float *k0 = AP_F4(p7->m_Matrix.col[0]), *k1 = AP_F4(p7->m_Matrix.col[1]), *k2 = AP_F4(p7->m_Matrix.col[2]);
	// v = Kinv u (x..z)
	float v[3];
	for (int i = 0; i < 3; i++)
		v[i] = vu0_add(vu0_add(vu0_mul(k0[i], u[0]), vu0_mul(k1[i], u[1])), vu0_mul(k2[i], u[2]));
	float e1 = p4 + 1.0f;
	// stop = -v - (0, 0, jn); bounce = (0, 0, jn * (1 + e))
	float stop[3] = {vu0_sub(vu0_sub(0.0f, v[0]), 0.0f), vu0_sub(vu0_sub(0.0f, v[1]), 0.0f), vu0_sub(vu0_sub(0.0f, v[2]), jn)};
	float bounce[3] = {vu0_mul(0.0f, e1), vu0_mul(0.0f, e1), vu0_mul(jn, e1)};
	float J[4];
	for (int i = 0; i < 3; i++) J[i] = vu0_add(bounce[i], vu0_mul(stop[i], p5));
	J[3] = 0.0f;
	float *out = AP_F4(p1->m_Vector);
	float tang2 = vu0_add(vu0_add(vu0_mul(J[0], J[0]), vu0_mul(J[1], J[1])), vu0_mul(0.0f, 0.0f));
	float lim = p3 * J[2];
	if (!(lim * lim < tang2)) {
		for (int i = 0; i < 4; i++) out[i] = J[i];
		return 0;
	}
	// outside the cone: slide
	float k = p3 * e1 * jn;
	float vt = __builtin_sqrtf(vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(0.0f, 0.0f)));
	float d = vt - p3 * stop[2];
	if (!(BITCAST(float, 0x3727c5acu) < __builtin_fabsf(d))) {
		for (int i = 0; i < 4; i++) out[i] = 0.0f;
		return 0;
	}
	k = k / d;
	for (int i = 0; i < 3; i++) out[i] = vu0_add(bounce[i], vu0_mul(stop[i], k));
	out[3] = 0.0f;
	return 0;
}

// 0x35bc90 dyImmuneToCollisions
unsigned int dyImmuneToCollisions(DYdynamics *p1) {
  switch(p1->field_0x144) {
  case 0x65:
  case 0x96:
    return 0;
  default:
    return 0;
  case 0x6e:
  case 0x78:
  case 0x8c:
  case 0xa0:
    return 1;
  }
}

