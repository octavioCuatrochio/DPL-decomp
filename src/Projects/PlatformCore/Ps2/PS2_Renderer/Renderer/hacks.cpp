// STATUS: PORTED untested: 0x335740(PureVirtualHandler: break trap) 0x3356c8 0x335718 (patch PS2 code via ps2_code.h, no-op on PC; PS2 code outside the test world) | all untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/hacks.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/hacks.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_code.h"

// 0x3355b8 myStrcasecmp
int myStrcasecmp(char *a, char *b) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 x;
	// uint8 y;
	// uint32 isUpper;
	// uint32 flags;
	// uint32 ptr;
	// uint8 result;
	// case-insensitive compare; newlib's C-locale _ctype_ marks only 'A'..'Z' as upper
	const uint8 *x = (const uint8 *)a;
	const uint8 *y = (const uint8 *)b;
	for (;;) {
		uint8 cx = *x, cy = *y;
		uint8 lx = (cx >= 'A' && cx <= 'Z') ? (uint8)(cx + 0x20) : cx;
		uint8 ly = (cy >= 'A' && cy <= 'Z') ? (uint8)(cy + 0x20) : cy;
		if (cx == 0 || lx != ly) return (int)lx - (int)ly;
		x++;
		y++;
	}
}

// 0x335638 myMemset
void myMemset(void *dest, int c, size_t count) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128 *dest128;
	// uint128 c16;
	// uint128 c64;
	// uint128 c128;
	// byte fill (the PS2 version stores 16-byte quadwords when dest is aligned; same result)
	uint8 *d = (uint8 *)dest;
	for (size_t i = 0; i < count; i++) d[i] = (uint8)c;
}

// 0x3356c8 installLibraryPatches
void installLibraryPatches() {
	// PS2: overwrites the start of the C library's strcasecmp (0x367c88) and memset (0x364058) with
	// `j 0x3359d8; nop; .word target` (0x3359d8: an asm trampoline that jumps to the word after the call site's
	// patch: myStrcasecmp / myMemset). On the PC there is no PS2 code image: ps2_code.h drops the stores.
	uint32_t jump = dpl_mips_j(0x3359d8);
	dpl_code_w32(0x367c88 + 8, 0x3355b8);   // myStrcasecmp
	dpl_code_w32(0x364058, jump);
	dpl_code_w32(0x364058 + 8, 0x335638);   // myMemset
	dpl_code_w32(0x367c88, jump);
	dpl_code_w32(0x367c88 + 4, 0);          // nop (delay slot)
	dpl_code_w32(0x364058 + 4, 0);
}

// 0x335718 installPureVirtualHandler
void installPureVirtualHandler() {
	// PS2: writes `j PureVirtualHandler` (0x335740) over ___pure_virtual (0x307e88) in the C++ runtime
	dpl_code_w32(0x307e88, (0x335740u >> 2) | 0x08000000u);
}

// 0x335738 trapWriters
void trapWriters() {
  return;
}

// 0x335740 PureVirtualHandler
void PureVirtualHandler() {
  __builtin_trap() /* break 0 */;
  return;
}

