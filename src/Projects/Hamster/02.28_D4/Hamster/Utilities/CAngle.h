// STATUS: AUTO autoport r8
// bucket: header   PS2 file: Projects/Hamster/02.28_D4/Hamster/Utilities/CAngle.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Utilities/CAngle.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c32b8 NDriver3Utilities::CAngle::MakeBetweenPiAndMinusPi
float CAngle::MakeBetweenPiAndMinusPi(float fAngle) {
  for (; 3.1415927f < fAngle; fAngle = fAngle - 6.2831855f) {
  }
  for (; fAngle < -3.1415927f; fAngle = fAngle + 6.2831855f) {
  }
  return fAngle;
}

