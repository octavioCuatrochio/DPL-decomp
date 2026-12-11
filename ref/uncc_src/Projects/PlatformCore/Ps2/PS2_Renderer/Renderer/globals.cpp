// STATUS: NOT STARTED

#include "globals.h"

float maxLodThreshold_g;
float minLodThreshold_g;
bool perspective_g = true;
float orthogonalScale_g = 1.f;
bool occludersFrozen_g;
bool freezeOccluders_g;
unsigned int carEnvMapAlpha_g = 64;
StaticSubModel *boxSubModel_g;
Model *boxModel_g;
bool useBlob_g;
float redTint_g;
float greenTint_g;
float blueTint_g;
int textureTotal_g = 0;
int k_bias_g = 0;
bool useEnvMap = false;
float carShadowPushAmount_g = 1.0002f;
float carShadowOffsetAmount_g = -150.f;
float pedShadowPushAmount_g = 1.0002f;
float pedShadowOffsetAmount_g = -150.f;
unsigned int screenWidth_g = 640;
unsigned int screenHeight_g = 512;
unsigned int displayWidth_g = 640;
unsigned int displayHeight_g = 512;
bool inInterrupt_g = false;
bool lastFrameReset_g = false;
bool inViewportDraw_g = false;
bool instrumentFunctionsEnabled_g = false;
MAv4 ambientTint;
MAv4 sunTint;
uint128 viewDirection_g;
unsigned int numParticles_g;
long long unsigned int cameraPosition_g[10];
MAm4 *worldToCamera_g;
long long unsigned int frozenOccluderWorldToCamera_g[4];
uint128 froenOccluderCameraPosition_g;
unsigned char realBinNumber_g[256];
short unsigned int binProperties_g[91];
int textureCount_g[20][8][2];
int biggestTexture_g[8];

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
}

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_globals.cppgsaaaa() {}
