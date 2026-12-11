// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_AI_H
#define PROJECTS_AI_DEV_AI_AI_H

MAm4 AI::lookAt(MAv4 &from, MAv4 &to, MAv4 &normal);
MAm4 AI::inverseMatrix(MAm4 &matrix);
unsigned int AI::finiteLineIntersectHorizontalCircleSizeOrderResults(MAv2 &linePositionMinusCirclePosition, MAv2 &lineDirection, float radiusSquared, float &returnIntersectionParameter0, float &returnIntersectionParameter1);
void AI::intersectNonParallelLines(MAv2 &linePositionMinusOtherLinePosition, MAv2 &lineDirection, MAv2 &otherLineDirection, float &returnIntersectionParameter, float &returnOtherIntersectionParameter);
float AI::quaternionToEulerRoll(MAq &quaternion);
float AI::quaternionToEulerPitch(MAq &quaternion);
float AI::quaternionToEulerYaw(MAq &quaternion);
void AI::tangentDirectionToNormalDirectionAndBinormalDirection(MAv4 &tangentDirection, MAv4 &returnNormalDirection, MAv4 &returnBinormalDirection);
void AI::tangentDirectionUnitAndReciprocalNormalLengthToNormalDirectionUnitAndBinormalDirectionUnit(MAv4 &tangentDirectionUnit, float reciprocalNormalLength, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit);
void AI::tangentDirectionToCoordinateFrame(MAv4 &tangentDirection, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit);
float AI::normaliseAngle(float angle);
float AI::smallestAngleFromAToB(float angleA, float angleB);
unsigned int AI::infiniteLineIntersectHorizontalCircleSizeOrderResults(MAv2 &linePositionMinusCirclePosition, MAv2 &lineDirection, float radiusSquared, float &returnIntersectionParameter0, float &returnIntersectionParameter1);
bool AI::parallel(MAv2 &lineDirection, MAv2 &otherLineDirection);
MAv4 AI::tangentDirectionToNormalDirection(MAv4 &tangentDirection);
MAv4 AI::tangentDirectionUnitAndReciprocalNormalLengthToNormalDirectionUnit(MAv4 &tangentDirectionUnit, float reciprocalNormalLength);
MAv4 AI::directionUnit(MAv4 &direction, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance);
MAv2 AI::directionUnit(MAv2 &direction, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance);
MAv4 AI::directionUnit(MAv4 &positionA, MAv4 &positionB, MAv4 &returnDirection, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance);
MAv2 AI::directionUnit(MAv2 &positionA, MAv2 &positionB, MAv2 &returnDirection, float &returnDistanceSquared, float &returnDistance, float &returnReciprocalDistance);
float AI::reciprocalXZNormalLength(MAv4 &direction);
float AI::radiansToSteerValueUnits(float value);
float AI::modulatedBrake(float speedDifference, float modulation);
bool AI::AxisAlignedBoundingBox::intersect(Class &A, Class &B);

#endif // PROJECTS_AI_DEV_AI_AI_H
