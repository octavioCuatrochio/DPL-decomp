// EE FPU (COP1) operations whose PC spelling is not a plain float operator.
#pragma once
#include <cstdint>
#include <cstring>

// div.s fd = fs / ft. The EE rounds the quotient to nearest (PCSX2 FPUDivFPCR); a float `/` in the game sources
// does the same through the ps2fpu plugin (pc/tools/ps2fpu). Division by zero: no Inf on the PS2, +-max with the
// sign of fs ^ ft.
static inline float ee_div(float fs, float ft) {
	if (ft == 0.0f) {
		uint32_t a, b;
		memcpy(&a, &fs, 4);
		memcpy(&b, &ft, 4);
		uint32_t r = ((a ^ b) & 0x80000000u) | 0x7f7fffffu;
		float f;
		memcpy(&f, &r, 4);
		return f;
	}
	return fs / ft;
}
