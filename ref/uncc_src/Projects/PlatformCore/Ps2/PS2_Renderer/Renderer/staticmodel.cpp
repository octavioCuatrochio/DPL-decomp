// STATUS: NOT STARTED

#include "staticmodel.h"

struct StaticSubModel : SubModel {
	StaticSubModel& operator=();
	StaticSubModel();
	StaticSubModel();
	void addModel(DisplayList *displayList, MAm4 *subModelToInstance, void *instance, MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha, bool fadeTest);
	DmaEntry* addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer);
	DmaEntry* addInstance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest);
	DmaEntry* addD4Instance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest);
	DmaEntry* addD4LitInstance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest);
	DmaEntry* addD4LitInstanceWithGif(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest, unsigned int reg, uint64 data, bool noDirectionalAmbient);
	DmaEntry* addLitInstance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest);
};

struct VuDLInstance : VuInstance {
protected:
	uint32 prim_m;
	uint32 localLight_m;
	uint32 alpha_m;
	unsigned int qwalign_m[2];
	
public:
	VuDLInstance& operator=();
	VuDLInstance();
	VuDLInstance();
	void setFlags();
	void setAlpha();
	void setAlignment();
	void setPrim();
};

struct VuD4DLInstance : VuInstance {
protected:
	uint32 prim_m;
	uint32 localLight_m;
	uint32 alpha_m;
	float stTransform1_m[2];
	float reflectiveWeight_m;
	float stTransform2_m[2];
	float emissiveWeight_m;
	
public:
	VuD4DLInstance& operator=();
	VuD4DLInstance();
	VuD4DLInstance();
	void setFlags();
	void setAlpha();
	void setAlignment();
	void setPrim();
	void setColourWeights();
	void setSTTransform();
};

struct VuD4LitDLInstance : VuInstance {
protected:
	uint32 prim_m;
	uint32 localLight_m;
	uint32 alpha_m;
	float stTransform1_m[2];
	float reflectiveWeight_m;
	float stTransform2_m[2];
	float emissiveWeight_m;
	packedMAv4 ambientColour_m;
	packedMAv4 sunDirection_m;
	packedMAv4 sunColour_m;
	unsigned int qwalign_m[3];
	
public:
	VuD4LitDLInstance& operator=();
	VuD4LitDLInstance();
	VuD4LitDLInstance();
	void setFlags();
	void setAlpha();
	void setAlignment();
	void setPrim();
	void setColourWeights();
	void setSTTransform();
	void setAmbientColour();
	void setSunDirection();
	void setSunColour();
};

struct VuD4LitDLInstanceWithGif : VuInstance {
protected:
	uint32 prim_m;
	uint32 localLight_m;
	uint32 alpha_m;
	float stTransform1_m[2];
	float reflectiveWeight_m;
	float stTransform2_m[2];
	float emissiveWeight_m;
	packedMAv4 ambientColour_m;
	packedMAv4 sunDirection_m;
	packedMAv4 sunColour_m;
	unsigned int pad_m[3];
	unsigned int gifTag_m[3];
	unsigned int gifData_m[3];
	unsigned int qwalign_m[2];
	
public:
	VuD4LitDLInstanceWithGif& operator=();
	VuD4LitDLInstanceWithGif();
	VuD4LitDLInstanceWithGif();
	void setFlags();
	void setAlpha();
	void setAlignment();
	void setPrim();
	void setColourWeights();
	void setSTTransform();
	void setAmbientColour();
	void setSunDirection();
	void setSunColour();
	void setGif();
};

struct VuLitDLInstance : VuInstance {
protected:
	uint32 prim_m;
	uint32 localLight_m;
	uint32 alpha_m;
	packedMAv4 ambientColour_m;
	packedMAv4 sunDirection_m;
	packedMAv4 sunColour_m;
	unsigned int qwalign_m[1];
	
public:
	VuLitDLInstance& operator=();
	VuLitDLInstance();
	VuLitDLInstance();
	void setFlags();
	void setAlpha();
	void setAlignment();
	void setAmbientColour();
	void setSunDirection();
	void setSunColour();
	void setPrim();
};

float noMoodLighting_g = 0.5f;
void *debugGeometryPtr_g;
unsigned int testModel_g;
float substanceScrollSpeed_g = 0.008f;
Substance *subModelSubstance = NULL;
MAm4 stTransform_g;

DmaEntry* StaticSubModel::addInstance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	bool fadeTest;
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	VuDLInstance *instance;
	MAm4 subModelToWorld;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	VuInstance *this;
	VuInstance *this;
	unsigned int viewport;
	unsigned int alpha;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuDLInstance *this;
	bool fadeAlpha;
	VuDLInstance *this;
	unsigned int alpha;
	VuDLInstance *this;
	VuDLInstance *this;
	VuDLInstance *this;
}

DmaEntry* StaticSubModel::addD4Instance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	bool fadeTest;
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	VuD4DLInstance *instance;
	MAm4 subModelToWorld;
	float reflectiveWeight;
	float emissiveWeight;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	VuInstance *this;
	VuInstance *this;
	unsigned int viewport;
	unsigned int alpha;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuD4DLInstance *this;
	bool fadeAlpha;
	VuD4DLInstance *this;
	unsigned int alpha;
	PS2Renderer *this;
	SubModel *this;
	VuD4DLInstance *this;
	float reflective;
	float emissive;
	VuD4DLInstance *this;
	MAv4 x;
	MAv4 x;
	VuD4DLInstance *this;
	VuD4DLInstance *this;
	VuD4DLInstance *this;
}

DmaEntry* StaticSubModel::addD4LitInstance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	bool fadeTest;
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	VuD4LitDLInstance *instance;
	MAm4 subModelToWorld;
	float reflectiveWeight;
	float emissiveWeight;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	VuInstance *this;
	VuInstance *this;
	unsigned int viewport;
	unsigned int alpha;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuD4LitDLInstance *this;
	bool fadeAlpha;
	VuD4LitDLInstance *this;
	bool fadeAlpha;
	VuD4LitDLInstance *this;
	bool fadeAlpha;
	VuD4LitDLInstance *this;
	unsigned int alpha;
	PS2Renderer *this;
	SubModel *this;
	VuD4LitDLInstance *this;
	float reflective;
	float emissive;
	VuD4LitDLInstance *this;
	MAv4 x;
	MAv4 x;
	VuD4LitDLInstance *this;
	VuD4LitDLInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuD4LitDLInstance *this;
	MAv4 x;
	VuD4LitDLInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuD4LitDLInstance *this;
	VuD4LitDLInstance *this;
}

DmaEntry* StaticSubModel::addD4LitInstanceWithGif(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest, unsigned int reg, uint64 data, bool noDirectionalAmbient) {
	bool fadeTest;
	unsigned int reg;
	uint64 data;
	bool noDirectionalAmbient;
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	VuD4LitDLInstanceWithGif *instance;
	MAm4 subModelToWorld;
	float reflectiveWeight;
	float emissiveWeight;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	VuInstance *this;
	VuInstance *this;
	unsigned int viewport;
	unsigned int alpha;
	VuInstance *this;
	unsigned int sizeInQW;
	VuD4LitDLInstanceWithGif *this;
	unsigned int reg;
	uint64 data;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuD4LitDLInstanceWithGif *this;
	bool fadeAlpha;
	bool noDirectionalAmbient;
	VuD4LitDLInstanceWithGif *this;
	bool fadeAlpha;
	bool noDirectionalAmbient;
	VuD4LitDLInstanceWithGif *this;
	bool fadeAlpha;
	bool noDirectionalAmbient;
	VuD4LitDLInstanceWithGif *this;
	unsigned int alpha;
	PS2Renderer *this;
	SubModel *this;
	VuD4LitDLInstanceWithGif *this;
	float reflective;
	float emissive;
	VuD4LitDLInstanceWithGif *this;
	MAv4 x;
	MAv4 x;
	VuD4LitDLInstanceWithGif *this;
	VuD4LitDLInstanceWithGif *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuD4LitDLInstanceWithGif *this;
	MAv4 x;
	VuD4LitDLInstanceWithGif *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuD4LitDLInstanceWithGif *this;
	VuD4LitDLInstanceWithGif *this;
}

DmaEntry* StaticSubModel::addLitInstance(MAm4 *subModelToInstance, void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, bool fadeTest) {
	bool fadeTest;
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	VuLitDLInstance *instance;
	MAm4 subModelToWorld;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	VuInstance *this;
	VuInstance *this;
	unsigned int viewport;
	unsigned int alpha;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuLitDLInstance *this;
	bool fadeAlpha;
	VuLitDLInstance *this;
	bool fadeAlpha;
	VuLitDLInstance *this;
	bool fadeAlpha;
	VuLitDLInstance *this;
	unsigned int alpha;
	VuLitDLInstance *this;
	VuLitDLInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuLitDLInstance *this;
	MAv4 x;
	VuLitDLInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuLitDLInstance *this;
	VuLitDLInstance *this;
}

void StaticSubModel::addModel(DisplayList *displayList, MAm4 *subModelToInstance, void *instance, MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha, bool fadeTest) {
	bool fadeTest;
	DmaBuffer *dmaBuffer;
	unsigned int whichSubstance;
	Substance *substance;
	uint64 fogValue;
	DisplayList *this;
	Material *this;
	unsigned int which;
	SubstanceReference *this;
	Substance *this;
	PS2Renderer *this;
	Substance *this;
	Substance *this;
	SLitStaticInstance litInstance;
	MAv4 screenPosition;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	float distance;
	MAreal dummy;
	Substance *this;
	SLitStaticInstance litInstance;
	MAv4 screenPosition;
	SLitStaticInstance *this;
	SStaticInstance *this;
	SInstanceBase *this;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	float distance;
	PS2Renderer *this;
	Substance *this;
	SLitStaticInstance litInstance;
	MAv4 screenPosition;
	float treeRange;
	float treeOffset;
	float colourVariation;
	float brightnessVariation;
	SLitStaticInstance *this;
	SStaticInstance *this;
	SInstanceBase *this;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	PS2Renderer *this;
	MAreal dummy;
	MAv4 *this;
	float distance;
	PS2Renderer *this;
	MAreal result;
	MAreal dummy;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	SLitStaticInstance litInstance;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	DmaEntry *geometryEntry;
	uint8 thisFrame;
	unsigned int instanceSize;
	DmaEntry *displayListStart;
	DmaEntry *displayListEnd;
	unsigned int lastFrame;
	DisplayList *this;
	DisplayList *this;
	DisplayList *this;
	StaticSubModel *this;
	DmaEntry *prev;
	DmaBuffer *dmaBuffer;
	DmaEntry *geometryEntry;
	SubModel *this;
	SubModel *this;
	unsigned int addr;
	Substance *this;
	Substance *this;
	Substance *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	MAm4 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

DmaEntry* StaticSubModel::addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer) {
	DmaEntry *geometryEntry;
	SubModel *this;
	SubModel *this;
	unsigned int addr;
}

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_staticmodel.cpp2jbaaa() {}
