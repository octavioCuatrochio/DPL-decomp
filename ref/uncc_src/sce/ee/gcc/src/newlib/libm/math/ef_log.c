// STATUS: NOT STARTED

#include "ef_log.h"

static float ln2_hi = 0.693138123f;
static float ln2_lo = 9.05800061e-06f;
static float two25 = 33554432.f;
static float Lg1 = 0.666666687f;
static float Lg2 = 0.4f;
static float Lg3 = 0.285714298f;
static float Lg4 = 0.222221985f;
static float Lg5 = 0.181835726f;
static float Lg6 = 0.153138384f;
static float Lg7 = 0.147981986f;
static float zero = 0.f;

float __ieee754_logf(float x) {
	float hfsq;
	float f;
	float s;
	float z;
	float R;
	float w;
	float t1;
	float t2;
	float dk;
	__int32_t k;
	__int32_t ix;
	__int32_t i;
	__int32_t j;
}
