// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_PARTICLEMODEL_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_PARTICLEMODEL_H

struct SParticleGroupInstance {
	float currentTime;
	PI_MODEL_HANDLE hParticleGroup;
	PI_MATERIAL_HANDLE hMaterial;
	float alpha;
	int whichSubstance;
};

struct ParticleModel {
private:
	uint16 vuInstanceAddress_m;
	uint8 numInstances_m;
	Material *material_m;
	unsigned int numParticles_m;
	unsigned int numBatches_m;
	unsigned int rawGeometrySizeInQW_m;
	EParticleType particleType_m;
	DmaEntry *firstInstance_m;
	DmaEntry *geometryEntry_m;
	uint16 lastFrame_m;
	uint8 *geometry_m;
	uint8 *batch_m[0];
	
public:
	ParticleModel& operator=();
	ParticleModel();
	ParticleModel();
	void create(unsigned int numParticles, Material *material, EParticleType particleType);
	void updateModel(SUpdateLineParticle *data);
	void updateModel();
	void addModel(DisplayList *displayList, SParticleGroupInstance *instance, unsigned int viewport);
	static unsigned int getSize(/* parameters unknown */);
private:
	DmaEntry* addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer);
	DmaEntry* addInstance(DmaEntry *prev, DmaBuffer *dmaBuffer, SParticleGroupInstance *particleInstance, unsigned int viewport);
};

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_PARTICLEMODEL_H
