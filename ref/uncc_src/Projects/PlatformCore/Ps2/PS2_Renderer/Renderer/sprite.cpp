// STATUS: NOT STARTED

#include "sprite.h"

typedef struct {
	uint64 rgba;
	PackedSpriteVertexRegs vertex[2];
} PackedSpriteRegs;

typedef struct {
	uint64 st;
	uint64 xyz;
} PackedSTSpriteVertexRegs;

typedef struct {
	uint64 rgba;
	PackedSTSpriteVertexRegs vertex[2];
} PackedSTSpriteRegs;

struct SpritePacket : GifPacket {
private:
	A_D frame_m;
	A_D scissor_m;
	A_D xyoffset_m;
	A_D tex0_m;
	A_D tex1_m;
	A_D dimx_m;
	A_D clamp_m;
	A_D miptbp_m;
	A_D alpha_m;
	A_D fba_m;
	A_D dthe_m;
	A_D test_m;
	A_D prim_m;
	uint128 geomTag_m;
	PackedSTSpriteRegs sprites_m[0];
	
public:
	SpritePacket& operator=();
	SpritePacket();
	SpritePacket();
	void init(Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport, bool useLightingBuffer);
};

struct UntexturedSpritePacket : GifPacket {
private:
	A_D frame_m;
	A_D scissor_m;
	A_D xyoffset_m;
	A_D alpha_m;
	A_D fba_m;
	A_D dthe_m;
	A_D test_m;
	A_D prim_m;
	uint128 geomTag_m;
	PackedSpriteRegs sprites_m[0];
	
public:
	UntexturedSpritePacket& operator=();
	UntexturedSpritePacket();
	UntexturedSpritePacket();
	void init(Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport);
};

void SpritePacket::init(Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport, bool useLightingBuffer) {
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	float brightness;
	uint32 mask;
	float topY;
	Texture *texture;
	float textureScroll;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	uint64 tag;
	uint64 low;
	Substance *this;
	int fbmask;
	Substance *this;
	int fbmask;
	int fbmask;
	Substance *this;
	TextureReference *this;
	Substance *this;
	uint16 k;
	unsigned int numMipmaps;
	TextureReference *this;
	Substance *this;
	int k;
	int mxl;
	int k;
	int mxl;
	Substance *this;
	Substance *this;
	uint64 low;
	uint64 low;
	Substance *this;
	uint64 low;
	Substance *this;
	uint64 low;
	PS2Renderer *this;
	uint64 low;
	uint64 low;
	Substance *this;
	Substance *this;
	unsigned int numRegisterSettings;
	Texture *this;
	unsigned int i;
	RegisterSetting *setting;
	Texture *this;
	unsigned int which;
	Substance *this;
	uint64 tag;
	uint64 low;
	Substance *this;
	PS2Renderer *this;
	Substance *this;
	unsigned int i;
	float width;
	float height;
	MAv4 colour;
	float halfX;
	MAreal dummy;
	MAv4 *this;
	MAreal x;
	float x;
	float y;
	float width;
	float height;
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	unsigned int viewportWidth;
	float x;
	unsigned int viewportHeight;
	float y;
	MAreal x;
	float x;
	float y;
	float width;
	float height;
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	unsigned int viewportWidth;
	float x;
	unsigned int viewportHeight;
	float y;
}

void UntexturedSpritePacket::init(Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport) {
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	float brightness;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int i;
	float width;
	float height;
	MAv4 colour;
	MAreal dummy;
	MAv4 *this;
	float x;
	float y;
	float width;
	float height;
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	unsigned int viewportWidth;
	float x;
	unsigned int viewportHeight;
	float y;
	float x;
	float y;
	float width;
	float height;
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	unsigned int viewportWidth;
	float x;
	unsigned int viewportHeight;
	float y;
}
