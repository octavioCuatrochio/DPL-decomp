// STATUS: NOT STARTED

#include "pedmodel.h"

struct PedSubModel : SubModel {
	PedSubModel& operator=();
	PedSubModel();
	PedSubModel();
	void addModel(DisplayList *displayList, void *parent_instance, MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones, bool localLights);
	DmaEntry* addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer);
	DmaEntry* addInstance(void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones);
	DmaEntry* addLitInstance(void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones);
};

typedef struct {
	uint32 unpack_m;
	miniPackedMAm4 boneToWorld_m;
	unsigned int qwalign_m[2];
} SmallPedBoneInstance;

struct VuPedInstance : VuInstance {
protected:
	float alpha_m;
	uint32 localLight_m;
	uint32 numBones_m;
	unsigned int qwalign_m[2];
	SmallPedBoneInstance bones_m[0];
	
public:
	VuPedInstance& operator=();
	VuPedInstance();
	VuPedInstance();
	void setLocalLight();
	void setNumBones();
	void setBoneToWorld(unsigned int instanceAddr, unsigned int bone, MAm4 *boneToWorld, bool newFormat);
	void setAlignment();
	void setAlpha();
};

struct VuLitPedInstance : VuInstance {
protected:
	float alpha_m;
	uint32 localLight_m;
	uint32 numBones_m;
	packedMAv4 ambientColour_m;
	packedMAv4 sunDirection_m;
	packedMAv4 sunColour_m;
	unsigned int qwalign_m[1];
	SmallPedBoneInstance bones_m[0];
	
public:
	VuLitPedInstance& operator=();
	VuLitPedInstance();
	VuLitPedInstance();
	void setLocalLight();
	void setNumBones();
	void setBoneToWorld(unsigned int instanceAddr, unsigned int bone, MAm4 *boneToWorld, bool newFormat);
	void setAmbientColour();
	void setSunDirection();
	void setSunColour();
	void setAlignment();
	void setAlpha();
};

float pedAADistance_g = 7.f;

static bool disableAA(MAm4 *instanceToWorld) {
	MAm4 objectToCamera;
	MAm4 &rhs;
	uint128_t m3;
	uint128_t m2;
	uint128_t m1;
	uint128_t m0;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
}

DmaEntry* PedSubModel::addInstance(void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones) {
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	VuPedInstance *instance;
	MAm4 *instanceToWorld;
	MAm4 subModelToWorld;
	MAm4 *boneToObject;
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
	VuPedInstance *this;
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	ELodType lhs;
	VuPedInstance *this;
	float alpha;
	VuPedInstance *this;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuPedInstance *this;
	VuPedInstance *this;
	unsigned int numBones;
	VuPedInstance *this;
	unsigned int numBones;
	unsigned int i;
	MAm4 boneToWorld;
	uint128_t m3;
	uint128_t m2;
	uint128_t m1;
	uint128_t m0;
	VuPedInstance *this;
}

DmaEntry* PedSubModel::addLitInstance(void *parent_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones) {
	unsigned int instanceVuAddr;
	unsigned int instanceSizeInQW;
	unsigned int instanceOffset;
	unsigned int instanceLoadSizeInQW;
	VuLitPedInstance *instance;
	MAm4 *instanceToWorld;
	MAm4 subModelToWorld;
	MAm4 *boneToObject;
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
	VuLitPedInstance *this;
	VuLitPedInstance *this;
	VuLitPedInstance *this;
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	ELodType lhs;
	VuLitPedInstance *this;
	float alpha;
	VuLitPedInstance *this;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuLitPedInstance *this;
	VuLitPedInstance *this;
	unsigned int numBones;
	VuLitPedInstance *this;
	unsigned int numBones;
	unsigned int i;
	MAm4 boneToWorld;
	uint128_t m3;
	uint128_t m2;
	uint128_t m1;
	uint128_t m0;
	VuLitPedInstance *this;
	MAv4 tint;
	MAv4 src;
	VuLitPedInstance *this;
	MAv4 sunDirection;
	VuLitPedInstance *this;
	MAv4 tint;
	MAv4 src;
	VuLitPedInstance *this;
}

DmaEntry* PedSubModel::addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer) {
	DmaEntry *geometryEntry;
	DmaNextEntry *entry;
	unsigned int addr;
	DmaNextEntry *entry;
}

void PedSubModel::addModel(DisplayList *displayList, void *parent_instance, MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones, bool localLights) {
	DmaBuffer *dmaBuffer;
	unsigned int whichSubstance;
	float scale;
	float oldStScale;
	Substance *substance;
	DisplayList *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	Material *this;
	unsigned int which;
	SubstanceReference *this;
	DmaEntry *geometryEntry;
	uint thisFrame;
	DisplayList *this;
}

void VuPedInstance::setBoneToWorld(unsigned int instanceAddr, unsigned int bone, MAm4 *boneToWorld, bool newFormat) {
	unsigned int boneLoadSize;
	unsigned int boneSize;
	unsigned int boneOffset;
	unsigned int destVUAddress;
	unsigned int count;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 *this;
	MAv4 x;
	int *ptr;
	MAm4 *this;
	MAv4 x;
	int *ptr;
	MAm4 *this;
	MAv4 x;
	int *ptr;
}

void VuLitPedInstance::setBoneToWorld(unsigned int instanceAddr, unsigned int bone, MAm4 *boneToWorld, bool newFormat) {
	unsigned int boneLoadSize;
	unsigned int boneSize;
	unsigned int boneOffset;
	unsigned int destVUAddress;
	unsigned int count;
	unsigned int destVUAddress;
	unsigned int count;
	MAm4 *this;
	MAv4 x;
	int *ptr;
	MAm4 *this;
	MAv4 x;
	int *ptr;
	MAm4 *this;
	MAv4 x;
	int *ptr;
}
