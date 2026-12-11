// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/AI.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/AI.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3164a0 AI::inverseMatrix
struct MAm4 AI__inverseMatrix(struct MAm4 &matrix) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 inverseTranslationMatrix;
	// struct MAm4 inverseRotationMatrix;
	// struct MAm4 result;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal col0_0;
	// MAreal col1_0;
	// MAreal col2_0;
	// MAreal col0_1;
	// MAreal col1_1;
	// MAreal col2_1;
	// MAreal col0_2;
	// MAreal col1_2;
	// MAreal col2_2;
	// MAreal x;
	// MAreal y;
	// MAreal z;
  MAm4 inverseTranslationMatrix;
  MAm4 inverseRotationMatrix;
  float src[4][4], rot[4][4], trans[4][4];
  memcpy(src, &matrix.m_Matrix, sizeof(src));
  for (int c = 0; c < 4; c++) {
    for (int r = 0; r < 4; r++) {
      trans[c][r] = (c == r) ? 1.0f : 0.0f;
      rot[c][r] = 0.0f;
    }
  }
  trans[3][0] = -src[3][0];
  trans[3][1] = -src[3][1];
  trans[3][2] = -src[3][2];
  for (int c = 0; c < 3; c++) {
    for (int r = 0; r < 3; r++) {
      rot[c][r] = src[r][c];
    }
  }
  rot[3][3] = 1.0f;
  memcpy(&inverseTranslationMatrix.m_Matrix, trans, sizeof(trans));
  memcpy(&inverseRotationMatrix.m_Matrix, rot, sizeof(rot));
  return inverseRotationMatrix.operator*(inverseTranslationMatrix);
}

// 0x316648 AI::finiteLineIntersectHorizontalCircleSizeOrderResults
unsigned int AI__finiteLineIntersectHorizontalCircleSizeOrderResults(struct MAv2 &linePositionMinusCirclePosition, struct MAv2 &lineDirection, float radiusSquared, float &returnIntersectionParameter0, float &returnIntersectionParameter1) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int returnValue;
	// float infiniteLineIntersectionArray[2];
	// float *finiteLineIntersectionPtrArray[2];
	// struct MAv2 &linePositionMinusCirclePosition;
	// struct MAv2 &lineDirection;
	// float bSquaredMinusFourAC;
	// float b;
	// struct MAv2 &rhs;
	// float reciprocalTwoA;
	// MAreal x;
	// float root;
	// float rootB;
	// float rootA;
	// float temp;
	// unsigned int infiniteLineIntersectionIndex;
  float *pfVar1;
  float **ppfVar2;
  float *pfVar3;
  uint uVar4;
  uint uVar5;
  unsigned int uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float lineDirection_y;
  float infiniteLineIntersectionArray [2];
  float *finiteLineIntersectionPtrArray [2];
  
  fVar9 = (linePositionMinusCirclePosition.m_Vector).v[1];
  pfVar3 = infiniteLineIntersectionArray;
  fVar7 = (linePositionMinusCirclePosition.m_Vector).v[0];
  lineDirection_y = (lineDirection.m_Vector).v[1];
  fVar10 = (lineDirection.m_Vector).v[0];
  infiniteLineIntersectionArray[0] = 0.0f;
  infiniteLineIntersectionArray[1] = 0.0f;
  fVar8 = fVar7 * fVar10 + fVar9 * lineDirection_y;
  fVar8 = fVar8 + fVar8;
  fVar10 = fVar10 * fVar10 + lineDirection_y * lineDirection_y;
  fVar7 = fVar8 * fVar8 - fVar10 * ((fVar7 * fVar7 + fVar9 * fVar9) - radiusSquared) * 4.0f;
  uVar6 = 0;
  if ((fVar7 < 0.0f) || (ABS(fVar10) <= 0.0f)) {
    uVar5 = 0;
  }
  else {
    fVar9 = 1.0f / (fVar10 + fVar10);
    uVar5 = 1;
    if (ABS(fVar7) <= 1e-05f) {
      infiniteLineIntersectionArray[0] = -(fVar8 * fVar9);
    }
    else {
      infiniteLineIntersectionArray[0] = (SQRT(fVar7) - fVar8) * fVar9;
      fVar9 = (-SQRT(fVar7) - fVar8) * fVar9;
      infiniteLineIntersectionArray[1] = fVar9;
      if (fVar9 < infiniteLineIntersectionArray[0]) {
        infiniteLineIntersectionArray[1] = infiniteLineIntersectionArray[0];
        infiniteLineIntersectionArray[0] = fVar9;
      }
      uVar5 = 2;
    }
  }
  uVar4 = 0;
  finiteLineIntersectionPtrArray[0] = (&returnIntersectionParameter0);
  finiteLineIntersectionPtrArray[1] = (&returnIntersectionParameter1);
  if (uVar5 != 0) {
    ppfVar2 = finiteLineIntersectionPtrArray;
    do {
      fVar7 = *pfVar3;
      uVar4 = uVar4 + 1;
      if ((0.0f <= fVar7) && (fVar7 <= 1.0f)) {
        pfVar1 = *ppfVar2;
        uVar6 = uVar6 + 1;
        ppfVar2 = ppfVar2 + 1;
        *pfVar1 = fVar7;
      }
      pfVar3 = pfVar3 + 1;
    } while (uVar4 < uVar5);
  }
  return uVar6;
}

// 0x3167d0 AI::intersectNonParallelLines
void AI__intersectNonParallelLines(struct MAv2 &linePositionMinusOtherLinePosition, struct MAv2 &lineDirection, struct MAv2 &otherLineDirection, float &returnIntersectionParameter, float &returnOtherIntersectionParameter) {
  float fVar1;
  float fVar2;
  
  fVar1 = (lineDirection.m_Vector).v[0] * (otherLineDirection.m_Vector).v[1] -
          (lineDirection.m_Vector).v[1] * (otherLineDirection.m_Vector).v[0];
  if (1e-05f < ABS(fVar1)) {
    fVar1 = 1.0f / fVar1;
    fVar2 = (otherLineDirection.m_Vector).v[0];
  }
  else {
    fVar1 = 0.0f;
    fVar2 = (otherLineDirection.m_Vector).v[0];
  }
  returnIntersectionParameter =
       ((linePositionMinusOtherLinePosition.m_Vector).v[1] * fVar2 - (linePositionMinusOtherLinePosition.m_Vector).v[0] * (otherLineDirection.m_Vector).v[1]) *
       fVar1;
  returnOtherIntersectionParameter =
       ((linePositionMinusOtherLinePosition.m_Vector).v[1] * (lineDirection.m_Vector).v[0] - (linePositionMinusOtherLinePosition.m_Vector).v[0] * (lineDirection.m_Vector).v[1]) * fVar1
  ;
  return;
}

// 0x316878 AI::quaternionToEulerYaw
float AI__quaternionToEulerYaw(struct MAq &quaternion) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  float fVar1;
  float fVar2;
  float fVar3;
  MAreal MVar4;
  float fVar5;
  float quaternion_x;
  
  quaternion_x = AP_F4(quaternion.m_Quaternion)[0];
  fVar1 = AP_F4(quaternion.m_Quaternion)[1] + 0.0f;
  fVar2 = AP_F4(quaternion.m_Quaternion)[3] + 0.0f;
  fVar3 = AP_F4(quaternion.m_Quaternion)[2] + 0.0f;
  fVar5 = fVar1 * fVar3 + quaternion_x * fVar2;
  MVar4 = maATan2(fVar5 + fVar5,((quaternion_x * quaternion_x + fVar1 * fVar1) - fVar3 * fVar3) - fVar2 * fVar2);
  return MVar4;
}

// 0x3168f0 AI::tangentDirectionToNormalDirectionAndBinormalDirection
void AI__tangentDirectionToNormalDirectionAndBinormalDirection(struct MAv4 &tangentDirection, struct MAv4 &returnNormalDirection, struct MAv4 &returnBinormalDirection) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &tangentDirection;
	// MAreal result;
	// uint128_t t2;
	// uint128_t t1;
  float fVar1;
  float tangentDirection_y;
  float tangentDirection_z;
  float returnNormalDirection_z;
  float returnNormalDirection_x;
  
  fVar1 = AP_F4(tangentDirection.m_Vector)[0];
  AP_SET4(returnNormalDirection.m_Vector, AP_F4(tangentDirection.m_Vector)[2], 0.0f, -fVar1, 0.0f);
  fVar1 = AP_F4(tangentDirection.m_Vector)[0];
  tangentDirection_y = AP_F4(tangentDirection.m_Vector)[1];
  tangentDirection_z = AP_F4(tangentDirection.m_Vector)[2];
  returnNormalDirection_x = AP_F4(returnNormalDirection.m_Vector)[0];
  returnNormalDirection_z = AP_F4(returnNormalDirection.m_Vector)[2];
  AP_SET4(returnBinormalDirection.m_Vector, tangentDirection_y * returnNormalDirection_z, tangentDirection_z * returnNormalDirection_x - returnNormalDirection_z * fVar1, -(returnNormalDirection_x * tangentDirection_y), 0.0f);
  return;
}

// 0x316998 AI::tangentDirectionToCoordinateFrame
void AI__tangentDirectionToCoordinateFrame(struct MAv4 &tangentDirection, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 normalDirection;
	// struct MAv4 binormalDirection;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &rhs;
	auto *tangentDirection__p = &tangentDirection;
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAv4 normalDirection;
  MAv4 binormalDirection;
  
  fVar6 = 1.0f;
  AP_F4(binormalDirection.m_Vector)[0] = 0.0f;
  AP_F4(binormalDirection.m_Vector)[1] = 1.0f;
  AP_F4(binormalDirection.m_Vector)[2] = 0.0f;
  AP_F4(binormalDirection.m_Vector)[3] = 0.0f;
  AP_F4(normalDirection.m_Vector)[0] = 1.0f;
  AP_F4(normalDirection.m_Vector)[1] = 0.0f;
  AP_F4(normalDirection.m_Vector)[2] = 0.0f;
  AP_F4(normalDirection.m_Vector)[3] = 0.0f;
  AI__tangentDirectionToNormalDirectionAndBinormalDirection(*tangentDirection__p, normalDirection, binormalDirection);
  fVar5 = AP_F4(tangentDirection__p->m_Vector)[0];
  fVar1 = AP_F4(tangentDirection__p->m_Vector)[1];
  fVar2 = AP_F4(tangentDirection__p->m_Vector)[2];
  fVar3 = AP_F4(tangentDirection__p->m_Vector)[3];
  fVar4 = fVar6 / SQRT(fVar5 * fVar5 + fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3);
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = fVar5 * fVar4;
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = fVar1 * fVar4;
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = fVar2 * fVar4;
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = fVar3 * fVar4;
  fVar5 = fVar6 / SQRT(AP_F4(normalDirection.m_Vector)[0] * AP_F4(normalDirection.m_Vector)[0] + AP_F4(normalDirection.m_Vector)[1] * AP_F4(normalDirection.m_Vector)[1] + AP_F4(normalDirection.m_Vector)[2] * AP_F4(normalDirection.m_Vector)[2] + AP_F4(normalDirection.m_Vector)[3] * AP_F4(normalDirection.m_Vector)[3]);
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = AP_F4(normalDirection.m_Vector)[0] * fVar5;
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = AP_F4(normalDirection.m_Vector)[1] * fVar5;
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = AP_F4(normalDirection.m_Vector)[2] * fVar5;
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = AP_F4(normalDirection.m_Vector)[3] * fVar5;
  fVar6 = fVar6 / SQRT(AP_F4(binormalDirection.m_Vector)[0] * AP_F4(binormalDirection.m_Vector)[0] + AP_F4(binormalDirection.m_Vector)[1] * AP_F4(binormalDirection.m_Vector)[1] + AP_F4(binormalDirection.m_Vector)[2] * AP_F4(binormalDirection.m_Vector)[2] + AP_F4(binormalDirection.m_Vector)[3] * AP_F4(binormalDirection.m_Vector)[3]);
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = AP_F4(binormalDirection.m_Vector)[0] * fVar6;
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = AP_F4(binormalDirection.m_Vector)[1] * fVar6;
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = AP_F4(binormalDirection.m_Vector)[2] * fVar6;
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = AP_F4(binormalDirection.m_Vector)[3] * fVar6;
  return;
}

// 0x316a88 AI::normaliseAngle
float AI__normaliseAngle(float angle) {
  float floorf2;
  
                    /* end of inlined section */
  floorf2 = floorf(angle * 0.15915494f);
  return angle - floorf2 * 6.2831855f;
}

// 0x316ad0 AI::smallestAngleFromAToB
float AI__smallestAngleFromAToB(float angleA, float angleB) {
	// locals in the PS2 build (incl. inlined callees):
	// float angleBetween;
	// float angle;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = 6.2831855f;
  fVar2 = floorf(angleA * 0.15915494f);
  fVar3 = angleA - fVar2 * fVar1;
  fVar2 = floorf(angleB * 0.15915494f);
  fVar3 = (angleB - fVar2 * fVar1) - fVar3;
  if (3.1415927f < fVar3) {
    fVar3 = fVar3 - fVar1;
  }
  else if (fVar3 < -3.1415927f) {
    fVar3 = fVar3 + fVar1;
  }
  return fVar3;
}

// 0x316b90 AI::infiniteLineIntersectHorizontalCircleSizeOrderResults
unsigned int AI__infiniteLineIntersectHorizontalCircleSizeOrderResults(struct MAv2 &linePositionMinusCirclePosition, struct MAv2 &lineDirection, float radiusSquared, float &returnIntersectionParameter0, float &returnIntersectionParameter1) {
	// locals in the PS2 build (incl. inlined callees):
	// float b;
	// float bSquaredMinusFourAC;
	// struct MAv2 &rhs;
	// float reciprocalTwoA;
	// MAreal x;
	// float root;
	// float rootA;
	// float rootB;
	// float temp;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float lineDirection_y;
  
  fVar3 = (linePositionMinusCirclePosition.m_Vector).v[1];
  fVar1 = (linePositionMinusCirclePosition.m_Vector).v[0];
  lineDirection_y = (lineDirection.m_Vector).v[1];
  fVar4 = (lineDirection.m_Vector).v[0];
  fVar2 = fVar1 * fVar4 + fVar3 * lineDirection_y;
  fVar2 = fVar2 + fVar2;
  fVar4 = fVar4 * fVar4 + lineDirection_y * lineDirection_y;
  fVar1 = fVar2 * fVar2 - fVar4 * ((fVar1 * fVar1 + fVar3 * fVar3) - radiusSquared) * 4.0f;
  if ((0.0f <= fVar1) && (0.0f < ABS(fVar4))) {
    fVar3 = 1.0f / (fVar4 + fVar4);
    if (ABS(fVar1) <= 1e-05f) {
      returnIntersectionParameter0 = -(fVar2 * fVar3);
      return 1;
    }
    fVar4 = (SQRT(fVar1) - fVar2) * fVar3;
    fVar3 = (-SQRT(fVar1) - fVar2) * fVar3;
    fVar1 = fVar3;
    if (fVar3 < fVar4) {
      fVar1 = fVar4;
      fVar4 = fVar3;
    }
    returnIntersectionParameter0 = fVar4;
    returnIntersectionParameter1 = fVar1;
    return 2;
  }
  return 0;
}

// 0x316ca0 AI::parallel
bool AI__parallel(struct MAv2 &lineDirection, struct MAv2 &otherLineDirection) {
  return ABS((lineDirection.m_Vector).v[0] * (otherLineDirection.m_Vector).v[1] - (lineDirection.m_Vector).v[1] * (otherLineDirection.m_Vector).v[0]) <= 1e-05f;
}

// 0x316ce8 AI::directionUnit
struct MAv4 AI__directionUnit(struct MAv4 &direction, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &rhs;
	// MAreal result;
	// MAreal dummy;
	auto *direction__p = &direction;
	auto *returnDistanceSquared__p = &returnDistanceSquared;
	auto *returnDistance__p = &returnDistance;
	auto *returnReciprocalDistance__p = &returnReciprocalDistance;
  float fVar1;
  MAv4 MVar2;
  float fVar3;
  
  fVar3 = 0.0f;
  fVar1 = AP_F4(direction__p->m_Vector)[0] * AP_F4(direction__p->m_Vector)[0] +
          AP_F4(direction__p->m_Vector)[1] * AP_F4(direction__p->m_Vector)[1] +
          AP_F4(direction__p->m_Vector)[2] * AP_F4(direction__p->m_Vector)[2];
  *returnDistanceSquared__p = fVar1;
  if (1e-05f < fVar1) {
    fVar3 = SQRT(fVar1);
  }
  *returnDistance__p = fVar3;
  if (1e-05f < fVar3) {
    fVar3 = 1.0f / fVar3;
    *returnReciprocalDistance__p = fVar3;
  }
  else {
    fVar3 = 0.0f;
    *returnReciprocalDistance__p = 0.0f;
  }
  AP_F4(MVar2.m_Vector)[0] = AP_F4(direction__p->m_Vector)[0] * fVar3;
  AP_F4(MVar2.m_Vector)[1] = AP_F4(direction__p->m_Vector)[1] * fVar3;
  AP_F4(MVar2.m_Vector)[2] = AP_F4(direction__p->m_Vector)[2] * fVar3;
  AP_F4(MVar2.m_Vector)[3] = AP_F4(direction__p->m_Vector)[3] * fVar3;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x316d80 AI::directionUnit
struct MAv2 AI__directionUnit(struct MAv2 &direction, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 &rhs;
	// struct MAv2 result;
  MAv2 result;
  float distanceSquared = direction.m_Vector.v[0] * direction.m_Vector.v[0] + direction.m_Vector.v[1] * direction.m_Vector.v[1];
  float distance = 0.0f;
  float reciprocal;
  returnDistanceSquared = distanceSquared;
  if (1e-05f < distanceSquared) {
    distance = SQRT(distanceSquared);
  }
  returnDistance = distance;
  if (1e-05f < distance) {
    reciprocal = 1.0f / distance;
  } else {
    reciprocal = 0.0f;
  }
  returnReciprocalDistance = reciprocal;
  result.m_Vector.v[0] = direction.m_Vector.v[0] * reciprocal;
  result.m_Vector.v[1] = direction.m_Vector.v[1] * reciprocal;
  return result;
}

// 0x316e28 AI::directionUnit
struct MAv4 AI__directionUnit(struct MAv4 &positionA, struct MAv4 &positionB, struct MAv4 &returnDirection, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &direction;
	// float &returnDistance;
	// float &returnReciprocalDistance;
	// struct MAv4 &rhs;
	// MAreal result;
	// MAreal dummy;
	auto *positionA__p = &positionA;
	auto *positionB__p = &positionB;
	auto *returnDirection__p = &returnDirection;
	auto *returnDistanceSquared__p = &returnDistanceSquared;
	auto *returnDistance__p = &returnDistance;
	auto *returnReciprocalDistance__p = &returnReciprocalDistance;
  float fVar1;
  float fVar2;
  float fVar3;
  MAv4 MVar4;
  float fVar5;
  float fVar6;
  
  fVar6 = AP_F4(positionA__p->m_Vector)[3];
  fVar5 = AP_F4(positionB__p->m_Vector)[3];
  fVar1 = AP_F4(positionB__p->m_Vector)[0] - AP_F4(positionA__p->m_Vector)[0];
  fVar2 = AP_F4(positionB__p->m_Vector)[1] - AP_F4(positionA__p->m_Vector)[1];
  fVar3 = AP_F4(positionB__p->m_Vector)[2] - AP_F4(positionA__p->m_Vector)[2];
  AP_F4(returnDirection__p->m_Vector)[0] = fVar1;
  AP_F4(returnDirection__p->m_Vector)[1] = fVar2;
  AP_F4(returnDirection__p->m_Vector)[2] = fVar3;
  AP_F4(returnDirection__p->m_Vector)[3] = fVar5 - fVar6;
  fVar5 = 0.0f;
  fVar1 = fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3;
  *returnDistanceSquared__p = fVar1;
  if (1e-05f < fVar1) {
    fVar5 = SQRT(fVar1);
  }
  *returnDistance__p = fVar5;
  if (1e-05f < fVar5) {
    fVar5 = 1.0f / fVar5;
    *returnReciprocalDistance__p = fVar5;
  }
  else {
    fVar5 = 0.0f;
    *returnReciprocalDistance__p = 0.0f;
  }
  AP_F4(MVar4.m_Vector)[0] = AP_F4(returnDirection__p->m_Vector)[0] * fVar5;
  AP_F4(MVar4.m_Vector)[1] = AP_F4(returnDirection__p->m_Vector)[1] * fVar5;
  AP_F4(MVar4.m_Vector)[2] = AP_F4(returnDirection__p->m_Vector)[2] * fVar5;
  AP_F4(MVar4.m_Vector)[3] = AP_F4(returnDirection__p->m_Vector)[3] * fVar5;
  return AP_VEC<MAv4>(MVar4.m_Vector);
}

// 0x316ec8 AI::directionUnit
struct MAv2 AI__directionUnit(struct MAv2 &positionA, struct MAv2 &positionB, struct MAv2 &returnDirection, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 &rhs;
	// struct MAv2 result;
	// struct MAv2 &direction;
	// float &returnDistance;
	// float &returnReciprocalDistance;
  MAv2 result;
  float dx = positionB.m_Vector.v[0] - positionA.m_Vector.v[0];
  float dy = positionB.m_Vector.v[1] - positionA.m_Vector.v[1];
  returnDirection.m_Vector.v[0] = dx;
  returnDirection.m_Vector.v[1] = dy;
  float distanceSquared = returnDirection.m_Vector.v[0] * returnDirection.m_Vector.v[0] + returnDirection.m_Vector.v[1] * returnDirection.m_Vector.v[1];
  float distance = 0.0f;
  float reciprocal;
  returnDistanceSquared = distanceSquared;
  if (1e-05f < distanceSquared) {
    distance = SQRT(distanceSquared);
  }
  returnDistance = distance;
  if (1e-05f < distance) {
    reciprocal = 1.0f / distance;
  } else {
    reciprocal = 0.0f;
  }
  returnReciprocalDistance = reciprocal;
  result.m_Vector.v[0] = returnDirection.m_Vector.v[0] * reciprocal;
  result.m_Vector.v[1] = returnDirection.m_Vector.v[1] * reciprocal;
  return result;
}

// 0x316fa0 AI::radiansToSteerValueUnits
float AI__radiansToSteerValueUnits(float value) {
  return value * 0.63661975f;
}

// 0x316fb8 AI::modulatedBrake
float AI__modulatedBrake(float speedDifference, float modulation) {
  float fVar1;
  float floorf2;
  float x;
  
  if (2.0f <= speedDifference) {
    fVar1 = 1.0f / (modulation * 3.0f + 4.0f);
    x = (speedDifference - 2.0f) * fVar1;
    fVar1 = modulation * 3.0f * fVar1;
    floorf2 = floorf(x);
    if (x - floorf2 <= fVar1) {
      return -1.0f;
    }
  }
  return 0.0f;
}

