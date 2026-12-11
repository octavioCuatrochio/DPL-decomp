// STATUS: PORTED  (PS2 FPU: sqrt.s of a negative = sqrt(|x|))
// bucket: vecmath   PS2 file: Projects/Shared-D4/Source/Crossplatform/Terrain/Terrain.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-D4/Source/Crossplatform/Terrain/Terrain.h
#include "dpl.h"
#include <cmath>
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b6400 terrain::TPlane::GetPlaneEquation
struct MAv4 terrain__TPlane::GetPlaneEquation() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 plane_equation;
	// float rootx;
	// float rootz;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  MAv4 plane_equation;
  
  fVar2 = (float)(this->m_plane_rootx & 0x7fff) * 3.051851e-05f;
  fVar3 = (float)(this->m_plane_rootz & 0x7fff) * 3.051851e-05f;
  AP_F4(plane_equation.m_Vector)[0] = fVar2 * fVar2;
  fVar3 = fVar3 * fVar3;
  fVar4 = AP_F4(plane_equation.m_Vector)[0] * AP_F4(plane_equation.m_Vector)[0];
  fVar2 = fVar3 * fVar3;
  if ((this->m_plane_rootx & 0x8000U) != 0) {
    AP_F4(plane_equation.m_Vector)[0] = -AP_F4(plane_equation.m_Vector)[0];
  }
  if ((this->m_plane_rootz & 0x8000U) != 0) {
    fVar3 = -fVar3;
  }
  AP_F4(MVar1.m_Vector)[1] = sqrtf(fabsf((1.0f - fVar4) - fVar2));
  AP_F4(MVar1.m_Vector)[0] = AP_F4(plane_equation.m_Vector)[0];
  AP_F4(MVar1.m_Vector)[2] = fVar3;
  AP_F4(MVar1.m_Vector)[3] = (float)(int)(short)this->m_plane_w / _7terrain_Terrain_DistanceComponentScale;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

