// STATUS: NOT STARTED

#include "AIRoad.h"

Class *AI::Road::theArray = NULL;
Class *AI::Road::theSplineArray = NULL;
ConnectorClass *AI::Road::theConnectorArray = NULL;
Class *AI::Road::theJunctionExitArray = NULL;
Class *AI::Road::theTrafficLightArray = NULL;
Class *AI::Road::theTrafficLightJunctionArray = NULL;
Class *AI::Road::theNormalLaneArray = NULL;
Class *AI::Road::thePavementLaneArray = NULL;
Class *AI::Road::theParkingLaneArray = NULL;

MAv4 AI::Road::Class::someVector(struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} splineExtremityVectorFunctionPtr, struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} splineParameterVectorFunctionPtr, MAv4 &defaultVector, float parameter) {
	Class *splinePtr;
	float splineParameter;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	float parameter;
	Class *&returnSplinePtr;
	float &returnSplineParameter;
	float distance;
	float splineStartDistance;
	Class *this;
	Class *this;
	unsigned char splineIndex;
	float splineEndDistance;
	Class *this;
	Class *this;
}

MAv4 AI::Road::Class::position(AIExtremityEnum extremity) {
	uint128_t t1;
	uint128_t t2;
	Class *this;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} splineVectorFunctionPtr;
	AIExtremityEnum extremity;
	Class *this;
	Class *this;
	Class *this;
}

MAv4 AI::Road::Class::tangentDirectionUnit(AIExtremityEnum extremity) {
	uint128_t t1;
	uint128_t t2;
	Class *this;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} splineVectorFunctionPtr;
	AIExtremityEnum extremity;
	Class *this;
	Class *this;
	Class *this;
}

MAv4 AI::Road::Class::normalDirectionUnit(AIExtremityEnum extremity) {
	uint128_t t1;
	uint128_t t2;
	Class *this;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} splineVectorFunctionPtr;
	AIExtremityEnum extremity;
	Class *this;
	Class *this;
	Class *this;
}

MAv4 AI::Road::Class::binormalDirectionUnit(AIExtremityEnum extremity) {
	uint128_t t1;
	uint128_t t2;
	Class *this;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} splineVectorFunctionPtr;
	AIExtremityEnum extremity;
	Class *this;
	Class *this;
	Class *this;
}

void AI::Road::Class::coordinateFrame(float parameter, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	Class *splinePtr;
	float splineParameter;
	Class *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	Class *this;
	Class *this;
	float parameter;
	Class *&returnSplinePtr;
	float &returnSplineParameter;
	float distance;
	float splineStartDistance;
	Class *this;
	Class *this;
	unsigned char splineIndex;
	float splineEndDistance;
	Class *this;
	Class *this;
}

void AI::Road::Class::coordinateFrame(AIExtremityEnum extremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	Class *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	Class *this;
}

float AI::Road::Class::closestParameter(MAv4 &position, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	float splineStartDistance;
	float closestDistance;
	bool gotClosest;
	unsigned char splineIndex;
	Class *this;
	uint128_t t1;
	uint128_t t2;
	Class *splinePtr;
	Class *this;
	float splineDistanceSquared;
	MAv4 splineClosestPosition;
	unsigned char splineLineIndex;
	float splineLineParameter;
	MAv4 splineLineStartPosition;
	float splineClosestParameter;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	Class *this;
	Class *this;
	MAreal x;
}

Class* AI::Road::Class::closestLanePtr(MAv4 &position, AIDirectionEnum &returnDirection, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition, Class *&returnNormalLanePtr, Class *&returnPavementLanePtr, Class *&returnParkingLanePtr) {
	Class *returnValue;
	AIDirectionEnum normalDirection;
	float normalClosestParameter;
	float normalDistanceSquared;
	MAv4 normalClosestPosition;
	float pavementClosestParameter;
	float pavementDistanceSquared;
	MAv4 pavementClosestPosition;
	float parkingClosestParameter;
	float parkingDistanceSquared;
	MAv4 parkingClosestPosition;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	Class *this;
	MAv4 &position;
	AIDirectionEnum &returnDirection;
	float &returnClosestParameter;
	float &returnDistanceSquared;
	Class *returnValue;
	unsigned int directionIndex;
	MAv4 directionClosestPosition;
	float directionDistanceSquared;
	float directionClosestParameter;
	MAv4 &position;
	AIDirectionEnum direction;
	Class *this;
	Class *this;
	AIDirectionEnum direction;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	MAv4 &position;
	Class *this;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	MAv4 &position;
	Class *this;
}

ConnectorClass* AI::Road::ConnectorClass::ConnectorClass(short unsigned int index, AIExtremityEnum extremity) {}

void AI::Road::ConnectorClass::import(Class *array) {}

Class* AI::Road::ConnectorClass::ptr() {}

AIExtremityEnum AI::Road::ConnectorClass::extremity() {}

Class* __Q32AI4Road5ClassUcUsfPCUcPCUsT4T5PCbQ32AI10SpeedLimit4EnumT4N34T5UcUsUcUsbN619_(unsigned char splineArraySize, short unsigned int splineIndex, float length, unsigned char *connectorArraySizeArray, short unsigned int *connectorIndexArray, unsigned char *junctionExitArraySizeArray, short unsigned int *junctionExitIndexArray, bool *culDeSacArray, Enum speedLimit, unsigned char *roadTrafficLightIndexArray, unsigned char *pedestrianTrafficLightIndexArray, unsigned char *trafficLightJunctionIndexArray, unsigned char *normalLaneArraySizeArray, short unsigned int *normalLaneIndexArray, int pavementLaneArraySize, int pavementLaneIndex, int parkingLaneArraySize, int parkingLaneIndex, bool helicopterRouteFind, bool vehicleRouteFind, bool matchesTerrain, bool duplicate, bool litter, bool seperatedLanes, bool copPing) {
	Enum speedLimit;
	unsigned char *roadTrafficLightIndexArray;
	unsigned char *pedestrianTrafficLightIndexArray;
	unsigned char *trafficLightJunctionIndexArray;
}

void AI::Road::Class::import(unsigned int base, Class *array, Class *splineArray, LineClass *splineLineArray, ConnectorClass *connectorArray, Class *junctionExitArray, Class *trafficLightArray, Class *trafficLightJunctionArray, OffsetClass *laneOffsetArray, Class *roadArray, Class *normalLaneJunctionExitArray, short unsigned int *normalLaneJunctionExitIndexArray, Class *normalLaneArray, ConnectorClass *normalLaneConnectorArray, Class *pavementLaneArray, ConnectorClass *pavementLaneConnectorArray, Class *pavementLaneJunctionExitArray, Class *parkingLaneArray) {
	Class *trafficLightJunctionArray;
	Class *roadArray;
	Class *parkingLaneArray;
	unsigned char splineIndex;
	unsigned int extremityIndex;
	unsigned char connectorIndex;
	Class *array;
	unsigned char junctionExitIndex;
	unsigned int directionIndex;
	unsigned char normalLaneIndex;
	unsigned char pavementLaneIndex;
	unsigned char parkingLaneIndex;
}

unsigned char AI::Road::Class::splineArraySize() {}

Class* AI::Road::Class::splineArray() {}

Class& AI::Road::Class::spline(unsigned char index) {}

float AI::Road::Class::reciprocalLength() {
	MAreal x;
}

ConnectorClass* AI::Road::Class::connectorArray(AIExtremityEnum extremity) {}

ConnectorClass& AI::Road::Class::connector(AIExtremityEnum extremity, unsigned char index) {}

Class* AI::Road::Class::junctionExitArray(AIExtremityEnum extremity) {}

Class& AI::Road::Class::junctionExit(AIExtremityEnum extremity, unsigned char index) {}

bool AI::Road::Class::culDeSac(AIExtremityEnum extremity) {}

Enum AI::Road::Class::speedLimit() {}

bool AI::Road::Class::helicopterRouteFind() {}

bool AI::Road::Class::vehicleRouteFind() {}

bool AI::Road::Class::matchesTerrain() {}

bool AI::Road::Class::duplicate() {}

bool AI::Road::Class::litter() {}

bool AI::Road::Class::seperatedLanes() {}

bool AI::Road::Class::copPing() {}

Class* AI::Road::Class::normalLaneArray(AIDirectionEnum direction) {}

Class& AI::Road::Class::normalLane(AIDirectionEnum direction, unsigned char index) {}

Class* AI::Road::Class::pavementLaneArray() {}

Class& AI::Road::Class::pavementLane(unsigned char index) {}

Class* AI::Road::Class::parkingLaneArray() {}

Class& AI::Road::Class::parkingLane(unsigned char index) {}

void AI::Road::Class::spline(float parameter, Class *&returnSplinePtr, float &returnSplineParameter) {
	float splineStartDistance;
	float distance;
	Class *this;
	Class *this;
	unsigned char splineIndex;
	float splineEndDistance;
	Class *this;
	Class *this;
}

MAv4 AI::Road::Class::someVector(struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} splineVectorFunctionPtr, MAv4 &defaultVector, AIExtremityEnum extremity) {
	Class *this;
	Class *this;
	Class *this;
}

MAv4 AI::Road::Class::position(float parameter) {
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Class::tangentDirectionUnit(float parameter) {
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Class::normalDirectionUnit(float parameter) {
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Road::Class::binormalDirectionUnit(float parameter) {
	uint128_t t1;
	uint128_t t2;
}

Class* AI::Road::Class::closestNormalLanePtr(AIDirectionEnum direction, MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	Class *this;
	AIDirectionEnum direction;
}

Class* AI::Road::Class::closestNormalLanePtr(MAv4 &position, AIDirectionEnum &returnDirection, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	Class *returnValue;
	uint128_t t1;
	uint128_t t2;
	unsigned int directionIndex;
	float directionClosestParameter;
	float directionDistanceSquared;
	MAv4 directionClosestPosition;
	Class *this;
	AIDirectionEnum direction;
	MAv4 &position;
	AIDirectionEnum direction;
	Class *this;
}

Class* AI::Road::Class::closestPavementLanePtr(MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	Class *this;
}

Class* AI::Road::Class::closestParkingLanePtr(MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	Class *this;
}

unsigned int AI::Road::Class::intersectHorizontalCircle(MAv2 &position, float radiusSquared, float *intersectionParameterArray, MAv4 *intersectionPositionArray, unsigned int intersectionArraySize) {
	float splineDistance;
	unsigned int intersectionIndex;
	Class *splinePtr;
	Class *this;
	Class *this;
	unsigned int splineIndex;
	unsigned int numberOfSplineIntersections;
	Class *this;
	unsigned int splineIntersectionIndex;
	Class *this;
	MAreal x;
}

Enum AI::Road::Class::splineCurvature() {
	Enum returnValue;
	Class *splinePtr;
	Class *this;
	Class *this;
	unsigned char splineIndex;
	Class *this;
}

unsigned char AI::Road::Class::normalLaneIndex(Class &normalLane, AIDirectionEnum direction) {
	unsigned char normalLaneArraySize;
	Class *normalLanePtr;
	Class *this;
	AIDirectionEnum direction;
	unsigned char thisNormalLaneIndex;
}

unsigned char AI::Road::Class::normalLaneDirectionAndIndex(Class &normalLane, AIDirectionEnum &returnDirection) {
	unsigned int directionIndex;
	unsigned char normalLaneArraySize;
	Class *normalLanePtr;
	Class *this;
	AIDirectionEnum direction;
	unsigned char thisNormalLaneIndex;
}

Class* AI::Road::Class::roadTrafficLightPtr(AIExtremityEnum extremity) {}

Class* AI::Road::Class::pedestrianTrafficLightPtr(AIExtremityEnum extremity) {}

Class* AI::Road::Class::trafficLightJunctionPtr(AIExtremityEnum extremity) {}

Class* AI::Road::NormalLane::Class * AI::Road::closestLanePtr<AI::Road::NormalLane::Class>(unsigned char laneArraySize, Class *laneArray, MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	Class *returnValue;
	Class *lanePtr;
	uint128_t t1;
	uint128_t t2;
	unsigned int laneindex;
	float laneDistanceSquared;
	MAv4 laneClosestPosition;
	float laneClosestParameter;
}

Class* AI::Road::PavementLane::Class * AI::Road::closestLanePtr<AI::Road::PavementLane::Class>(unsigned char laneArraySize, Class *laneArray, MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	Class *returnValue;
	Class *lanePtr;
	uint128_t t1;
	uint128_t t2;
	unsigned int laneindex;
	float laneDistanceSquared;
	MAv4 laneClosestPosition;
	float laneClosestParameter;
}

Class* AI::Road::ParkingLane::Class * AI::Road::closestLanePtr<AI::Road::ParkingLane::Class>(unsigned char laneArraySize, Class *laneArray, MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition) {
	Class *returnValue;
	Class *lanePtr;
	uint128_t t1;
	uint128_t t2;
	unsigned int laneindex;
	float laneDistanceSquared;
	MAv4 laneClosestPosition;
	float laneClosestParameter;
}
