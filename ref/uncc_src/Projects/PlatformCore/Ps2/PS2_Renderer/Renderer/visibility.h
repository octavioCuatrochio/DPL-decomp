// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VISIBILITY_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VISIBILITY_H

extern float hyperlowThreshold_g;

bool modelIsVisible(PS2Viewport *viewport, Model *model, MAm4 &instanceToWorld, CFrustrum *occluderFrusta, ELodType lod, uint32 roomMask);
void clearVisibilityCache();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VISIBILITY_H
