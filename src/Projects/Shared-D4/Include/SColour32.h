// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Shared-D4/Include/SColour32.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-D4/Include/SColour32.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3baf38 ri::operator*
struct SColour32 ri__operator_(struct SColour32 &lhs, MAreal s) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SColour32 c;
  SColour32 SVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  uint8_t auStack_30 [16];
  
  memset(auStack_30,0,4);
  fVar4 = (float)lhs.a * s;
  fVar2 = (float)lhs.r * s;
  fVar5 = (float)lhs.g * s;
  fVar3 = (float)lhs.b * s;
  fVar4 = BITCAST(float,BITCAST(int,fVar4) * (uint)(fVar4 < 255.0f) | (uint)(fVar4 >= 255.0f) * 0x437f0000);
  fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar2 < 255.0f) | (uint)(fVar2 >= 255.0f) * 0x437f0000);
  fVar5 = BITCAST(float,BITCAST(int,fVar5) * (uint)(fVar5 < 255.0f) | (uint)(fVar5 >= 255.0f) * 0x437f0000);
  fVar3 = BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar3 < 255.0f) | (uint)(fVar3 >= 255.0f) * 0x437f0000);
  SVar1.g = (char)(int)(BITCAST(float,BITCAST(int,fVar5) * (uint)(0.0f < fVar5)));
  SVar1.r = (char)(int)(BITCAST(float,BITCAST(int,fVar2) * (uint)(0.0f < fVar2)));
  SVar1.b = (char)(int)(BITCAST(float,BITCAST(int,fVar3) * (uint)(0.0f < fVar3)));
  SVar1.a = (uint8_t)(int)(BITCAST(float,BITCAST(int,fVar4) * (uint)(0.0f < fVar4)));
  return SVar1;
}

