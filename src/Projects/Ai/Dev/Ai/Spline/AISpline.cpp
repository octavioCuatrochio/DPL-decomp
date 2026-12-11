// STATUS: PORTED (tester gap: Class::tangentDirectionUnit(float)/normalDirectionUnit(float)/coordinateFrame x2 crash on the PC only when m_lineIndex >= ~52000 puts theLineArray+index above PS2 1MB: readable PS2 RAM, unmapped on PC)
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/Spline/AISpline.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Spline/AISpline.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 16-byte vector helpers: lane-by-lane copies (the test objects need not be 16-byte aligned on the PC).
static inline void splineLoad(float d[4], const void *s) { memcpy(d, s, 16); }
static inline void splineStore(void *d, const float s[4]) { memcpy(d, s, 16); }
static inline MAv4 splineMake(const float s[4]) { MAv4 r; memcpy((void *)&r, s, 16); return r; }
static inline MAv4 splineCopy(const MAv4 &v) { MAv4 r; memcpy((void *)&r, (const void *)&v, 16); return r; }
// VU0 vsub.xyzw / vmul.xyzw / vaddy.x / vaddz.x: (dx*dx + dy*dy) + dz*dz
static inline float splineDist2(const float a[4], const float b[4]) {
	float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
	return (x * x + y * y) + z * z;
}
// theLineArray + lineIndex as an integer sum: the PS2 tests the sum against NULL (pointer arithmetic on a NULL
// theLineArray would let the PC compiler fold that test away).
static inline AI__Spline__LineClass *splineLines(unsigned short lineIndex) {
	return (AI__Spline__LineClass *)((uintptr_t)_Q22AI6Spline_theLineArray + (uintptr_t)lineIndex * sizeof(AI__Spline__LineClass));
}
// Default direction returned when the spline has no lines: axis.xyz with w = 0 (vmulw by vf0w, vsub.w vf0-vf0).
static inline MAv4 splineAxisDefault(const MAv3 &axis) {
	float a[4]; splineLoad(a, &axis); a[3] = 0.0f; return splineMake(a);
}

// 0x30f9c8 AI::Spline::lineIndex
unsigned char AI__Spline__lineIndex(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float length, float parameter, float &returnLineParameter, struct MAv4 &returnLineStartPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float lineStartDistance;
	// float distance;
	// struct AI__Spline__LineClass *linePtr;
	// unsigned char thisLineIndex;
	// float lineEndDistance;
	// MAreal dummy;
  byte thisLineIndex;
  MAv4 MVar2;
  float fVar3;
  float *pfVar4;
  AI__Spline__LineClass *this_;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float returnLineStartPosition_z;
  float returnLineStartPosition_w;
  
  if ((lineArraySize == '\0') || (lineArray == nullptr)) {
    returnLineParameter = 0.0f;
    thisLineIndex = 0xff;
    fVar7 = AP_F4(startPosition.m_Vector)[1];
    fVar3 = AP_F4(startPosition.m_Vector)[2];
    fVar5 = AP_F4(startPosition.m_Vector)[3];
    AP_SET4(returnLineStartPosition.m_Vector, AP_F4(startPosition.m_Vector)[0], fVar7, fVar3, fVar5);
  }
  else {
    fVar7 = AP_F4(startPosition.m_Vector)[1];
    fVar3 = AP_F4(startPosition.m_Vector)[2];
    fVar5 = AP_F4(startPosition.m_Vector)[3];
    fVar8 = parameter * length;
    AP_SET4(returnLineStartPosition.m_Vector, AP_F4(startPosition.m_Vector)[0], fVar7, fVar3, fVar5);
    thisLineIndex = 0;
    if (lineArraySize != '\0') {
      pfVar4 = &lineArray->m_length;
      fVar3 = 1.0f;
      fVar7 = 0.0f;
      this_ = lineArray;
      do {
        fVar6 = *pfVar4;
        fVar5 = fVar7 + fVar6;
        if ((fVar7 <= fVar8) && (fVar8 <= fVar5)) {
          fVar5 = 0.0f;
          if (1e-05f < fVar6) {
            fVar5 = fVar3 / fVar6;
          }
          returnLineParameter = (fVar8 - fVar7) * fVar5;
          return thisLineIndex;
        }
        MVar2 = this_->directionUnit();
        this_ = this_ + 1;
        fVar7 = *pfVar4;
        fVar6 = AP_F4(returnLineStartPosition.m_Vector)[1];
        returnLineStartPosition_z = AP_F4(returnLineStartPosition.m_Vector)[2];
        returnLineStartPosition_w = AP_F4(returnLineStartPosition.m_Vector)[3];
        thisLineIndex = thisLineIndex + 1;
        pfVar4 = pfVar4 + 5;
        AP_F4(returnLineStartPosition.m_Vector)[0] =
             AP_F4(returnLineStartPosition.m_Vector)[0] + AP_F4(MVar2.m_Vector)[0] * fVar7;
        AP_F4(returnLineStartPosition.m_Vector)[1] = fVar6 + AP_F4(MVar2.m_Vector)[1] * fVar7;
        AP_F4(returnLineStartPosition.m_Vector)[2] = returnLineStartPosition_z + AP_F4(MVar2.m_Vector)[2] * fVar7;
        AP_F4(returnLineStartPosition.m_Vector)[3] = returnLineStartPosition_w + AP_F4(MVar2.m_Vector)[3] * fVar7;
        fVar7 = fVar5;
      } while (thisLineIndex < lineArraySize);
    }
    thisLineIndex = lineArraySize - 1;
    returnLineParameter = 1.0f;
    MVar2 = ((AI__Spline__LineClass *)(lineArray + thisLineIndex))->directionUnit();
    fVar7 = lineArray[thisLineIndex].m_length;
    fVar3 = AP_F4(returnLineStartPosition.m_Vector)[1];
    fVar5 = AP_F4(returnLineStartPosition.m_Vector)[2];
    fVar8 = AP_F4(returnLineStartPosition.m_Vector)[3];
    AP_F4(returnLineStartPosition.m_Vector)[0] =
         AP_F4(returnLineStartPosition.m_Vector)[0] - AP_F4(MVar2.m_Vector)[0] * fVar7;
    AP_F4(returnLineStartPosition.m_Vector)[1] = fVar3 - AP_F4(MVar2.m_Vector)[1] * fVar7;
    AP_F4(returnLineStartPosition.m_Vector)[2] = fVar5 - AP_F4(MVar2.m_Vector)[2] * fVar7;
    AP_F4(returnLineStartPosition.m_Vector)[3] = fVar8 - AP_F4(MVar2.m_Vector)[3] * fVar7;
  }
  return thisLineIndex;
}

// 0x30fb80 AI::Spline::Class::lineIndex
unsigned char AI__Spline__Class::lineIndex(float parameter, float &returnLineParameter, struct MAv4 &returnLineStartPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
	auto *returnLineParameter__p = &returnLineParameter;
	auto *returnLineStartPosition__p = &returnLineStartPosition;
  unsigned char uVar1;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  uVar1 = AI__Spline__lineIndex(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), this->m_length, parameter, *returnLineParameter__p, *returnLineStartPosition__p);
  return uVar1;
}

// 0x30fc68 AI::Spline::position
struct MAv4 AI__Spline__position(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float length, float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// float lineParameter;
	// struct MAv4 lineStartPosition;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	if (lineArraySize == 0 || lineArray == nullptr || parameter <= 0.0f) {
		return splineCopy(startPosition);
	}
	float lineParameter = 0.0f;
	const float zeroPoint[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	MAv4 lineStartPosition = splineMake(zeroPoint);
	unsigned char index = AI__Spline__lineIndex(startPosition, lineArraySize, lineArray, length, parameter, lineParameter, lineStartPosition);
	AI__Spline__LineClass *linePtr = lineArray + index;
	MAv4 direction = linePtr->directionUnit();
	float dummy = linePtr->m_length;
	float d[4], s[4], r[4];
	splineLoad(d, &direction);
	splineLoad(s, &lineStartPosition);
	for (int i = 0; i < 4; i++) r[i] = s[i] + (d[i] * dummy) * lineParameter;
	return splineMake(r);
}

// 0x30fd30 AI::Spline::Class::position
struct MAv4 AI__Spline__Class::position(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  MAv4 MVar1;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  MVar1 = AI__Spline__position(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), this->m_length, parameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x30fe10 AI::Spline::Class::position
struct MAv4 AI__Spline__Class::position(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
	// struct AI__Spline__LineClass *linePtr;
	// struct MAv4 returnValue;
	// unsigned char lineIndex;
	// MAreal dummy;
  byte bVar1;
  MAv4 MVar2;
  MAv4 MVar3;
  AI__Spline__LineClass *linePtr;
  float *pfVar4;
  byte bVar5;
  float fVar6;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  
  bVar1 = this->m_lineArraySize;
  AP_F4(MVar3.m_Vector)[3] = 1.0f;
  AP_F4(MVar3.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MVar3.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MVar3.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  linePtr = splineLines(this->m_lineIndex);
  if ((((extremity != AIExtremityStart) && (bVar1 != 0)) && (linePtr != (AI__Spline__LineClass *)0x0)) && (bVar5 = 0, bVar1 != 0)) {
    pfVar4 = &linePtr->m_length;
    do {
      MVar2 = ((AI__Spline__LineClass *)(linePtr))->AI__Spline__LineClass::directionUnit();
      linePtr = linePtr + 1;
      fVar6 = *pfVar4;
      bVar5 = bVar5 + 1;
      fStack_40 = AP_F4(MVar3.m_Vector)[0];
      fStack_3c = AP_F4(MVar3.m_Vector)[1];
      fStack_38 = AP_F4(MVar3.m_Vector)[2];
      fStack_34 = AP_F4(MVar3.m_Vector)[3];
      pfVar4 = pfVar4 + 5;
      AP_F4(MVar3.m_Vector)[1] = fStack_3c + AP_F4(MVar2.m_Vector)[1] * fVar6;
      AP_F4(MVar3.m_Vector)[0] = fStack_40 + AP_F4(MVar2.m_Vector)[0] * fVar6;
      AP_F4(MVar3.m_Vector)[2] = fStack_38 + AP_F4(MVar2.m_Vector)[2] * fVar6;
      AP_F4(MVar3.m_Vector)[3] = fStack_34 + AP_F4(MVar2.m_Vector)[3] * fVar6;
    } while (bVar5 < bVar1);
  }
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x30ff68 AI::Spline::tangentDirectionUnit
struct MAv4 AI__Spline__tangentDirectionUnit(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float length, float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &startPosition;
	// unsigned char lineArraySize;
	// struct AI__Spline__LineClass *lineArray;
	// float length;
	// dpl_anon_2 lineDirectionUnitFunctionPtr;
	// float parameter;
	// struct MAv4 lineStartPosition;
	// float lineParameter;
	// uint128_t t2;
	// uint128_t t1;
	// lineDirectionUnitFunctionPtr = &LineClass::tangentDirectionUnit (member-pointer constant at 0x44d588).
	MAv4 result = splineAxisDefault(_Q22AI6Spline_zAxis);
	if (lineArraySize == 0 || lineArray == nullptr) return result;
	if (parameter <= 0.0f) return lineArray->tangentDirectionUnit();
	if (1.0f <= parameter) return lineArray[lineArraySize - 1].tangentDirectionUnit();
	float lineParameter = 0.0f;
	const float zeroPoint[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	MAv4 lineStartPosition = splineMake(zeroPoint);
	unsigned char index = AI__Spline__lineIndex(startPosition, lineArraySize, lineArray, length, parameter, lineParameter, lineStartPosition);
	return lineArray[index].tangentDirectionUnit();
}

// 0x310088 AI::Spline::Class::tangentDirectionUnit
struct MAv4 AI__Spline__Class::tangentDirectionUnit(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  MAv4 MVar1;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  MVar1 = AI__Spline__tangentDirectionUnit(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), this->m_length, parameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x310168 AI::Spline::Class::tangentDirectionUnit
struct MAv4 AI__Spline__Class::tangentDirectionUnit(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// AIExtremityEnum extremity;
	// dpl_anon_2 lineDirectionUnitFunctionPtr;
	// lineDirectionUnitFunctionPtr = &LineClass::tangentDirectionUnit (0x44d588).
	AI__Spline__LineClass *linePtr = splineLines(this->m_lineIndex);
	unsigned char lineArraySize = this->m_lineArraySize;
	MAv4 result = splineAxisDefault(_Q22AI6Spline_zAxis);
	if (lineArraySize == 0 || linePtr == nullptr) return result;
	if (extremity == AIExtremityStart) return linePtr->tangentDirectionUnit();
	return linePtr[lineArraySize - 1].tangentDirectionUnit();
}

// 0x310218 AI::Spline::normalDirectionUnit
struct MAv4 AI__Spline__normalDirectionUnit(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float length, float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &startPosition;
	// unsigned char lineArraySize;
	// struct AI__Spline__LineClass *lineArray;
	// float length;
	// dpl_anon_2 lineDirectionUnitFunctionPtr;
	// float parameter;
	// struct MAv4 lineStartPosition;
	// float lineParameter;
	// uint128_t t2;
	// uint128_t t1;
	// lineDirectionUnitFunctionPtr = &LineClass::normalDirectionUnit (member-pointer constant at 0x44d590).
	MAv4 result = splineAxisDefault(_Q22AI6Spline_xAxis);
	if (lineArraySize == 0 || lineArray == nullptr) return result;
	if (parameter <= 0.0f) return lineArray->normalDirectionUnit();
	if (1.0f <= parameter) return lineArray[lineArraySize - 1].normalDirectionUnit();
	float lineParameter = 0.0f;
	const float zeroPoint[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	MAv4 lineStartPosition = splineMake(zeroPoint);
	unsigned char index = AI__Spline__lineIndex(startPosition, lineArraySize, lineArray, length, parameter, lineParameter, lineStartPosition);
	return lineArray[index].normalDirectionUnit();
}

// 0x310338 AI::Spline::Class::normalDirectionUnit
struct MAv4 AI__Spline__Class::normalDirectionUnit(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  MAv4 MVar1;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  MVar1 = AI__Spline__normalDirectionUnit(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), this->m_length, parameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x310418 AI::Spline::Class::normalDirectionUnit
struct MAv4 AI__Spline__Class::normalDirectionUnit(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// AIExtremityEnum extremity;
	// dpl_anon_2 lineDirectionUnitFunctionPtr;
	// lineDirectionUnitFunctionPtr = &LineClass::normalDirectionUnit (0x44d590).
	AI__Spline__LineClass *linePtr = splineLines(this->m_lineIndex);
	unsigned char lineArraySize = this->m_lineArraySize;
	MAv4 result = splineAxisDefault(_Q22AI6Spline_xAxis);
	if (lineArraySize == 0 || linePtr == nullptr) return result;
	if (extremity == AIExtremityStart) return linePtr->normalDirectionUnit();
	return linePtr[lineArraySize - 1].normalDirectionUnit();
}

// 0x3104c8 AI::Spline::binormalDirectionUnit
struct MAv4 AI__Spline__binormalDirectionUnit(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float length, float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &startPosition;
	// unsigned char lineArraySize;
	// struct AI__Spline__LineClass *lineArray;
	// float length;
	// dpl_anon_2 lineDirectionUnitFunctionPtr;
	// float parameter;
	// struct MAv4 lineStartPosition;
	// float lineParameter;
	// uint128_t t2;
	// uint128_t t1;
	// lineDirectionUnitFunctionPtr = &LineClass::binormalDirectionUnit (member-pointer constant at 0x44d598).
	MAv4 result = splineAxisDefault(_Q22AI6Spline_yAxis);
	if (lineArraySize == 0 || lineArray == nullptr) return result;
	if (parameter <= 0.0f) return lineArray->binormalDirectionUnit();
	if (1.0f <= parameter) return lineArray[lineArraySize - 1].binormalDirectionUnit();
	float lineParameter = 0.0f;
	const float zeroPoint[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	MAv4 lineStartPosition = splineMake(zeroPoint);
	unsigned char index = AI__Spline__lineIndex(startPosition, lineArraySize, lineArray, length, parameter, lineParameter, lineStartPosition);
	return lineArray[index].binormalDirectionUnit();
}

// 0x3105e8 AI::Spline::Class::binormalDirectionUnit
struct MAv4 AI__Spline__Class::binormalDirectionUnit(float parameter) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  MAv4 MVar1;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  MVar1 = AI__Spline__binormalDirectionUnit(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), this->m_length, parameter);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x3106c8 AI::Spline::Class::binormalDirectionUnit
struct MAv4 AI__Spline__Class::binormalDirectionUnit(AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// AIExtremityEnum extremity;
	// dpl_anon_2 lineDirectionUnitFunctionPtr;
	// lineDirectionUnitFunctionPtr = &LineClass::binormalDirectionUnit (0x44d598).
	AI__Spline__LineClass *linePtr = splineLines(this->m_lineIndex);
	unsigned char lineArraySize = this->m_lineArraySize;
	MAv4 result = splineAxisDefault(_Q22AI6Spline_yAxis);
	if (lineArraySize == 0 || linePtr == nullptr) return result;
	if (extremity == AIExtremityStart) return linePtr->binormalDirectionUnit();
	return linePtr[lineArraySize - 1].binormalDirectionUnit();
}

// 0x310778 AI::Spline::coordinateFrame
void AI__Spline__coordinateFrame(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float length, float parameter, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// float lineParameter;
	// struct MAv4 lineStartPosition;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &returnTangentDirectionUnit;
	// struct MAv4 &returnNormalDirectionUnit;
	// struct MAv4 &returnBinormalDirectionUnit;
	auto *startPosition__p = &startPosition;
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  unsigned char uVar1;
  int iVar2;
  MAv4 MVar3;
  MAv4 lineStartPosition;
  float lineParameter;
  
  if ((lineArraySize == '\0') || (lineArray == (AI__Spline__LineClass *)0x0)) {
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = 0.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = 0.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = 1.0f;
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = 1.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = 1.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = 0.0f;
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = 0.0f;
  }
  else {
    if (parameter <= 0.0f) {
      MVar3 = ((AI__Spline__LineClass *)(lineArray))->AI__Spline__LineClass::directionUnit();
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
      MVar3 = ((AI__Spline__LineClass *)(lineArray))->AI__Spline__LineClass::normalDirectionUnit();
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
    }
    else {
      if (1.0f <= parameter) {
        iVar2 = lineArraySize - 1;
      }
      else {
        lineParameter = 0.0f;
        AP_F4(lineStartPosition.m_Vector)[0] = 0.0f;
        AP_F4(lineStartPosition.m_Vector)[1] = 0.0f;
        AP_F4(lineStartPosition.m_Vector)[2] = 0.0f;
        AP_F4(lineStartPosition.m_Vector)[3] = 1.0f;
        uVar1 = AI__Spline__lineIndex(*startPosition__p, lineArraySize, lineArray, length, parameter, lineParameter, lineStartPosition);
        iVar2 = (int)(char)uVar1;
      }
      lineArray = lineArray + iVar2;
      MVar3 = ((AI__Spline__LineClass *)(lineArray))->AI__Spline__LineClass::directionUnit();
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
      AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
      MVar3 = ((AI__Spline__LineClass *)(lineArray))->AI__Spline__LineClass::normalDirectionUnit();
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
      AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
    }
    MVar3 = ((AI__Spline__LineClass *)(lineArray))->AI__Spline__LineClass::binormalDirectionUnit();
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = AP_F4(MVar3.m_Vector)[0];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = AP_F4(MVar3.m_Vector)[1];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = AP_F4(MVar3.m_Vector)[2];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = AP_F4(MVar3.m_Vector)[3];
  }
  return;
}

// 0x3108d0 AI::Spline::coordinateFrame
void AI__Spline__coordinateFrame(unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, AIExtremityEnum extremity, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &returnTangentDirectionUnit;
	// struct MAv4 &returnNormalDirectionUnit;
	// struct MAv4 &returnBinormalDirectionUnit;
  MAv4 MVar1;
  
  if ((lineArraySize == '\0') || (lineArray == nullptr)) {
    AP_SET4(returnTangentDirectionUnit.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
    AP_SET4(returnNormalDirectionUnit.m_Vector, 1.0f, 0.0f, 0.0f, 0.0f);
    AP_SET4(returnBinormalDirectionUnit.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
  }
  else {
    if (extremity == AIExtremityStart) {
      MVar1 = lineArray->directionUnit();
      AP_COPY4(returnTangentDirectionUnit.m_Vector, MVar1.m_Vector);
      MVar1 = lineArray->normalDirectionUnit();
      AP_COPY4(returnNormalDirectionUnit.m_Vector, MVar1.m_Vector);
    }
    else {
      lineArray = lineArray + (lineArraySize - 1);
      MVar1 = lineArray->directionUnit();
      AP_COPY4(returnTangentDirectionUnit.m_Vector, MVar1.m_Vector);
      MVar1 = lineArray->normalDirectionUnit();
      AP_COPY4(returnNormalDirectionUnit.m_Vector, MVar1.m_Vector);
    }
    MVar1 = lineArray->binormalDirectionUnit();
    AP_COPY4(returnBinormalDirectionUnit.m_Vector, MVar1.m_Vector);
  }
  return;
}

// 0x3109c0 AI::Spline::closestParameter
float AI__Spline__closestParameter(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float reciprocalLength, struct MAv4 &position, float &returnClosestDistanceSquared, struct MAv4 &returnClosestPosition, unsigned char &returnClosestLineIndex, float &returnClosestLineParameter, struct MAv4 &returnClosestLineStartPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &returnClosestLineStartPosition;
	// struct MAv4 splineStartPosition;
	// struct MAv4 lineStartPosition;
	// float lineStartDistanceAlongSpline;
	// unsigned char closestLineStartIndex;
	// float toLineStartDistanceSquared;
	// unsigned char lineIndex;
	// struct AI__Spline__LineClass *linePtr;
	// struct MAv4 *lineStartPositionArrayIterator;
	// struct MAv4 splineEndPosition;
	// AIExtremityEnum extremity;
	// float toExtremityDistanceSquared;
	// unsigned char closestLineIndex;
	// float closestLineDistanceAlongLine;
	// float toLineDistanceSquared;
	// struct MAv4 linePosition;
	// struct MAv4 &rhs;
	// MAreal result;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// float distanceAlongLine;
	// MAreal s;
	// size_t i;
	// Hand-written from the asm (0x3109c0).
	// Initial "infinite" distance: float literal at 0x44d5a0. Its value only reaches an output on a path that
	// needs a NaN comparison (impossible on the PS2 FPU); FLT_MAX assumed.
	const float bigDistance = 3.40282347e+38f;
	float splineStartPosition[4];
	float positionV[4];
	splineLoad(splineStartPosition, &startPosition);
	splineLoad(positionV, &position);
	float toStartDistanceSquared = splineDist2(splineStartPosition, positionV);
	if (lineArraySize == 0 || lineArray == nullptr) {
		returnClosestDistanceSquared = toStartDistanceSquared;
		splineStore(&returnClosestPosition, splineStartPosition);
		returnClosestLineIndex = 0xff;
		returnClosestLineParameter = 0.5f;
		memcpy((void *)&returnClosestLineStartPosition, (const void *)&startPosition, 16);
		return 0.5f;
	}
	MAv4 *positionArray = _Q22AI6Spline_PositionArray.elems;
	float *distanceArray = _Q22AI6Spline_DistanceAlongSplineArray.elems;

	// Pass 1: line start positions (and distances along the spline), closest line start.
	splineStore(&positionArray[0], splineStartPosition);
	distanceArray[0] = 0.0f;
	float toLineStartDistanceSquared = bigDistance;
	unsigned int closestLineStartIndex = 0x80;
	float splineEndPosition[4];
	float dir[4];
	MAv4 direction = lineArray[0].directionUnit();
	float lineStartDistanceAlongSpline = lineArray[0].m_length;
	splineLoad(dir, &direction);
	for (int k = 0; k < 4; k++) splineEndPosition[k] = splineStartPosition[k] + dir[k] * lineStartDistanceAlongSpline;
	unsigned int lineIndex = 1;
	if (lineIndex < lineArraySize) {
		for (;;) {
			splineStore(&positionArray[lineIndex], splineEndPosition);
			distanceArray[lineIndex] = lineStartDistanceAlongSpline;
			splineLoad(positionV, &position);
			float toLineStart = splineDist2(splineEndPosition, positionV);
			if (toLineStart < toLineStartDistanceSquared || closestLineStartIndex == 0x80) {
				toLineStartDistanceSquared = toLineStart;
				closestLineStartIndex = lineIndex;
			}
			direction = lineArray[lineIndex].directionUnit();
			float lineLength = lineArray[lineIndex].m_length;
			lineIndex = (lineIndex + 1) & 0xff;
			lineStartDistanceAlongSpline = lineStartDistanceAlongSpline + lineLength;
			splineLoad(dir, &direction);
			for (int k = 0; k < 4; k++) splineEndPosition[k] = splineEndPosition[k] + dir[k] * lineLength;
			if (!(lineIndex < lineArraySize)) break;
			if ((signed char)lineIndex < 0) break;
		}
	}
	splineLoad(positionV, &position);
	float toEndDistanceSquared = splineDist2(splineEndPosition, positionV);
	float toExtremityDistanceSquared;
	int extremity; // 0 = start, 1 = end
	if (toStartDistanceSquared < toEndDistanceSquared) {
		toExtremityDistanceSquared = toStartDistanceSquared;
		extremity = 0;
	} else {
		toExtremityDistanceSquared = toEndDistanceSquared;
		extremity = 1;
	}

	// Pass 2: closest point inside a line (directionUnit inlined).
	float closestLineDistanceAlongLine = 0.0f;
	float toLineDistanceSquared = bigDistance;
	unsigned int closestLineIndex = 0x80;
	float linePosition[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	splineLoad(positionV, &position);
	lineIndex = 0;
	for (;;) {
		AI__Spline__LineClass *linePtr = &lineArray[lineIndex];
		float qz = linePtr->m_orientationZ;
		float qy = linePtr->m_orientationY;
		float qx = linePtr->m_orientationX;
		float qw = linePtr->m_orientationW;
		float a = qx * qz + qy * qw;
		float b = qz * qy - qw * qx;
		float c = ((qz * qz - qy * qy) + qw * qw) - qx * qx;
		float lineDir[4] = {a + a, b + b, c, 0.0f};
		float lineStart[4];
		splineLoad(lineStart, &positionArray[lineIndex]);
		float distanceAlongLine = ((positionV[0] * lineDir[0] + positionV[1] * lineDir[1]) + positionV[2] * lineDir[2]) -
			((lineStart[0] * lineDir[0] + lineStart[1] * lineDir[1]) + lineStart[2] * lineDir[2]);
		if (0.0f < distanceAlongLine && distanceAlongLine < linePtr->m_length) {
			float p[4];
			for (int k = 0; k < 4; k++) p[k] = lineStart[k] + lineDir[k] * distanceAlongLine;
			float toLine = splineDist2(p, positionV);
			if (toLine < toLineDistanceSquared || closestLineIndex == 0x80) {
				closestLineDistanceAlongLine = distanceAlongLine;
				toLineDistanceSquared = toLine;
				memcpy(linePosition, p, 16);
				closestLineIndex = lineIndex;
			}
		}
		lineIndex = (lineIndex + 1) & 0xff;
		if (!(lineIndex < lineArraySize)) break;
		if ((signed char)lineIndex < 0) break;
	}

	enum { kLine, kLineStart, kExtremity, kNone } choice;
	if (closestLineIndex == 0x80) {
		if (closestLineStartIndex == 0x80) choice = kExtremity;
		else if (toLineStartDistanceSquared < toExtremityDistanceSquared) choice = kLineStart;
		else choice = kExtremity;
	} else if (closestLineStartIndex == 0x80) {
		choice = (toLineDistanceSquared < toExtremityDistanceSquared) ? kLine : kExtremity;
	} else if (toLineDistanceSquared <= toLineStartDistanceSquared && toLineDistanceSquared <= toExtremityDistanceSquared) {
		choice = kLine;
	} else if (toLineStartDistanceSquared <= toLineDistanceSquared && toLineStartDistanceSquared <= toExtremityDistanceSquared) {
		// closest line start (asm 0x310e30): line parameter 0
		returnClosestDistanceSquared = toLineStartDistanceSquared;
		memcpy((void *)&returnClosestPosition, (const void *)&positionArray[closestLineStartIndex], 16);
		returnClosestLineIndex = (unsigned char)closestLineStartIndex;
		returnClosestLineParameter = 0.0f;
		memcpy((void *)&returnClosestLineStartPosition, (const void *)&positionArray[closestLineStartIndex], 16);
		return distanceArray[closestLineStartIndex] * reciprocalLength;
	} else if (toExtremityDistanceSquared <= toLineDistanceSquared) {
		choice = kExtremity;
	} else {
		choice = kNone;
	}

	if (choice == kLine) {
		returnClosestDistanceSquared = toLineDistanceSquared;
		splineStore(&returnClosestPosition, linePosition);
		returnClosestLineIndex = (unsigned char)closestLineIndex;
		float len = lineArray[closestLineIndex].m_length;
		float lineParameter;
		if (1e-05f < len) lineParameter = closestLineDistanceAlongLine * (1.0f / len);
		else lineParameter = closestLineDistanceAlongLine * 0.0f;
		returnClosestLineParameter = lineParameter;
		memcpy((void *)&returnClosestLineStartPosition, (const void *)&positionArray[closestLineIndex], 16);
		return (distanceArray[closestLineIndex] + closestLineDistanceAlongLine) * reciprocalLength;
	}
	if (choice == kLineStart) {
		// asm 0x310fc8: same as the line case with closestLineDistanceAlongLine (still 0) on the line start
		returnClosestDistanceSquared = toLineStartDistanceSquared;
		memcpy((void *)&returnClosestPosition, (const void *)&positionArray[closestLineStartIndex], 16);
		returnClosestLineIndex = (unsigned char)closestLineStartIndex;
		float len = lineArray[closestLineStartIndex].m_length;
		float lineParameter;
		if (1e-05f < len) lineParameter = closestLineDistanceAlongLine * (1.0f / len);
		else lineParameter = closestLineDistanceAlongLine * 0.0f;
		returnClosestLineParameter = lineParameter;
		memcpy((void *)&returnClosestLineStartPosition, (const void *)&positionArray[closestLineStartIndex], 16);
		return distanceArray[closestLineStartIndex] * reciprocalLength;
	}
	if (choice == kNone) {
		// only reachable through NaN comparisons (asm 0x310eb8); returnClosestPosition is not written
		returnClosestDistanceSquared = bigDistance;
		returnClosestLineIndex = 0xff;
		returnClosestLineParameter = 0.5f;
		memcpy((void *)&returnClosestLineStartPosition, (const void *)&startPosition, 16);
		return 0.5f;
	}
	// extremity
	const float *extremityPosition = extremity ? splineEndPosition : splineStartPosition;
	returnClosestDistanceSquared = toExtremityDistanceSquared;
	splineStore(&returnClosestPosition, extremityPosition);
	if (extremity) {
		returnClosestLineIndex = (unsigned char)(lineArraySize - 1);
		returnClosestLineParameter = 1.0f;
	} else {
		returnClosestLineIndex = 0;
		returnClosestLineParameter = 0.0f;
	}
	splineStore(&returnClosestLineStartPosition, extremityPosition);
	return extremity ? 1.0f : 0.0f;
}

// 0x311110 AI::Spline::farthestParameter
float AI__Spline__farthestParameter(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float reciprocalLength, struct MAv4 &position, float &returnFarthestDistanceSquared, struct MAv4 &returnFarthestPosition, unsigned char &returnFarthestLineIndex, float &returnFarthestLineParameter, struct MAv4 &returnFarthestLineStartPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 lineStartPosition;
	// float lineStartDistanceAlongSpline;
	// struct MAv4 farthestLineStartPosition;
	// struct MAv4 farthestLineEndPosition;
	// float toFarthestLineEndDistanceSquared;
	// unsigned char farthestLineIndex;
	// float farthestLineEndDistanceAlongSpline;
	// struct AI__Spline__LineClass *linePtr;
	// struct MAv4 &rhs;
	// MAreal result;
	// unsigned char lineIndex;
	// float lineEndDistanceAlongSpline;
	// MAreal dummy;
	// Hand-written from the asm (0x311110).
	float start[4], positionV[4];
	splineLoad(start, &startPosition);
	splineLoad(positionV, &position);
	float toStartDistanceSquared = splineDist2(start, positionV);
	if (lineArraySize == 0 || lineArray == nullptr) {
		returnFarthestDistanceSquared = toStartDistanceSquared;
		memcpy((void *)&returnFarthestPosition, (const void *)&startPosition, 16);
		returnFarthestLineIndex = 0xff;
		returnFarthestLineParameter = 0.5f;
		memcpy((void *)&returnFarthestLineStartPosition, (const void *)&startPosition, 16);
		return 0.0f;
	}
	float lineEndDistanceAlongSpline = 0.0f;
	float toFarthestLineEndDistanceSquared = 0.0f;
	float farthestLineEndDistanceAlongSpline = 0.0f;
	unsigned int farthestLineIndex = 0x80;
	float farthestLineStartPosition[4], farthestLineEndPosition[4], lineStartPosition[4];
	memcpy(farthestLineStartPosition, start, 16);
	memcpy(farthestLineEndPosition, start, 16);
	memcpy(lineStartPosition, start, 16);
	unsigned int lineIndex = 0;
	for (;;) {
		MAv4 direction = lineArray[lineIndex].directionUnit();
		float lineLength = lineArray[lineIndex].m_length;
		float dir[4], lineEnd[4];
		splineLoad(dir, &direction);
		splineLoad(positionV, &position);
		float distanceAlong = lineEndDistanceAlongSpline + lineLength;
		for (int k = 0; k < 4; k++) lineEnd[k] = lineStartPosition[k] + dir[k] * lineLength;
		float toLineEnd = splineDist2(lineEnd, positionV);
		if (toFarthestLineEndDistanceSquared < toLineEnd) {
			farthestLineIndex = lineIndex;
			memcpy(farthestLineStartPosition, lineStartPosition, 16);
			memcpy(farthestLineEndPosition, lineEnd, 16);
			toFarthestLineEndDistanceSquared = toLineEnd;
			farthestLineEndDistanceAlongSpline = distanceAlong;
		}
		memcpy(lineStartPosition, lineEnd, 16);
		lineIndex = (lineIndex + 1) & 0xff;
		lineEndDistanceAlongSpline = distanceAlong;
		if (!(lineIndex < lineArraySize)) break;
		if ((signed char)lineIndex < 0) break;
	}
	if (toStartDistanceSquared < toFarthestLineEndDistanceSquared) {
		returnFarthestDistanceSquared = toFarthestLineEndDistanceSquared;
		float result = farthestLineEndDistanceAlongSpline * reciprocalLength;
		splineStore(&returnFarthestPosition, farthestLineEndPosition);
		returnFarthestLineIndex = (unsigned char)farthestLineIndex;
		returnFarthestLineParameter = 1.0f;
		splineStore(&returnFarthestLineStartPosition, farthestLineStartPosition);
		return result;
	}
	returnFarthestDistanceSquared = toStartDistanceSquared;
	memcpy((void *)&returnFarthestPosition, (const void *)&startPosition, 16);
	returnFarthestLineIndex = 0;
	returnFarthestLineParameter = 0.0f;
	memcpy((void *)&returnFarthestLineStartPosition, (const void *)&startPosition, 16);
	return 0.0f;
}

// 0x311368 AI::Spline::intersectHorizontalCircle
unsigned int AI__Spline__intersectHorizontalCircle(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, float reciprocalLength, struct MAv2 &position, float radiusSquared, float *intersectionParameterArray, struct MAv4 *intersectionPositionArray, unsigned int intersectionArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 linePosition;
	// float lineDistance;
	// unsigned char intersectionIndex;
	// struct AI__Spline__LineClass *linePtr;
	// unsigned char lineIndex;
	// float lineIntersectionParameterArray[2];
	// unsigned int numberOfLineIntersections;
	// MAreal dummy;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// struct MAv2 &rhs;
	// MAreal result;
	// unsigned int lineIntersectionIndex;
	// Hand-written from the asm (0x311368).
	unsigned int intersectionIndex = 0;
	float lineDistance = 0.0f;
	float linePosition[4];
	splineLoad(linePosition, &startPosition);
	for (unsigned int lineIndex = 0; lineIndex < lineArraySize; lineIndex = (lineIndex + 1) & 0xff) {
		AI__Spline__LineClass *linePtr = &lineArray[lineIndex];
		MAv4 direction = linePtr->directionUnit();
		float lineLength = linePtr->m_length;
		float dir[4], lineVector[4];
		splineLoad(dir, &direction);
		for (int k = 0; k < 4; k++) lineVector[k] = dir[k] * lineLength;
		MAv2 relative;
		relative.m_Vector.v[0] = linePosition[0] - position.m_Vector.v[0];
		relative.m_Vector.v[1] = linePosition[2] - position.m_Vector.v[1];
		MAv2 lineDirection;
		lineDirection.m_Vector.v[0] = lineVector[0];
		lineDirection.m_Vector.v[1] = lineVector[2];
		float lineIntersectionParameterArray[2];
		unsigned int numberOfLineIntersections = AI__finiteLineIntersectHorizontalCircleSizeOrderResults(relative, lineDirection, radiusSquared, lineIntersectionParameterArray[0], lineIntersectionParameterArray[1]);
		for (unsigned int i = 0; i < numberOfLineIntersections; i++) {
			if (!(intersectionIndex < intersectionArraySize)) return intersectionIndex;
			float t = lineIntersectionParameterArray[i];
			intersectionParameterArray[intersectionIndex] = (lineDistance + t * lineLength) * reciprocalLength;
			float p[4];
			for (int k = 0; k < 4; k++) p[k] = linePosition[k] + lineVector[k] * t;
			splineStore(&intersectionPositionArray[intersectionIndex], p);
			intersectionIndex = (intersectionIndex + 1) & 0xff;
		}
		for (int k = 0; k < 4; k++) linePosition[k] = linePosition[k] + lineVector[k];
		lineDistance = lineDistance + lineLength;
	}
	return intersectionIndex;
}

// 0x311618 AI::Spline::LineClass::directionUnit
struct MAv4 AI__Spline__LineClass::directionUnit() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar2 = this->m_orientationZ;
  fVar7 = this->m_orientationY;
  fVar5 = this->m_orientationW;
  fVar6 = this->m_orientationX;
  fVar4 = fVar6 * fVar2 + fVar7 * fVar5;
  fVar3 = fVar2 * fVar7 - fVar5 * fVar6;
  AP_F4(MVar1.m_Vector)[1] = fVar3 + fVar3;
  AP_F4(MVar1.m_Vector)[0] = fVar4 + fVar4;
  AP_F4(MVar1.m_Vector)[2] = ((fVar2 * fVar2 - fVar7 * fVar7) + fVar5 * fVar5) - fVar6 * fVar6;
  AP_F4(MVar1.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x311690 AI::Spline::LineClass::normalDirectionUnit
struct MAv4 AI__Spline__LineClass::normalDirectionUnit() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar2 = this->m_orientationW;
  fVar7 = this->m_orientationX;
  fVar6 = this->m_orientationY;
  fVar4 = this->m_orientationZ;
  fVar5 = fVar4 * fVar7 - fVar6 * fVar2;
  fVar3 = fVar2 * fVar4 + fVar7 * fVar6;
  AP_F4(MVar1.m_Vector)[1] = fVar3 + fVar3;
  AP_F4(MVar1.m_Vector)[0] = ((fVar2 * fVar2 + fVar7 * fVar7) - fVar4 * fVar4) - fVar6 * fVar6;
  AP_F4(MVar1.m_Vector)[2] = fVar5 + fVar5;
  AP_F4(MVar1.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x311708 AI::Spline::LineClass::binormalDirectionUnit
struct MAv4 AI__Spline__LineClass::binormalDirectionUnit() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar2 = this->m_orientationX;
  fVar4 = this->m_orientationW;
  fVar5 = this->m_orientationZ;
  fVar6 = this->m_orientationY;
  fVar7 = fVar6 * fVar5 + fVar2 * fVar4;
  fVar3 = fVar6 * fVar2 - fVar4 * fVar5;
  AP_F4(MVar1.m_Vector)[1] = ((fVar4 * fVar4 - fVar2 * fVar2) - fVar5 * fVar5) + fVar6 * fVar6;
  AP_F4(MVar1.m_Vector)[0] = fVar3 + fVar3;
  AP_F4(MVar1.m_Vector)[2] = fVar7 + fVar7;
  AP_F4(MVar1.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x311780 AI::Spline::Class::import
void AI__Spline__Class::import(unsigned int base, struct AI__Spline__LineClass *lineArray) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char lineIndex;
  byte index;
  
  index = 0;
  _Q22AI6Spline_theLineArray = lineArray;
  if (this->m_lineArraySize != '\0') {
    do {
      this->line(index);
      index = index + 1;
    } while (index < this->m_lineArraySize);
  }
  return;
}

// 0x311800 AI::Spline::Class::startPosition
struct MAv4 AI__Spline__Class::startPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  ulong uVar1;
  MAv4 MVar2;
  
  AP_F4(MVar2.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MVar2.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  uVar1 = SUB168(ZEXT416(0x3f800000),0) << 0x20 |
          (ulong)BITCAST(uint,(float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f);
  AP_F4(MVar2.m_Vector)[2] = BITCAST(float,(int)uVar1);
  AP_F4(MVar2.m_Vector)[3] = BITCAST(float,(int)(uVar1 >> 0x20));
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x3118a0 AI::Spline::Class::lineArray
struct AI__Spline__LineClass *AI__Spline__Class::lineArray() {
  return splineLines(this->m_lineIndex);
}

// 0x3118c0 AI::Spline::Class::line
struct AI__Spline__LineClass &AI__Spline__Class::line(unsigned char index) {
  return *(_Q22AI6Spline_theLineArray + (uint)(ushort)this->m_lineIndex + (uint)index);
}

// 0x3118e8 AI::Spline::Class::reciprocalLength
float AI__Spline__Class::reciprocalLength() {
  if (this->m_length <= 1e-05f) {
    return 0.0f;
  }
  return 1.0f / this->m_length;
}

// 0x311930 AI::Spline::position
struct MAv4 AI__Spline__position(struct MAv4 &startPosition, unsigned char lineArraySize, struct AI__Spline__LineClass *lineArray, AIExtremityEnum extremity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 returnValue;
	// struct AI__Spline__LineClass *linePtr;
	// unsigned char lineIndex;
	// MAreal dummy;
	if (extremity == AIExtremityStart || lineArraySize == 0 || lineArray == nullptr) {
		return splineCopy(startPosition);
	}
	float returnValue[4];
	splineLoad(returnValue, &startPosition);
	AI__Spline__LineClass *linePtr = lineArray;
	unsigned int lineIndex = 0;
	do {
		MAv4 direction = linePtr->directionUnit();
		float dummy = linePtr->m_length;
		float dir[4];
		splineLoad(dir, &direction);
		for (int k = 0; k < 4; k++) returnValue[k] = returnValue[k] + dir[k] * dummy;
		linePtr++;
		lineIndex = (lineIndex + 1) & 0xff;
	} while (lineIndex < lineArraySize);
	return splineMake(returnValue);
}

// 0x3119e8 AI::Spline::Class::coordinateFrame
void AI__Spline__Class::coordinateFrame(float parameter, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  AI__Spline__coordinateFrame(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), this->m_length, parameter, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  return;
}

// 0x311ad8 AI::Spline::Class::coordinateFrame
void AI__Spline__Class::coordinateFrame(AIExtremityEnum extremity, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  AI__Spline__coordinateFrame(this->m_lineArraySize, splineLines(this->m_lineIndex), extremity, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  return;
}

// 0x311b28 AI::Spline::Class::closestParameter
float AI__Spline__Class::closestParameter(struct MAv4 &position, float &returnClosestDistanceSquared, struct MAv4 &returnClosestPosition, unsigned char &returnClosestLineIndex, float &returnClosestLineParameter, struct MAv4 &returnClosestLineStartPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
	auto *position__p = &position;
	auto *returnClosestDistanceSquared__p = &returnClosestDistanceSquared;
	auto *returnClosestPosition__p = &returnClosestPosition;
	auto *returnClosestLineIndex__p = &returnClosestLineIndex;
	auto *returnClosestLineParameter__p = &returnClosestLineParameter;
	auto *returnClosestLineStartPosition__p = &returnClosestLineStartPosition;
  float fVar1;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  fVar1 = 0.0f;
  if (1e-05f < this->m_length) {
    fVar1 = 1.0f / this->m_length;
  }
  fVar1 = AI__Spline__closestParameter(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), fVar1, *position__p, *returnClosestDistanceSquared__p, *returnClosestPosition__p, *returnClosestLineIndex__p, *returnClosestLineParameter__p, *returnClosestLineStartPosition__p);
  return fVar1;
}

// 0x311c60 AI::Spline::Class::intersectHorizontalCircle
unsigned int AI__Spline__Class::intersectHorizontalCircle(struct MAv2 &position, float radiusSquared, float *intersectionParameterArray, struct MAv4 *intersectionPositionArray, unsigned int intersectionArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
	auto *position__p = &position;
  unsigned int uVar1;
  float reciprocalLength;
  MAv4 MStack_20;
  
  AP_F4(MStack_20.m_Vector)[2] =
       (float)(int)((this->m_startPositionZAndLowStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[0] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY & 0xffffff) - 0x800000) * 0.01f;
  AP_F4(MStack_20.m_Vector)[1] =
       (float)(int)((this->m_startPositionXAndHiStartPositionY >> 0x10 & 0xff00 | this->m_startPositionZAndLowStartPositionY >> 0x18) - 0x8000) * 0.01f;
  reciprocalLength = 0.0f;
  AP_F4(MStack_20.m_Vector)[3] = 1.0f;
  if (1e-05f < this->m_length) {
    reciprocalLength = 1.0f / this->m_length;
  }
  uVar1 = AI__Spline__intersectHorizontalCircle(MStack_20, this->m_lineArraySize, splineLines(this->m_lineIndex), reciprocalLength, *position__p, radiusSquared, intersectionParameterArray, intersectionPositionArray, intersectionArraySize);
  return uVar1;
}

// 0x311d80 _GLOBAL_$I$z__Projects_Ai_Dev_Ai_Spline_AISpline.cppgRaaaa
void _GLOBAL__I_z__Projects_Ai_Dev_Ai_Spline_AISpline_cppgRaaaa() {
	// __static_initialization_and_destruction_0 (0x311590, local to this file) inlined: it sets the three axes
	// (the PositionArray / DistanceAlongSplineArray element constructors are empty loops).
	const float xAxis[4] = {1.0f, 0.0f, 0.0f, 0.0f};
	const float yAxis[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	const float zAxis[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	splineStore(&_Q22AI6Spline_xAxis, xAxis);
	splineStore(&_Q22AI6Spline_yAxis, yAxis);
	splineStore(&_Q22AI6Spline_zAxis, zAxis);
}

