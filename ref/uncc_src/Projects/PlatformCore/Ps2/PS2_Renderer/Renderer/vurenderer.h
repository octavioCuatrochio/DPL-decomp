// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VURENDERER_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VURENDERER_H

extern unsigned int vuRendererSets_g[13];
extern u_long128 *vuRoutineSets[5];
extern unsigned int vuRenderers_g[13];
extern unsigned int vuRoutineSetChainSizes[5];

void addRoutineSetLoader(DmaBuffer *buffer, DmaEntry *prev, unsigned int routineSet);
void addGlobalRoutineSetLoader(DmaBuffer *buffer, DmaEntry *prev, unsigned int routineSet);
void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_vurenderer.cppBsaaaa();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VURENDERER_H
