// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Maths/PS2/ma4matrices.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/PS2/ma4matrices.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// inlined MAm4::setIdentity (built from vf0 = {0,0,0,1} by vmr32 rotations)
static void setIdentityRows(struct MAm4 *m) {
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			AP_F4(m->m_Matrix.col[i])[j] = i == j ? 1.0f : 0.0f;
		}
	}
}

// 0x38c298 MAm4::initFromQandV3
void MAm4::initFromQandV3(struct MAq &q, struct MAv3 v) {
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float q_z;
  float fVar8;
  float q_y;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float q_x;
  float q_y2;
  float fVar16;
  float q_w;
  
  AP_SET4((this->m_Matrix).col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_Matrix).col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_Matrix).col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_Matrix).col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  q_x = AP_F4(q.m_Quaternion)[0];
  q_y2 = AP_F4(q.m_Quaternion)[1];
  fVar16 = AP_F4(q.m_Quaternion)[2];
  q_w = AP_F4(q.m_Quaternion)[3];
  fVar10 = (0.0f - q_y2 * q_y2) - fVar16 * fVar16;
  fVar12 = (0.0f - q_x * q_x) - q_y2 * q_y2;
  fVar11 = (0.0f - q_x * q_x) - fVar16 * fVar16;
  AP_SET4((this->m_Matrix).col[2], 0.0f, 0.0f, fVar12, 0.0f);
  AP_SET4((this->m_Matrix).col[1], 0.0f, fVar11, 0.0f, 0.0f);
  AP_SET4((this->m_Matrix).col[0], fVar10, 0.0f, 0.0f, 0.0f);
  fVar6 = AP_F4(q.m_Quaternion)[1] * AP_F4(q.m_Quaternion)[0];
  fVar8 = AP_F4(q.m_Quaternion)[2] * AP_F4(q.m_Quaternion)[0];
  AP_SET4((this->m_Matrix).col[0], fVar10, fVar6, fVar8, 0.0f);
  fVar6 = fVar6 + fVar16 * q_w;
  fVar1 = AP_F4(v.m_Vector)[0] + 0.0f;
  fVar2 = AP_F4(v.m_Vector)[1] + 0.0f;
  fVar3 = AP_F4(v.m_Vector)[2] + 0.0f;
  fVar13 = fVar8 - q_y2 * q_w;
  fVar4 = AP_F4(q.m_Quaternion)[0] * AP_F4(q.m_Quaternion)[1];
  q_y = AP_F4(q.m_Quaternion)[2] * AP_F4(q.m_Quaternion)[1];
  fVar13 = fVar13 + fVar13;
  AP_SET4((this->m_Matrix).col[1], fVar4, fVar11, q_y, 0.0f);
  fVar4 = fVar4 - fVar16 * q_w;
  fVar16 = q_y + q_x * q_w;
  fVar5 = AP_F4(q.m_Quaternion)[0] * AP_F4(q.m_Quaternion)[2];
  q_z = AP_F4(q.m_Quaternion)[1] * AP_F4(q.m_Quaternion)[2];
  AP_SET4((this->m_Matrix).col[0], fVar10, fVar6, fVar8, 0.0f);
  fVar16 = fVar16 + fVar16;
  fVar8 = q_z - q_x * q_w;
  AP_SET4((this->m_Matrix).col[2], fVar5, q_z, fVar12, 0.0f);
  AP_SET4((this->m_Matrix).col[2], fVar5, fVar8, fVar12, 0.0f);
  fVar5 = fVar5 + q_y2 * q_w;
  AP_SET4((this->m_Matrix).col[1], fVar4, fVar11, q_y, 0.0f);
  AP_SET4((this->m_Matrix).col[2], fVar5, fVar8, fVar12, 0.0f);
  AP_SET4((this->m_Matrix).col[0], fVar10 + fVar10, fVar6 + fVar6, fVar13, 0.0f);
  AP_SET4((this->m_Matrix).col[1], fVar4 + fVar4, fVar11 + fVar11, fVar16, 0.0f);
  AP_SET4((this->m_Matrix).col[2], fVar5 + fVar5, fVar8 + fVar8, fVar12 + fVar12, 0.0f);
  AP_SET4((this->m_Matrix).col[0], fVar10 + fVar10 + 1.0f, fVar6 + fVar6, fVar13, 0.0f);
  AP_SET4((this->m_Matrix).col[1], fVar4 + fVar4, fVar11 + fVar11 + 1.0f, fVar16, 0.0f);
  AP_SET4((this->m_Matrix).col[2], fVar5 + fVar5, fVar8 + fVar8, fVar12 + fVar12 + 1.0f, 0.0f);
  AP_SET4((this->m_Matrix).col[3], fVar1, fVar2, fVar3, 1.0f);
  AP_SET4((this->m_Matrix).col[3], fVar1, fVar2, fVar3, 1.0f);
  return;
}

// 0x38c3c0 MAq::construct
struct MAq MAq::construct(struct MAm4 &m) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq result;
	// MAreal trace;
	// MAreal s;
	// struct MAq dummy;
	// MAreal m_00;
	// MAreal m_11;
	// MAreal m_22;
	auto *m__p = &m;
  float fVar1;
  MAq MVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  MAq result;
  
  fVar9 = AP_F4((m__p->m_Matrix).col[0])[0];
  fVar10 = AP_F4((m__p->m_Matrix).col[0])[1];
  fVar11 = AP_F4((m__p->m_Matrix).col[0])[2];
  fVar7 = AP_F4((m__p->m_Matrix).col[1])[0];
  fVar8 = AP_F4((m__p->m_Matrix).col[1])[2];
  fVar3 = AP_F4((m__p->m_Matrix).col[1])[1] + 0.0f;
  fVar5 = AP_F4((m__p->m_Matrix).col[2])[0];
  fVar6 = AP_F4((m__p->m_Matrix).col[2])[1];
  fVar1 = AP_F4((m__p->m_Matrix).col[2])[2] + 0.0f;
  fVar4 = fVar9 + fVar3 + fVar1;
  if (0.0f <= fVar4) {
    fVar3 = SQRT(fVar4 + 1.0f);
    AP_F4(result.m_Quaternion)[3] = fVar3 * 0.5f;
    fVar3 = 0.5f / fVar3;
    AP_F4(result.m_Quaternion)[0] = ((fVar8 + 0.0f) - fVar6) * fVar3;
    AP_F4(result.m_Quaternion)[1] = ((fVar5 + 0.0f) - fVar11) * fVar3;
    AP_F4(result.m_Quaternion)[2] = ((fVar10 + 0.0f) - fVar7) * fVar3;
  }
  else if ((fVar9 <= fVar3) || (fVar9 <= fVar1)) {
    if ((fVar3 <= fVar9) || (fVar3 <= fVar1)) {
      fVar3 = SQRT(((fVar1 + 1.0f) - fVar9) - fVar3);
      AP_F4(result.m_Quaternion)[2] = fVar3 * 0.5f;
      fVar3 = 0.5f / fVar3;
      AP_F4(result.m_Quaternion)[0] = (AP_F4((m__p->m_Matrix).col[2])[0] + AP_F4((m__p->m_Matrix).col[0])[2]) * fVar3;
      AP_F4(result.m_Quaternion)[1] = (AP_F4((m__p->m_Matrix).col[2])[1] + AP_F4((m__p->m_Matrix).col[1])[2]) * fVar3;
      AP_F4(result.m_Quaternion)[3] = (AP_F4((m__p->m_Matrix).col[0])[1] * 1.0f - AP_F4((m__p->m_Matrix).col[1])[0]) * fVar3;
    }
    else {
      fVar3 = SQRT(((fVar3 + 1.0f) - fVar1) - fVar9);
      AP_F4(result.m_Quaternion)[1] = fVar3 * 0.5f;
      fVar3 = 0.5f / fVar3;
      AP_F4(result.m_Quaternion)[0] = (AP_F4((m__p->m_Matrix).col[1])[0] + AP_F4((m__p->m_Matrix).col[0])[1]) * fVar3;
      AP_F4(result.m_Quaternion)[2] = (AP_F4((m__p->m_Matrix).col[1])[2] + AP_F4((m__p->m_Matrix).col[2])[1]) * fVar3;
      AP_F4(result.m_Quaternion)[3] = (AP_F4((m__p->m_Matrix).col[2])[0] * 1.0f - AP_F4((m__p->m_Matrix).col[0])[2]) * fVar3;
    }
  }
  else {
    fVar3 = SQRT(((fVar9 + 1.0f) - fVar3) - fVar1);
    AP_F4(result.m_Quaternion)[0] = fVar3 * 0.5f;
    fVar3 = 0.5f / fVar3;
    AP_F4(result.m_Quaternion)[1] = (fVar10 + fVar7) * fVar3;
    AP_F4(result.m_Quaternion)[2] = (fVar11 + fVar5) * fVar3;
    AP_F4(result.m_Quaternion)[3] = (fVar8 * 1.0f - fVar6) * fVar3;
  }
  AP_F4(MVar2.m_Quaternion)[0] = AP_F4(result.m_Quaternion)[0];
  AP_F4(MVar2.m_Quaternion)[1] = AP_F4(result.m_Quaternion)[1];
  AP_F4(MVar2.m_Quaternion)[2] = AP_F4(result.m_Quaternion)[2];
  AP_F4(MVar2.m_Quaternion)[3] = AP_F4(result.m_Quaternion)[3];
  return AP_VEC<MAq>(MVar2.m_Quaternion);
}

// 0x3965f0 MAm4::setXRotation
void MAm4::setXRotation(MAreal theta) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// float result;
	// int128_t vec1;
	setIdentityRows(this);
	if (theta == 0.0f) {
		return;
	}
	float c = vu0_cos(theta); // vcallms 0x530
	float sn = vu0_sin(theta); // vcallms 0x478
	AP_F4(this->m_Matrix.col[2])[2] = c;
	AP_F4(this->m_Matrix.col[1])[1] = c;
	AP_F4(this->m_Matrix.col[1])[2] = sn;
	AP_F4(this->m_Matrix.col[2])[1] = -sn;
}

// 0x396680 MAm4::setYRotation
void MAm4::setYRotation(MAreal theta) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// float result;
	// int128_t vec1;
	setIdentityRows(this);
	if (theta == 0.0f) {
		return;
	}
	float c = vu0_cos(theta); // vcallms 0x530
	float sn = vu0_sin(theta); // vcallms 0x478
	AP_F4(this->m_Matrix.col[0])[0] = c;
	AP_F4(this->m_Matrix.col[2])[2] = c;
	AP_F4(this->m_Matrix.col[2])[0] = sn;
	AP_F4(this->m_Matrix.col[0])[2] = -sn;
}

// 0x396708 MAm4::setZRotation
void MAm4::setZRotation(MAreal theta) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// float result;
	// int128_t vec1;
	setIdentityRows(this);
	if (theta == 0.0f) {
		return;
	}
	float c = vu0_cos(theta); // vcallms 0x530
	float sn = vu0_sin(theta); // vcallms 0x478
	AP_F4(this->m_Matrix.col[0])[0] = c;
	AP_F4(this->m_Matrix.col[1])[1] = c;
	AP_F4(this->m_Matrix.col[0])[1] = sn;
	AP_F4(this->m_Matrix.col[1])[0] = -sn;
}

// 0x396790 MAm4::operator*
struct MAm4 MAm4::operator*(struct MAm4 &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 *result;
	// uint128_t m0;
	// uint128_t m1;
	// uint128_t m2;
	// uint128_t m3;
	// result.col[i] = this.col[0]*rhs.col[i].x + this.col[1]*rhs.col[i].y + this.col[2]*rhs.col[i].z + this.col[3]*rhs.col[i].w
	// (vmulax / vmadday / vmaddaz / vmaddw: accumulated in that order)
	struct MAm4 result;
	for (int i = 0; i < 4; i++) {
		float r[4];
		for (int k = 0; k < 4; k++) {
			r[k] = AP_F4(rhs.m_Matrix.col[i])[k];
		}
		for (int j = 0; j < 4; j++) {
			float acc = vu0_mul(AP_F4(this->m_Matrix.col[0])[j], r[0]);
			acc = vu0_add(acc, vu0_mul(AP_F4(this->m_Matrix.col[1])[j], r[1]));
			acc = vu0_add(acc, vu0_mul(AP_F4(this->m_Matrix.col[2])[j], r[2]));
			AP_F4(result.m_Matrix.col[i])[j] = vu0_add(acc, vu0_mul(AP_F4(this->m_Matrix.col[3])[j], r[3]));
		}
	}
	return result;
}

// 0x39a628 MAm4::getTranspose
void MAm4::getTranspose(struct MAm4 &rhs) {
  float fVar1;
  float fVar2;
  float fVar3;
  float rhs_x;
  float rhs_y;
  float rhs_y2;
  float rhs_y3;
  float rhs_z;
  float rhs_z2;
  float rhs_z3;
  float rhs_w;
  float rhs_w2;
  float rhs_w3;
  float rhs_x2;
  float fVar15;
  float rhs_z4;
  float rhs_w4;
  
  rhs_x2 = AP_F4((rhs.m_Matrix).col[0])[0];
  fVar15 = AP_F4((rhs.m_Matrix).col[0])[1];
  rhs_z4 = AP_F4((rhs.m_Matrix).col[0])[2];
  rhs_w4 = AP_F4((rhs.m_Matrix).col[0])[3];
  AP_SET4((this->m_Matrix).col[0], rhs_x2, fVar15, rhs_z4, rhs_w4);
  fVar3 = AP_F4((rhs.m_Matrix).col[1])[0];
  rhs_y = AP_F4((rhs.m_Matrix).col[1])[1];
  rhs_z = AP_F4((rhs.m_Matrix).col[1])[2];
  rhs_w = AP_F4((rhs.m_Matrix).col[1])[3];
  fVar1 = fVar3 + 0.0f;
  AP_SET4((this->m_Matrix).col[1], fVar3, rhs_y, rhs_z, rhs_w);
  fVar15 = fVar15 + 0.0f;
  fVar3 = AP_F4((rhs.m_Matrix).col[2])[0];
  rhs_y2 = AP_F4((rhs.m_Matrix).col[2])[1];
  rhs_z2 = AP_F4((rhs.m_Matrix).col[2])[2];
  rhs_w2 = AP_F4((rhs.m_Matrix).col[2])[3];
  fVar2 = fVar3 + 0.0f;
  AP_SET4((this->m_Matrix).col[2], fVar3, rhs_y2, rhs_z2, rhs_w2);
  fVar3 = rhs_z4 + 0.0f;
  rhs_x = AP_F4((rhs.m_Matrix).col[3])[0];
  rhs_y3 = AP_F4((rhs.m_Matrix).col[3])[1];
  rhs_z3 = AP_F4((rhs.m_Matrix).col[3])[2];
  rhs_w3 = AP_F4((rhs.m_Matrix).col[3])[3];
  AP_SET4((this->m_Matrix).col[0], rhs_x2, fVar1, rhs_z4, rhs_w4);
  AP_SET4((this->m_Matrix).col[1], fVar15, rhs_y, rhs_z, rhs_w);
  AP_SET4((this->m_Matrix).col[2], fVar3, rhs_y2, rhs_z2, rhs_w2);
  AP_SET4((this->m_Matrix).col[3], rhs_x, rhs_y3, rhs_z3, rhs_w3);
  AP_SET4((this->m_Matrix).col[0], rhs_x2, fVar1, fVar2, rhs_w4);
  AP_SET4((this->m_Matrix).col[1], fVar15, rhs_y, rhs_y2 + 0.0f, rhs_w);
  AP_SET4((this->m_Matrix).col[2], fVar3, rhs_z + 0.0f, rhs_z2, rhs_w2);
  AP_SET4((this->m_Matrix).col[3], rhs_w4 + 0.0f, rhs_y3, rhs_z3, rhs_w3);
  AP_SET4((this->m_Matrix).col[2], fVar3, rhs_z + 0.0f, rhs_z2, rhs_z3 * 1.0f);
  AP_SET4((this->m_Matrix).col[0], rhs_x2, fVar1, fVar2, rhs_x * 1.0f);
  AP_SET4((this->m_Matrix).col[1], fVar15, rhs_y, rhs_y2 + 0.0f, rhs_y3 * 1.0f);
  AP_SET4((this->m_Matrix).col[3], rhs_w4 + 0.0f, rhs_w + 0.0f, rhs_w2 + 0.0f, rhs_w3);
  return;
}

