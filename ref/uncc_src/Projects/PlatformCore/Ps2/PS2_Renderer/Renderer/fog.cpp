// STATUS: NOT STARTED

#include "fog.h"

struct FogPacket : GifPacket {
private:
	A_D xyoffset;
	A_D scissor;
	A_D frame;
	struct {
		A_D test;
		A_D alpha;
		A_D prim;
		A_D rgba;
		UncolouredSpriteRegs sprite[20];
	} clearAlpha;
	struct {
		A_D texflush;
		A_D test;
		A_D alpha;
		A_D fba;
		A_D prim;
		A_D rgba;
		UncolouredSpriteRegs sprite[20];
	} setAlpha;
	struct {
		A_D texflush;
		A_D frame;
		A_D tex0;
		A_D test;
		A_D alpha;
		A_D dthe;
		A_D dimx;
		A_D prim;
		A_D rgba;
		UncolouredTexturedSpriteRegs sprite[20];
	} fog;
	A_D xyoffsetRestore;
	A_D testRestore;
	A_D fogReg;
	
public:
	FogPacket& operator=();
	FogPacket();
	FogPacket();
	void init(Rect &screenRect, MAv4 colour);
};

static FogPacket fog;
unsigned char treeFogValues[256];

void FogPacket::init(Rect &screenRect, MAv4 colour) {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	int v;
	int v;
	uint64 low;
}

void initFog(unsigned int which, FogParameters &parameters) {
	uint32 *fogColour;
	uint8 *fogAlpha;
	unsigned int r;
	unsigned int g;
	unsigned int b;
	uint32 c;
	unsigned int nearDistance;
	float nearValue;
	float farValue;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	unsigned int i;
	unsigned int i;
	int j;
	int b;
	unsigned int i;
	int j;
	float distance;
	unsigned int i;
	int j;
}

GifPacket* getFogPacket(unsigned int which) {}

uint64 getFogValue(float distance) {
	unsigned int middle;
}
