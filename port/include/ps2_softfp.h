// PC glue: the PS2's double-precision maths is software (libgcc soft-fp, newlib strtod) and rounds to nearest,
// while the PC game (pc/include/pc_fpmode.h, MXCSR) and the tester run the FPU round-toward-zero to match the PS2's
// single-precision FPU. Code that works in double on the PS2 (atof / sscanf("%f") / a double -> float conversion)
// runs inside a ps2_round_nearest scope: "0.2" parsed under round-toward-zero gave 0x3e4ccccc, the PS2 0x3e4ccccd.
//
// The scope saves and restores MXCSR itself: glibc's fegetround() on x86-64 reads the x87 control word, which the
// game's MXCSR switch never touches (always "nearest"), so fesetround(saved) put the game thread in round to nearest
// for good after the first parse (CSound's 50 Hz time frame: 5898240, the PS2 5898239).
#pragma once
#include <xmmintrin.h>

struct ps2_round_nearest {
	unsigned saved;
	ps2_round_nearest() : saved(_mm_getcsr()) { _mm_setcsr(saved & ~0x6000u); }
	~ps2_round_nearest() { _mm_setcsr((saved & ~0x3fu) | (_mm_getcsr() & 0x3fu)); }
	ps2_round_nearest(const ps2_round_nearest &) = delete;
	ps2_round_nearest &operator=(const ps2_round_nearest &) = delete;
};

// double -> float as the PS2's __truncdfsf2 (round to nearest); volatile keeps the conversion inside the scope
static inline float ps2_double_to_float(double d) {
	ps2_round_nearest rn;
	volatile float f = (float)d;
	return f;
}
