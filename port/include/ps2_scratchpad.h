#pragma once
// PC stand-in for the EE scratchpad RAM (PS2 0x70000000, 16 KB): code that builds work data there (batches,
// vertex rows) uses this one buffer, so the behaviour tester maps it to and from 0x70000000.
// PS2_SPR(off) = the PC address of PS2 0x70000000 + off.
// The standalone PC build (DPL_PC_BUILD) maps the buffer at the PS2 address itself (pc/rt/pc_rt.cpp), so the
// 32-bit scratchpad addresses the game keeps in integers (CMatrixPalette::m_matrix_palette_address) work as they are.
#include <cstdint>
#ifdef DPL_PC_BUILD
#define DPL_PS2_SCRATCHPAD_ADDR 0x70000000u
#define DPL_PS2_SCRATCHPAD_SIZE 0x4000u
#define g_ps2_scratchpad (*(unsigned char (*)[DPL_PS2_SCRATCHPAD_SIZE])(uintptr_t)DPL_PS2_SCRATCHPAD_ADDR)
#else
alignas(16) inline unsigned char g_ps2_scratchpad[0x4000];
#endif
#define PS2_SPR(off) ((void *)(g_ps2_scratchpad + (off)))
