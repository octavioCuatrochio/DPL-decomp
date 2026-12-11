// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HACKS_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HACKS_H

extern bool alwaysFalse;
extern unsigned int rendererMemoryUsed_g;

void countRendererMemory();
int myStrcasecmp(char *a, char *b);
void myMemset(void *dest, int c, size_t count);
void installLibraryPatches();
void installPureVirtualHandler();
void trapWriters();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HACKS_H
