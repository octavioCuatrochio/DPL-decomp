// PC glue: the PS2's C library (newlib) functions whose results the game depends on. The host libc gives
// other values (glibc rand() is a different generator), so a port calls these instead.
#pragma once
#include <stdint.h>

// newlib rand / srand (0x366a80): 32-bit LCG kept in _impure_ptr->_rand_next, which starts at 1.
inline uint32_t g_ps2_rand_next = 1;

inline int ps2_rand() {
	g_ps2_rand_next = g_ps2_rand_next * 1103515245u + 12345u;
	return (int)(g_ps2_rand_next & 0x7fffffffu);
}

inline void ps2_srand(unsigned int seed) {
	g_ps2_rand_next = seed;
}
