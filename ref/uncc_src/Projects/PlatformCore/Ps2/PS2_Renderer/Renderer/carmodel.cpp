// STATUS: NOT STARTED

#include "carmodel.h"

struct CarSubModel : SubModel {
	CarSubModel& operator=();
	CarSubModel();
	CarSubModel();
	void addModel(DisplayList *displayList, void *instance, MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha);
	DmaEntry* addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer, unsigned int shiny);
	DmaEntry* addInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha, unsigned int shiny);
private:
	DmaEntry* addLitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha);
	DmaEntry* addUnlitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha);
	DmaEntry* addShinyLitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, int envmapAlpha, uint64 alphaReg, uint64 testReg);
	DmaEntry* addShinyUnlitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, int envmapAlpha, uint64 alphaReg, uint64 testReg);
};

struct VuCarInstance : VuInstance {
protected:
	float damage1_m;
	float damage2_m;
	uint32 alpha_m;
	uint32 localLight_m;
	unsigned int pad_m[2];
	unsigned int qwalign_m[3];
	
public:
	VuCarInstance& operator=();
	VuCarInstance();
	VuCarInstance();
	void setLocalLight();
	void setAlpha();
	void setDamage();
	void setAlignment();
};

struct VuLitCarInstance : VuInstance {
protected:
	float damage1_m;
	float damage2_m;
	uint32 alpha_m;
	uint32 localLight_m;
	unsigned int pad_m[2];
	packedMAv4 ambientColour_m;
	packedMAv4 sunDirection_m;
	packedMAv4 sunColour_m;
	unsigned int qwalign_m[2];
	
public:
	VuLitCarInstance& operator=();
	VuLitCarInstance();
	VuLitCarInstance();
	void setLocalLight();
	void setAlpha();
	void setDamage();
	void setAlignment();
	void setAmbientColour();
	void setSunDirection();
	void setSunColour();
};

struct VuShinyCarInstance : VuInstance {
protected:
	float damage1_m;
	float damage2_m;
	uint32 alpha_m;
	uint32 localLight_m;
	unsigned int pad_m[2];
	float pad2_m[3][3];
	unsigned int envMap1TEX0_m[2];
	uint32 envMapAlpha_m;
	unsigned int envMapALPHAReg_m[2];
	uint32 pad3_m;
	unsigned int envMapTESTReg_m[2];
	uint32 pad4_m;
	unsigned int envMap2TEX0_m[2];
	uint32 pad5_m;
	unsigned int qwalign_m[2];
	
public:
	VuShinyCarInstance& operator=();
	VuShinyCarInstance();
	VuShinyCarInstance();
	void setLocalLight();
	void setAlpha();
	void setDamage();
	void setAlignment();
	void setEnvMapTEX0();
	void setEnvMapAlpha();
	void setEnvMapALPHAReg();
	void setEnvMapTESTReg();
};

struct VuShinyLitCarInstance : VuInstance {
protected:
	float damage1_m;
	float damage2_m;
	uint32 alpha_m;
	uint32 localLight_m;
	unsigned int pad_m[2];
	packedMAv4 ambientColour_m;
	packedMAv4 sunDirection_m;
	packedMAv4 sunColour_m;
	unsigned int envMap1TEX0_m[2];
	uint32 envMapAlpha_m;
	unsigned int envMapALPHAReg_m[2];
	uint32 pad3_m;
	unsigned int envMapTESTReg_m[2];
	uint32 pad4_m;
	unsigned int envMap2TEX0_m[2];
	uint32 pad5_m;
	unsigned int qwalign_m[2];
	
public:
	VuShinyLitCarInstance& operator=();
	VuShinyLitCarInstance();
	VuShinyLitCarInstance();
	void setLocalLight();
	void setAlpha();
	void setDamage();
	void setAlignment();
	void setAmbientColour();
	void setSunDirection();
	void setSunColour();
	void setEnvMapTEX0();
	void setEnvMapAlpha();
	void setEnvMapALPHAReg();
	void setEnvMapTESTReg();
};

bool useLodInstanceTransform_g;

DmaEntry* CarSubModel::addLitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha) {
	unsigned int instanceVuAddr;
	unsigned int instanceOffset;
	unsigned int instanceSizeInQW;
	unsigned int instanceLoadSizeInQW;
	VuLitCarInstance *instance;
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
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuLitCarInstance *this;
	VuLitCarInstance *this;
	VuLitCarInstance *this;
	VuLitCarInstance *this;
	VuLitCarInstance *this;
	float damage1;
	float damage2;
	VuLitCarInstance *this;
	unsigned int alpha;
	VuInstance *this;
	MAv4 m2;
	MAv4 m1;
	VuLitCarInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuLitCarInstance *this;
	MAv4 sunDirection;
	MAv4 *this;
	VuLitCarInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuLitCarInstance *this;
}

DmaEntry* CarSubModel::addUnlitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha) {
	unsigned int instanceVuAddr;
	unsigned int instanceOffset;
	unsigned int instanceSizeInQW;
	unsigned int instanceLoadSizeInQW;
	VuCarInstance *instance;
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
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuCarInstance *this;
	VuCarInstance *this;
	VuCarInstance *this;
	float damage1;
	float damage2;
	VuCarInstance *this;
	unsigned int alpha;
	VuInstance *this;
	MAv4 m2;
	MAv4 m1;
	VuCarInstance *this;
}

DmaEntry* CarSubModel::addShinyLitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, int envmapAlpha, uint64 alphaReg, uint64 testReg) {
	uint64 alphaReg;
	uint64 testReg;
	unsigned int instanceVuAddr;
	unsigned int instanceOffset;
	unsigned int instanceSizeInQW;
	unsigned int instanceLoadSizeInQW;
	VuShinyLitCarInstance *instance;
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
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuShinyLitCarInstance *this;
	VuShinyLitCarInstance *this;
	VuShinyLitCarInstance *this;
	VuShinyLitCarInstance *this;
	VuShinyLitCarInstance *this;
	float damage1;
	float damage2;
	VuShinyLitCarInstance *this;
	unsigned int alpha;
	VuInstance *this;
	MAv4 m2;
	MAv4 m1;
	VuShinyLitCarInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuShinyLitCarInstance *this;
	MAv4 x;
	VuShinyLitCarInstance *this;
	MAv4 tint;
	MAv4 src;
	MAv4 *this;
	MAv4 *this;
	VuShinyLitCarInstance *this;
	uint64 tex01;
	uint64 tex02;
	VuShinyLitCarInstance *this;
	VuShinyLitCarInstance *this;
	uint64 alpha;
	VuShinyLitCarInstance *this;
	uint64 test;
	VuShinyLitCarInstance *this;
}

DmaEntry* CarSubModel::addShinyUnlitInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, int alpha, int envmapAlpha, uint64 alphaReg, uint64 testReg) {
	uint64 alphaReg;
	uint64 testReg;
	unsigned int instanceVuAddr;
	unsigned int instanceOffset;
	unsigned int instanceSizeInQW;
	unsigned int instanceLoadSizeInQW;
	VuShinyCarInstance *instance;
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
	VuInstance *this;
	unsigned int viewport;
	VuInstance *this;
	unsigned int sizeInQW;
	VuInstance *this;
	MAv4 positionAndStScale;
	MAv4 *this;
	VuShinyCarInstance *this;
	VuShinyCarInstance *this;
	VuShinyCarInstance *this;
	float damage1;
	float damage2;
	VuShinyCarInstance *this;
	unsigned int alpha;
	VuInstance *this;
	MAv4 m2;
	MAv4 m1;
	VuShinyCarInstance *this;
	uint64 tex01;
	uint64 tex02;
	VuShinyCarInstance *this;
	VuShinyCarInstance *this;
	uint64 alpha;
	VuShinyCarInstance *this;
	uint64 test;
	VuShinyCarInstance *this;
}

DmaEntry* CarSubModel::addInstance(void *par_instance, DmaEntry *prev, DmaBuffer *dmaBuffer, MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha, unsigned int shiny) {
	unsigned int shiny;
	DmaEntry *instanceEntry;
}

DmaEntry* CarSubModel::addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer, unsigned int shiny) {
	DmaEntry *geometryEntry;
	unsigned int addr;
}

void CarSubModel::addModel(DisplayList *displayList, void *instance, MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha) {
	DmaBuffer *dmaBuffer;
	unsigned int whichSubstance;
	Substance *substance;
	DisplayList *this;
	Material *this;
	unsigned int which;
	SubstanceReference *this;
	Substance *this;
	EEnvMapType shiny;
	DmaEntry *geometryEntry;
	uint8 thisFrame;
	bool isNew;
	float damage;
	MAv4 colour;
	Substance *this;
	DisplayList *this;
}
