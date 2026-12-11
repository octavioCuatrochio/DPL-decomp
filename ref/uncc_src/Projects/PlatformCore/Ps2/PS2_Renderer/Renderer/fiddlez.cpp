// STATUS: NOT STARTED

#include "fiddlez.h"

struct FiddleZ : GifPacket {
private:
	A_D xyoffset;
	struct {
		A_D texflush;
		A_D scissor;
		A_D frame;
		A_D dthe;
		A_D fba;
		A_D test;
		A_D texa;
		A_D tex0;
		A_D tex1;
		A_D prim;
		A_D rgbaq;
		UncolouredTexturedSpriteRegs sprite[40];
	} copyGToA;
	A_D frameRestore;
	A_D xyoffsetRestore;
	
public:
	FiddleZ& operator=();
	FiddleZ();
	FiddleZ();
	void init();
};

uint32 fogZ;
FiddleZ fiddleZ_g;

void FiddleZ::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
}

void initFiddleZ() {}

GifPacket* getFiddleZ() {}
