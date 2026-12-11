// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_RUNTIMEMODEL_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_RUNTIMEMODEL_H

struct RuntimeModel {
private:
	Model model_m;
	Lod lod_m;
	LodInstance lodInstance_m;
	uint8 *geometry_m;
	SubModel subModel_m;
	uint16 numVertices_m;
	uint16 numBatches_m;
	EStripType geomType_m;
	uint8 *batch_m[0];
	
public:
	RuntimeModel& operator=();
	RuntimeModel();
	RuntimeModel();
	void create(unsigned int numVertices, Material *material, EStripType geomType);
	void update(SUpdateModel *data);
	void resetLastFrame();
};

unsigned int runtimeModelSize(unsigned int numVertices, EStripType geomType);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_RUNTIMEMODEL_H
