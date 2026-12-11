// STATUS: NOT STARTED

#include "occludedsprite.h"

struct OccludedSpritePacket : GifPacket {
private:
	A_D clamp;
	struct {
		A_D frame;
		A_D scissor;
		A_D xyoffset;
		A_D dthe;
		A_D fba;
		A_D test;
		A_D alpha;
		A_D prim;
		SpriteRegs sprite;
	} clearAlpha_m;
	struct {
		A_D test;
		SpriteRegs sprite;
		A_D texflush;
	} setAlpha_m;
	struct {
		A_D frame;
		A_D tex0_1;
		A_D tex1;
		A_D test;
		A_D prim;
		TexturedSpriteRegs sprite1;
		A_D tex0_2;
		A_D texflush1;
		TexturedSpriteRegs sprite2;
		A_D texflush2;
		TexturedSpriteRegs sprite3;
		A_D texflush3;
	} shrink_m;
	struct {
		TexturedSpriteRegs sprite[8];
	} enlarge_m;
	struct {
		A_D tex0;
		A_D test;
		A_D alpha;
		TexturedSpriteRegs sprite[8];
	} copyFrame;
	struct {
		A_D tex0;
		A_D test;
		A_D prim;
		A_D alpha;
		TexturedSpriteRegs sprite[8];
	} blendTexture;
	struct {
		A_D frame;
		A_D tex0;
		A_D dthe;
		A_D dimx;
		A_D alpha;
		A_D xyoffset;
		A_D scissor;
		A_D prim;
		TexturedSpriteRegs sprite[8];
	} drawSprite;
	
public:
	OccludedSpritePacket& operator=();
	OccludedSpritePacket();
	OccludedSpritePacket();
	void init(Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport);
};

void OccludedSpritePacket::init(Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport) {
	unsigned int occludedBufferAddress;
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	unsigned int viewportLeft;
	unsigned int viewportTop;
	float textureWidth;
	float textureHeight;
	int spriteLeft;
	int spriteRight;
	int spriteTop;
	int spriteBottom;
	int sampleLeft;
	int sampleRight;
	int sampleTop;
	int sampleBottom;
	int spriteWidth;
	int spriteHeight;
	int textureLeft;
	int textureRight;
	int textureTop;
	int textureBottom;
	int spriteOffsetLeft;
	int spriteOffsetRight;
	int spriteOffsetTop;
	int spriteOffsetBottom;
	MAv4 colour;
	uint64 tag;
	uint64 low;
	Substance *this;
	TextureReference *this;
	Substance *this;
	SubstancePrivateData *this;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	unsigned int tw;
	unsigned int th;
	float x;
	unsigned int viewportWidth;
	float x;
	unsigned int viewportWidth;
	float y;
	unsigned int viewportHeight;
	float y;
	unsigned int viewportHeight;
	int b;
	int result;
	int b;
	int result;
	int result;
	int result;
	unsigned int t;
	unsigned int t;
	uint64 low;
	Substance *this;
	Substance *this;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	int x;
	int y;
	int x;
	int y;
	uint64 low;
	int x;
	int y;
	int x;
	int y;
	Substance *this;
	Substance *this;
	uint64 low;
	uint64 low;
	uint64 low;
	int u;
	int v;
	int u;
	int v;
	Substance *this;
	Substance *this;
	uint64 low;
	uint64 low;
	int u;
	int u;
	int y;
	MAreal dummy;
	uint64 low;
	uint64 low;
	uint64 low;
	MAv4 *this;
	int u;
	int v;
	int u;
	int v;
	int y;
	Substance *this;
	Substance *this;
	uint64 low;
	Substance *this;
	uint64 low;
	unsigned int i;
	int result;
	int u;
	int x;
	int y;
	int result;
	int u;
	int x;
	int y;
}

unsigned int Substance::getVramAddress() {
	SubstancePrivateData *this;
}
