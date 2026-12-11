// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_FOG_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_FOG_H

typedef struct {
	MAv4 colour;
	unsigned int nearDistance;
	unsigned int farDistance;
	unsigned int nearValue;
	unsigned int farValue;
	float gamma;
	Rect screenRect;
} FogParameters;

extern unsigned char treeFogValues[256];

void initFog(unsigned int which, FogParameters &parameters);
GifPacket* getFogPacket(unsigned int which);
uint64 getFogValue(float distance);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_FOG_H
