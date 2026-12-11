// STATUS: NOT STARTED

#include "renderer.h"

enum EPS2_RendererMood {
	PS2Mood_None = 0,
	PS2Mood_DisplayMode = 1,
	PS2Mood_ScreenOffsetX = 2,
	PS2Mood_ScreenOffsetY = 3,
	PS2Mood_EnableColourClear = 4,
	PS2Mood_FrameRateHack = 5,
	PS2Mood_EmissiveAmount = 6,
	PS2Mood_Headlights = 7,
	PS2Mood_HeadlightIntensity = 8,
	PS2Mood_CarSpecularColour = 9,
	PS2Mood_CarSpecularIntensity = 10,
	PS2Mood_CarSpecularIntensityAwaySun = 11,
	PS2Mood_ShinyRoadTint = 12,
	PS2Mood_ShinyRoadIntensity = 13,
	PS2Mood_EnableLightGlow = 14,
	PS2Mood_LightGlowIntensity = 15,
	PS2Mood_NightLightGlow = 16,
	PS2Mood_TreeRange = 17,
	PS2Mood_TreeOffset = 18,
	PS2Mood_TreeColourVariation = 19,
	PS2Mood_TreeBrightnessVariation = 20,
	PS2Mood_ZoomRadius = 21,
	PS2Mood_ZoomShape = 22,
	PS2Mood_ZoomColour = 23,
	PS2Mood_ZoomSpeedThreshold = 24,
	PS2Mood_ZoomSpeedAmount = 25,
	PS2Mood_ZoomAmountOverride = 26,
	PS2Mood_ZoomCameraVelocity = 27,
	PS2Mood_TreeWallColour = 28,
	PS2Mood_Tripotron = 29
};

typedef void (*MovieCallback)(/* parameters unknown */);
unsigned int paTriggerAddr_g;
PS2Renderer *renderer_g = NULL;
bool stallIfNotReady_g = false;
static unsigned int currentColour = 0;
unsigned int virtualCounter_g;
bool inDrawIfReady = false;
unsigned int totalRuntimeSize = 0;
unsigned int totalRuntimeVertices = 0;
DisplayList *building_g;
Rect prevScreenRect_g;
int renderCPUSpeed_g;
unsigned int lodCounts[5];
unsigned int totalStatic;
unsigned int lastLodCounts[5];
unsigned int lastTotalStatic;
static unsigned int lastFrameTimes[30];
PS2Viewport *currentViewport_g;
unsigned int profilingCounter_g;
unsigned int maxTestedDma_g;

PS2Renderer* PS2Renderer::PS2Renderer() {
	unsigned int i;
}

void PS2Renderer::setDisplayMode() {}

PI_RESULT PS2Renderer::initialise(RendererDisplayMode displayMode) {
	uint32 fbrst;
	unsigned int i;
	PS2Renderer *this;
}

bool PS2Renderer::drawIfReady(MovieCallback movieCallback, void *movieCallbackData) {
	uint32 endTime;
	unsigned int i;
	GifPacket *lightingPacket;
	float totalTime;
	unsigned int i;
	DisplayList *this;
	int a;
	int result;
	FogParameters fogParameters;
	int viewportWidth;
	int viewportHeight;
	int viewportXPosition;
	int viewportYPosition;
	Rect screenRect;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Renderer *this;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	GifPacket *zoomBlurPacket;
	PS2Renderer *this;
	GifPacket *glowPacket;
	unsigned int glowPacketSize;
	PS2Renderer *this;
	PS2Renderer *this;
	GifPacket *trippyPacket;
	DisplayList *this;
	DisplayList *displayList;
	DisplayList *this;
	DisplayList *this;
	PS2Renderer *this;
	DisplayList *displayList;
	PS2Viewport *this;
	PS2Viewport *viewport;
	DisplayList *this;
	unsigned int i;
	PS2Renderer *this;
	unsigned int i;
	DisplayList *displayList;
	PS2Viewport *this;
	PS2Viewport *viewport;
	DisplayList *this;
	unsigned int i;
	DisplayList *this;
}

void PS2Renderer::setMood(EPS2_RendererMood mood_id, void *pData) {
	bool foundHeadLights;
	PS2Renderer *this;
	PS2Renderer *this;
}

void PS2Renderer::initMoodSettings() {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void TRIGGER_PA() {}

void PS2Renderer::setGameTime(float gameTime) {}

void PS2Renderer::setMovieMode(bool movieMode) {}

void PS2Renderer::drawViewport(unsigned int i) {
	DisplayList *displayList;
	PS2Viewport *this;
	DisplayList *this;
	PS2Viewport *viewport;
}

void PS2Renderer::vsyncHandler() {}

void PS2Renderer::vif1InterruptHandler() {}

void PS2Renderer::waitForVsync() {
	unsigned int oldVsyncCounter;
}

PS2ModelContainer* PS2Renderer::createRuntimeModelContainer(SRTModel *data) {
	unsigned int dataSize;
	PS2ModelContainer *container;
	unsigned int size;
}

PS2ModelContainer* PS2Renderer::createParticleModelContainer() {
	int containerID;
}

PS2ModelContainer* PS2Renderer::createModelContainer() {}

void PS2Renderer::deleteModelContainer(PS2ModelContainer *modelContainer) {}

PS2Viewport* PS2Renderer::createViewport(DrawFunction drawFunction, void *drawFunctionData) {
	unsigned int i;
}

PS2Viewport* PS2Renderer::createViewport2D(DrawFunction drawFunction, void *drawFunctionData) {
	unsigned int i;
}

void PS2Renderer::deleteViewport(PS2Viewport *viewport) {
	unsigned int i;
}

PS2RenderTarget* PS2Renderer::createRenderTarget(SRenderTarget *data) {}

void PS2Renderer::deleteRenderTarget(PS2RenderTarget *renderTarget) {}

void PS2Renderer::addMovieFrame(SPS2MovieInstance *instance) {}

float PS2Renderer::getDmaTime() {}

void PS2Renderer::captureNextFrame() {}

bool PS2Renderer::captureFinished() {}

unsigned int PS2Renderer::getNumberDebugOptions() {}

char* PS2Renderer::getDebugOptionName(unsigned int index) {}

int PS2Renderer::getDebugOptionMin(unsigned int index) {}

int PS2Renderer::getDebugOptionMax(unsigned int index) {}

int PS2Renderer::getDebugOptionValue(unsigned int index) {}

void PS2Renderer::setDebugOptionValue(unsigned int index, int value) {}

void PS2Renderer::setRendererMode(ERendererMode mode) {}

ERendererMode PS2Renderer::getRendererMode() {}

void* PS2Renderer::borrowRendererMemory(unsigned int size) {
	DisplayList *this;
}

void PS2Renderer::returnRendererMemory(void *block) {}

PS2Viewport* PS2Renderer::theSkyIsFalling() {
	bool gotOne;
	PS2Viewport *result;
	unsigned int i;
}

char* findNextLine(char *data, unsigned int *size) {}

void PS2Renderer::release() {}

void PS2Renderer::getBoundingBox(PI_MODEL_HANDLE handle, MAv4 *result) {
	Model *model;
}

bool PS2Renderer::dmaIsFull(unsigned int budget) {
	unsigned int dmaUsed;
	DisplayList *this;
}

unsigned int PS2Renderer::remainingDMA() {
	unsigned int dmaUsed;
	DisplayList *this;
}

unsigned int PS2Renderer::getLightingMode(PI_MODEL_HANDLE handle) {
	Model *model;
}

void PS2Renderer::setLightingMode(PI_MODEL_HANDLE handle, unsigned int mode) {
	Model *model;
}
