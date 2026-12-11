// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_STATICMODEL_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_STATICMODEL_H

typedef float packedMAv4[3];

struct VuInstance {
protected:
	miniPackedMAm4 objectToWorld_m;
	packedMAv4 positionScale_m;
	uint32 viewport_m;
	uint32 sizeInQW_m;
	float stScale_m;
	
public:
	VuInstance& operator=();
	VuInstance();
	VuInstance();
	unsigned int getSizeInQW();
	void setViewport();
	void setSizeInQW();
	void setPositionAndStScale();
	void setObjectToWorld();
};

extern float noMoodLighting_g;
extern void *debugGeometryPtr_g;
extern unsigned int testModel_g;
extern float substanceScrollSpeed_g;
extern Substance *subModelSubstance;
extern MAm4 stTransform_g;

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_staticmodel.cpp2jbaaa();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_STATICMODEL_H
