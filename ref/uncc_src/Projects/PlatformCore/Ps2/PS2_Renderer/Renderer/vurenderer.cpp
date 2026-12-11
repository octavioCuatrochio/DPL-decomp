// STATUS: NOT STARTED

#include "vurenderer.h"

unsigned int vuRendererSets_g[13] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 1,
	/* [3] = */ 3,
	/* [4] = */ 1,
	/* [5] = */ 0,
	/* [6] = */ 3,
	/* [7] = */ 0,
	/* [8] = */ 0,
	/* [9] = */ 3,
	/* [10] = */ 3,
	/* [11] = */ 4,
	/* [12] = */ 2
};

u_long128 *vuRoutineSets[5] = {
	/* [0] = */ 0x3dc7b0,
	/* [1] = */ 0x3dec70,
	/* [2] = */ 0x3e0150,
	/* [3] = */ 0x3e1ce0,
	/* [4] = */ 0x3e3ac0
};

unsigned int vuRenderers_g[13];
unsigned int vuRoutineSetChainSizes[5];

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void addRoutineSetLoader(DmaBuffer *buffer, DmaEntry *prev, unsigned int routineSet) {
	DmaEntry *entry;
}

void addGlobalRoutineSetLoader(DmaBuffer *buffer, DmaEntry *prev, unsigned int routineSet) {
	DmaEntry *entry;
}

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_vurenderer.cppBsaaaa() {}
