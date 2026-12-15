// STATUS: PORTED untested: 0x32a9e8 0x32aa38 (PS2 crashes in addDmaRef on random buffers) | untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/vurenderer.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/vurenderer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// VIF FLUSH (0x10000000) around the routine-set upload, NOPs elsewhere
static void vuSetFlushes(struct DmaEntry *entry) {
	entry->_anon0.refEntry.nextTag.p[1] = 0x10000000;
	entry->_anon0.refEntry.refTag.p[0] = 0;
	entry->_anon0.refEntry.refTag.p[1] = 0x10000000;
	entry->_anon0.refEntry.nextTag.p[0] = 0;
}

// 0x32a888 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x32a9e8 addRoutineSetLoader
void addRoutineSetLoader(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int routineSet) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *entry;
	struct DmaEntry *entry = addDmaRef(buffer, prev, vuRoutineSets[routineSet], vuRoutineSetChainSizes[routineSet]);
	vuSetFlushes(entry);
}

// 0x32aa38 addGlobalRoutineSetLoader
void addGlobalRoutineSetLoader(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int routineSet) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *entry;
	// the global VU1 routine set: microcode DMA chain linked into the ELF at 0x3daca0..0x3dc4a0 (no symbol; like
	// vuRoutineSets[], the pointer is the PS2 address)
	u_long128 *globalRoutines = (u_long128 *)(uintptr_t)0x3daca0;
	struct DmaEntry *entry = addDmaRef(buffer, prev, globalRoutines, (0x3dc4a0u - 0x3daca0u + 0xf) >> 4);
	vuSetFlushes(entry);
}

// 0x32aa80 _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_vurenderer.cppBsaaaa
void _GLOBAL__I_z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_vurenderer_cppBsaaaa() {
	// __static_initialization_and_destruction_0(1, 0xffff) of this file (0x32a888), inlined: the PC build
	// has one shared copy of that name. Values are VU microcode link addresses (>>3) and routine-set sizes
	// in quadwords, resolved at link time on the PS2.
	vuRenderers_g[0] = 0x327;
	vuRenderers_g[1] = 0x473;
	vuRenderers_g[2] = 0;
	vuRenderers_g[3] = 0;
	vuRenderers_g[4] = 0x327;
	vuRenderers_g[5] = 0;
	vuRenderers_g[6] = 0x327;
	vuRenderers_g[7] = 0;
	vuRenderers_g[8] = 0;
	vuRenderers_g[9] = 0x46d;
	vuRenderers_g[10] = 0x46d;
	vuRenderers_g[11] = 0x327;
	vuRenderers_g[12] = 0x329;
	vuRoutineSetChainSizes[0] = 0x21b;
	vuRoutineSetChainSizes[1] = 0x11d;
	vuRoutineSetChainSizes[2] = 0x188;
	vuRoutineSetChainSizes[3] = 0x1ad;
	vuRoutineSetChainSizes[4] = 0x12f;
}

