// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HEADLIGHT_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HEADLIGHT_H

extern float coneTruncation_g;
extern float extraDisplacement_g;
extern float extraConeLength_g;
extern float maxConeRadius;
extern float maxConeLength;

void initHeadLightGeometry();
ShadowModel* getHeadLightModel(float angle, float length);
MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
float getHeadLightTruncationLength(float length);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_HEADLIGHT_H
