// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MOTIONBLUR_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MOTIONBLUR_H

extern unsigned int motionBlurBias_g;

void initMotionBlur(unsigned int which, Rect &screenRect, float amount);
GifPacket* getMotionBlurPacket(unsigned int which);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MOTIONBLUR_H
