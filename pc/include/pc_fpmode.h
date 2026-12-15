// Floating-point mode of the game code on the PC.
//
// The PS2 EE FPU (and VU0) rounds every add, sub, mul and div toward zero and has no denormals (inputs read as 0,
// results flush to 0). Code that converts a float to an int sees the difference: LifeNode_CivilianTrafficControl's
// (int)(0.08f * 100.0f) is 7 on the PS2 (7.9999995) and 8 with the host's round-to-nearest, and the traffic picks
// other car models. So the game runs with SSE rounding toward zero, FTZ and DAZ (MXCSR), set when game_main starts;
// DPL_PC_ROUND_NEAREST=1 keeps the host default.
//
// Host work runs in the host default under HostFp: code that creates threads (GL context, SDL audio, gamepads: a
// thread inherits its creator's MXCSR) and the C library's number parsing and formatting (pc_fpmode.cpp wraps
// atof/strtod/sscanf/printf...: the PS2 libc did those in software doubles, rounding to nearest).
#pragma once
#include <xmmintrin.h>

namespace pcfp {

constexpr unsigned kHostMxcsr = 0x1f80;               // all exceptions masked, round to nearest, no FTZ/DAZ
constexpr unsigned kPs2Mxcsr = 0x1f80 | 0x6000 | 0x8000 | 0x40;   // + round toward zero, FTZ, DAZ

// game_main: switch the game thread to the PS2 mode (unless DPL_PC_ROUND_NEAREST)
void enter_ps2_mode();

struct HostFp {
	unsigned saved;
	HostFp() : saved(_mm_getcsr()) { _mm_setcsr(kHostMxcsr | (saved & 0x3f)); }
	~HostFp() { _mm_setcsr((saved & ~0x3fu) | (_mm_getcsr() & 0x3f)); }
	HostFp(const HostFp &) = delete;
	HostFp &operator=(const HostFp &) = delete;
};

}  // namespace pcfp
