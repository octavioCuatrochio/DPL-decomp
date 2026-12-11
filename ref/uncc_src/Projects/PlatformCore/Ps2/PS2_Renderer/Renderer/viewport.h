// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VIEWPORT_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VIEWPORT_H

struct SStaticInstance : SInstanceBase {
	ELodType eLOD;
	float fAlpha;
};

struct SPS2SimpleBonedInstance {
	PI_MODEL_HANDLE hModel;
	MAm4 mtxWorldTransform;
	ELodType eLOD;
	float alpha;
	MAm4 *mtxBoneTransforms;
	bool bMorphing;
	unsigned int whichSubstance;
	unsigned int roomMask;
	float scale;
};

struct PS2Viewport {
private:
	PS2Renderer *renderer_m;
	unsigned int index_m;
	float width_m;
	float height_m;
	float xPosition_m;
	float yPosition_m;
	float fieldOfView_m;
	float distanceMultiplier_m;
	float aspectRatio_m;
	bool worldToCameraLocked_m;
	MAm4 lockedWorldToCamera_m;
	MAm4 worldToCamera_m;
	MAm4 cameraToScreen_m;
	MAm4 worldToScreen_m;
	MAv4 cameraPosition_m;
	MAv4 clipPlanes_m[5];
	MAv4 hyperlowNearPlane_m;
	unsigned int numOccluders_m;
	CFrustrum *occluders_m;
	MAv4 ambientColour_m;
	MAv4 lightDirections_m[3];
	MAv4 lightColours_m[3];
	MAv4 shadowDirection_m;
	float brightness_m;
	DrawFunction drawFunction_m;
	void *drawFunctionData_m;
	DisplayList *displayList_m;
	unsigned int numDrawnInstances_m;
	unsigned int totalNumInstances_m;
	MAv4 fogColour_m;
	float fogNearDistance_m;
	float fogFarDistance_m;
	float fogNearValue_m;
	float fogFarValue_m;
	bool fogParametersChanged_m;
	float motionBlur_m;
	uint32 DOFIntensity_m;
	uint32 DOFNbPixBlur_m;
	uint32 DOFWidth_m;
	uint32 DOFHeight_m;
	uint32 DOFBPP_m;
	uint32 DOFNbPass_m;
	uint32 BlurType_m;
	uint32 BlurIntensity_m;
	bool dofParametersChanged_m;
	uint32 GlowLightNbPixelBlur_m;
	uint32 GlowLightIntensity_m;
	bool GlowLightONOFF_m;
	bool GlowLightParametersChanged_m;
	
public:
	PS2Viewport& operator=();
	PS2Viewport(PS2Renderer *renderer, unsigned int index, DrawFunction drawFunction, void *drawFunctionData);
	PS2Viewport();
	void* getWrapperViewport();
	float getWidth();
	float getHeight();
	void setViewportSize(float width, float height);
	void setViewportPosition(float x, float y);
	void displayModeChanged();
	float getXPosition();
	float getYPosition();
	void setFieldOfView(float fieldOfView);
	float getFieldOfView();
	void setAspectRatio();
	float getAspectRatio();
	void setWorldToCamera(MAm4 &worldToCamera);
	MAm4& getWorldToCamera();
	void setAmbientLight(MAv4 colour);
	MAv4 getAmbientLight();
	void setShadowDirection();
	MAv4 getShadowDirection();
	void setDirectionalLight(unsigned int which, MAv4 direction, MAv4 colour);
	MAv4 getLightDirection();
	MAv4 getLightColour();
	MAv4 getCameraScale();
	void addStaticInstance(SStaticInstance *instance, bool localLights);
	unsigned int addStaticInstances(SLitStaticInstance *instances, int n);
	unsigned int addStaticInstances();
	void addRoadInstance(SStaticInstance *instance);
	bool addCarInstance(SLinearMorphInstance *instance, bool localLights);
	void addPedInstance(SPS2SimpleBonedInstance *instance, bool localLights);
	void addRuntimeModelInstance(SRunTimeModelInstance *instance, bool localLights);
	void addParticleInstance(SParticleGroupInstance *instance);
	void addColourResponseInstance(SPerVertexColourResponseInstance *instance);
	void addAntiShadowConeInstance(SAntiShadowConeInstance *instance);
	unsigned int remainingInstances();
	void addSprites(SSpriteInstance *sprites);
	void addStrips(PS2StripInstance *strips);
	void addOccluders(CFrustrum *occluders);
	MAv4 getCameraPosition();
	void calculateCameraPosition();
	void SetDisplayList();
	void Render();
	unsigned int getIndex();
	MAv4 getClipPlane();
	MAv4 getHyperlowNearPlane();
	MAm4& getWorldToScreen();
	void setBrightness();
	void setFog(float nearDistance, float nearValue, float farDistance, float farValue, MAv4 colour);
	void setMotionBlur();
	MAv4 getFogColour();
	unsigned int getFogNearDistance();
	unsigned int getFogFarDistance();
	float getFogNearValue();
	float getFogFarValue();
	float getMotionBlur();
	bool fogParametersChanged();
	void setFogParametersChanged();
	float getHyperlowMaxZ();
	float getEmissiveMax();
	bool dofParametersChanged();
	void setdofParametersChanged();
	void setDOF(bool bONOFF, uint32 intesity, uint32 NbPixBlur, uint32 TexWidth, uint32 TexHeight, uint32 NbPass);
	void setGlow(bool bONOFF, uint32 intesity, uint32 NbPixBlur, uint32 TexWidth, uint32 TexHeight, uint32 NbPass);
	int32 getDOFIntensity();
	uint32 getDOFNbPixBlur();
	uint32 getDOFWidth();
	uint32 getDOFHeight();
	uint32 getDOFBlurBPP();
	uint32 getDOFNbPass();
	uint32 getBlurType();
	uint32 getBlurIntensity();
	bool GlowLightParametersChanged();
	void setGlowLightParametersChanged();
	void setGlowLight(bool bONOFF, uint32 intensity, uint32 NbPixelBlur);
	uint32 getGlowLightIntensity();
	uint32 getGlowLightNbPixBlur();
	bool getGlowLightONOFF();
	void addRealStaticInstance();
	unsigned int getNumDrawnInstances();
	unsigned int getTotalNumInstances();
	float getBrightness();
	MAv4 getViewportPosition(MAv4 worldPosition);
	float getMinX();
	float getMaxX();
	float getMinY();
	float getMaxY();
	uint64 getScissor();
	uint64 getXYOffset();
	bool modelVisible(PI_MODEL_HANDLE modelHandle, MAm4 &instanceToWorld, float extrusionLength, uint32 roomMask);
	bool boxVisible(MAv4 *box, bool bOccluderCheck, bool bAntiOccluderCheck, uint32 roomMask);
	float getEffectiveZNear();
private:
	void buildCameraToScreenMatrix();
	void buildClipPlanes();
	bool shadowVolumeVisible(Model *model, MAm4 &instanceToWorld, CFrustrum *occluderFrusta, ELodType lod, float extrusionLength);
};

extern bool lockWorldToCamera_g;
extern float transformThreshold_g;
extern int numBits;
extern uint32 debugMaterial_g;
extern float debugMaterialBrightness_g;
extern float debugCubeSize;
extern unsigned int modelCounts_g[4];

bool transformNotScaled(MAm4 &transform);
void extrudeBox(MAv4 *box, MAv4 direction, float length);
MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
float mytrunc(float x);
float myfloor(float x);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_VIEWPORT_H
