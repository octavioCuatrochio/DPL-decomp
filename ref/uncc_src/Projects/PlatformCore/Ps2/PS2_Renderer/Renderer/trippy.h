// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TRIPPY_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TRIPPY_H

extern float trippySpeed_g[3];
extern float trippySize_g[3];
extern TrippyPacket trippy_g;

void initTrippy(Rect &screenRect, float amount);
GifPacket* getTrippyPacket();
unsigned int getTrippyPacketSize();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TRIPPY_H
