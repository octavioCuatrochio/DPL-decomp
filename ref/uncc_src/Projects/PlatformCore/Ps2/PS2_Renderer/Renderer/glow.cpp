// STATUS: NOT STARTED

#include "glow.h"

typedef struct {
	uint128 tag;
	A_D texflush;
	A_D frame;
	A_D alpha;
	A_D tex0;
	A_D clamp;
	A_D prim;
	uint128 spriteTag;
	PackedUncolouredTexturedSpriteRegs sprite[10];
} Blur;

typedef struct {
	uint128 tag;
	A_D texflush;
	A_D frame;
	A_D alpha;
	A_D tex0;
	A_D tex1;
	A_D clamp;
	A_D prim;
	uint128 spriteTag;
	PackedUncolouredTexturedSpriteRegs sprite[20];
} Apply;

typedef struct {
	struct {
		uint128 tag;
		A_D texflush;
		A_D frame;
		A_D tex0;
		A_D clamp;
		A_D prim;
		uint128 spriteTag;
		PackedUncolouredTexturedSpriteRegs sprite[10];
	} copy;
	struct {
		uint128 tag;
		A_D texflush;
		A_D frame;
		A_D alpha;
		A_D prim;
		A_D rgba;
		uint128 spriteTag;
		PackedUncolouredSpriteRegs sprite[10];
	} applyThreshold;
	struct {
		uint128 tag;
		A_D frame;
		A_D prim;
		A_D rgba;
		uint128 spriteTag;
		PackedUncolouredSpriteRegs sprite[10];
	} clear;
	uint128 tag;
	A_D preBlurXyoffset;
	Blur blur[5];
	uint128 postBlurTag;
	A_D postBlurXyoffset;
} Pass;

struct FullScreenGlowPacket : GifPacket {
private:
	A_D scissor;
	A_D xyoffset;
	A_D colclamp;
	A_D clamp;
	A_D tex1;
	A_D dthe;
	A_D test;
	struct {
		A_D texflush;
		A_D frame;
		A_D tex0;
		A_D clamp;
		A_D prim;
		uint128 spriteTag;
		PackedUncolouredTexturedSpriteRegs sprite[10];
	} shrink;
	Pass pass[3];
	Apply apply[3];
	uint128 restoreTag;
	A_D clampRestore;
	A_D frameRestore;
	A_D xyoffsetRestore;
	
public:
	FullScreenGlowPacket& operator=();
	FullScreenGlowPacket();
	FullScreenGlowPacket();
	void init(Rect screenRect, float *amount);
};

float glowRedThreshold_g[3] = {
	/* [0] = */ 0.78f,
	/* [1] = */ 0.8f,
	/* [2] = */ 0.8f
};

float glowGreenThreshold_g[3] = {
	/* [0] = */ 0.78f,
	/* [1] = */ 0.8f,
	/* [2] = */ 0.8f
};

float glowBlueThreshold_g[3] = {
	/* [0] = */ 0.78f,
	/* [1] = */ 0.8f,
	/* [2] = */ 0.8f
};

float glowAmount_g[3] = {
	/* [0] = */ 1.f,
	/* [1] = */ 0.9f,
	/* [2] = */ 0.2f
};

unsigned int whichGlowBuffer;
unsigned int glowBlurAmount = 255;
float glowRingRadius = 2.f;
unsigned int numGlowBlurPasses = 5;
bool glowPrevScreen_g = false;
static FullScreenGlowPacket fullScreenGlowPacket_g;
unsigned int bufferWidth[6];
unsigned int bufferHeight[6];
unsigned int bufferAddr[6];

void FullScreenGlowPacket::init(Rect screenRect, float *amount) {
	unsigned int copySourceStripWidth;
	unsigned int copyDestStripWidth;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	int result;
	int result;
	int result;
	int result;
	int result;
	int result;
	uint64 low;
	uint64 tag;
	uint64 low;
	int v;
	int v;
	unsigned int p;
	int redT;
	int greenT;
	int blueT;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	int v;
	int v;
	uint64 low;
	uint64 low;
	int r;
	int g;
	int b;
	float q;
	uint64 tag;
	uint64 low;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	uint64 low;
	unsigned int blurPass;
	float radius;
	unsigned int xOffset;
	unsigned int yOffset;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	int y;
	int v;
	int y;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	int v;
	int v;
	uint64 tag;
	uint64 low;
}

void initFullScreenGlow(unsigned int which, Rect &screenRect, float amount) {}

GifPacket* getFullScreenGlowPacket(unsigned int which) {}

unsigned int getGlowPacketSize() {}
