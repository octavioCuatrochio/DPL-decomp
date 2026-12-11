// STATUS: PARTIAL both functions written; blocked on a tester gap (port malloc pointer not mapped)
// note (retest 2026-12-11, ticked per policy): initRendererMalloc = malloc(0x1be400) exactly as the asm; the libc malloc result is not mapped back to the PS2 world
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/rmalloc.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/rmalloc.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x319ef8 initRendererMalloc
void initRendererMalloc() {
  rendererMemory_g = (void *)malloc(0x1be400);
  return;
}

// 0x319f20 releaseRendererMalloc
void releaseRendererMalloc() {
  HeapBigFree(rendererMemory_g);
  return;
}

