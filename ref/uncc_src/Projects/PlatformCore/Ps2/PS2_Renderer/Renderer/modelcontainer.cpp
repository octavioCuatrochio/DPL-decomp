// STATUS: NOT STARTED

#include "modelcontainer.h"

typedef struct {
	SParticleGroup groupData;
	PS2ModelContainer *container;
} SParticleGroupInfo;

unsigned int lastUsedTextureData = 0;
unsigned int lastUsedSubstanceData = 0;
unsigned int highestUsedParticleData_g = 0;
unsigned int highestUsedTextureData_g = 0;
unsigned int highestUsedSubstanceData_g = 0;
SParticleGroupInfo particleModelData_g[300];
TexturePrivateData texturePrivateData_g[1100];
SubstancePrivateData substancePrivateData_g[1000];

void PS2ModelContainerData::registerRuntimeContainer(SRTModel *setupData) {
	Material *material;
	RuntimeModel *runtimeModel;
	unsigned int i;
	unsigned int i;
	Model *thisModel;
	unsigned int id;
	SubModel *subModel;
	unsigned int j;
	Model *this;
	Model *this;
}

void PS2ModelContainerData::registerContainer(bool override, unsigned int id) {
	unsigned int numTextures;
	unsigned int numSubstances;
	Model *firstModel;
	uint8 modelType;
	Model *this;
	PS2ModelContainerData *this;
	uint8 *base;
	unsigned int i;
	unsigned int i;
	Model *thisModel;
	unsigned int id;
	SubModel *subModel;
	unsigned int j;
	Model *this;
	Model *this;
	unsigned int i;
	TexturePrivateData *textureData;
	unsigned int i;
	TexturePrivateData *data;
	unsigned int textureIndex;
	TextureReference *this;
	TexturePrivateData *data;
	unsigned int textureIndex;
	TextureReference *this;
	unsigned int i;
	SubstancePrivateData *substanceData;
	unsigned int i;
	SubstancePrivateData *data;
	SubstancePrivateData *this;
	unsigned int substanceIndex;
	SubstancePrivateData *data;
	unsigned int substanceIndex;
}

void PS2ModelContainerData::freePrivateData() {
	unsigned int numTextures;
	unsigned int numSubstances;
	unsigned int i;
	unsigned int textureIndex;
	TextureReference *this;
	unsigned int i;
	unsigned int substanceIndex;
}

bool PS2ModelContainer::areYouDoneYet() {
	bool looping;
	bool finished;
	bool result;
	PS2Renderer *this;
	PS2ModelContainerData *this;
}

void PS2ModelContainer::endParticleModelContainer() {
	unsigned int dataSize;
	unsigned int i;
	unsigned int size;
	void *result;
	unsigned int id;
	unsigned int numModels;
	PS2ModelContainer *owner;
	unsigned int modelOffset;
	PS2Renderer *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void initParticleInfo() {
	unsigned int i;
}

void PS2ModelContainerData::resolvePointers(uint8 *base) {
	unsigned int i;
}

void PS2ModelContainerData::registerParticleContainer(unsigned int id, unsigned int numModels, PS2ModelContainer *owner) {
	unsigned int modelOffset;
}

void PS2ModelContainerData::unregisterContainer() {}

unsigned int PS2ModelContainerData::getNumSubModels() {
	unsigned int result;
	unsigned int i;
}

Model* PS2ModelContainerData::getModel(PI_MODEL_HANDLE modelID) {
	uint16 modelIndex;
}

unsigned int PS2ModelContainerData::getNumTextures() {}

unsigned int PS2ModelContainerData::getNumSubstances() {}

void PS2ModelContainerData::updateModel(SUpdateModel *data) {
	unsigned int nId;
}

void PS2ModelContainerData::resetLastFrame() {
	unsigned int modelIndex;
}

void PS2ModelContainerData::resetRuntimeLastFrame() {
	unsigned int modelIndex;
}

PS2ModelContainer* PS2ModelContainer::PS2ModelContainer(PS2Renderer *renderer, unsigned int containerID) {}

void PS2ModelContainer::registerRuntimeContainer(PS2ModelContainerData *data, SRTModel *setupData) {
	PS2ModelContainerData *this;
	PS2Renderer *this;
}

void PS2ModelContainer::registerContainer(PS2ModelContainerData *data, bool override, unsigned int id) {
	PS2ModelContainerData *this;
	PS2Renderer *this;
}

void PS2ModelContainer::unregisterContainer() {
	PS2Renderer *this;
}

void PS2ModelContainer::beginParticleModelContainer() {}

PI_MODEL_HANDLE PS2ModelContainer::addParticleModel(SParticleGroup *data) {
	unsigned int i;
	unsigned int containerId;
	unsigned int id;
	int a;
	int b;
	int result;
}

void PS2ModelContainer::updateParticleModel(SUpdateParticle *data) {
	unsigned int nId;
	PS2ModelContainerData *this;
	ParticleModel *model;
}

void PS2ModelContainer::updateParticleModel(SUpdateLineParticle *data) {
	unsigned int nId;
	PS2ModelContainerData *this;
	ParticleModel *model;
}

void PS2ModelContainer::updateModel(SUpdateModel *data) {
	int a;
	int b;
	int result;
	unsigned int nId;
	int a;
	int result;
	PS2ModelContainerData *this;
	SUpdateModel *data;
	unsigned int nId;
}

void PS2ModelContainer::setDrawFunction(DrawFunction drawFunction, void *drawFunctionData) {}

void PS2ModelContainer::draw() {}

void initModelContainers() {}

void resetLastFrameArray() {}

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_modelcontainer.cppmjaaaa() {}
