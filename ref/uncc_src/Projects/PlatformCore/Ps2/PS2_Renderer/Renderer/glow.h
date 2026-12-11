// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GLOW_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GLOW_H

typedef struct {
	PackedTexturedSpriteVertexRegs vertex[2];
} PackedUncolouredTexturedSpriteRegs;

typedef struct {
	PackedSpriteVertexRegs vertex[2];
} PackedUncolouredSpriteRegs;

extern float glowRedThreshold_g[3];
extern float glowGreenThreshold_g[3];
extern float glowBlueThreshold_g[3];
extern float glowAmount_g[3];
extern unsigned int whichGlowBuffer;
extern unsigned int glowBlurAmount;
extern float glowRingRadius;
extern unsigned int numGlowBlurPasses;
extern bool glowPrevScreen_g;
extern unsigned int bufferWidth[6];
extern unsigned int bufferHeight[6];
extern unsigned int bufferAddr[6];

void initFullScreenGlow(unsigned int which, Rect &screenRect, float amount);
GifPacket* getFullScreenGlowPacket(unsigned int which);
unsigned int getGlowPacketSize();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GLOW_H
