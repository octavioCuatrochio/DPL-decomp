// STATUS: NOT STARTED

#include "viewport.h"

bool lockWorldToCamera_g = false;
float transformThreshold_g;
int numBits;
uint32 debugMaterial_g;
float debugMaterialBrightness_g;
float debugCubeSize;
unsigned int modelCounts_g[4];

PS2Viewport* PS2Viewport::PS2Viewport(PS2Renderer *renderer, unsigned int index, DrawFunction drawFunction, void *drawFunctionData) {
	PS2Viewport *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void PS2Viewport::displayModeChanged() {
	int viewportHeight;
	int viewportWidth;
	int viewportXPosition;
	int viewportYPosition;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	Rect screenRect;
}

void PS2Viewport::setAmbientLight(MAv4 colour) {
	MAreal dummy;
}

void PS2Viewport::setDirectionalLight(unsigned int which, MAv4 direction, MAv4 colour) {}

bool transformNotScaled(MAm4 &transform) {
	MAv4 tmp;
	MAm4 *this;
	float x;
	float result;
	MAm4 *this;
	float x;
	float result;
	MAm4 *this;
	float x;
	float result;
	MAm4 *this;
	float result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAv4 *this;
	MAreal result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	float result;
	float result;
	float result;
}

void extrudeBox(MAv4 *box, MAv4 direction, float length) {
	float dots[8];
	float dot;
	unsigned int closestIndex;
	float closestDot;
	float nearPlaneW;
	float directionY;
	float oneOnDirectionY;
	MAv4 a;
	MAv4 maxXZ;
	MAv4 minXZ;
	MAv4 result;
	MAreal dummy;
	unsigned int i;
	MAreal dummy;
	MAv4 *this;
	MAv4 &rhs;
	float result;
	float result;
	MAreal s;
	MAreal dummy;
	float result;
	MAreal s;
	float result;
	MAreal s;
	float result;
	MAreal s;
}

bool PS2Viewport::shadowVolumeVisible(Model *model, MAm4 &instanceToWorld, CFrustrum *occluderFrusta, ELodType lod, float extrusionLength) {
	MAm4 worldToInstance;
	long long unsigned int boundingBoxData[8];
	MAv4 *boundingBox;
	PS2Renderer *this;
	PS2Viewport *this;
	MAm4 *this;
	PS2Viewport *this;
	PS2Viewport *this;
	MAm4 *this;
	CFrustrum *this;
	MAv4 *points;
}

void PS2Viewport::addStaticInstance(SStaticInstance *instance, bool localLights) {
	Model *model;
	bool visible;
	int whichShadow;
	float extrusionLength;
	MAm4 &matrix;
	MAm4 *this;
	ELodType lhs;
	PS2Renderer *this;
	Model *this;
	int which;
	int which;
}

unsigned int PS2Viewport::addStaticInstances(SStaticInstance *instances, int n) {
	unsigned int result;
	Model **model;
	int *shadowToDraw;
	bool *visible;
	int i;
	SStaticInstance *instance;
	int whichShadow;
	float extrusionLength;
	MAm4 *this;
	Model *this;
	int which;
	int which;
	MAm4 &matrix;
	PS2Renderer *this;
	MAm4 *this;
}

unsigned int PS2Viewport::addStaticInstances(SLitStaticInstance *instances, int n) {
	unsigned int result;
	Model **model;
	int *shadowToDraw;
	bool *visible;
	int i;
	SLitStaticInstance *instance;
	int whichShadow;
	float extrusionLength;
	MAm4 *this;
	Model *this;
	int which;
	int which;
	MAm4 &matrix;
	PS2Renderer *this;
	MAm4 *this;
}

bool PS2Viewport::addCarInstance(SLinearMorphInstance *instance, bool localLights) {
	MAm4 cameraToWorld;
	float cameraToSunDot;
	Model *model;
	PS2Renderer *this;
	float extrusionLength;
	MAm4 &matrix;
	MAm4 *this;
	ELodType lhs;
	PS2Renderer *this;
	Model *this;
}

void PS2Viewport::addPedInstance(SPS2SimpleBonedInstance *instance, bool localLights) {
	Model *model;
	bool visible;
	int whichShadow;
	float extrusionLength;
	MAm4 &matrix;
	ELodType lhs;
	PS2Renderer *this;
	Model *this;
	int which;
	int which;
}

void PS2Viewport::addRuntimeModelInstance(SRunTimeModelInstance *instance, bool localLights) {
	SStaticInstance *staticInstance;
	SLitStaticInstance instance;
	uint128_t t2;
	uint128_t t1;
	SStaticInstance instance;
	uint128_t t1;
	uint128_t t2;
}

void PS2Viewport::addAntiShadowConeInstance(SAntiShadowConeInstance *instance) {
	ShadowModel *model;
	SStaticInstance staticInstance;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

void PS2Viewport::buildCameraToScreenMatrix() {
	float screenWidth;
	float screenHeight;
	float dist;
	float cx;
	float cz;
	float az;
	PS2Viewport *this;
	MAreal col2_0;
	MAreal col2_2;
	MAreal col3_2;
	MAreal col3_2;
	MAreal col2_2;
	MAreal col2_0;
	MAm4 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	MAreal x;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAm4 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void PS2Viewport::buildClipPlanes() {
	float screenWidth;
	float screenHeight;
	MAm4 planeToWorld;
	float d;
	float width;
	float height;
	PS2Renderer *this;
	PS2Viewport *this;
	uint128_t t1;
	uint128_t t2;
	PS2Renderer *this;
	uint128_t t2;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
}

void PS2Viewport::Render() {
	static float log2_s;
	PS2Viewport *this;
	DisplayList *this;
}

MAm4& PS2Viewport::getWorldToScreen() {
	uint128_t m3;
	uint128_t m2;
	uint128_t m1;
	uint128_t m0;
}

void PS2Viewport::addOccluders(CFrustrum *occluders) {
	MAm4 cameraToWorld;
	float xNear;
	float yNear;
	PS2Viewport *this;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t1;
	PS2Viewport *this;
	CFrustrum *this;
}

MAv4 PS2Viewport::getViewportPosition(MAv4 worldPosition) {
	MAv4 result;
	float x;
	float y;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

uint64 PS2Viewport::getScissor() {
	int left;
	int top;
	int width;
	int height;
	int scax0;
	int scax1;
	int scay0;
	int scay1;
}

uint64 PS2Viewport::getXYOffset() {
	int left;
	int top;
	int width;
	int height;
}

void PS2Viewport::setFog(float nearDistance, float nearValue, float farDistance, float farValue, MAv4 colour) {}

unsigned int PS2Viewport::getFogNearDistance() {
	MAv4 v;
	float result;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	MAreal y;
}

unsigned int PS2Viewport::getFogFarDistance() {
	MAv4 v;
	float result;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	MAreal y;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

void PS2Viewport::setFieldOfView(float fieldOfView) {}

void PS2Viewport::setViewportSize(float width, float height) {
	float prevWidth;
	float prevHeight;
}

void PS2Viewport::setViewportPosition(float x, float y) {
	float prevXPosition;
	float prevYPosition;
}

void PS2Viewport::setWorldToCamera(MAm4 &worldToCamera) {}

MAv4 PS2Viewport::getCameraScale() {
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

bool PS2Viewport::modelVisible(PI_MODEL_HANDLE modelHandle, MAm4 &instanceToWorld, float extrusionLength, uint32 roomMask) {
	Model *model;
}

bool PS2Viewport::boxVisible(MAv4 *box, bool bOccluderCheck, bool bAntiOccluderCheck, uint32 roomMask) {
	MAv4 *points;
	bool doOcclusion;
	bool doAntiOcclusion;
	uint32 roomMask;
}

void PS2Viewport::addRoadInstance(SStaticInstance *instance) {}

void PS2Viewport::addParticleInstance(SParticleGroupInstance *instance) {
	ParticleModel *model;
}

void PS2Viewport::addSprites(SSpriteInstance *sprites) {
	unsigned int nContainerID;
}

void PS2Viewport::addColourResponseInstance(SPerVertexColourResponseInstance *instance) {}

void PS2Viewport::addStrips(PS2StripInstance *strips) {
	unsigned int nContainerID;
}

void PS2Viewport::calculateCameraPosition() {
	MAm4 cameraToWorld;
}

float PS2Viewport::getMinX() {
	float zero;
	float one;
}

float PS2Viewport::getMaxX() {
	float zero;
	float one;
}

float PS2Viewport::getMinY() {
	float zero;
	float one;
}

float PS2Viewport::getMaxY() {
	float zero;
	float one;
}

float PS2Viewport::getHyperlowMaxZ() {
	MAv4 v;
	PS2Renderer *this;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
}

void PS2Viewport::setDOF(bool bONOFF, uint32 intesity, uint32 NbPixBlur, uint32 TexWidth, uint32 TexHeight, uint32 NbPass) {
	PS2Viewport *this;
}

void PS2Viewport::setGlow(bool bONOFF, uint32 intesity, uint32 NbPixBlur, uint32 TexWidth, uint32 TexHeight, uint32 NbPass) {
	PS2Viewport *this;
}

void PS2Viewport::setGlowLight(bool bONOFF, uint32 intensity, uint32 NbPixelBlur) {
	PS2Viewport *this;
}

unsigned int PS2Viewport::remainingInstances() {}

float mytrunc(float x) {
	uint32 xx;
	int shift;
}

float myfloor(float x) {
	uint32 xx;
	uint32 offset;
	int shift;
	uint32 mask;
}
