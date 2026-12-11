// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/LifePropertyDefs.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/LifePropertyDefs.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a4190 LifeProperties::LifePropertyEnumToString
char *LifeProperties__LifePropertyEnumToString(unsigned int type) {
  switch(type) {
  case 0:
    return (char *)"no property";
  case 1:
    return (char *)"integer property";
  case 2:
    return (char *)"scalar property";
  case 3:
    return (char *)"string property";
  case 4:
    return (char *)"boolean property";
  case 5:
    return (char *)"IPOINT2 property";
  case 6:
    return (char *)"enum property";
  case 7:
    return (char *)"actor reference property";
  case 8:
    return (char *)"TextFile item property";
  case 9:
    return (char *)"flags property";
  case 10:
    return (char *)"FPOINT4 property";
  case 0xb:
    return (char *)"audioclip property";
  case 0xc:
    return (char *)"input-stream property";
  case 0xd:
    return (char *)"input-stream reference property";
  case 0xe:
    return (char *)"image property";
  case 0xf:
    return (char *)"int64 property";
  case 0x10:
    return (char *)"IPOINT3 property";
  case 0x11:
    return (char *)"FPOINT3 property";
  case 0x12:
    return (char *)"filename property";
  case 0x13:
    return (char *)"wire-collection property";
  case 0x14:
    return (char *)"localised string property";
  case 0x15:
    return (char *)"unicode string property";
  case 0x16:
    return (char *)"raw data block";
  default:
    return (char *)"Invalid\134Illegal property type";
  }
}

