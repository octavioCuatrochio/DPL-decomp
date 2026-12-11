#pragma once
// PC stand-in for the EE scratchpad RAM (PS2 0x70000000, 16 KB): code that builds work data there (batches,
// vertex rows) uses this one buffer, so the behaviour tester maps it to and from 0x70000000.
// PS2_SPR(off) = the PC address of PS2 0x70000000 + off.
alignas(16) inline unsigned char g_ps2_scratchpad[0x4000];
#define PS2_SPR(off) ((void *)(g_ps2_scratchpad + (off)))
