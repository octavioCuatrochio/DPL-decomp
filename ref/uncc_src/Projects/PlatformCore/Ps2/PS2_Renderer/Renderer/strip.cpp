// STATUS: NOT STARTED

#include "strip.h"

typedef struct {
	A_D st;
	A_D xyz;
} STStripVertexRegs;

typedef struct {
	A_D xyz;
} StripVertexRegs;

typedef struct {
	A_D rgba;
	StripVertexRegs vertex;
} StripRegs;

typedef struct {
	A_D rgba;
	STStripVertexRegs vertex;
} STStripRegs;

struct StripPacket : GifPacket {
private:
	A_D frame_m;
	A_D scissor_m;
	A_D xyoffset_m;
	A_D alpha_m;
	A_D tex0_m;
	A_D tex1_m;
	A_D dthe_m;
	A_D test_m;
	A_D prim_m;
	STStripRegs strips_m[0];
	
public:
	StripPacket& operator=();
	StripPacket();
	StripPacket();
	void init(Substance *substance, PS2StripInstance *strips, PS2Viewport *viewport);
};

struct UntexturedStripPacket : GifPacket {
private:
	A_D frame_m;
	A_D scissor_m;
	A_D xyoffset_m;
	A_D alpha_m;
	A_D dthe_m;
	A_D test_m;
	A_D prim_m;
	StripRegs strips_m[0];
	
public:
	UntexturedStripPacket& operator=();
	UntexturedStripPacket();
	UntexturedStripPacket();
	void init(Substance *substance, PS2StripInstance *strips, PS2Viewport *viewport);
};

void StripPacket::init(Substance *substance, PS2StripInstance *strips, PS2Viewport *viewport) {
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	float brightness;
	Texture *texture;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	unsigned int nloop;
	uint64 tag;
	uint64 low;
	Substance *this;
	Substance *this;
	uint64 low;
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
	uint64 low;
	Substance *this;
	Substance *this;
	unsigned int numRegisterSettings;
	Texture *this;
	unsigned int i;
	RegisterSetting *setting;
	Texture *this;
	unsigned int which;
	uint64 low;
	uint64 low;
	unsigned int i;
	MAv4 colour;
	MAreal dummy;
	MAv4 *this;
	unsigned int viewportWidth;
	unsigned int viewportHeight;
}

void UntexturedStripPacket::init(Substance *substance, PS2StripInstance *strips, PS2Viewport *viewport) {
	unsigned int viewportWidth;
	unsigned int viewportHeight;
	float brightness;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	unsigned int nloop;
	uint64 tag;
	uint64 low;
	Substance *this;
	Substance *this;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	MAv4 colour;
	MAreal dummy;
	MAv4 *this;
	unsigned int viewportWidth;
	unsigned int viewportHeight;
}
