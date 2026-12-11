// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GS_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GS_H

struct GifPacket {
protected:
	uint128 tag_m;
	
public:
	GifPacket& operator=();
	GifPacket();
	GifPacket();
	unsigned int getSizeInQW();
};

extern int scanmsk_g;
extern int options_g;
extern int whichdimx_g;
extern int whichBuffer_g;
extern bool enableTimeoutTrigger_g;
extern unsigned int rgbUpdateSpeed;
extern A_D copyrgb;
extern GSPrivateData gsPrivate_g;
extern unsigned int maxR;
extern unsigned int maxG;
extern unsigned int maxB;

void sendToGS(GifPacket *packet);
void setDisplayRegs();
void initGS(PS2Renderer *renderer);
int vsyncHandler(int cause);
uint64 getFullDIMX();
uint64 getHalfDIMX();
void removeGSInterrupts();
void reinitGS();
void copyToDisplayBuffer();
unsigned int getTextureBufferSizeInWords(unsigned int bin);
unsigned int getTextureBufferAddress(unsigned int bin);
void setGSMovieMode(bool movieMode);
unsigned int reserveVram(unsigned int bin, unsigned int numWords);
void setBackgroundColour(int red, int green, int blue);
unsigned int getFrameBufferAddress();
unsigned int getZBufferAddress();
unsigned int getLightingBufferAddress();
unsigned int getDisplayBufferAddress();
GifPacket* getInitGSPacket();
GifPacket* getClearScreenPacket();
GifPacket* getClearVramPacket();
GifPacket* getCopyScreenPacket();
GifPacket* getLightingPacket();
GifPacket* getPreLightingPacket();
void setResolution(int width, int height);
void allocateScreenShotTempBuffer();
void freeScreenShotTempBuffer();
void grabDisplayBuffer();
void readScreenShotPixel(unsigned int x, unsigned int y, unsigned int &r, unsigned int &g, unsigned int &b);
void allocateZShotTempBuffer();
void freeZShotTempBuffer();
void grabZBuffer(void *buffer);
uint64 getUntexturedPRIM(unsigned int primType);
uint64 getShadowPRIM();
void setPixelation(bool enable);
void setGSOffset(int x, int y);
void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_gs.cpptLaaaa();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GS_H
