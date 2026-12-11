// STATUS: NOT STARTED

#include "motionblur.h"

struct MotionBlurPacket : GifPacket {
private:
	A_D scissor1;
	A_D colclamp;
	A_D clamp;
	A_D xyoffset;
	A_D tex1;
	A_D dthe;
	A_D texflush;
	A_D test;
	A_D frame;
	A_D zbuf;
	A_D alpha;
	A_D tex0;
	A_D prim;
	TexturedSpriteRegs sprite[20];
	A_D clampRestore;
	A_D frameRestore;
	A_D xyoffsetRestore;
	
public:
	MotionBlurPacket& operator=();
	MotionBlurPacket();
	MotionBlurPacket();
	void init(Rect screenRect, float amount);
};

unsigned int motionBlurBias_g = 8;
static MotionBlurPacket motionBlurPacket_g;

void MotionBlurPacket::init(Rect screenRect, float amount) {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int v;
	int u;
	int v;
	uint64 low;
}

void initMotionBlur(unsigned int which, Rect &screenRect, float amount) {}

GifPacket* getMotionBlurPacket(unsigned int which) {}
