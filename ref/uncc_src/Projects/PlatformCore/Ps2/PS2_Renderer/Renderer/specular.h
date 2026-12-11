// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_SPECULAR_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_SPECULAR_H

extern float specularPower_g;

MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void updateSpecular(PS2Viewport *viewport, unsigned int which, MAv4 colour, float amount);
void initSpecular(PS2Viewport *viewport, unsigned int which);
void addSpecularPacket(unsigned int which, DisplayList *displayList);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_SPECULAR_H
