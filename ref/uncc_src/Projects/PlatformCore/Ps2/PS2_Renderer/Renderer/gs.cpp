// STATUS: NOT STARTED

#include "gs.h"

typedef struct {
	unsigned int EN1 : 1;
	unsigned int EN2 : 1;
	unsigned int CRTMD : 3;
	unsigned int MMOD : 1;
	unsigned int AMOD : 1;
	unsigned int SLBG : 1;
	unsigned int ALP : 8;
	unsigned int p0 : 16;
	unsigned int p1;
} tGS_PMODE;

typedef struct {
	unsigned int INT : 1;
	unsigned int FFMD : 1;
	unsigned int DPMS : 2;
	unsigned int p0 : 28;
	unsigned int p1;
} tGS_SMODE2;

typedef struct {
	unsigned int FBP : 9;
	unsigned int FBW : 6;
	unsigned int PSM : 5;
	unsigned int p0 : 12;
	unsigned int DBX : 11;
	unsigned int DBY : 11;
	unsigned int p1 : 10;
} tGS_DISPFB2;

typedef struct {
	unsigned int DX : 12;
	unsigned int DY : 11;
	unsigned int MAGH : 4;
	unsigned int MAGV : 2;
	unsigned int p0 : 3;
	unsigned int DW : 12;
	unsigned int DH : 11;
	unsigned int p1 : 9;
} tGS_DISPLAY2;

typedef struct {
	unsigned int R : 8;
	unsigned int G : 8;
	unsigned int B : 8;
	unsigned int p0 : 8;
	unsigned int p1;
} tGS_BGCOLOR;

typedef struct {
	tGS_PMODE pmode;
	tGS_SMODE2 smode2;
	tGS_DISPFB2 dispfb;
	tGS_DISPLAY2 display;
	tGS_BGCOLOR bgcolor;
} sceGsDispEnv;

typedef struct {
	tGS_DISPFB2 dispfb1;
	tGS_DISPFB2 dispfb2;
	tGS_DISPLAY2 display1;
	tGS_DISPLAY2 display2;
	tGS_PMODE pmode;
	tGS_SMODE2 smode2;
} GSDisplayRegisters;

struct GSInitPacket : GifPacket {
private:
	A_D alpha2;
	A_D clamp1;
	A_D clamp2;
	A_D colclamp;
	A_D dimx;
	A_D dthe;
	A_D fba1;
	A_D fba2;
	A_D frame1;
	A_D frame2;
	A_D pabe;
	A_D prmodecont;
	A_D scanmsk;
	A_D scissor1;
	A_D scissor2;
	A_D test1;
	A_D test2;
	A_D xyoffset1;
	A_D xyoffset2;
	A_D zbuf1;
	A_D zbuf2;
	A_D trxpos;
	
public:
	GSInitPacket& operator=();
	GSInitPacket();
	GSInitPacket();
	void init();
	void setDIMX();
};

struct ClearVRAMPacket : GifPacket {
private:
	A_D dthe;
	A_D fba;
	A_D frame;
	A_D zbuf;
	A_D pabe;
	A_D prmodecont;
	A_D scanmsk;
	A_D scissor;
	A_D test;
	A_D xyoffset;
	A_D prim;
	A_D rgba;
	UncolouredSpriteRegs sprite;
	A_D finish;
	A_D signal;
	
public:
	ClearVRAMPacket& operator=();
	ClearVRAMPacket();
	ClearVRAMPacket();
	void init();
};

struct ClearScreenPacket : GifPacket {
private:
	A_D test;
	A_D frame;
	A_D zbuf;
	A_D xyoffset;
	A_D scissor;
	A_D dthe;
	A_D fba;
	A_D prim;
	A_D rgba;
	UncolouredSpriteRegs sprite[20];
	A_D frameRestore;
	A_D zbufRestore;
	A_D fbaRestore;
	A_D xyoffsetRestore;
	A_D scissorRestore;
	
public:
	ClearScreenPacket& operator=();
	ClearScreenPacket();
	ClearScreenPacket();
	void init();
};

struct CopyScreenPacket : GifPacket {
private:
	A_D scissor1;
	A_D colclamp;
	A_D clamp;
	A_D xyoffset;
	A_D tex1;
	A_D dthe;
	A_D dimx;
	A_D texflush;
	A_D test;
	A_D frame;
	A_D zbuf;
	A_D alpha;
	A_D tex0;
	A_D prim;
	A_D rgba;
	UncolouredTexturedSpriteRegs sprite[20];
	A_D clampRestore;
	A_D frameRestore;
	A_D xyoffsetRestore;
	A_D finish;
	A_D signal;
	
public:
	CopyScreenPacket& operator=();
	CopyScreenPacket();
	CopyScreenPacket();
	void init();
	void setALPHA();
	void setCLAMP();
};

struct LightingPacket : GifPacket {
private:
	A_D scissor1;
	A_D alpha;
	A_D fba;
	A_D colclamp;
	A_D test;
	A_D xyoffset;
	A_D dthe;
	A_D dimx;
	struct {
		A_D tex0;
		A_D tex1;
		A_D frame;
		A_D prim;
		A_D rgba;
		UncolouredTexturedSpriteRegs sprite[20];
	} applyLighting;
	struct {
		A_D tex0;
		A_D frame;
		A_D dthe;
		A_D prim;
		A_D rgba;
		UncolouredTexturedSpriteRegs sprite[20];
	} copyFrame;
	struct {
		A_D tex0;
		A_D frame;
		A_D dthe;
		A_D prim;
		A_D rgba;
		UncolouredTexturedSpriteRegs sprite[20];
	} copyFrameBack;
	A_D frameRestore;
	A_D xyoffsetRestore;
	
public:
	LightingPacket& operator=();
	LightingPacket();
	LightingPacket();
	void init();
};

struct PreLightingPacket : GifPacket {
private:
	A_D scissor1;
	A_D alpha;
	A_D colclamp;
	A_D test;
	A_D xyoffset;
	A_D dthe;
	A_D dimx;
	struct {
		A_D tex0;
		A_D frame;
		A_D dthe;
		A_D prim;
		A_D rgba;
		UncolouredTexturedSpriteRegs sprite[20];
	} copyFrame;
	struct {
		A_D tex0;
		A_D frame;
		A_D dthe;
		A_D prim;
		A_D rgba;
		UncolouredTexturedSpriteRegs sprite[20];
	} copyFrameBack;
	struct {
		A_D frame;
		A_D rgba;
		A_D prim;
		UncolouredSpriteRegs sprite[20];
	} clearLighting;
	A_D frameRestore;
	A_D xyoffsetRestore;
	
public:
	PreLightingPacket& operator=();
	PreLightingPacket();
	PreLightingPacket();
	void init();
};

typedef struct {
	unsigned int nop[2];
	uint32 flusha;
	uint32 direct;
	uint128 giftag;
	A_D finish;
	A_D bitbltbuf;
	A_D trxpos;
	A_D trxreg;
	A_D trxdir;
} GrabVRAMRegs;

typedef struct {
	GSInitPacket initGS;
	ClearVRAMPacket clearVRAM;
	ClearScreenPacket clearScreen;
	CopyScreenPacket copyScreen;
	LightingPacket lighting;
	PreLightingPacket preLighting;
	GSDisplayRegisters displayRegisters[2];
	GrabVRAMRegs grabVRAM;
	PS2Renderer *renderer;
	uint16 *zShotTempBuffer;
	bool movieMode;
	unsigned int displayWidth;
	unsigned int displayHeight;
	unsigned int renderTargetWidth;
	unsigned int renderTargetHeight;
	int xOffset;
	int yOffset;
	int xOffsetBase0;
	int yOffsetBase0;
	int xOffsetBase1;
	int yOffsetBase1;
	int vsyncCounter;
	uint8 backgroundRed;
	uint8 backgroundGreen;
	uint8 backgroundBlue;
	unsigned int displayBufferSize;
	unsigned int frameBufferSize;
	unsigned int lightingBufferSize;
	unsigned int renderTargetBufferSize;
	unsigned int zBufferSize;
	unsigned int displayBufferAddr;
	unsigned int frameBufferAddr;
	unsigned int lightingBufferAddr;
	unsigned int renderTargetBufferAddr;
	unsigned int zBufferAddr;
	unsigned int textureBufferAddr[91][2];
	unsigned int textureBufferSizeInWords[91][2];
	bool gotNewDisplay;
	int vsyncHandlerID;
} GSPrivateData;

int scanmsk_g = 0;
int options_g;
int whichdimx_g;
int whichBuffer_g = 0;
bool enableTimeoutTrigger_g = false;
unsigned int rgbUpdateSpeed;
A_D copyrgb;
GSPrivateData gsPrivate_g;
static uint32 lastVSyncTime_g;
unsigned int maxR;
unsigned int maxG;
unsigned int maxB;

void GSInitPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
}

void ClearScreenPacket::init() {
	unsigned int clearSize;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	uint64 low;
}

void ClearVRAMPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
}

void CopyScreenPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	int screenX;
	int displayX;
	int u;
	int x;
	int u;
	int v;
	int x;
	uint64 low;
}

void LightingPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	int v;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	int v;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	int v;
}

void PreLightingPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	int v;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	int v;
	uint64 low;
	unsigned int i;
}

void sendToGS(GifPacket *packet) {
	uint32 endTime;
	uint32 timeout;
	GifPacket *this;
	unsigned int flg;
	unsigned int nloop;
	unsigned int nreg;
}

void setDisplayRegs() {
	sceGsDispEnv gsDispEnv;
	PS2Renderer *this;
}

void initGS(PS2Renderer *renderer) {
	unsigned int y;
	unsigned int i;
	PS2Renderer *this;
	uint64 tag;
	uint64 low;
}

int vsyncHandler(int cause) {
	uint32 now;
}

uint64 getFullDIMX() {}

uint64 getHalfDIMX() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

unsigned int GifPacket::getSizeInQW() {
	unsigned int nreg;
	unsigned int nloop;
	unsigned int flg;
}

void removeGSInterrupts() {}

void reinitGS() {}

void copyToDisplayBuffer() {}

unsigned int getTextureBufferSizeInWords(unsigned int bin) {}

unsigned int getTextureBufferAddress(unsigned int bin) {}

void setGSMovieMode(bool movieMode) {}

unsigned int reserveVram(unsigned int bin, unsigned int numWords) {
	unsigned int result;
}

void setBackgroundColour(int red, int green, int blue) {}

unsigned int getFrameBufferAddress() {}

unsigned int getZBufferAddress() {}

unsigned int getLightingBufferAddress() {}

unsigned int getDisplayBufferAddress() {}

GifPacket* getInitGSPacket() {}

GifPacket* getClearScreenPacket() {}

GifPacket* getClearVramPacket() {}

GifPacket* getCopyScreenPacket() {}

GifPacket* getLightingPacket() {}

GifPacket* getPreLightingPacket() {}

void setResolution(int width, int height) {}

void allocateScreenShotTempBuffer() {}

void freeScreenShotTempBuffer() {}

void grabDisplayBuffer() {}

void readScreenShotPixel(unsigned int x, unsigned int y, unsigned int &r, unsigned int &g, unsigned int &b) {}

void allocateZShotTempBuffer() {}

void freeZShotTempBuffer() {}

void grabZBuffer(void *buffer) {}

uint64 getUntexturedPRIM(unsigned int primType) {}

uint64 getShadowPRIM() {}

void setPixelation(bool enable) {}

void setGSOffset(int x, int y) {}

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_gs.cpptLaaaa() {}
