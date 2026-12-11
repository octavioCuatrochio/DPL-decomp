// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MATERIALS_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MATERIALS_H

extern int envMapContrast;
extern float carRefractionIndex_g;
extern unsigned int envMapAlphaPower_g;
extern float envMapMinAlpha;
extern unsigned int envMapSunPower_g;
extern float envMapSkyColourRed;
extern float envMapSkyColourGreen;
extern float envMapSkyColourBlue;
extern uint8 *envMapPalettes[2];
extern uint8 *envMapImages[2];
extern unsigned int envMapSourceWidth[2];
extern unsigned int envMapSourceHeight[2];

void initDummyMaterials();
void drawEnvMap(MAm4 &worldToCamera, MAv4 sunDirection);
float power(float x, float e);
void reserveEnvMaps();
Material* getDummyMaterial(unsigned int bin);
Material* getMovieFrameMaterial();
Material* getShadowMaterial();
Texture* getEnvMapTexture(unsigned int which);
uint64 getEnvMapTEX0(unsigned int which);
uint64 getEnvMapPRIM();
unsigned int getEnvMapAddr(unsigned int which);
Texture* getFogClutTexture();
unsigned int getFogClutAddr();
uint8* getFogClutPixmap();
void showEnvMap(PS2Viewport *viewport);
void _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_materials.cppHmaaaa();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_MATERIALS_H
