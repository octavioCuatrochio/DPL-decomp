// STATUS: PORTED untested: 0x2bce68(PS2 spins forever on the VIF0 CHCR busy bit: the emulator register file never clears it) | 0x2bce68 asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Maths/maMath.cpp
// Bodies: python3 -I tools/agent.py body Projects/Maths/maMath.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include "ps2_hw.h"
#include "ps2_data.h"
#include <math.h>
#include "vu0_math.h"
#include <string.h>

// 0x2bce68 maLoadVu0MicroCode
void maLoadVu0MicroCode() {
	SemaParam sema;
	sema.initCount = 0;
	sema.maxCount = 1;
	CreateSema(&sema);
	// cfc2 $8,$vi0 / ctc2 $8,$vi27: VU0 integer register copy (no PC state)
	// 2^(i/128) table in the .x lane of each quadword
	for (unsigned int i = 0; i < 0x80; i++) {
		mathsTable[i * 4] = (float)pow(2.0, (double)((float)i * 0.0078125f));
	}
	for (unsigned int i = 0; i < 0x20; i++) {
		const float step = 0.19634955f; // 0x3e490fdb = pi/16
		mathsTable[i * 4 + 1] = cosf((float)i * step) * step;
		mathsTable[i * 4 + 2] = sinf((float)i * step);
		mathsTable[i * 4 + 0x81] = cosf((float)i * step) * 0.0012616487f; // 0x3aa55de8
		mathsTable[i * 4 + 0x82] = sinf((float)i * step) * 0.019276572f; // 0x3c9de9e7
	}
	FlushCache(0);
	// VIF0 DMA: send the VU0 microcode chain (PS2 address 0x3da690, no symbol)
	dpl_hw_w32(0x10008020, 0);                          // D0_QWC
	dpl_hw_w32(0x10008030, 0x3da690u);                  // D0_TADR
	dpl_hw_w32(0x10008000, dpl_hw_r32(0x10008000) | 0x105); // D0_CHCR: chain, start
	vuGlobalsLoader_g.p[1] = 0x6c800000;
	vuGlobalsLoader_g.qwc = 0x80;
	vuGlobalsLoader_g.next = dpl_word32(mathsTable);
	vuGlobalsLoader_g.mark = 0;
	vuGlobalsLoader_g.id = 0;
	vuGlobalsLoader_g.p[0] = 0;
	FlushCache(0);
	while ((dpl_hw_r32(0x10008000) & 0x100) != 0) {
	}
	// VIF0 DMA: upload mathsTable to VU0 data memory
	dpl_hw_w32(0x10008020, 0);
	dpl_hw_w32(0x10008030, dpl_word32(&vuGlobalsLoader_g));
	dpl_hw_w32(0x10008000, dpl_hw_r32(0x10008000) | 0x145);
	while ((dpl_hw_r32(0x10008000) & 0x100) != 0) {
	}
}

static float ma_atan_core(float t) {
	// atan approximation of t >= 0 (t = |ratio|)
	if (1.0f < t) {
		t = 1.0f / t;
		return 1.5707964f - t / (t * t * 0.28f + 1.0f);
	}
	return t / (t * t * 0.28f + 1.0f);
}

// 0x2bd1e8 maATan2
MAreal maATan2(MAreal y, MAreal x) {
	float result;
	if (__builtin_fabsf(x) < 0.001f) {
		return (0.0f < y) ? 1.5707964f : -1.5707964f;
	}
	if (x < 0.0f) {
		float q = y / -x;
		result = ma_atan_core(__builtin_fabsf(q));
		if (q < 0.0f) result = -result;
		if (0.0f < y) result = 3.1415927f - result;
		else result = -3.1415927f - result;
	} else {
		float q = y / x;
		result = ma_atan_core(__builtin_fabsf(q));
		if (q < 0.0f) result = -result;
	}
	return result;
}

// 0x2bd7b8 maRand
MAreal maRand() {
	maRand__idum = maRand__idum * 0x19660d + 0x3c6ef35f;
	uint32_t bits = maRand__jflone | (maRand__jflmsk & maRand__idum);
	float f;
	memcpy(&f, &bits, 4);
	return f - 1.0f;
}

// 0x2bd828 maATan
MAreal maATan(MAreal y) {
	// locals in the PS2 build (incl. inlined callees):
	// float result;
	// float yuse;
	// MAreal x;
  float fVar1;
  
  fVar1 = ABS(y);
  if (1.0f < fVar1) {
    fVar1 = 1.0f / fVar1;
    fVar1 = 1.5707964f - fVar1 / (fVar1 * fVar1 * 0.28f + 1.0f);
  }
  else {
    fVar1 = fVar1 / (fVar1 * fVar1 * 0.28f + 1.0f);
  }
  if (y < 0.0f) {
    fVar1 = -fVar1;
  }
  return fVar1;
}

// 0x2bd8c8 maExp
MAreal maExp(MAreal x) {
	// ctc2 0x3c8>>3, vi27; vcallmsr vi27: VU0 microprogram at 0x3c8 (exp, see vu0_math.h)
	return vu0_exp(x);
}
