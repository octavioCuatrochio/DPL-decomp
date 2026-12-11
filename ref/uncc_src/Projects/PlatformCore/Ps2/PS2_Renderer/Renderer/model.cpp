// STATUS: NOT STARTED

#include "model.h"

float carShadowExtrusionLength_g = 5.f;

void SubModel::resolvePointers(PS2ModelContainerData *thisContainer, uint8 *base) {
	Substance *substance;
	unsigned int numSubstances;
	Material *this;
	unsigned int i;
	Material *this;
	unsigned int which;
	SubstanceReference *this;
	Substance *this;
	Substance *this;
	Substance *this;
}

void LodInstance::addModel(DisplayList *displayList, void *instance, MAv4 positionAndStScale, unsigned int viewport, bool localLights, uint8 numBones, int alpha, ELodType lodMask, ELodType requestedLod) {
	ELodType lodMask;
	ELodType requestedLod;
	MAm4 subModelToInstance;
	int geom_type;
	SubModel *this;
	ELodType lhs;
	ELodType lhs;
	ELodType lhs;
}

void Lod::addModel(DisplayList *displayList, void *instance, unsigned int viewport, bool localLights, uint8 numBones, int alpha, ELodType requestedLod, bool oldSubModelFormat) {
	bool oldSubModelFormat;
	unsigned int numLodInstances;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	MAreal w;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	Lod *this;
	unsigned int i;
	SubModel *subModel;
	MAm4 subModelToInstance;
	unsigned int i;
	SubModel *this;
	int geometryType;
	SubModel *this;
	bool fadeTest;
	ELodType lhs;
}

void Model::resolvePointers(PS2ModelContainerData *thisContainer, uint8 *base) {
	LodInstance *lodInstances;
	SubModel *subModel;
	bool d3Model;
	unsigned int i;
	Model *this;
	Model *this;
	Lod *this;
	Lod *this;
	Lod *this;
	Lod *this;
	Lod *this;
	Lod *this;
	Lod *this;
	unsigned int i;
	uint8 *base;
	unsigned int i;
	uint8 *base;
	unsigned int i;
	Model *this;
	SubModel *this;
	uint32 rawGeometryOffset;
	uint32 materialID;
	Model *this;
}

bool Model::addModel(DisplayList *displayList, void *instance, unsigned int viewport, bool localLights, ELodType instanceLod) {
	int lodFade;
	uint16 originalLod;
	uint16 highestLod;
	uint16 lod;
	bool result;
	unsigned int bit;
	unsigned int i;
	Model *this;
	Model *this;
}

float Model::getShadowExtrusionLength(MAv4 shadowDirection, MAv4 instancePosition) {
	Model *this;
	Model *this;
	MAreal x;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal x;
}

void Model::setBoundingBox(MAv4 minPosition, MAv4 maxPosition) {
	MAv4 size;
	MAv4 *this;
}

bool Model::pointInBoundingBox(MAv4 position) {
	MAv4 v;
}

void SubModel::packOldSubModel() {
	uint32 materialID;
	uint32 rawGeometryOffset;
}

void SubModel::initPrivateData(PI_MODEL_HANDLE modelHandle, uint16 subModelIndex) {}

void SubModel::initRuntimeModel(Material *material, unsigned int rawGeometrySize, uint8 *rawGeometry, bool linePrimitive) {}

void LodInstance::initBoxModel(SubModel *subModel) {}

void LodInstance::initRuntimeModel(SubModel *subModel) {}

void LodInstance::resolvePointers(uint8 *base) {}

void Lod::resolvePointers(uint8 *base) {}

void Lod::initBoxModel(LodInstance *lodInstance) {}

void Lod::initRuntimeModel(LodInstance *lodInstance) {}

unsigned int Model::getLightingMode() {}

void Model::setLightingMode(unsigned int mode) {
	SubModel *subModel;
	unsigned int i;
	Model *this;
	SubModel *this;
	unsigned int mode;
	SubModel *this;
	unsigned int mode;
}

Lod* Model::getFirstLod() {}

LodInstance* Model::getFirstLodInstance() {
	Model *this;
}

SubModel* Model::getFirstSubModel() {
	uint32 sub_model_qw;
	Model *this;
	Model *this;
}

void Model::getBoundingBox(MAv4 *boundingBox) {
	MAv4 size;
}

void Model::addShadow(DisplayList *displayList, void *parent_instance, unsigned int viewport, unsigned int which, float extrusionLength) {
	float pushAmount;
	float offsetAmount;
	Model *this;
}

void Model::initBoxModel(LodInstance *lodInstance) {}

void Model::initRuntimeModel(LodInstance *lodInstance) {}

void Model::resetLastFrame() {
	Model *this;
	uint32 sub_model_qw;
	Model *this;
	Model *this;
	unsigned int i;
	Model *this;
}

unsigned int Model::whichShadow(ELodType lod, bool modelVisible, ELodType thresholdLod) {
	Model *this;
	Model *this;
}
