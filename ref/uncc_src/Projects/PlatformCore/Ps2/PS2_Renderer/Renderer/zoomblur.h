// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_ZOOMBLUR_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_ZOOMBLUR_H

typedef struct {
	unsigned int x0;
	unsigned int y0;
	unsigned int x1;
	unsigned int y1;
} Rect;


void updateZoomBlur(unsigned int which, Rect &screenRect, MAm4 &worldToCamera, MAv4 cameraVelocity);
void initZoomBlur(unsigned int which, Rect &screenRect);
GifPacket* getZoomBlurPacket(unsigned int which);
unsigned int getZoomBlurPacketSize();
bool zoomBlurVisible(unsigned int which);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_ZOOMBLUR_H
