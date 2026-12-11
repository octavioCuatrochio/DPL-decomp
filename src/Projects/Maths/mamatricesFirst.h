// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Maths/mamatricesFirst.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/mamatricesFirst.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x38c238 MAm3::construct
struct MAm3 MAm3::construct(struct MAm4 &m) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm3 result;
	struct MAm3 __ret;
	struct MAm3 *__return_storage_ptr__ = &__ret;
	auto *m__p = &m;
	for (int c = 0; c < 3; c++) {
		for (int l = 0; l < 3; l++) AP_F4((__ret.m_Matrix).col[c])[l] = AP_F4((m__p->m_Matrix).col[c])[l] + 0.0f;
		AP_F4((__ret.m_Matrix).col[c])[3] = 0.0f;
	}
  return __ret;
}

// 0x3b3990 MAm4::construct
struct MAm4 MAm4::construct(struct MAm3 &rotation, MAv4ref translation) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 result;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float rotation_x;
  float rotation_y;
  float rotation_z;
  float rotation_x2;
  float rotation_y2;
  float rotation_z2;
  float rotation_y3;
  float rotation_z3;
  
  rotation_y3 = AP_F4((rotation.m_Matrix).col[0])[1];
  rotation_z3 = AP_F4((rotation.m_Matrix).col[0])[2];
  rotation_x = AP_F4((rotation.m_Matrix).col[1])[0];
  rotation_y = AP_F4((rotation.m_Matrix).col[1])[1];
  rotation_z = AP_F4((rotation.m_Matrix).col[1])[2];
  rotation_x2 = AP_F4((rotation.m_Matrix).col[2])[0];
  rotation_y2 = AP_F4((rotation.m_Matrix).col[2])[1];
  rotation_z2 = AP_F4((rotation.m_Matrix).col[2])[2];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((rotation.m_Matrix).col[0])[0] * 1.0f, rotation_y3 * 1.0f, rotation_z3 * 1.0f, 0.0f);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], rotation_x * 1.0f, rotation_y * 1.0f, rotation_z * 1.0f, 0.0f);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], rotation_x2 * 1.0f, rotation_y2 * 1.0f, rotation_z2 * 1.0f, 0.0f);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4(translation.m_Vector)[0], AP_F4(translation.m_Vector)[1], AP_F4(translation.m_Vector)[2], 1.0f);
  return __ret;
}

// 0x3b4410 MAm3::operator+=
struct MAm3 &MAm3::operator+=(struct MAm3 &rhs) {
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
  
  fVar8 = AP_F4((rhs__p->m_Matrix).col[0])[1];
  fVar9 = AP_F4((rhs__p->m_Matrix).col[0])[2];
  fVar10 = AP_F4((rhs__p->m_Matrix).col[0])[3];
  fVar1 = AP_F4((this->m_Matrix).col[0])[1];
  fVar2 = AP_F4((this->m_Matrix).col[0])[2];
  fVar3 = AP_F4((this->m_Matrix).col[0])[3];
  fVar4 = AP_F4((this->m_Matrix).col[1])[0];
  fVar5 = AP_F4((this->m_Matrix).col[1])[1];
  fVar6 = AP_F4((this->m_Matrix).col[1])[2];
  fVar7 = AP_F4((this->m_Matrix).col[1])[3];
  AP_F4((this->m_Matrix).col[0])[0] = AP_F4((this->m_Matrix).col[0])[0] + AP_F4((rhs__p->m_Matrix).col[0])[0];
  AP_F4((this->m_Matrix).col[0])[1] = fVar1 + fVar8;
  AP_F4((this->m_Matrix).col[0])[2] = fVar2 + fVar9;
  AP_F4((this->m_Matrix).col[0])[3] = fVar3 + fVar10;
  fVar8 = AP_F4((this->m_Matrix).col[2])[0];
  fVar9 = AP_F4((this->m_Matrix).col[2])[1];
  fVar10 = AP_F4((this->m_Matrix).col[2])[2];
  fVar11 = AP_F4((this->m_Matrix).col[2])[3];
  fVar1 = AP_F4((rhs__p->m_Matrix).col[1])[1];
  fVar2 = AP_F4((rhs__p->m_Matrix).col[1])[2];
  fVar3 = AP_F4((rhs__p->m_Matrix).col[1])[3];
  AP_F4((this->m_Matrix).col[1])[0] = fVar4 + AP_F4((rhs__p->m_Matrix).col[1])[0];
  AP_F4((this->m_Matrix).col[1])[1] = fVar5 + fVar1;
  AP_F4((this->m_Matrix).col[1])[2] = fVar6 + fVar2;
  AP_F4((this->m_Matrix).col[1])[3] = fVar7 + fVar3;
  fVar1 = AP_F4((rhs__p->m_Matrix).col[2])[1];
  fVar2 = AP_F4((rhs__p->m_Matrix).col[2])[2];
  fVar3 = AP_F4((rhs__p->m_Matrix).col[2])[3];
  AP_F4((this->m_Matrix).col[2])[0] = fVar8 + AP_F4((rhs__p->m_Matrix).col[2])[0];
  AP_F4((this->m_Matrix).col[2])[1] = fVar9 + fVar1;
  AP_F4((this->m_Matrix).col[2])[2] = fVar10 + fVar2;
  AP_F4((this->m_Matrix).col[2])[3] = fVar11 + fVar3;
  return *(this);
}

// 0x3b5460 MAm4::rotationIsOrthonormal
bool MAm4::rotationIsOrthonormal(MAreal tolerance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 tmpVec;
	// MAreal tolerance;
	// MAreal result;
	// struct MAv3 dummy;
  float fVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  fVar8 = AP_F4((this->m_Matrix).col[0])[0];
  fVar9 = AP_F4((this->m_Matrix).col[0])[1];
  fVar10 = AP_F4((this->m_Matrix).col[0])[2];
  fVar11 = AP_F4((this->m_Matrix).col[2])[0];
  fVar12 = AP_F4((this->m_Matrix).col[2])[1];
  fVar13 = AP_F4((this->m_Matrix).col[2])[2];
  fVar5 = AP_F4((this->m_Matrix).col[1])[0];
  fVar6 = AP_F4((this->m_Matrix).col[1])[1];
  fVar7 = AP_F4((this->m_Matrix).col[1])[2];
  fVar1 = ((fVar9 + 0.0f) * (fVar7 + 0.0f) - (fVar6 + 0.0f) * (fVar10 + 0.0f)) - (fVar11 + 0.0f);
  fVar2 = ((fVar10 + 0.0f) * (fVar5 + 0.0f) - (fVar7 + 0.0f) * (fVar8 + 0.0f)) - (fVar12 + 0.0f);
  fVar3 = ((fVar8 + 0.0f) * (fVar6 + 0.0f) - (fVar5 + 0.0f) * (fVar9 + 0.0f)) - (fVar13 + 0.0f);
  bVar4 = false;
  if (fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3 < tolerance * tolerance) {
    bVar4 = false;
    if (((ABS((fVar8 * fVar8 + fVar5 * fVar5 + fVar11 * fVar11 + 0.0f) - 1.0f) < tolerance) && (ABS((fVar9 * fVar9 + fVar6 * fVar6 + fVar12 * fVar12 + 0.0f) - 1.0f) < tolerance)) && (ABS((fVar10 * fVar10 + fVar7 * fVar7 + fVar13 * fVar13 + 0.0f) - 1.0f) < tolerance)) {
      bVar4 = true;
    }
  }
  return bVar4;
}

// 0x3b7740 MAm4::approxEqual
bool MAm4::approxEqual(struct MAm4 &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64_t result64;
	// uint128_t resultI;
	const float eps = vu0_from_bits(0x36a7c5acu);
	for (int c = 0; c < 4; c++) {
		const float *a = AP_F4(this->m_Matrix.col[c]);
		const float *b = AP_F4(rhs.m_Matrix.col[c]);
		for (int l = 0; l < 4; l++) {
			float sum = vu0_add(a[l], b[l]);
			sum = vu0_from_bits(vu0_bits(sum) & 0x7fffffffu);
			if (!(sum > 1.0f)) sum = 1.0f;          // vmaxw with vf0.w = 1.0
			float diff = vu0_sub(a[l], b[l]);
			diff = vu0_from_bits(vu0_bits(diff) & 0x7fffffffu);
			float r = vu0_sub(diff, vu0_mul(sum, eps));
			if (!(vu0_bits(r) & 0x80000000u)) return false;   // ppac5 keeps the sign bit of each lane
		}
	}
	return true;
}

// 0x3b7f70 MAm4::operator+=
struct MAm4 &MAm4::operator+=(MAm4ref rhs) {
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
  
  fVar8 = AP_F4((rhs.m_Matrix).col[0])[1];
  fVar9 = AP_F4((rhs.m_Matrix).col[0])[2];
  fVar10 = AP_F4((rhs.m_Matrix).col[0])[3];
  fVar1 = AP_F4((this->m_Matrix).col[0])[1];
  fVar2 = AP_F4((this->m_Matrix).col[0])[2];
  fVar3 = AP_F4((this->m_Matrix).col[0])[3];
  fVar4 = AP_F4((this->m_Matrix).col[1])[0];
  fVar5 = AP_F4((this->m_Matrix).col[1])[1];
  fVar6 = AP_F4((this->m_Matrix).col[1])[2];
  fVar7 = AP_F4((this->m_Matrix).col[1])[3];
  AP_F4((this->m_Matrix).col[0])[0] = AP_F4((this->m_Matrix).col[0])[0] + AP_F4((rhs.m_Matrix).col[0])[0];
  AP_F4((this->m_Matrix).col[0])[1] = fVar1 + fVar8;
  AP_F4((this->m_Matrix).col[0])[2] = fVar2 + fVar9;
  AP_F4((this->m_Matrix).col[0])[3] = fVar3 + fVar10;
  fVar8 = AP_F4((this->m_Matrix).col[2])[0];
  fVar9 = AP_F4((this->m_Matrix).col[2])[1];
  fVar10 = AP_F4((this->m_Matrix).col[2])[2];
  fVar11 = AP_F4((this->m_Matrix).col[2])[3];
  fVar12 = AP_F4((this->m_Matrix).col[3])[0];
  fVar13 = AP_F4((this->m_Matrix).col[3])[1];
  fVar14 = AP_F4((this->m_Matrix).col[3])[2];
  fVar15 = AP_F4((this->m_Matrix).col[3])[3];
  fVar1 = AP_F4((rhs.m_Matrix).col[1])[1];
  fVar2 = AP_F4((rhs.m_Matrix).col[1])[2];
  fVar3 = AP_F4((rhs.m_Matrix).col[1])[3];
  AP_F4((this->m_Matrix).col[1])[0] = fVar4 + AP_F4((rhs.m_Matrix).col[1])[0];
  AP_F4((this->m_Matrix).col[1])[1] = fVar5 + fVar1;
  AP_F4((this->m_Matrix).col[1])[2] = fVar6 + fVar2;
  AP_F4((this->m_Matrix).col[1])[3] = fVar7 + fVar3;
  fVar1 = AP_F4((rhs.m_Matrix).col[2])[1];
  fVar2 = AP_F4((rhs.m_Matrix).col[2])[2];
  fVar3 = AP_F4((rhs.m_Matrix).col[2])[3];
  AP_F4((this->m_Matrix).col[2])[0] = fVar8 + AP_F4((rhs.m_Matrix).col[2])[0];
  AP_F4((this->m_Matrix).col[2])[1] = fVar9 + fVar1;
  AP_F4((this->m_Matrix).col[2])[2] = fVar10 + fVar2;
  AP_F4((this->m_Matrix).col[2])[3] = fVar11 + fVar3;
  fVar1 = AP_F4((rhs.m_Matrix).col[3])[1];
  fVar2 = AP_F4((rhs.m_Matrix).col[3])[2];
  fVar3 = AP_F4((rhs.m_Matrix).col[3])[3];
  AP_F4((this->m_Matrix).col[3])[0] = fVar12 + AP_F4((rhs.m_Matrix).col[3])[0];
  AP_F4((this->m_Matrix).col[3])[1] = fVar13 + fVar1;
  AP_F4((this->m_Matrix).col[3])[2] = fVar14 + fVar2;
  AP_F4((this->m_Matrix).col[3])[3] = fVar15 + fVar3;
  return *(this);
}

