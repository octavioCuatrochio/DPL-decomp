// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/UnderwaterTest.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/UnderwaterTest.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a3fc0 camera::UnderwaterTest
float camera__UnderwaterTest(MAv4ref pos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 pos2d;
	// float fWaterHeight;
	// MAreal result;
	// struct MAv2 result;
	// float fToleranceHeight;
  float pos4[4];
  memcpy(pos4, &pos.m_Vector, sizeof(pos4));
  MAv2 pos2d;
  pos2d.m_Vector.v[0] = pos4[0];
  pos2d.m_Vector.v[1] = pos4[2];
  float fWaterHeight = 0.0f;
  if (((CWaterManager *)_7hamster_g_aSingletons[0x41])->IsWaterPresent(pos2d, fWaterHeight)) {
    float surface = fWaterHeight + BITCAST(float, 0x3f333333u);
    if (pos4[1] < surface) {
      return surface - pos4[1];
    }
  }
  return 0.0f;
}

