// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Shared-All/Include/RICarDefines.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Include/RICarDefines.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d5ab8 nRICarPartCharacteristics::GetPartHingeZero
void nRICarPartCharacteristics__GetPartHingeZero(ePartSubType part, float *zero) {
  float fVar1;
  
  switch(part) {
  case PST_BONNET:
  case PST_FBUMPER:
  case PST_BBUMPER:
  case PST_SWINGARM:
  case PST_MAINARM:
  case PST_TARM1:
  case PST_GUN:
    fVar1 = 1.0f;
    zero[2] = 0.0f;
    break;
  case PST_BOOT:
    fVar1 = -1.0f;
    zero[2] = 0.0f;
    break;
  default:
    zero[2] = 0.5774f;
    *zero = 0.5774f;
    zero[1] = 0.5774f;
    return;
  case PST_FLDOOR:
  case PST_MLDOOR:
  case PST_BLDOOR:
  case PST_BLDOOR2:
    fVar1 = 1.0f;
    zero[2] = 0.0f;
    goto LAB_003d5b14;
  case PST_FRDOOR:
  case PST_MRDOOR:
  case PST_BRDOOR:
  case PST_BRDOOR2:
  case PST_FRONT_FORKS:
    fVar1 = -1.0f;
    zero[2] = 0.0f;
LAB_003d5b14:
    *zero = fVar1;
    zero[1] = 0.0f;
    return;
  case PST_BCHASSIS:
  case PST_MAGNET:
  case PST_TURRET:
    *zero = 0.0f;
    zero[2] = 1.0f;
    zero[1] = 0.0f;
    return;
  }
  zero[1] = fVar1;
  *zero = 0.0f;
  return;
}

