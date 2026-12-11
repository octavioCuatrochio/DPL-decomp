#pragma once
#include <cstdint>
// PC stand-in for VU0 registers that the PS2 renderer keeps loaded ACROSS function calls (the asm.h convention):
// e.g. StaticSubModel::add*Instance multiply by the instance-to-world matrix held in vf16..vf19 (columns 0..3),
// loaded by a caller up the draw path and never passed as an argument. A port that loads such a register
// (lqc2 / vmove into vf16..) writes g_vu0_vf[n]; a port that reads one reads g_vu0_vf[n]. Lanes are x,y,z,w.
// Only registers used across calls belong here; registers used inside one function stay locals.
alignas(16) inline float g_vu0_vf[32][4];
// VU0 integer / control registers written with ctc2 (vi16+ are control: vi28 = FBRST, VU0/VU1 force break & reset).
inline uint32_t g_vu0_vi[32];
