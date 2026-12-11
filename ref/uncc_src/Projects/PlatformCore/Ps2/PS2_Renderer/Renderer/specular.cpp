// STATUS: NOT STARTED

#include "specular.h"

typedef struct {
	uint64 rgba;
	uint64 xyz2;
} SpecularStripVertex;

typedef struct {
	uint128 tag1;
	A_D prim;
	uint128 tag2;
	SpecularStripVertex vertices[22];
} SpecularStrip;

struct PreRoadPacket : GifPacket {
private:
	A_D frame_m;
	A_D scissor_m;
	A_D xyoffset_m;
	A_D dthe_m;
	A_D test_m;
	A_D rgba_m;
	A_D prim_m;
	uint128 spriteTag_m;
	long unsigned int xyz2[40];
	
public:
	PreRoadPacket& operator=();
	PreRoadPacket();
	PreRoadPacket();
	void init();
};

struct SpecularPacket : GifPacket {
private:
	A_D frame_m;
	A_D zbuf_m;
	A_D scissor_m;
	A_D xyoffset_m;
	A_D dthe;
	A_D dimx;
	A_D test;
	A_D alpha;
	SpecularStrip strips[20];
	uint128 restoreTag;
	A_D zbufRestore;
	
public:
	SpecularPacket& operator=();
	SpecularPacket();
	SpecularPacket();
	void init(PS2Viewport *viewport);
	void update(PS2Viewport *viewport, MAv4 colour, float amount);
};

float specularPower_g;
static PreRoadPacket preRoadPacket_g;
static SpecularPacket specular_g;

void PreRoadPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int i;
}

void SpecularPacket::init(PS2Viewport *viewport) {
	float blockHeight;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int x;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	unsigned int y;
	unsigned int dx;
	uint64 tag;
	uint64 low;
}

void SpecularPacket::update(PS2Viewport *viewport, MAv4 colour, float amount) {
	float dist;
	float distSquared;
	float cameraYIncrement;
	float cameraXIncrement;
	float baseCameraX;
	PS2Viewport *this;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	unsigned int x;
	SpecularStripVertex *vertices;
	float cameraY;
	unsigned int y;
	float cameraYSquared;
	float cameraX;
	unsigned int dx;
	float d;
	MAreal result;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	float result;
	MAreal y;
	MAreal s;
	MAreal dummy;
	MAv4 x;
	uint64 tag;
	uint64 low;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

void updateSpecular(PS2Viewport *viewport, unsigned int which, MAv4 colour, float amount) {}

void initSpecular(PS2Viewport *viewport, unsigned int which) {}

void addSpecularPacket(unsigned int which, DisplayList *displayList) {}
