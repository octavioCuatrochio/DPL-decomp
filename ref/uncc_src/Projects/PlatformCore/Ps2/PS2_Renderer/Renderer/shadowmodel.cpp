// STATUS: NOT STARTED

#include "shadowmodel.h"

typedef float packedMAm4[12];

typedef struct {
	uint32 unpack_m;
	packedMAm4 boneToWorld_m;
	unsigned int qwalign_m[3];
} PedBoneInstance;

struct VuSHInstance : VuInstance {
protected:
	unsigned int frontColour_m[3];
	unsigned int backColour_m[3];
	float extrusionLength_m;
	uint32 invert_m;
	uint32 pad;
	
public:
	VuSHInstance& operator=();
	VuSHInstance();
	VuSHInstance();
	void setColours();
	void setExtrusionLength();
	void setAlignment();
	void setInvertNormal();
};

struct VuPedSHInstance : VuSHInstance {
protected:
	PedBoneInstance bones_m[0];
	
public:
	VuPedSHInstance& operator=();
	VuPedSHInstance();
	VuPedSHInstance();
	void setBoneToWorld(unsigned int instanceAddr, unsigned int bone, MAm4 *boneToWorld);
};

struct PreShadowPacket : GifPacket {
private:
	A_D texflush_m;
	A_D colclamp_m;
	A_D clamp_m;
	A_D fba_m;
	struct {
		A_D dthe_m;
		A_D alpha_m;
		A_D frame_m;
		A_D zbuf_m;
		A_D test_m;
		A_D scissor_m;
		A_D xyoffset_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredSpriteRegs sprite_m[20];
	} invert;
	A_D zbuf_m;
	A_D texflush2_m;
	A_D xyoffset_m;
	A_D scissor_m;
	
public:
	PreShadowPacket& operator=();
	PreShadowPacket();
	PreShadowPacket();
	void init();
};

struct ShadowBiasPacket : GifPacket {
private:
	A_D texflush_m;
	A_D colclamp_m;
	struct {
		A_D frame_m;
		A_D zbuf_m;
		A_D xyoffset_m;
		A_D scissor_m;
		A_D dthe_m;
		A_D test_m;
		A_D prim_m;
		A_D alpha_m;
		A_D rgba_m;
		UncolouredSpriteRegs sprite_m[20];
	} subtractBias;
	
public:
	ShadowBiasPacket& operator=();
	ShadowBiasPacket();
	ShadowBiasPacket();
	void init();
};

struct ShadowGToAPacket : GifPacket {
private:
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
		A_D rgba_m;
		UncolouredTexturedSpriteRegs sprite[40];
	} copyGToA;
	struct {
		A_D bitbltbuf;
		A_D trxreg;
		A_D trxdir;
		A_D data[128];
	} loadClut;
	
public:
	ShadowGToAPacket& operator=();
	ShadowGToAPacket();
	ShadowGToAPacket();
	void init();
};

struct ShadowApplyPacketDay : GifPacket {
private:
	struct {
		A_D texflush_m;
		A_D dthe_m;
		A_D zbuf_m;
		A_D clamp_m;
		A_D frame_m;
		A_D test_m;
		A_D tex0_m;
		A_D tex1_m;
		A_D texa_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredTexturedSpriteRegs sprite_m[20];
	} threshold1;
	struct {
		A_D texflush_m;
		A_D test_m;
		A_D tex0_m;
		A_D tex1_m;
		A_D alpha_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredTexturedSpriteRegs horizontal_m[20];
		UncolouredTexturedSpriteRegs vertical_m[20];
	} filter;
	struct {
		A_D texflush_m;
		A_D alpha_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredSpriteRegs sprite_m[20];
	} threshold2;
	struct {
		A_D texflush_m;
		A_D frame_m;
		A_D test_m;
		A_D tex0_m;
		A_D tex1_m;
		A_D texa_m;
		A_D alpha_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredTexturedSpriteRegs sprite_m[20];
	} applyStencil;
	struct {
		A_D dthe_m;
		A_D alpha_m;
		A_D frame_m;
		A_D test_m;
		A_D scissor_m;
		A_D xyoffset_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredSpriteRegs sprite_m[20];
	} invert;
	A_D clamp_m;
	A_D xyoffset_m;
	A_D scissor_m;
	A_D texa_m;
	A_D zbufRestore_m;
	
public:
	ShadowApplyPacketDay& operator=();
	ShadowApplyPacketDay();
	ShadowApplyPacketDay();
	void init();
};

struct ShadowApplyPacketNight : GifPacket {
private:
	struct {
		A_D texflush_m;
		A_D dthe_m;
		A_D zbuf_m;
		A_D clamp_m;
		A_D frame_m;
		A_D test_m;
		A_D tex0_m;
		A_D tex1_m;
		A_D texa_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredTexturedSpriteRegs sprite_m[20];
	} threshold1;
	struct {
		A_D texflush_m;
		A_D test_m;
		A_D tex0_m;
		A_D tex1_m;
		A_D alpha_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredTexturedSpriteRegs horizontal_m[20];
		UncolouredTexturedSpriteRegs vertical_m[20];
	} filter;
	struct {
		A_D texflush_m;
		A_D alpha_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredSpriteRegs sprite_m[20];
	} threshold2;
	struct {
		A_D texflush_m;
		A_D frame_m;
		A_D test_m;
		A_D tex0_m;
		A_D tex1_m;
		A_D texa_m;
		A_D alpha_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredTexturedSpriteRegs sprite_m[20];
	} applyStencil;
	struct {
		A_D dthe_m;
		A_D alpha_m;
		A_D frame_m;
		A_D test_m;
		A_D scissor_m;
		A_D xyoffset_m;
		A_D prim_m;
		A_D rgba_m;
		UncolouredSpriteRegs sprite_m[20];
	} invert;
	A_D clamp_m;
	A_D xyoffset_m;
	A_D scissor_m;
	A_D texa_m;
	A_D zbufRestore_m;
	
public:
	ShadowApplyPacketNight& operator=();
	ShadowApplyPacketNight();
	ShadowApplyPacketNight();
	void init();
};

struct ShadowSubstanceRegs {
	A_D alpha;
	A_D frame;
	A_D test;
	
	ShadowSubstanceRegs& operator=();
	ShadowSubstanceRegs();
	ShadowSubstanceRegs();
	void init();
};

bool invertShadows_g = false;
int shadowClutScale = 25;
static int prevShadowClutScale = -1;
static int prevEnableHeadLights = -1;
static int prevEnableHorizontalFilter_g = -1;
static int prevEnableVerticalFilter_g = -1;
static int prevFilterXOffset = -1;
static int prevFilterYOffset = -1;
static int prevThreshold2Value = -1;
static int prevApplyXOffset = -1;
static int prevApplyYOffset = -1;
static unsigned char shadowClut_g[1024];
static PreShadowPacket preShadowPacket_g;
static ShadowBiasPacket shadowBiasPacket_g;
static ShadowGToAPacket shadowGToAPacket_g;
static ShadowApplyPacketDay shadowApplyPacketDay_g;
static ShadowApplyPacketNight shadowApplyPacketNight_g;
ShadowSubstanceRegs shadowSubstanceRegs_g;

DmaEntry* ShadowModel::addInstance(DmaEntry *prev, DmaBuffer *dmaBuffer, void *parent_instance, MAv4 positionScale, unsigned int viewport, unsigned int which, float pushAmount, float offsetAmount, float extrusionLength) {
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	unsigned int numBones;
	unsigned int boneLoadSizeInQW;
	unsigned int lightColourIncrement;
	unsigned int lightColourDecrement;
	unsigned int colourIncrement;
	unsigned int colourDecrement;
	unsigned int invert;
	DmaEntry *itopEntry;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int destVUAddress;
	unsigned int count;
	VuSHInstance *instance;
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	VuInstance *this;
	MAv4 m2;
	MAv4 m1;
	VuSHInstance *this;
	VuSHInstance *this;
	unsigned int invert;
	PS2Renderer *this;
	VuSHInstance *this;
	VuSHInstance *this;
	VuSHInstance *this;
	float length;
	VuPedSHInstance *instance;
	MAm4 *boneTransforms;
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuInstance *this;
	MAv4 m2;
	MAv4 m1;
	VuSHInstance *this;
	VuSHInstance *this;
	unsigned int invert;
	unsigned int bone;
	VuSHInstance *this;
	VuSHInstance *this;
	float length;
}

void ShadowModel::addModel(DisplayList *displayList, void *parent_instance, uint16 modelHandle, unsigned int viewport, unsigned int which, float pushAmount, float offsetAmount, float extrusionLength) {
	DmaBuffer *dmaBuffer;
	Substance *substance;
	DisplayList *this;
	Material *this;
	SubstanceReference *this;
	DmaEntry *geometryEntry;
	unsigned int instanceSize;
	unsigned int thisFrame;
	DisplayList *this;
	ShadowModel *this;
	DmaEntry *prev;
	DmaBuffer *dmaBuffer;
	uint16 modelHandle;
	unsigned int which;
	DmaEntry *geometryEntry;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void PreShadowPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
}

void ShadowBiasPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
}

void ShadowGToAPacket::init() {
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	uint64 low;
	uint64 low;
	uint64 low;
}

void ShadowApplyPacketDay::init() {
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
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int x;
	int u;
	unsigned int i;
	int u;
	int u;
	uint64 low;
	uint64 low;
	unsigned int i;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	uint64 low;
}

void ShadowApplyPacketNight::init() {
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
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int x;
	int u;
	unsigned int i;
	int u;
	int u;
	uint64 low;
	uint64 low;
	unsigned int i;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	int u;
	int u;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	unsigned int i;
	uint64 low;
}

void ShadowSubstanceRegs::init() {
	uint64 low;
	uint64 low;
}

void initShadows() {
	PS2Renderer *this;
	PS2Renderer *this;
	unsigned int i;
	int j;
	int result;
	unsigned int i;
	int j;
}

void VuPedSHInstance::setBoneToWorld(unsigned int instanceAddr, unsigned int bone, MAm4 *boneToWorld) {
	MAm4 boneToWorldPrime;
	MAm4 positionScale;
	MAm4 positionScalePrime;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 &rhs;
	uint128_t m3;
	uint128_t m2;
	uint128_t m1;
	uint128_t m0;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

DmaEntry* ShadowModel::addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer, uint16 modelHandle, unsigned int which) {
	DmaEntry *geometryEntry;
}

void ShadowModel::resolvePointers() {
	uint32 offset;
}

GifPacket* getPreShadowPacket() {}

GifPacket* getShadowBiasPacket() {}

GifPacket* getShadowGToAPacket() {}

GifPacket* getShadowApplyPacket() {
	PS2Renderer *this;
}

u_long128* getShadowSubstanceRegs() {}

unsigned int getNumShadowSubstanceRegs() {}
