// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MODEL_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MODEL_H

enum ELodType {
	LT_ZERO = 0,
	LT_LODS = 1055,
	LT_FLAGS = 96,
	LT_LOW = 1,
	LT_HIGH = 2,
	LT_1 = 4,
	LT_2 = 8,
	LT_3 = 16,
	LT_NIGHT = 1024,
	LT_SHADOW = 32,
	LT_NOSHADOW = 0,
	LT_ALPHA = 128,
	LT_NOVISIBILITYTEST = 256,
	LT_CROSSFADE = 512,
	LT_CAMERADISTANCESET = 2048
};

struct SubModel {
protected:
	union {
	protected:
		Material *material_m;
		uint32 materialID_m;
	};
	uint16 vuInstanceAddress_m;
	uint8 numInstances_m;
	uint8 lastFrame_m;
	uint16 rawGeometrySizeInQW_m;
	uint8 geometryType_m;
	uint8 flags_m;
	union {
	protected:
		uint8 *rawGeometry_m;
		uint32 rawGeometryOffset_m;
	};
	DmaEntry *firstInstance_m;
	
public:
	SubModel& operator=();
	SubModel();
	SubModel();
	void packOldSubModel();
	void resolvePointers(PS2ModelContainerData *thisContainer, uint8 *base);
	void resetLastFrame();
	void initPrivateData(PI_MODEL_HANDLE modelHandle, uint16 subModelIndex);
	uint8* getRawGeometry();
	unsigned int rawGeometrySizeInQW();
	void setRawGeometrySizeInQW();
	uint8 getGeometryType();
	void initRuntimeModel(Material *material, unsigned int rawGeometrySize, uint8 *rawGeometry, bool linePrimitive);
	bool isPortal();
	Material* getMaterial();
	unsigned int getLightingMode();
	void setLightingMode();
};

struct LodInstance {
protected:
	union {
	protected:
		float *instanceRotation_m;
		uint32 rotationOffset_m;
	};
	union {
	protected:
		float *instanceTranslation_m;
		uint32 translationOffset_m;
	};
	union {
	protected:
		SubModel *subModel_m;
		uint32 subModelOffset_m;
	};
	
public:
	LodInstance& operator=();
	LodInstance();
	LodInstance();
	void resolvePointers(uint8 *base);
	void addModel(DisplayList *displayList, void *instance, MAv4 positionAndStScale, unsigned int viewport, bool localLights, uint8 numBones, int alpha, ELodType lodMask, ELodType requestedLod);
	SubModel* getSubModel();
	void initBoxModel(SubModel *subModel);
	void initRuntimeModel(SubModel *subModel);
};

struct Lod {
	float positionScale_m[3];
protected:
	float stScale_m;
	uint8 numLodInstances_m;
	uint8 flags_m;
	uint16 lodMask_m;
	union {
	protected:
		LodInstance *lodInstances_m;
		uint32 lodInstancesOffset_m;
		SubModel *subModels_m;
	};
	uint32 numTriangles_m;
	uint32 pad1;
	
public:
	Lod& operator=();
	Lod();
	Lod();
	void resolvePointers(uint8 *base);
	void addModel(DisplayList *displayList, void *instance, unsigned int viewport, bool localLights, uint8 numBones, int alpha, ELodType requestedLod, bool oldSubModelFormat);
	MAv4 getPositionScale();
	MAv4 getPositionAndStScale();
	LodInstance* getLodInstance();
	unsigned int getNumLodInstances();
	void initBoxModel(LodInstance *lodInstance);
	void initRuntimeModel(LodInstance *lodInstance);
	uint16 getLodMask();
	void setLodMask();
	unsigned int getNumTriangles();
	bool usesLodInstances();
};

struct Model {
protected:
	char identifier_m[4];
	uint8 numLod_m;
	uint8 numSubModels_m;
	uint8 numLodInstances_m;
	uint8 modelType_m;
	uint64 uid_m;
	float boundingBoxCorner_m[3];
	uint32 private_m;
	float boundingBoxSize_m[3];
	union {
	protected:
		uint32 shadowModelOffset_m;
		ShadowModel *shadowModel_m;
	};
	union {
	protected:
		uint32 bonePreTransformsOffset_m;
		MAm4 *bonePreTransforms_m;
	};
	uint8 numBones_m;
	uint8 shadowGeometryType_m;
	uint8 presentLods_m;
	uint8 emptyRuntimeModel_m;
	unsigned int pad1[2];
	Lod lod_m[0];
	
public:
	Model& operator=();
	Model();
	Model();
	void resolvePointers(PS2ModelContainerData *thisContainer, uint8 *base);
	unsigned int getNumSubModels();
	bool addModel(DisplayList *displayList, void *instance, unsigned int viewport, bool localLights, ELodType instanceLod);
	void addShadow(DisplayList *displayList, void *parent_instance, unsigned int viewport, unsigned int which, float extrusionLength);
	uint8 getModelType();
	Lod* getFirstLod();
	LodInstance* getFirstLodInstance();
	SubModel* getFirstSubModel();
	MAv4 getBoundingCircle();
	MAv4 getBoundingSphere();
	MAv4 getBoundingBoxSize();
	void getBoundingBox(MAv4 *boundingBox);
	uint64 getUID();
	void initBoxModel(LodInstance *lodInstance);
	void initRuntimeModel(LodInstance *lodInstance);
	bool hasShadow();
	float getShadowExtrusionLength(MAv4 shadowDirection, MAv4 instancePosition);
	void resetLastFrame();
	void setBoundingBox(MAv4 minPosition, MAv4 maxPosition);
	bool pointInBoundingBox(MAv4 position);
	void setPresentLods();
	unsigned int whichShadow(ELodType lod, bool modelVisible, ELodType thresholdLod);
	void setEmptyRuntimeModel();
	bool getEmptyRuntimeModel();
	unsigned int getNumLods();
	Lod* getLod();
	bool oldSubModelFormat();
	unsigned int getLightingMode();
	void setLightingMode(unsigned int mode);
};

extern float carShadowExtrusionLength_g;


#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MODEL_H
