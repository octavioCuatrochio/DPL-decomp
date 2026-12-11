// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Maths/mamatricesLast.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/mamatricesLast.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38b4a8 MAm4::invertRotateTranslate
void MAm4::invertRotateTranslate(struct MAm4 &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 &rhs;
	// MAreal dummy;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float rhs_y;
  float rhs_z;
  float rhs_w;
  float fVar10;
  float fVar11;
  float rhs_y2;
  float fVar13;
  float fVar14;
  float rhs_z2;
  float rhs_w2;
  float rhs_w3;
  float rhs_x;
  float fVar19;
  float rhs_z3;
  float rhs_w4;
  
  rhs_x = AP_F4((rhs.m_Matrix).col[0])[0];
  fVar19 = AP_F4((rhs.m_Matrix).col[0])[1];
  rhs_z3 = AP_F4((rhs.m_Matrix).col[0])[2];
  rhs_w4 = AP_F4((rhs.m_Matrix).col[0])[3];
  fVar1 = AP_F4((rhs.m_Matrix).col[3])[0] + 0.0f;
  fVar2 = AP_F4((rhs.m_Matrix).col[3])[1] + 0.0f;
  fVar3 = AP_F4((rhs.m_Matrix).col[3])[2] + 0.0f;
  AP_SET4((this->m_Matrix).col[0], rhs_x, fVar19, rhs_z3, rhs_w4);
  fVar10 = AP_F4((rhs.m_Matrix).col[1])[0];
  rhs_y2 = AP_F4((rhs.m_Matrix).col[1])[1];
  fVar14 = AP_F4((rhs.m_Matrix).col[1])[2];
  rhs_w2 = AP_F4((rhs.m_Matrix).col[1])[3];
  fVar4 = fVar10 + 0.0f;
  AP_SET4((this->m_Matrix).col[1], fVar10, rhs_y2, fVar14, rhs_w2);
  fVar10 = fVar19 + 0.0f + 0.0f;
  fVar11 = AP_F4((rhs.m_Matrix).col[2])[0];
  fVar13 = AP_F4((rhs.m_Matrix).col[2])[1];
  rhs_z2 = AP_F4((rhs.m_Matrix).col[2])[2];
  rhs_w3 = AP_F4((rhs.m_Matrix).col[2])[3];
  fVar5 = fVar11 + 0.0f;
  fVar19 = rhs_z3 + 0.0f + 0.0f;
  AP_SET4((this->m_Matrix).col[2], fVar11, fVar13, rhs_z2, rhs_w3);
  fVar11 = fVar13 + 0.0f + 0.0f;
  fVar14 = fVar14 + 0.0f;
  rhs_y = AP_F4((rhs.m_Matrix).col[3])[1];
  rhs_z = AP_F4((rhs.m_Matrix).col[3])[2];
  rhs_w = AP_F4((rhs.m_Matrix).col[3])[3];
  fVar13 = (rhs_x * fVar1 + fVar10 * fVar2 + fVar19 * fVar3) * 1.0f;
  fVar6 = (fVar4 * fVar1 + rhs_y2 * fVar2 + fVar14 * fVar3) * 1.0f;
  fVar1 = (fVar5 * fVar1 + fVar11 * fVar2 + rhs_z2 * fVar3) * 1.0f;
  AP_SET4((this->m_Matrix).col[3], AP_F4((rhs.m_Matrix).col[3])[0], rhs_y, rhs_z, rhs_w);
  AP_SET4((this->m_Matrix).col[3], fVar13, fVar6, fVar1, 0.0f);
  fVar13 = fVar13 * -1.0f;
  fVar6 = fVar6 * -1.0f;
  fVar1 = fVar1 * -1.0f;
  AP_SET4((this->m_Matrix).col[0], rhs_x, fVar4, rhs_z3, rhs_w4);
  AP_SET4((this->m_Matrix).col[3], fVar13, fVar6, fVar1, -0.0f);
  AP_SET4((this->m_Matrix).col[2], fVar19, fVar14, rhs_z2, rhs_w3);
  AP_SET4((this->m_Matrix).col[3], fVar13, fVar6, fVar1, 1.0f);
  AP_SET4((this->m_Matrix).col[1], fVar10, rhs_y2, fVar11, rhs_w2);
  AP_SET4((this->m_Matrix).col[0], rhs_x, fVar4, fVar5, rhs_w4);
  return;
}

// 0x38b570 MAq::operator=
struct MAq &MAq::operator=(struct MAm3 m) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal trace;
	// MAreal s;
	// struct MAq result;
	// int i;
	// int j;
	// int k;
	// MAint colIndex;
	// MAint i;
  int iVar1;
  uint uVar2;
  uint uVar3;
  float fVar4;
  float fVar5;
  float afStack_40 [12];
  MAq result;
  
  afStack_40[0] = AP_F4((m.m_Matrix).col[0])[0];
  afStack_40[1] = AP_F4((m.m_Matrix).col[0])[1];
  afStack_40[2] = AP_F4((m.m_Matrix).col[0])[2];
  afStack_40[4] = AP_F4((m.m_Matrix).col[1])[0];
  afStack_40[5] = AP_F4((m.m_Matrix).col[1])[1];
  afStack_40[6] = AP_F4((m.m_Matrix).col[1])[2];
  afStack_40[3] = AP_F4((m.m_Matrix).col[0])[3];
  afStack_40[7] = AP_F4((m.m_Matrix).col[1])[3];
  afStack_40[8] = AP_F4((m.m_Matrix).col[2])[0];
  afStack_40[9] = AP_F4((m.m_Matrix).col[2])[1];
  afStack_40[10] = AP_F4((m.m_Matrix).col[2])[2];
  afStack_40[0xb] = AP_F4((m.m_Matrix).col[2])[3];
  fVar4 = afStack_40[0] + afStack_40[5] + afStack_40[10];
  if (0.0f <= fVar4) {
    fVar4 = SQRT(fVar4 + 1.0f);
    AP_F4(result.m_Quaternion)[3] = fVar4 * 0.5f;
    fVar4 = 0.5f / fVar4;
    AP_F4(result.m_Quaternion)[0] = (afStack_40[6] - afStack_40[9]) * fVar4;
    AP_F4(result.m_Quaternion)[1] = (afStack_40[8] - afStack_40[2]) * fVar4;
    AP_F4(result.m_Quaternion)[2] = (afStack_40[1] - afStack_40[4]) * fVar4;
  }
  else {
    uVar3 = (uint)(afStack_40[0] < afStack_40[5]);
    if (afStack_40[uVar3 * 5] < afStack_40[10]) {
      uVar3 = 2;
    }
    uVar2 = uVar3 + 1;
    if (1 < uVar3) {
      uVar2 = 0;
    }
    iVar1 = uVar2 + 1;
    if (1 < uVar2) {
      iVar1 = 0;
    }
    fVar4 = SQRT((afStack_40[uVar3 * 5] - (afStack_40[uVar2 * 5] + afStack_40[iVar1 * 5])) + 1.0f);
    fVar5 = 0.5f / fVar4;
    AP_F4(result.m_Quaternion)[uVar3] = fVar4 * 0.5f;
    AP_F4(result.m_Quaternion)[uVar2] =
         (afStack_40[uVar2 * 4 + uVar3] + afStack_40[uVar3 * 4 + uVar2]) * fVar5;
    AP_F4(result.m_Quaternion)[iVar1] =
         (afStack_40[iVar1 * 4 + uVar3] + afStack_40[uVar3 * 4 + iVar1]) * fVar5;
    AP_F4(result.m_Quaternion)[3] = (afStack_40[uVar2 * 4 + iVar1] - afStack_40[iVar1 * 4 + uVar2]) * fVar5
    ;
  }
  AP_F4(this->m_Quaternion)[0] = AP_F4(result.m_Quaternion)[0];
  AP_F4(this->m_Quaternion)[1] = AP_F4(result.m_Quaternion)[1];
  AP_F4(this->m_Quaternion)[2] = AP_F4(result.m_Quaternion)[2];
  AP_F4(this->m_Quaternion)[3] = AP_F4(result.m_Quaternion)[3];
  return *(this);
}

// 0x396808 MAm4::operator*=
struct MAm4 &MAm4::operator*=(struct MAm4 &rhs) {
	auto *rhs__p = &rhs;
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
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  
  fVar29 = AP_F4((rhs__p->m_Matrix).col[3])[0];
  fVar30 = AP_F4((rhs__p->m_Matrix).col[3])[1];
  fVar31 = AP_F4((rhs__p->m_Matrix).col[3])[2];
  fVar32 = AP_F4((rhs__p->m_Matrix).col[3])[3];
  fVar25 = AP_F4((rhs__p->m_Matrix).col[0])[0];
  fVar26 = AP_F4((rhs__p->m_Matrix).col[0])[1];
  fVar27 = AP_F4((rhs__p->m_Matrix).col[0])[2];
  fVar28 = AP_F4((rhs__p->m_Matrix).col[0])[3];
  fVar17 = AP_F4((this->m_Matrix).col[0])[0];
  fVar18 = AP_F4((this->m_Matrix).col[0])[1];
  fVar19 = AP_F4((this->m_Matrix).col[0])[2];
  fVar20 = AP_F4((this->m_Matrix).col[0])[3];
  fVar9 = AP_F4((this->m_Matrix).col[1])[0];
  fVar10 = AP_F4((this->m_Matrix).col[1])[1];
  fVar11 = AP_F4((this->m_Matrix).col[1])[2];
  fVar12 = AP_F4((this->m_Matrix).col[1])[3];
  fVar5 = AP_F4((this->m_Matrix).col[2])[0];
  fVar6 = AP_F4((this->m_Matrix).col[2])[1];
  fVar7 = AP_F4((this->m_Matrix).col[2])[2];
  fVar8 = AP_F4((this->m_Matrix).col[2])[3];
  fVar1 = AP_F4((this->m_Matrix).col[3])[0];
  fVar2 = AP_F4((this->m_Matrix).col[3])[1];
  fVar3 = AP_F4((this->m_Matrix).col[3])[2];
  fVar4 = AP_F4((this->m_Matrix).col[3])[3];
  fVar21 = AP_F4((rhs__p->m_Matrix).col[1])[0];
  fVar22 = AP_F4((rhs__p->m_Matrix).col[1])[1];
  fVar23 = AP_F4((rhs__p->m_Matrix).col[1])[2];
  fVar24 = AP_F4((rhs__p->m_Matrix).col[1])[3];
  fVar13 = AP_F4((rhs__p->m_Matrix).col[2])[0];
  fVar14 = AP_F4((rhs__p->m_Matrix).col[2])[1];
  fVar15 = AP_F4((rhs__p->m_Matrix).col[2])[2];
  fVar16 = AP_F4((rhs__p->m_Matrix).col[2])[3];
  AP_F4((this->m_Matrix).col[3])[0] = fVar17 * fVar29 + fVar9 * fVar30 + fVar5 * fVar31 + fVar1 * fVar32;
  AP_F4((this->m_Matrix).col[3])[1] = fVar18 * fVar29 + fVar10 * fVar30 + fVar6 * fVar31 + fVar2 * fVar32;
  AP_F4((this->m_Matrix).col[3])[2] = fVar19 * fVar29 + fVar11 * fVar30 + fVar7 * fVar31 + fVar3 * fVar32;
  AP_F4((this->m_Matrix).col[3])[3] = fVar20 * fVar29 + fVar12 * fVar30 + fVar8 * fVar31 + fVar4 * fVar32;
  AP_F4((this->m_Matrix).col[0])[0] = fVar17 * fVar25 + fVar9 * fVar26 + fVar5 * fVar27 + fVar1 * fVar28;
  AP_F4((this->m_Matrix).col[0])[1] = fVar18 * fVar25 + fVar10 * fVar26 + fVar6 * fVar27 + fVar2 * fVar28;
  AP_F4((this->m_Matrix).col[0])[2] = fVar19 * fVar25 + fVar11 * fVar26 + fVar7 * fVar27 + fVar3 * fVar28;
  AP_F4((this->m_Matrix).col[0])[3] = fVar20 * fVar25 + fVar12 * fVar26 + fVar8 * fVar27 + fVar4 * fVar28;
  AP_F4((this->m_Matrix).col[1])[0] = fVar17 * fVar21 + fVar9 * fVar22 + fVar5 * fVar23 + fVar1 * fVar24;
  AP_F4((this->m_Matrix).col[1])[1] = fVar18 * fVar21 + fVar10 * fVar22 + fVar6 * fVar23 + fVar2 * fVar24;
  AP_F4((this->m_Matrix).col[1])[2] = fVar19 * fVar21 + fVar11 * fVar22 + fVar7 * fVar23 + fVar3 * fVar24;
  AP_F4((this->m_Matrix).col[1])[3] = fVar20 * fVar21 + fVar12 * fVar22 + fVar8 * fVar23 + fVar4 * fVar24;
  AP_F4((this->m_Matrix).col[2])[0] = fVar17 * fVar13 + fVar9 * fVar14 + fVar5 * fVar15 + fVar1 * fVar16;
  AP_F4((this->m_Matrix).col[2])[1] = fVar18 * fVar13 + fVar10 * fVar14 + fVar6 * fVar15 + fVar2 * fVar16;
  AP_F4((this->m_Matrix).col[2])[2] = fVar19 * fVar13 + fVar11 * fVar14 + fVar7 * fVar15 + fVar3 * fVar16;
  AP_F4((this->m_Matrix).col[2])[3] = fVar20 * fVar13 + fVar12 * fVar14 + fVar8 * fVar15 + fVar4 * fVar16;
  return *(this);
}

// 0x3a3da0 MAm4::invertHomogenous
void MAm4::invertHomogenous(struct MAm4 &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// float m[16];
	// struct MAv4 v;
	// float det;
	// float oodet;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal s;
	// MAreal dummy;
	// MAreal w;
  float fVar1;
  float fVar2;
  float fVar3;
  float rhs_x;
  float rhs_y;
  float rhs_z;
  float rhs_x2;
  float rhs_y2;
  float rhs_z2;
  float rhs_y3;
  float rhs_z3;
  float rhs_x3;
  float rhs_y4;
  float rhs_z4;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float m [16];
  
  rhs_x = AP_F4((rhs.m_Matrix).col[0])[0];
  rhs_y = AP_F4((rhs.m_Matrix).col[0])[1];
  rhs_z = AP_F4((rhs.m_Matrix).col[0])[2];
  rhs_x2 = AP_F4((rhs.m_Matrix).col[1])[0];
  rhs_y2 = AP_F4((rhs.m_Matrix).col[1])[1];
  rhs_z2 = AP_F4((rhs.m_Matrix).col[1])[2];
  fVar3 = AP_F4((rhs.m_Matrix).col[3])[0];
  rhs_y3 = AP_F4((rhs.m_Matrix).col[3])[1];
  rhs_z3 = AP_F4((rhs.m_Matrix).col[3])[2];
  rhs_x3 = AP_F4((rhs.m_Matrix).col[2])[0];
  rhs_y4 = AP_F4((rhs.m_Matrix).col[2])[1];
  rhs_z4 = AP_F4((rhs.m_Matrix).col[2])[2];
  fVar17 = -rhs_x;
  fVar18 = rhs_y * rhs_x2;
  fVar19 = rhs_z * rhs_x2;
  fVar15 = ((((rhs_x * rhs_y2 * rhs_z4 - rhs_x * rhs_z2 * rhs_y4) - fVar18 * rhs_z4) + rhs_y * rhs_z2 * rhs_x3 + fVar19 * rhs_y4) - rhs_z * rhs_y2 * rhs_x3) + 1e-37f;
  fVar16 = 1.0f / fVar15;
  AP_SET4((this->m_Matrix).col[0], (rhs_y2 * rhs_z4 - rhs_z2 * rhs_y4) * fVar16, (-rhs_y * rhs_z4 + rhs_z * rhs_y4) * fVar16, (rhs_y * rhs_z2 - rhs_z * rhs_y2) * fVar16, fVar16 * 0.0f);
  fVar1 = ((((-rhs_x2 * rhs_y4 * rhs_z3 + rhs_x2 * rhs_y3 * rhs_z4 + rhs_y2 * rhs_x3 * rhs_z3) - rhs_y2 * fVar3 * rhs_z4) - rhs_z2 * rhs_x3 * rhs_y3) + rhs_z2 * fVar3 * rhs_y4) * fVar16;
  fVar2 = ((((rhs_x * rhs_y4 * rhs_z3 - rhs_x * rhs_y3 * rhs_z4) - rhs_y * rhs_x3 * rhs_z3) + rhs_y * fVar3 * rhs_z4 + rhs_z * rhs_x3 * rhs_y3) - rhs_z * fVar3 * rhs_y4) * fVar16;
  fVar3 = ((((fVar17 * rhs_y2 * rhs_z3 + rhs_x * rhs_y3 * rhs_z2 + fVar18 * rhs_z3) - rhs_y * fVar3 * rhs_z2) - fVar19 * rhs_y3) + rhs_z * fVar3 * rhs_y2) * fVar16;
  AP_SET4((this->m_Matrix).col[1], (-rhs_x2 * rhs_z4 + rhs_z2 * rhs_x3) * fVar16, (rhs_x * rhs_z4 - rhs_z * rhs_x3) * fVar16, (fVar17 * rhs_z2 + fVar19) * fVar16, fVar16 * 0.0f);
  AP_SET4((this->m_Matrix).col[3], fVar1, fVar2, fVar3, fVar15 * fVar16);
  AP_SET4((this->m_Matrix).col[3], fVar1, fVar2, fVar3, 1.0f);
  AP_SET4((this->m_Matrix).col[2], (rhs_x2 * rhs_y4 - rhs_y2 * rhs_x3) * fVar16, (fVar17 * rhs_y4 + rhs_y * rhs_x3) * fVar16, (rhs_x * rhs_y2 - fVar18) * fVar16, fVar16 * 0.0f);
  return;
}

// 0x3b3b10 MAm3::operator*=
struct MAm3 &MAm3::operator*=(struct MAm3 &rhs) {
	auto *rhs__p = &rhs;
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
  
  fVar18 = AP_F4((rhs__p->m_Matrix).col[2])[0];
  fVar19 = AP_F4((rhs__p->m_Matrix).col[2])[1];
  fVar20 = AP_F4((rhs__p->m_Matrix).col[2])[2];
  fVar21 = AP_F4((rhs__p->m_Matrix).col[2])[3];
  fVar10 = AP_F4((rhs__p->m_Matrix).col[0])[0];
  fVar11 = AP_F4((rhs__p->m_Matrix).col[0])[1];
  fVar12 = AP_F4((rhs__p->m_Matrix).col[0])[2];
  fVar13 = AP_F4((rhs__p->m_Matrix).col[0])[3];
  fVar14 = AP_F4((this->m_Matrix).col[0])[0];
  fVar15 = AP_F4((this->m_Matrix).col[0])[1];
  fVar16 = AP_F4((this->m_Matrix).col[0])[2];
  fVar17 = AP_F4((this->m_Matrix).col[0])[3];
  fVar7 = AP_F4((this->m_Matrix).col[1])[0];
  fVar8 = AP_F4((this->m_Matrix).col[1])[1];
  fVar9 = AP_F4((this->m_Matrix).col[1])[2];
  fVar4 = AP_F4((this->m_Matrix).col[2])[0];
  fVar5 = AP_F4((this->m_Matrix).col[2])[1];
  fVar6 = AP_F4((this->m_Matrix).col[2])[2];
  fVar1 = AP_F4((rhs__p->m_Matrix).col[1])[0];
  fVar2 = AP_F4((rhs__p->m_Matrix).col[1])[1];
  fVar3 = AP_F4((rhs__p->m_Matrix).col[1])[2];
  AP_F4((this->m_Matrix).col[2])[0] = fVar14 * fVar18 + fVar7 * fVar19 + fVar4 * fVar20;
  AP_F4((this->m_Matrix).col[2])[1] = fVar15 * fVar18 + fVar8 * fVar19 + fVar5 * fVar20;
  AP_F4((this->m_Matrix).col[2])[2] = fVar16 * fVar18 + fVar9 * fVar19 + fVar6 * fVar20;
  AP_F4((this->m_Matrix).col[2])[3] = fVar21;
  AP_F4((this->m_Matrix).col[0])[0] = fVar14 * fVar10 + fVar7 * fVar11 + fVar4 * fVar12;
  AP_F4((this->m_Matrix).col[0])[1] = fVar15 * fVar10 + fVar8 * fVar11 + fVar5 * fVar12;
  AP_F4((this->m_Matrix).col[0])[2] = fVar16 * fVar10 + fVar9 * fVar11 + fVar6 * fVar12;
  AP_F4((this->m_Matrix).col[0])[3] = fVar13;
  AP_F4((this->m_Matrix).col[1])[0] = fVar14 * fVar1 + fVar7 * fVar2 + fVar4 * fVar3;
  AP_F4((this->m_Matrix).col[1])[1] = fVar15 * fVar1 + fVar8 * fVar2 + fVar5 * fVar3;
  AP_F4((this->m_Matrix).col[1])[2] = fVar16 * fVar1 + fVar9 * fVar2 + fVar6 * fVar3;
  AP_F4((this->m_Matrix).col[1])[3] = fVar17;
  return *(this);
}

// 0x3d0530 MAm3::getInverse
void MAm3::getInverse(struct MAm3 &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal invDet;
	// struct MAv3 dummy;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// struct MAm3 &rhs;
	float *A = AP_F4((rhs.m_Matrix).col[0]);
	float *B = AP_F4((rhs.m_Matrix).col[1]);
	float *C = AP_F4((rhs.m_Matrix).col[2]);
	// n = A x B, r0 = B x C, r1 = C x A (VU0 OPMULA/OPMSUB)
	float n[3], r0[3], r1[3];
	n[0] = A[1] * B[2] - B[1] * A[2];
	n[1] = A[2] * B[0] - B[2] * A[0];
	n[2] = A[0] * B[1] - B[0] * A[1];
	r0[0] = B[1] * C[2] - C[1] * B[2];
	r0[1] = B[2] * C[0] - C[2] * B[0];
	r0[2] = B[0] * C[1] - C[0] * B[1];
	r1[0] = C[1] * A[2] - A[1] * C[2];
	r1[1] = C[2] * A[0] - A[2] * C[0];
	r1[2] = C[0] * A[1] - A[0] * C[1];
	float det = C[0] * n[0] + C[1] * n[1] + C[2] * n[2];
	float inv = 1.0f / det;
	float w = C[3] * A[3];  // lane w of vf1 left over from the vmul
	float v1x = n[0] * inv, v1y = n[1] * inv, v1z = n[2] * inv;
	float v2x = r0[0] * inv, v2y = r0[1] * inv, v2z = r0[2] * inv;
	float v3x = r1[0] * inv, v3y = r1[1] * inv, v3z = r1[2] * inv;
	AP_SET4((this->m_Matrix).col[0], v2x, v3x + 0.0f, v1x + 0.0f, w);
	AP_SET4((this->m_Matrix).col[1], v2y + 0.0f + 0.0f, v3y, v1y + 0.0f + 0.0f, w);
	AP_SET4((this->m_Matrix).col[2], v2z + 0.0f + 0.0f, v3z + 0.0f, v1z, w);
}

