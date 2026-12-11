// ps2_code.h: stores into the PS2 ELF's own code (run-time patches of the Sony C library / C++ runtime,
// e.g. hacks.cpp writing `j myMemset` over memset). The PC build links its own C library, so there is no
// PS2 code image to patch. Default: the store is dropped. A backend that keeps a PS2 code image (an
// emulator-style loader) defines DPL_CODE_BACKEND and supplies dpl_code_w32.
#pragma once
#include <cstdint>
#ifndef DPL_CODE_BACKEND
inline void dpl_code_w32(uint32_t addr, uint32_t value) { (void)addr; (void)value; }
#else
void dpl_code_w32(uint32_t addr, uint32_t value);
#endif
// MIPS `j target` instruction word
inline uint32_t dpl_mips_j(uint32_t target) { return (target >> 2) + 0x08000000u; }
