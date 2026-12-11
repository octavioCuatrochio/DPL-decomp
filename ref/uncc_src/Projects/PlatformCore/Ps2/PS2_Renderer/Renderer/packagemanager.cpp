// STATUS: NOT STARTED

#include "packagemanager.h"

bool enableModelContainerCallbacks_g = true;
HashTable modelContainerHashTable_g;
PS2ModelContainerData *modelContainers_g[128];
ModelContainerPrivateData modelContainerPrivate_g[128];

Material* findMaterial(PI_MATERIAL_HANDLE handle, PS2ModelContainerData *thisContainer) {
	PS2ModelContainerData *materialLocation;
	unsigned int containerIndex;
	unsigned int materialIndex;
	Material *result;
	PS2ModelContainerData *this;
	unsigned int materialIndex;
	unsigned int index;
	int k;
	PS2ModelContainerData *this;
	unsigned int materialIndex;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void initPackageManager(PS2Renderer *renderer) {}

unsigned int numRegisteredContainers() {
	unsigned int result;
}

ModelContainerPrivateData* registerModelContainer(PS2ModelContainerData *container) {
	int k;
	PS2ModelContainerData *this;
}

void unregisterModelContainer(PS2ModelContainerData *container) {
	int k;
}

PS2ModelContainerData* findModelContainer(ModelContainerPrivateData **privateData, unsigned int index) {
	int k;
}

int getFreeContainerID() {
	unsigned int result;
}

void callModelContainerCallbacks() {
	PS2ModelContainer *modelContainer;
}

Model* getModel(PI_MODEL_HANDLE modelID) {
	PS2ModelContainerData *modelLocation;
	int k;
}

void resetLastFrame() {
	unsigned int i;
	PS2ModelContainerData *container;
	PS2ModelContainerData *this;
}

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_packagemanager.cpp6qaaaa() {}
