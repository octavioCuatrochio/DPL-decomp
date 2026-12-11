// PC build runtime: traps for functions nobody ports, start-up hooks.
#pragma once
#include <cstdint>

// A PS2 function no ported file defines (pc/gen/pc_glue.cpp). Prints the name and PS2 address, then aborts.
[[noreturn]] void dpl_pc_unimpl(uint32_t ps2_addr, const char *signature);
// An interface virtual with no PS2 body (the PS2's __pure_virtual).
[[noreturn]] void dpl_pc_pure(const char *signature);
