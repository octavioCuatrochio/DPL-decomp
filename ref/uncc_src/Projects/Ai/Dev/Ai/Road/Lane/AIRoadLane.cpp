// STATUS: NOT STARTED

#include "AIRoadLane.h"

OffsetClass *AI::Road::Lane::theOffsetArray = NULL;
Class *AI::Road::Lane::theRoadArray = NULL;

MAv2 AI::Road::Lane::Class::offsetPosition(AIExtremityEnum extremity) {
	Class *this;
	MAv2 *this;
	MAv2 result;
	MAv2 startOffsetPosition;
	Class *this;
	MAv2 result;
	MAv2 endOffsetPosition;
	OffsetClass *offsetPtr;
	unsigned char offsetIndex;
	OffsetClass *this;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
}

MAv4 AI::Road::Lane::Class::position(float parameter) {
	MAv2 theOffsetPosition;
	MAv4 roadPosition;
	MAv4 roadNormalDirectionUnit;
	Class *this;
	Class *this;
	MAv2 result;
	float splineStartDistance;
	float distance;
	OffsetClass *offsetPtr;
	Class *splinePtr;
	bool gotOffsetPosition;
	Class *this;
	unsigned char index;
	float splineEndDistance;
	Class *this;
	OffsetClass *this;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
	MAv2 result;
	OffsetClass *this;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Lane::Class::position(AIExtremityEnum extremity) {
	Class *this;
	MAv4 roadPosition;
	MAv4 roadNormalDirectionUnit;
	MAv2 theOffsetPosition;
	Class *this;
	MAv2 result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAv4 roadPosition;
	MAv4 roadNormalDirectionUnit;
	MAv2 theOffsetPosition;
	OffsetClass *offsetPtr;
	Class *this;
	MAv2 result;
	Class *this;
	unsigned char offsetIndex;
	OffsetClass *this;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Lane::Class::tangentDirectionUnit(float roadParameter) {
	Class *this;
	float roadDistance;
	float roadSplineStartRoadDistance;
	MAv2 roadSplineStartOffsetPosition;
	Class *roadSplinePtr;
	OffsetClass *roadSplineOffsetPtr;
	Class *this;
	MAv2 result;
	Class *this;
	unsigned int roadSplineIndex;
	float roadSplineEndRoadDistance;
	MAv2 roadSplineOffsetPositionChange;
	MAv2 roadSplineEndOffsetPosition;
	Class *this;
	OffsetClass *this;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
	MAv2 result;
	float roadSplineReciprocalLength;
	float roadSplineDistance;
	unsigned int roadSplineLineArraySize;
	float roadSplineLineStartRoadSplineDistance;
	MAv4 roadSplineLineStartPosition;
	LineClass *roadSplineLinePtr;
	Class *this;
	Class *this;
	unsigned int roadSplineLineIndex;
	float roadSplineLineEndRoadSplineDistance;
	LineClass *this;
	LineClass *this;
	MAreal dummy;
	MAv4 *this;
	MAv4 roadSplineLineNormalDirectionUnit;
	MAv2 roadSplineLineStartRoadSplineOffset;
	MAv2 roadSplineLineEndRoadSplineOffset;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Lane::Class::normalDirectionUnit(float parameter) {
	MAv4 theTangentDirectionUnit;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	Class *this;
}

MAv4 AI::Road::Lane::Class::binormalDirectionUnit(float parameter) {
	MAv4 theTangentDirectionUnit;
	MAv4 theNormalDirectionUnit;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	Class *this;
}

void AI::Road::Lane::OffsetClass::import() {}

Class* AI::Road::Lane::Class::Class(MAv2 &offsetPosition, unsigned char offsetArraySize, unsigned char offsetIndex, short unsigned int roadIndex) {
	MAv2 *this;
	MAv2 *this;
}

void AI::Road::Lane::Class::import(unsigned int base, OffsetClass *offsetArray, Class *roadArray) {
	unsigned char offsetIndex;
}

MAv2 AI::Road::Lane::Class::offsetPosition() {
	MAv2 *this;
	MAv2 result;
}

unsigned char AI::Road::Lane::Class::offsetArraySize() {}

OffsetClass* AI::Road::Lane::Class::offsetArray() {}

OffsetClass& AI::Road::Lane::Class::offset(unsigned char index) {}

Class* AI::Road::Lane::Class::roadPtr() {}

float AI::Road::Lane::Class::length() {}

float AI::Road::Lane::Class::reciprocalLength() {}

MAv4 AI::Road::Lane::Class::tangentDirectionUnit(AIExtremityEnum extremity) {
	Class *this;
}

MAv4 AI::Road::Lane::Class::normalDirectionUnit(AIExtremityEnum extremity) {
	Class *this;
}

MAv4 AI::Road::Lane::Class::binormalDirectionUnit(AIExtremityEnum extremity) {
	Class *this;
}

void AI::Road::Lane::Class::coordinateFrame(float parameter, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	Class *this;
}

void AI::Road::Lane::Class::coordinateFrame(AIExtremityEnum extremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	Class *this;
}

float AI::Road::Lane::Class::closestParameter(MAv4 &position, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	float roadDistanceSquared;
	MAv4 roadClosestPosition;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
}

Enum AI::Road::Lane::Class::splineCurvature() {}
