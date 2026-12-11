// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Maths/PS2/maquaternions.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/PS2/maquaternions.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// 0x38bf00 MAv3::rotate
struct MAv3 MAv3::rotate(struct MAq &q) {
	auto *q__p = &q;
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
  MAv3 MVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
  fVar5 = AP_F4(this->m_Vector)[0] * 1.0f;
  fVar6 = AP_F4(this->m_Vector)[1] * 1.0f;
  fVar7 = AP_F4(this->m_Vector)[2] * 1.0f;
  fVar12 = AP_F4(q__p->m_Quaternion)[0];
  fVar13 = AP_F4(q__p->m_Quaternion)[1];
  fVar14 = AP_F4(q__p->m_Quaternion)[2];
  fVar15 = AP_F4(q__p->m_Quaternion)[3];
  fVar8 = 0.0f - fVar12;
  fVar9 = 0.0f - fVar13;
  fVar10 = 0.0f - fVar14;
  fVar4 = fVar15 * 1.0f;
  fVar1 = fVar5 * fVar15 + fVar12 * 0.0f + (fVar13 * fVar7 - fVar6 * fVar14);
  fVar2 = fVar6 * fVar15 + fVar13 * 0.0f + (fVar14 * fVar5 - fVar7 * fVar12);
  fVar3 = fVar7 * fVar15 + fVar14 * 0.0f + (fVar12 * fVar6 - fVar5 * fVar13);
  fVar5 = fVar15 * 0.0f - (fVar12 * fVar5 + fVar13 * fVar6 + fVar14 * fVar7) * 1.0f;
  AP_F4(MVar11.m_Vector)[0] = fVar8 * fVar5 + fVar1 * fVar4 + (fVar2 * fVar10 - fVar9 * fVar3);
  AP_F4(MVar11.m_Vector)[1] = fVar9 * fVar5 + fVar2 * fVar4 + (fVar3 * fVar8 - fVar10 * fVar1);
  AP_F4(MVar11.m_Vector)[2] = fVar10 * fVar5 + fVar3 * fVar4 + (fVar1 * fVar9 - fVar8 * fVar2);
  AP_F4(MVar11.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv3>(MVar11.m_Vector);
}

// EE FPU div.s / rsqrt.s (no Inf on the PS2: x/0 gives +-max; rsqrt takes sqrt of |ft|). PS2 FPU otherwise
// truncates where the PC rounds: within the tester's tolerance.
static inline float slerp_ee_div(float fs, float ft) {
	if (ft == 0.0f) {
		return vu0_from_bits(((vu0_bits(fs) ^ vu0_bits(ft)) & 0x80000000u) | 0x7f7fffffu);
	}
	return fs / ft;
}
static inline float slerp_ee_rsqrt(float fs, float ft) {
	float a = __builtin_fabsf(ft);
	if (a == 0.0f) {
		return vu0_from_bits((vu0_bits(fs) & 0x80000000u) | 0x7f7fffffu);
	}
	return fs / __builtin_sqrtf(a);
}

// 0x38bfa0 MAq::slerp
struct MAq MAq::slerp(struct MAq &end, MAreal t) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq to1;
	// struct MAq result;
	// MAreal omega;
	// MAreal cosom;
	// MAreal sinom;
	// MAreal scale0;
	// MAreal scale1;
	// MAreal dummy;
	// MAreal &out1;
	// MAreal &out2;
	// MAreal &out3;
	// MAreal &out4;
	// MAreal in1;
	// long128 vec1;
	// long128 dummyVec;
	// long128 result;
	// MAreal t;
	// MAreal result;
	float from[4], to[4], res[4];
	memcpy(from, &this->m_Quaternion, 16);
	if (t < vu0_from_bits(0x3727c5acu)) {          // 1e-5
		return *this;
	}
	if (vu0_from_bits(0x3f7fff58u) < t) {          // 0.99999
		return end;
	}
	memcpy(to, &end.m_Quaternion, 16);
	// cosom = dot(this, end): vmul then vaddy/vaddz/vaddw into x
	float cosom = vu0_mul(from[0], to[0]);
	cosom = vu0_add(cosom, vu0_mul(from[1], to[1]));
	cosom = vu0_add(cosom, vu0_mul(from[2], to[2]));
	cosom = vu0_add(cosom, vu0_mul(from[3], to[3]));
	float to1[4] = {to[0], to[1], to[2], to[3]};
	if (cosom < 0.0f) {
		// vsub.xyzw vf4, vf0, vf4 (vf0 = {0,0,0,1}); then vsub.w vf4, vf4, vf0
		to1[0] = vu0_sub(0.0f, to1[0]);
		to1[1] = vu0_sub(0.0f, to1[1]);
		to1[2] = vu0_sub(0.0f, to1[2]);
		to1[3] = vu0_sub(vu0_sub(1.0f, to1[3]), 1.0f);
		cosom = -cosom;
	}
	float scale;
	if (cosom < vu0_from_bits(0x3f733333u)) {      // 0.95: real slerp
		float x = 1.0f - cosom;
		float omega = x * vu0_from_bits(0x3c7761a1u);
		omega = omega + vu0_from_bits(0xbbb4c341u);
		omega = x * omega;
		omega = omega + vu0_from_bits(0x3d433118u);
		omega = x * omega;
		omega = omega + vu0_from_bits(0x3e27d82eu);
		omega = x * omega;
		omega = omega + vu0_from_bits(0x400004c7u);
		omega = x * omega;
		omega = omega + vu0_from_bits(0xb6f2993au);
		omega = slerp_ee_rsqrt(omega, x + x);    // rsqrt.s: omega / sqrt(2 * (1 - cosom))
		float vf21[4];
		vf21[0] = omega;
		vf21[1] = vu0_add(0.0f, (1.0f - t) * omega);
		vf21[2] = vu0_add(0.0f, t * omega);
		vf21[3] = vu0_mul(1.0f, 0.0f);
		vu0_micro_sin4(vf21);                     // ctc2 2, $vi27; vcallmsr $vi27
		float sinom = vf21[0], scale0 = vf21[1], scale1 = vf21[2];
		scale = slerp_ee_div(1.0f, sinom);
		for (int i = 0; i < 4; i++) {
			res[i] = vu0_add(vu0_mul(from[i], scale0), vu0_mul(to1[i], scale1));
		}
	} else {
		// linear: ACC = to1*t - from*t + from*1, then normalise
		for (int i = 0; i < 4; i++) {
			float acc = vu0_mul(to1[i], t);
			acc = vu0_sub(acc, vu0_mul(from[i], t));
			res[i] = vu0_add(acc, vu0_mul(from[i], 1.0f));
		}
		float len2 = vu0_mul(res[0], res[0]);
		len2 = vu0_add(len2, vu0_mul(res[1], res[1]));
		len2 = vu0_add(len2, vu0_mul(res[2], res[2]));
		len2 = vu0_add(len2, vu0_mul(res[3], res[3]));
		scale = slerp_ee_rsqrt(1.0f, len2);
	}
	struct MAq result;
	for (int i = 0; i < 4; i++) res[i] = vu0_mul(res[i], scale);
	memcpy(&result.m_Quaternion, res, 16);
	return result;
}

// 0x3b5580 MAv4::rotate
struct MAv4 MAv4::rotate(struct MAq &q) {
	auto *q__p = &q;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAv4 MVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
  fVar13 = AP_F4(this->m_Vector)[0];
  fVar14 = AP_F4(this->m_Vector)[1];
  fVar15 = AP_F4(this->m_Vector)[2];
  fVar9 = AP_F4(q__p->m_Quaternion)[0];
  fVar10 = AP_F4(q__p->m_Quaternion)[1];
  fVar11 = AP_F4(q__p->m_Quaternion)[2];
  fVar12 = AP_F4(q__p->m_Quaternion)[3];
  fVar5 = 0.0f - fVar9;
  fVar6 = 0.0f - fVar10;
  fVar7 = 0.0f - fVar11;
  fVar4 = fVar12 * 1.0f;
  fVar1 = fVar13 * fVar12 + fVar9 * 0.0f + (fVar10 * fVar15 - fVar14 * fVar11);
  fVar2 = fVar14 * fVar12 + fVar10 * 0.0f + (fVar11 * fVar13 - fVar15 * fVar9);
  fVar3 = fVar15 * fVar12 + fVar11 * 0.0f + (fVar9 * fVar14 - fVar13 * fVar10);
  fVar9 = fVar12 * 0.0f - (fVar9 * fVar13 + fVar10 * fVar14 + fVar11 * fVar15) * 1.0f;
  AP_F4(MVar8.m_Vector)[0] = fVar5 * fVar9 + fVar1 * fVar4 + (fVar2 * fVar7 - fVar6 * fVar3);
  AP_F4(MVar8.m_Vector)[1] = fVar6 * fVar9 + fVar2 * fVar4 + (fVar3 * fVar5 - fVar7 * fVar1);
  AP_F4(MVar8.m_Vector)[2] = fVar7 * fVar9 + fVar3 * fVar4 + (fVar1 * fVar6 - fVar5 * fVar2);
  AP_F4(MVar8.m_Vector)[3] = AP_F4(this->m_Vector)[3] * 1.0f;
  return AP_VEC<MAv4>(MVar8.m_Vector);
}

