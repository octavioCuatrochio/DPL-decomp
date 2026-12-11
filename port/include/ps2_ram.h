#pragma once
// PC stand-in for the PS2 main RAM that HeapInitPS2 (0x2c1c30) turns into the big heap: everything between the
// end of the ELF's BSS (_end = 0x4d471c) and the bottom of the 64 KB main-thread stack (0x2000000 - 0x10000).
// The buffer starts 0xc bytes in, so the PC address standing for _end has the same low 4 bits as on the PS2 and
// the heap's 16-byte alignment code takes the same path.
#include <cstdint>

#define DPL_PS2_END_OF_BSS 0x4d471cu                // _end
#define DPL_PS2_STACK_SIZE 0x10000u                 // _stack_size
#ifdef DPL_PC_BUILD   // the standalone PC build: PC objects are bigger (8-byte pointers), so the heap is 512 MB
#define DPL_PS2_STACK_START (DPL_PS2_END_OF_BSS + 0x20000000u)
#else
#define DPL_PS2_STACK_START (0x2000000u - DPL_PS2_STACK_SIZE)
#endif
#define DPL_PS2_HEAP_RAM_SIZE (DPL_PS2_STACK_START - DPL_PS2_END_OF_BSS)

alignas(16) inline unsigned char g_ps2_heap_ram[(DPL_PS2_END_OF_BSS & 0xfu) + DPL_PS2_HEAP_RAM_SIZE];
// the PC address of PS2 _end (first byte after the BSS)
#define PS2_END_OF_BSS ((void *)(g_ps2_heap_ram + (DPL_PS2_END_OF_BSS & 0xfu)))
