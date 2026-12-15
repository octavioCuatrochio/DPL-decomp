// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Maths/AdditionalMaths.cpp
// Bodies: python3 -I tools/agent.py body Projects/Maths/AdditionalMaths.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"


// VU0 vrsqrt: Q = 1 / sqrt(x); the PS2 takes sqrt(|x|)
static inline float vu_rsqrt(float x) { return 1.0f / sqrtf(fabsf(x)); }

// 0x2c85f0 CreateLookAtMatrix
struct MAm4 CreateLookAtMatrix(MAv4ref from, MAv4ref to, MAv4ref normal) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 result;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  fVar3 = AP_F4(from.m_Vector)[0] - AP_F4(to.m_Vector)[0];
  fVar4 = AP_F4(from.m_Vector)[1] - AP_F4(to.m_Vector)[1];
  fVar5 = AP_F4(from.m_Vector)[2] - AP_F4(to.m_Vector)[2];
  fVar6 = AP_F4(from.m_Vector)[3] - AP_F4(to.m_Vector)[3];
  (__return_storage_ptr__->m_Matrix).col[3] = from.m_Vector;
  fVar7 = vu0_rsqrt(1.0f, fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);   // vrsqrt: |x|=0 gives max, not inf
  fVar3 = fVar3 * fVar7;
  fVar4 = fVar4 * fVar7;
  fVar5 = fVar5 * fVar7;
  fVar8 = AP_F4(normal.m_Vector)[1] * fVar5 - fVar4 * AP_F4(normal.m_Vector)[2];
  fVar1 = AP_F4(normal.m_Vector)[2] * fVar3 - fVar5 * AP_F4(normal.m_Vector)[0];
  fVar2 = AP_F4(normal.m_Vector)[0] * fVar4 - fVar3 * AP_F4(normal.m_Vector)[1];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], fVar3, fVar4, fVar5, fVar6 * fVar7);
  fVar7 = vu0_rsqrt(1.0f, fVar8 * fVar8 + fVar1 * fVar1 + fVar2 * fVar2 + 0.0f);   // vrsqrt: |x|=0 gives max, not inf
  fVar8 = fVar8 * fVar7;
  fVar1 = fVar1 * fVar7;
  fVar2 = fVar2 * fVar7;
  fVar6 = fVar4 * fVar2 - fVar1 * fVar5;
  fVar5 = fVar5 * fVar8 - fVar2 * fVar3;
  fVar3 = fVar3 * fVar1 - fVar8 * fVar4;
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], fVar8, fVar1, fVar2, fVar7 * 0.0f);
  fVar8 = vu0_rsqrt(1.0f, fVar6 * fVar6 + fVar5 * fVar5 + fVar3 * fVar3 + 0.0f);   // vrsqrt: |x|=0 gives max, not inf
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], fVar6 * fVar8, fVar5 * fVar8, fVar3 * fVar8, fVar8 * 0.0f);
  return __ret;
}

// 0x2c86b8 Reorthonormalise
void Reorthonormalise(struct MAm4 &mat, int nPrimaryAxis, int nSecondaryAxis) {
	int nTertiaryAxis = (3 - nSecondaryAxis) - nPrimaryAxis;
	float *P = AP_F4(mat.m_Matrix.col[nPrimaryAxis]);
	float *T = AP_F4(mat.m_Matrix.col[nTertiaryAxis]);
	float *S = AP_F4(mat.m_Matrix.col[nSecondaryAxis]);
	float px = P[0], py = P[1], pz = P[2], pw = P[3];
	float q = vu_rsqrt(px * px + py * py + pz * pz + pw * pw);
	P[0] = px * q;
	P[1] = py * q;
	P[2] = pz * q;
	P[3] = pw * q;
	// tertiary = col[(t+1)%3] x col[(t+2)%3], normalised, w = 0
	float *c1 = AP_F4(mat.m_Matrix.col[(nTertiaryAxis + 1) % 3]);
	float *c2 = AP_F4(mat.m_Matrix.col[(nTertiaryAxis + 2) % 3]);
	float cx = c1[1] * c2[2] - c2[1] * c1[2];
	float cy = c1[2] * c2[0] - c2[2] * c1[0];
	float cz = c1[0] * c2[1] - c2[0] * c1[1];
	q = vu_rsqrt(cx * cx + cy * cy + cz * cz + 0.0f * 0.0f);
	T[0] = cx * q;
	T[1] = cy * q;
	T[2] = cz * q;
	T[3] = 0.0f * q;
	// secondary = col[(s+1)%3] x col[(s+2)%3], w = 0
	float *d1 = AP_F4(mat.m_Matrix.col[(nSecondaryAxis + 1) % 3]);
	float *d2 = AP_F4(mat.m_Matrix.col[(nSecondaryAxis + 2) % 3]);
	float sx = d1[1] * d2[2] - d2[1] * d1[2];
	float sy = d1[2] * d2[0] - d2[2] * d1[0];
	float sz = d1[0] * d2[1] - d2[0] * d1[1];
	S[0] = sx;
	S[1] = sy;
	S[2] = sz;
	S[3] = 0.0f;
}

// 0x2c87c0 Reorthonormalise
void Reorthonormalise(struct MAm3 &mat, int nPrimaryAxis, int nSecondaryAxis) {
	// locals in the PS2 build (incl. inlined callees):
	// int nTertiaryAxis;
	// MAint colIndex;
	int nTertiaryAxis = (3 - nSecondaryAxis) - nPrimaryAxis;
	float *P = AP_F4(mat.m_Matrix.col[nPrimaryAxis]);
	float *T = AP_F4(mat.m_Matrix.col[nTertiaryAxis]);
	float *S = AP_F4(mat.m_Matrix.col[nSecondaryAxis]);
	float px = P[0], py = P[1], pz = P[2], pw = P[3];
	float q = vu_rsqrt(px * px + py * py + pz * pz);
	P[0] = px * q;
	P[1] = py * q;
	P[2] = pz * q;
	P[3] = pw * q;
	float *c1 = AP_F4(mat.m_Matrix.col[(nTertiaryAxis + 1) % 3]);
	float *c2 = AP_F4(mat.m_Matrix.col[(nTertiaryAxis + 2) % 3]);
	float cx = c1[1] * c2[2] - c2[1] * c1[2];
	float cy = c1[2] * c2[0] - c2[2] * c1[0];
	float cz = c1[0] * c2[1] - c2[0] * c1[1];
	float cw = c1[3];
	q = vu_rsqrt(cx * cx + cy * cy + cz * cz);
	T[0] = cx * q;
	T[1] = cy * q;
	T[2] = cz * q;
	T[3] = cw * q;
	float *d1 = AP_F4(mat.m_Matrix.col[(nSecondaryAxis + 1) % 3]);
	float *d2 = AP_F4(mat.m_Matrix.col[(nSecondaryAxis + 2) % 3]);
	float sx = d1[1] * d2[2] - d2[1] * d1[2];
	float sy = d1[2] * d2[0] - d2[2] * d1[0];
	float sz = d1[0] * d2[1] - d2[0] * d1[1];
	float sw = d1[3];
	S[0] = sx;
	S[1] = sy;
	S[2] = sz;
	S[3] = sw;
}

// 0x2c88b0 LinearInterpolate
struct MAm4 LinearInterpolate(struct MAm4 &from, struct MAm4 &to, MAreal ratio, int nPrimaryAxis, int nSecondaryAxis) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Result;
	// MAreal t;
	// MAint dummy;
	struct MAm4 __ret;
	MAm4 m4Result;
	memset(&m4Result, 0, sizeof m4Result);
	if (from.approxEqual(to)) {
		__ret = from;
		return __ret;
	}
	float *fp = AP_F4(from.m_Matrix.col[nPrimaryAxis]);
	float *tp = AP_F4(to.m_Matrix.col[nPrimaryAxis]);
	float *fs = AP_F4(from.m_Matrix.col[nSecondaryAxis]);
	float *ts = AP_F4(to.m_Matrix.col[nSecondaryAxis]);
	float *rp = AP_F4(m4Result.m_Matrix.col[nPrimaryAxis]);
	for (int k = 0; k < 4; k++) rp[k] = (fp[k] * 1.0f - fp[k] * ratio) + tp[k] * ratio;
	float *rs = AP_F4(m4Result.m_Matrix.col[nSecondaryAxis]);
	for (int k = 0; k < 4; k++) rs[k] = (fs[k] * 1.0f - fs[k] * ratio) + ts[k] * ratio;
	float *f3 = AP_F4(from.m_Matrix.col[3]);
	float *t3 = AP_F4(to.m_Matrix.col[3]);
	float *r3 = AP_F4(m4Result.m_Matrix.col[3]);
	for (int k = 0; k < 4; k++) r3[k] = (f3[k] * 1.0f - f3[k] * ratio) + t3[k] * ratio;
	Reorthonormalise(m4Result, nPrimaryAxis, nSecondaryAxis);
	__ret = m4Result;
	return __ret;
}

// 0x2c89e8 DecompressQuat32
struct MAq DecompressQuat32(uint32_t compressed_orientation) {
	// locals in the PS2 build (incl. inlined callees):
	// int largest1;
	// int largest2;
	// struct MAq orientation;
	// int shift;
	// float sq_sum;
	// MAint i;
	// int i;
	MAq orientation;
	float *q = AP_F4(orientation.m_Quaternion);
	uint32_t largest1 = compressed_orientation >> 0x1c & 3;
	uint32_t largest2 = compressed_orientation >> 0x1e;
	float v = (float)(int)((compressed_orientation >> 0x12 & 0x3ff) - 0x1ff) * 0.0013824166f;
	float sq_sum = v * v;
	q[largest1] = v;
	int shift = 9;
	for (uint32_t i = 0; i < 4; i++) {
		if (i != largest2 && i != largest1) {
			uint32_t bits = compressed_orientation >> shift;
			shift = 0;
			float f = (float)(int)((bits & 0x1ff) - 0xff) * 0.0022596873f;
			q[i] = f;
			sq_sum = sq_sum + f * f;
		}
	}
	// PS2 FPU: sqrt of a negative gives sqrt(|x|)
	q[largest2] = sqrtf(fabsf(1.0f - sq_sum));
	return orientation;
}

// 0x2c8ac8 DecompressNormal16_1
struct MAv4 DecompressNormal16_1(uint16_t packed_normal) {
	// locals in the PS2 build (incl. inlined callees):
	// int sign_bits;
	// int index;
	// int iy;
	// int ixz;
	// float xz_scale;
	// float x;
	// float y;
	// float z;
	// float xz_ratio;
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  fVar8 = 1.0f;
  fVar3 = floorf(SQRT((float)((int)packed_normal & 0x1fffU)));
  iVar2 = (int)(fVar3);
  fVar3 = (float)iVar2 * 0.011235955f;
  if (iVar2 == 0) {
    fVar3 = 0.0f;
    fVar7 = 1.0f;
    fVar6 = 0.0f;
  }
  else {
    fVar7 = 1.0f - fVar3;
    fVar4 = (float)(int)(((int)packed_normal & 0x1fffU) - iVar2 * iVar2) / (float)(iVar2 << 1);
    fVar6 = fVar4 * fVar3;
    fVar3 = (1.0f - fVar4) * fVar3;
  }
  fVar5 = (float)((int)(uint)((ushort)packed_normal >> 0xd) >> 1 & 1);
  fVar4 = (float)((ushort)packed_normal >> 0xd & 1);
  fVar3 = (((float)((ushort)packed_normal >> 0xf) + (float)((ushort)packed_normal >> 0xf)) - 1.0f) *
          fVar3;
  fVar7 = ((fVar5 + fVar5) - 1.0f) * fVar7;
  fVar6 = ((fVar4 + fVar4) - 1.0f) * fVar6;
  fVar8 = fVar8 / SQRT(fVar3 * fVar3 + fVar7 * fVar7 + fVar6 * fVar6);
  AP_F4(MVar1.m_Vector)[0] = fVar3 * fVar8;
  AP_F4(MVar1.m_Vector)[1] = fVar7 * fVar8;
  AP_F4(MVar1.m_Vector)[2] = fVar6 * fVar8;
  AP_F4(MVar1.m_Vector)[3] = fVar8 * 0.0f;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x2c8c40 LinearInterpolate
MAreal LinearInterpolate(MAreal lhs, MAreal rhs, MAreal t) {
                    /* end of inlined section */
  return lhs * (1.0f - t) + rhs * t;
}

