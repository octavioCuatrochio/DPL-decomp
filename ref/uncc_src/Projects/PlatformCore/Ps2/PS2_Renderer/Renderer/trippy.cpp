// STATUS: NOT STARTED

#include "trippy.h"

struct TrippyPacket : GifPacket {
private:
	A_D xyoffset;
	A_D scissor;
	struct {
		A_D texflush;
		A_D frame;
		A_D tex0;
		A_D tex1;
		A_D test;
		A_D dthe;
		A_D prim;
		uint128 spriteTag;
		PackedUncolouredTexturedSpriteRegs sprite[20];
	} copy;
	struct {
		uint128 tag;
		A_D frame;
		A_D test;
		A_D dthe;
		A_D prim;
		A_D rgba;
		A_D lines[5];
	} border;
	struct {
		A_D texflush;
		A_D frame;
		A_D tex0;
		A_D tex1;
		A_D clamp;
		A_D test;
		A_D dthe;
		A_D prim;
		struct {
			uint128 tag;
			A_D rgba;
			A_D alpha;
			uint128 spriteTag;
			PackedUncolouredTexturedSpriteRegs sprite[20];
		} pass[3];
	} apply;
	
public:
	TrippyPacket& operator=();
	TrippyPacket();
	TrippyPacket();
	void init(Rect &screenRect, float amount);
};

float trippySpeed_g[3] = {
	/* [0] = */ 1.f,
	/* [1] = */ -1.8f,
	/* [2] = */ 2.7f
};

float trippySize_g[3] = {
	/* [0] = */ 10.f,
	/* [1] = */ 12.f,
	/* [2] = */ 16.f
};

TrippyPacket trippy_g;

void TrippyPacket::init(Rect &screenRect, float amount) {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	int v;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	int x;
	int y;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int p;
	float angle;
	float dx;
	float dy;
	PS2Renderer *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint64 tag;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int i;
}

void initTrippy(Rect &screenRect, float amount) {}

GifPacket* getTrippyPacket() {}

unsigned int getTrippyPacketSize() {}
