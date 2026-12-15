// STATUS: PORTED (0x30e008 normalDirectionUnit, 0x30e2c8 length: tester gap, port SEGV on garbage roadIndex where PS2 reads without crashing; code matches asm)
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Road/Lane/AIRoadLane.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/Lane/AIRoadLane.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

static inline MAv4 lane_v4(const float f[4]) {
  MAv4 r;
  memcpy(&r, f, 16);
  return r;
}
static inline void lane_f4(const MAv4 &v, float f[4]) { memcpy(f, &v, 16); }
// VU0 vrsqrt: Q = 1 / sqrt(x); sqrt of a negative takes |x|, division by zero gives the largest float.
static inline float lane_vu_rsqrt(float x) {
  float ax = __builtin_fabsf(x);
  if (ax == 0.0f) return vu0_from_bits(0x7f7fffffu);
  return vu0_rsqrt(1.0f, ax);
}
// result = pos + (n.x * S, T, n.z * S, 0): FPU multiplies, VU0 vadd.
static inline MAv4 lane_offset_result(const float pos[4], const float nrm[4], float S, float T) {
  float r[4];
  r[0] = vu0_add(pos[0], nrm[0] * S);
  r[1] = vu0_add(pos[1], T);
  r[2] = vu0_add(pos[2], nrm[2] * S);
  r[3] = vu0_add(pos[3], 0.0f);
  return lane_v4(r);
}


// 0x30d6f0 AI::Road::Lane::Class::position
struct MAv4 AI__Road__Lane__Class::position(float parameter) {
  AI__Road__Class *road = _Q32AI4Road4Lane_theRoadArray + m_roadIndex;
  float offsetPosition[2];
  offsetPosition[1] = (float)(int)m_scaledOffsetPositionT * 0.01f;
  offsetPosition[0] = (float)(int)m_scaledOffsetPositionS * 0.01f;
  if (m_offsetArraySize != 0) {
    OffsetClass *offsetPtr = _Q32AI4Road4Lane_theOffsetArray + m_offsetIndex;
    float distance = parameter * road->m_length;
    unsigned char index = 0;
    AI__Spline__Class *splinePtr = road->splineArray();
    bool gotOffsetPosition = false;
    if (m_offsetArraySize != 0) {
      float splineStartDistance = 0.0f;
      for (;;) {
        float splineEndDistance = splineStartDistance + splinePtr->m_length;
        if (splineStartDistance <= distance) {
          if (distance <= splineEndDistance) {
            OffsetClass o = *offsetPtr;
            float reciprocal = splinePtr->reciprocalLength();
            gotOffsetPosition = true;
            float fraction = (distance - splineStartDistance) * reciprocal;
            offsetPosition[1] = offsetPosition[1] + o.m_positionChangeT * fraction;
            offsetPosition[0] = offsetPosition[0] + o.m_positionChangeS * fraction;
          } else {
            offsetPosition[1] = offsetPosition[1] + offsetPtr->m_positionChangeT;
            offsetPosition[0] = offsetPosition[0] + offsetPtr->m_positionChangeS;
          }
        } else {
          offsetPosition[1] = offsetPosition[1] + offsetPtr->m_positionChangeT;
          offsetPosition[0] = offsetPosition[0] + offsetPtr->m_positionChangeS;
        }
        index = index + 1;
        splineStartDistance = splineEndDistance;
        offsetPtr = offsetPtr + 1;
        splinePtr = splinePtr + 1;
        if (!(index < m_offsetArraySize)) break;
        if (gotOffsetPosition) break;
      }
    }
  }
  float roadPosition[4], roadNormalDirectionUnit[4];
  lane_f4(road->position(parameter), roadPosition);
  lane_f4(road->normalDirectionUnit(parameter), roadNormalDirectionUnit);
  return lane_offset_result(roadPosition, roadNormalDirectionUnit, offsetPosition[0], offsetPosition[1]);
}

// 0x30d988 AI::Road::Lane::Class::position
struct MAv4 AI__Road__Lane__Class::position(AIExtremityEnum extremity) {
  AI__Road__Class *road = _Q32AI4Road4Lane_theRoadArray + m_roadIndex;
  float roadPosition[4], roadNormalDirectionUnit[4];
  float S, T;
  if (extremity == AIExtremityStart) {
    lane_f4(road->position(AIExtremityStart), roadPosition);
    lane_f4(road->normalDirectionUnit(AIExtremityStart), roadNormalDirectionUnit);
    T = (float)(int)m_scaledOffsetPositionT * 0.01f;
    S = (float)(int)m_scaledOffsetPositionS * 0.01f;
  } else {
    lane_f4(road->position(AIExtremityEnd), roadPosition);
    lane_f4(road->normalDirectionUnit(AIExtremityEnd), roadNormalDirectionUnit);
    OffsetClass *offsetPtr = _Q32AI4Road4Lane_theOffsetArray + m_offsetIndex;
    T = (float)(int)m_scaledOffsetPositionT * 0.01f;
    S = (float)(int)m_scaledOffsetPositionS * 0.01f;
    if (m_offsetArraySize != 0) {
      unsigned char offsetIndex = 0;
      do {
        float cs = offsetPtr->m_positionChangeS, ct = offsetPtr->m_positionChangeT;
        offsetIndex = offsetIndex + 1;
        offsetPtr = offsetPtr + 1;
        S = S + cs;
        T = T + ct;
      } while (offsetIndex < m_offsetArraySize);
    }
  }
  return lane_offset_result(roadPosition, roadNormalDirectionUnit, S, T);
}

// 0x30dbd0 AI::Road::Lane::Class::tangentDirectionUnit
struct MAv4 AI__Road__Lane__Class::tangentDirectionUnit(float roadParameter) {
  AI__Road__Class *road = _Q32AI4Road4Lane_theRoadArray + m_roadIndex;
  if (m_offsetArraySize != 0) {
    unsigned int roadSplineIndex = 0;
    float roadDistance = roadParameter * road->m_length;
    unsigned char splineCount = road->splineArraySize();
    float roadSplineStartRoadDistance = 0.0f;
    float startOff[2];
    startOff[1] = (float)(int)m_scaledOffsetPositionT * 0.01f;
    startOff[0] = (float)(int)m_scaledOffsetPositionS * 0.01f;
    AI__Spline__Class *roadSplinePtr = road->splineArray();
    OffsetClass *roadSplineOffsetPtr = _Q32AI4Road4Lane_theOffsetArray + m_offsetIndex;
    if (splineCount != 0) {
      do {
        float change[2] = {roadSplineOffsetPtr->m_positionChangeS, roadSplineOffsetPtr->m_positionChangeT};
        float endOff[2] = {startOff[0] + change[0], startOff[1] + change[1]};
        float roadSplineEndRoadDistance = roadSplineStartRoadDistance + roadSplinePtr->m_length;
        if (roadSplineStartRoadDistance <= roadDistance && roadDistance <= roadSplineEndRoadDistance) {
          float splineLength = roadSplinePtr->m_length;
          float roadSplineReciprocalLength = roadSplinePtr->reciprocalLength();
          unsigned int lineCount = roadSplinePtr->m_lineArraySize;
          float lineStart = 0.0f;
          float roadSplineDistance = (roadDistance - roadSplineStartRoadDistance) * roadSplineReciprocalLength * splineLength;
          float lineStartPos[4];
          lane_f4(roadSplinePtr->startPosition(), lineStartPos);
          AI__Spline__LineClass *linePtr = roadSplinePtr->lineArray();
          if (lineCount != 0) {
            unsigned int lineIndex = 0;
            do {
              float lineLength = linePtr->m_length;
              float lineEnd = lineStart + lineLength;
              float dir[4];
              lane_f4(linePtr->directionUnit(), dir);
              lineLength = linePtr->m_length;
              float lineEndPos[4];
              for (int i = 0; i < 4; i++) lineEndPos[i] = vu0_add(lineStartPos[i], vu0_mul(dir[i], lineLength));
              lineIndex++;
              if (lineStart <= roadSplineDistance && roadSplineDistance <= lineEnd) {
                float nrm[4];
                lane_f4(linePtr->normalDirectionUnit(), nrm);
                float f0 = lineStart * roadSplineReciprocalLength;
                float f2 = lineEnd * roadSplineReciprocalLength;
                float sDelta[2] = {change[0] * f0, change[1] * f0};
                float eDelta[2] = {change[0] * f2, change[1] * f2};
                float lsOff[2] = {startOff[0] + sDelta[0], startOff[1] + sDelta[1]};
                float leOff[2] = {startOff[0] + eDelta[0], startOff[1] + eDelta[1]};
                float p0[4], p1[4], d[4];
                p0[0] = lineStartPos[0] + nrm[0] * lsOff[0];
                p0[1] = lineStartPos[1] + lsOff[1];
                p0[2] = lineStartPos[2] + nrm[2] * lsOff[0];
                p0[3] = 1.0f;
                p1[0] = lineEndPos[0] + nrm[0] * leOff[0];
                p1[1] = lineEndPos[1] + leOff[1];
                p1[2] = lineEndPos[2] + nrm[2] * leOff[0];
                p1[3] = 1.0f;
                for (int i = 0; i < 4; i++) d[i] = vu0_sub(p1[i], p0[i]);
                float sum = vu0_add(vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2])), vu0_mul(d[3], d[3]));
                float q = lane_vu_rsqrt(sum);
                float r[4];
                for (int i = 0; i < 4; i++) r[i] = vu0_mul(d[i], q);
                return lane_v4(r);
              }
              memcpy(lineStartPos, lineEndPos, 16);
              lineStart = lineEnd;
              linePtr = linePtr + 1;
            } while (lineIndex < lineCount);
          }
        }
        roadSplineStartRoadDistance = roadSplineEndRoadDistance;
        roadSplineIndex = roadSplineIndex + 1;
        roadSplinePtr = roadSplinePtr + 1;
        roadSplineOffsetPtr = roadSplineOffsetPtr + 1;
        startOff[0] = endOff[0];
        startOff[1] = endOff[1];
      } while (roadSplineIndex < splineCount);
    }
  }
  return road->tangentDirectionUnit(roadParameter);
}

// 0x30e008 AI::Road::Lane::Class::normalDirectionUnit
struct MAv4 AI__Road__Lane__Class::normalDirectionUnit(float parameter) {
  if (m_offsetArraySize == 0) {
    return (_Q32AI4Road4Lane_theRoadArray + m_roadIndex)->normalDirectionUnit(parameter);
  }
  float t[4];
  lane_f4(tangentDirectionUnit(parameter), t);
  // vector (t.z, 0, -t.x, 0), normalised on VU0
  float v[4] = {t[2], 0.0f, -t[0], 0.0f};
  float sum = vu0_add(vu0_add(vu0_add(vu0_mul(v[0], v[0]), vu0_mul(v[1], v[1])), vu0_mul(v[2], v[2])), vu0_mul(v[3], v[3]));
  float q = lane_vu_rsqrt(sum);
  float r[4];
  for (int i = 0; i < 4; i++) r[i] = vu0_mul(v[i], q);
  return lane_v4(r);
}

// 0x30e0b0 AI::Road::Lane::Class::binormalDirectionUnit
struct MAv4 AI__Road__Lane__Class::binormalDirectionUnit(float parameter) {
  if (m_offsetArraySize == 0) {
    return (_Q32AI4Road4Lane_theRoadArray + m_roadIndex)->binormalDirectionUnit(parameter);
  }
  float t[4], n[4];
  lane_f4(tangentDirectionUnit(parameter), t);
  lane_f4(normalDirectionUnit(parameter), n);
  float r[4];
  r[0] = t[1] * n[2];
  r[1] = t[2] * n[0] - n[2] * t[0];
  r[2] = -(n[0] * t[1]);
  r[3] = 0.0f;
  return lane_v4(r);
}

// 0x30e1b0 AI::Road::Lane::Class::import
void AI__Road__Lane__Class::import(unsigned int base, struct OffsetClass *offsetArray, struct AI__Road__Class *roadArray) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char offsetIndex;
  byte index;
  
  index = 0;
  _Q32AI4Road4Lane_theOffsetArray = offsetArray;
  _Q32AI4Road4Lane_theRoadArray = roadArray;
  if (this->m_offsetArraySize != '\0') {
    do {
      this->offset(index);
      index = index + 1;
    } while (index < this->m_offsetArraySize);
  }
  return;
}

// 0x30e220 AI::Road::Lane::Class::offsetPosition
struct MAv2 AI__Road__Lane__Class::offsetPosition() {
  MAv2 result;
  result.m_Vector.v[0] = (float)(int)m_scaledOffsetPositionS * 0.01f;
  result.m_Vector.v[1] = (float)(int)m_scaledOffsetPositionT * 0.01f;
  return result;
}

// 0x30e278 AI::Road::Lane::Class::offsetArraySize
unsigned char AI__Road__Lane__Class::offsetArraySize() {
  return this->m_offsetArraySize;
}

// 0x30e280 AI::Road::Lane::Class::offset
struct OffsetClass &AI__Road__Lane__Class::offset(unsigned char index) {
  return *(_Q32AI4Road4Lane_theOffsetArray + (uint)this->m_offsetIndex + (uint)index);
}

// 0x30e2a8 AI::Road::Lane::Class::roadPtr
struct AI__Road__Class *AI__Road__Lane__Class::roadPtr() {
  return _Q32AI4Road4Lane_theRoadArray + (ushort)this->m_roadIndex;
}

// 0x30e2c8 AI::Road::Lane::Class::length
float AI__Road__Lane__Class::length() {
  return _Q32AI4Road4Lane_theRoadArray[(ushort)this->m_roadIndex].m_length;
}

// 0x30e2e8 AI::Road::Lane::Class::reciprocalLength
float AI__Road__Lane__Class::reciprocalLength() {
  float reciprocalLength2;
  
  reciprocalLength2 = ((AI__Road__Class *)(_Q32AI4Road4Lane_theRoadArray + (ushort)this->m_roadIndex))->reciprocalLength();
  return reciprocalLength2;
}

// 0x30e318 AI::Road::Lane::Class::tangentDirectionUnit
struct MAv4 AI__Road__Lane__Class::tangentDirectionUnit(AIExtremityEnum extremity) {
  MAv4 MVar1;
  float roadParameter;
  
  if (this->m_offsetArraySize == '\0') {
    MVar1 = ((AI__Road__Class *)(_Q32AI4Road4Lane_theRoadArray + (ushort)this->m_roadIndex))->AI__Road__Class::tangentDirectionUnit(extremity);
  }
  else {
    roadParameter = 1.0f;
    if (extremity == AIExtremityStart) {
      roadParameter = 0.0f;
    }
    MVar1 = this->tangentDirectionUnit(roadParameter);
  }
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x30e388 AI::Road::Lane::Class::coordinateFrame
void AI__Road__Lane__Class::coordinateFrame(float parameter, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  MAv4 MVar1;
  
  if (this->m_offsetArraySize == '\0') {
    ((AI__Road__Class *)(_Q32AI4Road4Lane_theRoadArray + (ushort)this->m_roadIndex))->AI__Road__Class::coordinateFrame(parameter, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  }
  else {
    MVar1 = this->tangentDirectionUnit(parameter);
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    MVar1 = this->normalDirectionUnit(parameter);
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    MVar1 = this->binormalDirectionUnit(parameter);
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
  }
  return;
}

// 0x30e440 AI::Road::Lane::Class::coordinateFrame
void AI__Road__Lane__Class::coordinateFrame(AIExtremityEnum extremity, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  MAv4 MVar1;
  float roadParameter;
  
  if (this->m_offsetArraySize == '\0') {
    ((AI__Road__Class *)(_Q32AI4Road4Lane_theRoadArray + (ushort)this->m_roadIndex))->AI__Road__Class::coordinateFrame(extremity, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  }
  else {
    roadParameter = 1.0f;
    if (extremity == AIExtremityStart) {
      roadParameter = 0.0f;
    }
    MVar1 = this->tangentDirectionUnit(roadParameter);
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    MVar1 = this->normalDirectionUnit(roadParameter);
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
    MVar1 = this->binormalDirectionUnit(roadParameter);
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
    AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
  }
  return;
}

// 0x30e500 AI::Road::Lane::Class::closestParameter
float AI__Road__Lane__Class::closestParameter(struct MAv4 &position, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
  AI__Road__Class *road = _Q32AI4Road4Lane_theRoadArray + m_roadIndex;
  float roadDistanceSquared = 0.0f;
  float init[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  MAv4 roadClosestPosition = lane_v4(init);
  float parameter = road->closestParameter(position, roadDistanceSquared, roadClosestPosition);
  MAv4 closest = this->position(parameter);
  returnClosestPosition = closest;
  float c[4], p[4];
  lane_f4(closest, c);
  lane_f4(position, p);
  float d0 = vu0_sub(c[0], p[0]), d1 = vu0_sub(c[1], p[1]), d2 = vu0_sub(c[2], p[2]);
  returnDistanceSquared = vu0_add(vu0_add(vu0_mul(d0, d0), vu0_mul(d1, d1)), vu0_mul(d2, d2));
  return parameter;
}

// 0x30e5d8 AI::Road::Lane::Class::splineCurvature
Enum__6_12975 AI__Road__Lane__Class::splineCurvature() {
  Enum__6_12975 splineCurvature2;
  
  splineCurvature2 = ((AI__Road__Class *)(_Q32AI4Road4Lane_theRoadArray + (ushort)this->m_roadIndex))->splineCurvature();
  return splineCurvature2;
}

