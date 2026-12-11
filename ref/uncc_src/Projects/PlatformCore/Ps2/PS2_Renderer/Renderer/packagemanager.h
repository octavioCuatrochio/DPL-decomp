// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_PACKAGEMANAGER_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_PACKAGEMANAGER_H

struct ModelContainerPrivateData {
	SubModelPrivateData *subModelData;
	PS2ModelContainer *modelContainer;
	SubstancePrivateData *substanceData;
	TexturePrivateData *textureData;
	float cameraScaleX;
	float cameraScaleY;
};

extern bool enableModelContainerCallbacks_g;
extern HashTable modelContainerHashTable_g;
extern PS2ModelContainerData *modelContainers_g[128];
extern ModelContainerPrivateData modelContainerPrivate_g[128];

Material* findMaterial(PI_MATERIAL_HANDLE handle, PS2ModelContainerData *thisContainer);
void initPackageManager(PS2Renderer *renderer);
unsigned int numRegisteredContainers();
ModelContainerPrivateData* registerModelContainer(PS2ModelContainerData *container);
void unregisterModelContainer(PS2ModelContainerData *container);
PS2ModelContainerData* findModelContainer(ModelContainerPrivateData **privateData, unsigned int index);
int getFreeContainerID();
void callModelContainerCallbacks();
Model* getModel(PI_MODEL_HANDLE modelID);
void resetLastFrame();
void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_packagemanager.cpp6qaaaa();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_PACKAGEMANAGER_H
