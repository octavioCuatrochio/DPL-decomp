// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GLOBALS_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GLOBALS_H

typedef long long unsigned int uint128_t;
typedef uint128_t uint128;
extern float maxLodThreshold_g;
extern float minLodThreshold_g;
extern bool perspective_g;
extern float orthogonalScale_g;
extern bool occludersFrozen_g;
extern bool freezeOccluders_g;
extern unsigned int carEnvMapAlpha_g;
extern StaticSubModel *boxSubModel_g;
extern Model *boxModel_g;
extern bool useBlob_g;
extern float redTint_g;
extern float greenTint_g;
extern float blueTint_g;
extern int textureTotal_g;
extern int k_bias_g;
extern bool useEnvMap;
extern float carShadowPushAmount_g;
extern float carShadowOffsetAmount_g;
extern float pedShadowPushAmount_g;
extern float pedShadowOffsetAmount_g;
extern unsigned int screenWidth_g;
extern unsigned int screenHeight_g;
extern unsigned int displayWidth_g;
extern unsigned int displayHeight_g;
extern bool inInterrupt_g;
extern bool lastFrameReset_g;
extern bool inViewportDraw_g;
extern bool instrumentFunctionsEnabled_g;
extern MAv4 ambientTint;
extern MAv4 sunTint;
extern uint128 viewDirection_g;
extern unsigned int numParticles_g;
extern long long unsigned int cameraPosition_g[10];
extern MAm4 *worldToCamera_g;
extern long long unsigned int frozenOccluderWorldToCamera_g[4];
extern uint128 froenOccluderCameraPosition_g;
extern unsigned char realBinNumber_g[256];
extern short unsigned int binProperties_g[91];
extern int textureCount_g[20][8][2];
extern int biggestTexture_g[8];

void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_globals.cppgsaaaa();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GLOBALS_H
