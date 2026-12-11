// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MODELCONTAINER_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MODELCONTAINER_H

struct SRTModel {
	int nModelContainerID;
	int nNumRTModels;
	int nNumVerticesPerRTModel;
	PI_MATERIAL_HANDLE hMaterial;
	EStripType eType;
};

struct SUpdateModel {
	int nNumVertices;
	SStripVertexPNTC *pVertices;
	PI_MODEL_HANDLE hModel;
};

struct PS2ModelContainerData {
private:
	char ident_m[4];
	uint16 containerID_m;
	uint8 beenRegistered_m;
	uint8 pad;
	uint64 UID_m;
	union {
	private:
		EContainerType containerType_m;
		uint32 containerTypeUINT32_m;
	};
	uint32 numModels_m;
	union {
	private:
		Tsc *tsc_m;
		uint32 tscOffset_m;
	};
	ModelContainerPrivateData *privateData_m;
	union {
	private:
		Model *models_m[0];
		unsigned int modelsOffset_m[0];
	};
	
public:
	PS2ModelContainerData& operator=();
	PS2ModelContainerData();
	PS2ModelContainerData();
	void registerRuntimeContainer(SRTModel *setupData);
	void registerParticleContainer(unsigned int id, unsigned int numModels, PS2ModelContainer *owner);
	void registerContainer(bool override, unsigned int id);
	void unregisterContainer();
	unsigned int getContainerID();
	EContainerType getContainerType();
	unsigned int getNumModels();
	unsigned int getNumSubModels();
	unsigned int getNumTextures();
	unsigned int getNumSubstances();
	void updateModel(SUpdateModel *data);
	Model* getModel(PI_MODEL_HANDLE modelID);
	Tsc* getTsc();
	void freePrivateData();
	void setCameraScale();
	ModelContainerPrivateData* getPrivateData();
	void resetLastFrame();
	void resetRuntimeLastFrame();
private:
	void resolvePointers(uint8 *base);
};

struct PS2ModelContainer {
private:
	PS2Renderer *renderer_m;
	PS2ModelContainerData *data_m;
	DrawFunction drawFunction_m;
	void *drawFunctionData_m;
	int unregisterTime_m;
	bool releasing_m;
	unsigned int particleContainerID_m;
	unsigned int numParticleModels_m;
	float cameraScaleX_m;
	float cameraScaleY_m;
	unsigned int highestUsedVertex_m;
	unsigned int highestUsedModel_m;
	unsigned int maxNumVertices_m;
	
public:
	PS2ModelContainer& operator=();
	PS2ModelContainer(PS2Renderer *renderer, unsigned int containerID);
	PS2ModelContainer();
	void registerRuntimeContainer(PS2ModelContainerData *data, SRTModel *setupData);
	void registerContainer(PS2ModelContainerData *data, bool override, unsigned int id);
	void unregisterContainer();
	bool areYouDoneYet();
	PS2ModelContainerData* getData();
	void updateModel(SUpdateModel *data);
	void beginParticleModelContainer();
	PI_MODEL_HANDLE addParticleModel(SParticleGroup *data);
	void endParticleModelContainer();
	void updateParticleModel(SUpdateLineParticle *data);
	void updateParticleModel();
	void setDrawFunction(DrawFunction drawFunction, void *drawFunctionData);
	void draw();
};

extern unsigned int lastUsedTextureData;
extern unsigned int lastUsedSubstanceData;
extern unsigned int highestUsedParticleData_g;
extern unsigned int highestUsedTextureData_g;
extern unsigned int highestUsedSubstanceData_g;
extern SParticleGroupInfo particleModelData_g[300];
extern TexturePrivateData texturePrivateData_g[1100];
extern SubstancePrivateData substancePrivateData_g[1000];

void initParticleInfo();
void initModelContainers();
void resetLastFrameArray();
void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_modelcontainer.cppmjaaaa();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MODELCONTAINER_H
