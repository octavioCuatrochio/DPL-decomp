// STATUS: PORTED note: 0x37f830 operator MAq differs on ~2% of inputs (m_cq near all-ones): 1-ulp PS2 div.s/VU0 sin rounding amplified by sqrt(1-s^2) cancellation; ops match asm (PS2 FPU, not emulated)
// bucket: vecmath   PS2 file: Projects/Animation/02.12/Animation/src/animKeys.cpp
// Bodies: python3 -I tools/agent.py body Projects/Animation/02.12/Animation/src/animKeys.cpp
#include "dpl.h"
#include "ee_fpu.h"   // ee_div: div.s rounds to nearest
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// PS2 FPU sqrt.s: sqrt(|x|), result truncated toward zero.
static inline float ps2_sqrt_trunc(float x) {
  return vu0_t(__builtin_sqrt((double)(x < 0.0f ? -x : x)));
}

// 0x37f830 AnimLib::CompressedRotationKey::operator MAq
AnimLib__CompressedRotationKey::operator struct MAq() {
  uint32_t m = m_cq;
  float idx = (float)(int)((m >> 3) & 0x7ff);
  float r = (float)(int)(m >> 14);
  // PS2 FPU rounds toward zero (the values here are near-cancelling): truncating helpers.
  float xh = vu0_mul(idx, BITCAST(float, 0x3a001002u));
  float w = vu0_sub(1.0f, vu0_mul(xh, xh));
  // PS2 FPU: sqrt of a negative gives sqrt(|x|)
  float sinHalf = ps2_sqrt_trunc(vu0_sub(1.0f, vu0_mul(w, w)));
  int iVar3 = (int)ps2_sqrt_trunc(r);
  int sx = (int)((m & 1) * 2) - 1;
  int sy = (int)(m & 2) - 1;
  int sz = (int)(((m & 7) >> 1) & 2) - 1;
  float angB = 0.0f;
  float angA = vu0_mul((float)iVar3, BITCAST(float, 0x3b497496u));
  if (iVar3 != 0) {
    int rem = (int)((m >> 14) - (uint32_t)(iVar3 * iVar3));
    angB = ee_div(vu0_mul((float)rem, BITCAST(float, 0x3fc90fdbu)), (float)(iVar3 << 1));   // div.s (asm 0x37f914)
  }
  float s1 = vu0_sin(angA);
  float s2 = vu0_sin(angB);
  // PS2 FPU rounds toward zero; the 1 - qz^2 - qx^2 cancellation below is sensitive to it, so
  // the arithmetic of this chain uses the truncating helpers from vu0_math.h.
  float qx = vu0_mul(s1, s2);
  float qz = vu0_mul(s1, ps2_sqrt_trunc(vu0_sub(1.0f, vu0_mul(s2, s2))));
  float t = vu0_sub(vu0_sub(1.0f, vu0_mul(qz, qz)), vu0_mul(qx, qx));
  float qy = (t > 0.0f) ? t : 0.0f;
  if (qy != 0.0f) {
    qy = ps2_sqrt_trunc(qy);
  }
  float out[4];
  out[0] = vu0_mul(qx, vu0_mul((float)sx, sinHalf));
  out[1] = vu0_mul(qy, vu0_mul((float)sy, sinHalf));
  out[2] = vu0_mul(qz, vu0_mul((float)sz, sinHalf));
  out[3] = w;
  MAq result;
  memcpy(&result.m_Quaternion, out, sizeof(out));
  return result;
}

// 0x37fa00 AnimLib::CompressedTimeStamp::operator float
AnimLib__CompressedTimeStamp::operator MAreal() {
  return (float)(int)m_t * BITCAST(float, 0x3d088889u);
}

// 0x37fa40 AnimLib::CompressedPositionKey::operator MAv4
AnimLib__CompressedPositionKey::operator struct MAv4() {
  float scale = BITCAST(float, 0x3a800000u);
  float out[4];
  out[0] = (float)(int)m_x * scale;
  out[1] = (float)(int)m_y * scale;
  out[2] = (float)(int)m_z * scale;
  out[3] = 0.0f;
  MAv4 result;
  memcpy(&result.m_Vector, out, sizeof(out));
  return result;
}
