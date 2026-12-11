// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Maths/mapolynomials.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/mapolynomials.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// Inlined cube-root approximation (bit trick + 2 Newton-like steps), as compiled on the PS2.
static float maCubicCbrtApprox(float x) {
  float r = x;
  bool neg = x < 0.0f;
  if (neg) {
    r = -r;
  }
  if (r == 0.0f) {
    return r;
  }
  uint32_t bits;
  memcpy(&bits, &r, 4);
  uint32_t g = (bits + 0x7f000000u) / 3u;
  float third = BITCAST(float, 0x3eaaaaabu);
  float twoThirds = BITCAST(float, 0x3f2aaaabu);
  float t = r * third;
  float f;
  memcpy(&f, &g, 4);
  f = (t / (f * f)) + f * twoThirds;
  float res = (t / (f * f)) + f * twoThirds;
  if (neg) {
    res = -res;
  }
  return res;
}

// 0x39e6d8 maSolveCubic
MAint maSolveCubic(struct MAcubic *eqn) {
  float third = BITCAST(float, 0x3eaaaaabu);
  float b = eqn->b / eqn->a;
  float c = eqn->c / eqn->a;
  float d = eqn->d / eqn->a;
  float bb = b * b;
  float p = c * third - bb * BITCAST(float, 0x3de38e39u);
  float q = (c * b - d * 3.0f) * BITCAST(float, 0x3e2aaaabu) - (bb * b) * BITCAST(float, 0x3d17b426u);
  float disc = p * p * p + q * q;
  if (!(0.0f <= disc)) {
    float mag = SQRT(ABS(disc));
    float negmag = -mag;
    float cb = maCubicCbrtApprox(SQRT(mag * mag + q * q));
    float theta = atan2f(mag, q) * third;
    float s1re = cb * vu0_cos(theta);
    float s1im = cb * vu0_sin(theta);
    float theta2 = atan2f(negmag, q) * third;
    float s2re = cb * vu0_cos(theta2);
    float s2im = cb * vu0_sin(theta2);
    float sum = s1re + s2re;
    float shift = b * third;
    eqn->nroots = 3;
    eqn->roots[0] = sum - shift;
    float mid = sum * -0.5f - shift;
    float off = ((s2im - s1im) * SQRT(3.0f)) * 0.5f;
    eqn->roots[2] = mid - off;
    eqn->roots[1] = mid + off;
  } else {
    float sq = SQRT(disc);
    float u = ABS(q + sq);
    float v = ABS(q - sq);
    float lim = BITCAST(float, 0x3727c5acu);
    if (lim < u) {
      u = maCubicCbrtApprox(u);
      if (u < 0.0f) u = -u;
    } else {
      u = 0.0f;
    }
    if (lim < v) {
      v = maCubicCbrtApprox(v);
      if (v < 0.0f) v = -v;
    } else {
      v = 0.0f;
    }
    eqn->nroots = 1;
    eqn->roots[0] = (u + v) - b * third;
  }
  return 0;
}

// 0x3b97f8 maSolveQuad
MAint maSolveQuad(struct MAquadratic *eqn) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal discriminant;
	// struct MAquadratic *quad_t;
  float fVar1;
  float fVar2;
  
  fVar2 = eqn->b;
  fVar1 = fVar2 * fVar2 - eqn->a * eqn->c * 4.0f;
  if (0.0f <= fVar1) {
    fVar1 = SQRT(fVar1);
    if (fVar2 < 0.0f) {
      fVar2 = fVar2 - fVar1;
    }
    else {
      fVar2 = fVar2 + fVar1;
    }
    eqn->nroots = 2;
    eqn->roots[0] = (fVar2 * -0.5f) / eqn->a;
    eqn->roots[1] = eqn->c / (fVar2 * -0.5f);
    return 0;
  }
  eqn->nroots = 0;
  return 1;
}

