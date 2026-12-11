// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_SHADOWMODEL_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_SHADOWMODEL_H

struct ShadowModel {
protected:
	struct {
		uint32 rawGeometrySizeInQW_m;
		DmaEntry *geometry_m;
		DmaEntry *firstInstance_m;
		DmaEntry *lastInstance_m;
		uint32 lastFrame_m;
		uint32 vuInstanceAddress_m;
		uint32 numInstances_m;
		uint16 pad_m;
		uint8 shadowGeometryType_m;
		uint8 numBones_m;
		float positionScale_m[3];
		union {
			uint32 rawGeometryOffset_m;
			u_long128 *rawGeometry_m;
		} rawGeometry;
	} shadowModels_m[2];
	
public:
	ShadowModel& operator=();
	ShadowModel();
	ShadowModel();
	void addModel(DisplayList *displayList, void *parent_instance, uint16 modelHandle, unsigned int viewport, unsigned int which, float pushAmount, float offsetAmount, float extrusionLength);
	void resolvePointers();
	bool exists();
protected:
	DmaEntry* addInstance(DmaEntry *prev, DmaBuffer *dmaBuffer, void *parent_instance, MAv4 positionScale, unsigned int viewport, unsigned int which, float pushAmount, float offsetAmount, float extrusionLength);
	DmaEntry* addModelGeometry(DmaEntry *prev, DmaBuffer *dmaBuffer, uint16 modelHandle, unsigned int which);
};

typedef struct {
	TexturedSpriteVertexRegs vertex[2];
} UncolouredTexturedSpriteRegs;

typedef struct {
	SpriteVertexRegs vertex[2];
} UncolouredSpriteRegs;

extern bool invertShadows_g;
extern int shadowClutScale;
extern ShadowSubstanceRegs shadowSubstanceRegs_g;

void initShadows();
GifPacket* getPreShadowPacket();
GifPacket* getShadowBiasPacket();
GifPacket* getShadowGToAPacket();
GifPacket* getShadowApplyPacket();
u_long128* getShadowSubstanceRegs();
unsigned int getNumShadowSubstanceRegs();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_SHADOWMODEL_H
