// STATUS: NOT STARTED

#include "AIAtlas.h"

Class *AI::Atlas::SpatialUnit::theRoadArray = NULL;
short unsigned int *AI::Atlas::SpatialUnit::theRoadIndexArray = NULL;

Class* AI::Atlas::Class::closestRoadPtr(MAv4 &position, int testMinimumSpatialUnitS, int testMinimumSpatialUnitT, unsigned int testSpatialUnitRangeS, unsigned int testSpatialUnitRangeT, bool (*predicateFunctionPtr)(/* parameters unknown */), float &returnClosestRoadParameter, float &returnClosestRoadDistanceSquared, MAv4 &returnClosestRoadPosition) {
	float &returnClosestRoadDistanceSquared;
	Class *returnClosestRoadPtr;
	int testEndSpatialUnitS;
	int testEndSpatialUnitT;
	uint128_t t1;
	uint128_t t2;
	int testSpatialUnitS;
	int testSpatialUnitT;
	Class *this;
	int s;
	int t;
	Class *this;
	Class *this;
	int t;
	int s;
	Class *this;
	int s;
	int t;
	int t;
	int s;
	Class *this;
	unsigned int spatialUnitRoadPtrIndex;
	unsigned int index;
	float thisRoadDistanceSquared;
	MAv4 thisRoadClosestPosition;
	float thisRoadClosestParameter;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	unsigned int spatialUnitRoadPtrIndex;
	unsigned int index;
	AIDirectionEnum thisClosestLaneDirection;
	float thisClosestRoadLaneParameter;
	float thisClosestRoadLaneDistanceSquared;
	MAv4 thisClosestRoadLanePosition;
	Class *thisClosestRoadNormalLanePtr;
	Class *thisClosestRoadPavementLanePtr;
	Class *thisClosestRoadParkingLanePtr;
	Class *thisClosestRoadLanePtr;
	uint128_t t1;
	uint128_t t2;
}

Class* AI::Atlas::Class::closestRoadPtr(MAv4 &position, bool (*predicateFunctionPtr)(/* parameters unknown */), float &returnClosestRoadParameter, float &returnClosestRoadDistanceSquared, MAv4 &returnClosestRoadPosition) {
	Class *returnClosestRoadPtr;
	int positionIndex2DS;
	int positionIndex2DT;
	int testMinimumSpatialUnitS;
	int testMinimumSpatialUnitT;
	int testMaximumSpatialUnitS;
	int testMaximumSpatialUnitT;
	bool floodFilled;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	Class *this;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv2 result;
}

void AI::Atlas::SpatialUnit::index2D(MAv2 &position, int &returnS, int &returnT) {
	MAv2 *this;
	MAv2 *this;
}

unsigned int AI::Atlas::SpatialUnit::index(int s, int t, int minimumSpatialUnitS, int minimumSpatialUnitT, int spatialUnitRangeS) {}

bool AI::Atlas::SpatialUnit::validIndex2D(int s, int t, int minimumSpatialUnitS, int minimumSpatialUnitT, int maximumSpatialUnitS, int maximumSpatialUnitT) {}

Class& AI::Atlas::SpatialUnit::RoadIteratorClass::operator*() {}

Class* AI::Atlas::SpatialUnit::RoadIteratorClass::operator->() {}

void AI::Atlas::SpatialUnit::Class::import(Class *roadArray, short unsigned int *roadIndexArray) {}

Class* AI::Atlas::SpatialUnit::Class::roadPtr(unsigned int index) {}

void AI::Atlas::Class::import(unsigned int base, Class *splineArray, LineClass *splineLineArray, ConnectorClass *roadConnectorArray, Class *roadJunctionExitArray, Class *trafficLightArray, Class *trafficLightJunctionArray, OffsetClass *roadLaneOffsetArray, Class *roadArray, Class *roadNormalLaneJunctionExitArray, short unsigned int *roadNormalLaneJunctionExitIndexArray, Class *roadNormalLaneArray, ConnectorClass *roadNormalLaneConnectorArray, Class *roadPavementLaneArray, ConnectorClass *roadPavementLaneConnectorArray, Class *roadPavementLaneJunctionExitArray, Class *roadParkingLaneArray, short unsigned int *roadIndexArray) {
	Class *roadArray;
	unsigned int index;
	unsigned int spatialUnitIndex;
	Class *roadArray;
}

Class& AI::Atlas::Class::road(unsigned int index) {}

unsigned int AI::Atlas::Class::index(int s, int t) {
	int minimumSpatialUnitS;
	int minimumSpatialUnitT;
	int spatialUnitRangeS;
}

bool AI::Atlas::Class::validIndex2D(int s, int t) {
	Class *this;
	Class *this;
	int s;
	int t;
	int minimumSpatialUnitT;
}

bool AI::Atlas::allRoads() {}

bool AI::Atlas::helicopterRouteFindRoads(Class &road) {}

bool AI::Atlas::vehicleRouteFindRoads(Class &road) {}

Class* AI::Atlas::Class::closestRoadPtr(MAv4 &position, float &returnClosestRoadParameter, float &returnClosestRoadDistanceSquared, MAv4 &returnClosestRoadPosition, bool considerHelicopterRouteFindRoads, bool considerVehicleRouteFindRoads) {}

bool AI::Atlas::roadWithRoadNormalLane(Class &road) {
	Class *this;
	Class *this;
}

bool AI::Atlas::roadWithRoadPavementLane(Class &road) {}

bool AI::Atlas::roadWithRoadParkingLane(Class &road) {}

bool AI::Atlas::roadWithRoadNormalLaneAndRoadParkingLane(Class &road) {
	Class &road;
	Class *this;
	Class *this;
	Class &road;
	Class *this;
}

bool AI::Atlas::roadWithRoadLane(Class &road) {
	Class &road;
	Class *this;
	Class *this;
	Class &road;
	Class *this;
	Class &road;
	Class *this;
}

Class* AI::Atlas::Class::closestRoadLanePtr(MAv4 &position, float &returnClosestRoadLaneParameter, float &returnClosestRoadLaneDistanceSquared, MAv4 &returnClosestRoadLanePosition, Class *&returnClosestRoadNormalLanePtr, AIDirectionEnum &returnClosestRoadNormalLaneDirection, Class *&returnClosestRoadPavementLanePtr, Class *&returnClosestRoadParkingLanePtr) {
	Class *&returnClosestRoadParkingLanePtr;
	float closestRoadWithRoadLaneParameter;
	float closestRoadWithRoadLaneDistanceSquared;
	MAv4 closestRoadWithRoadLanePosition;
	Class *closestRoadWithRoadLanePtr;
	uint128_t t1;
	uint128_t t2;
}

Class* AI::Atlas::Class::closestRoadNormalLanePtr(MAv4 &position, AIDirectionEnum &returnClosestRoadNormalLaneDirection, float &returnClosestRoadNormalLaneParameter, float &returnClosestRoadNormalLaneDistanceSquared, MAv4 &returnClosestRoadNormalLanePosition) {
	float closestRoadWithRoadNormalLaneParameter;
	float closestRoadWithRoadNormalLaneDistanceSquared;
	MAv4 closestRoadWithRoadNormalLanePosition;
	Class *closestRoadWithRoadNormalLanePtr;
	uint128_t t1;
	uint128_t t2;
}

Class* AI::Atlas::Class::closestRoadPavementLanePtr(MAv4 &position, float &returnClosestRoadPavementLaneParameter, float &returnClosestRoadPavementLaneDistanceSquared, MAv4 &returnClosestRoadPavementLanePosition) {
	float closestRoadWithRoadPavementLaneParameter;
	float closestRoadWithRoadPavementLaneDistanceSquared;
	MAv4 closestRoadWithRoadPavementLanePosition;
	Class *closestRoadWithRoadPavementLanePtr;
	uint128_t t1;
	uint128_t t2;
}

Class* AI::Atlas::Class::closestRoadParkingLanePtr(MAv4 &position, float &returnClosestRoadParkingLaneParameter, float &returnClosestRoadParkingLaneDistanceSquared, MAv4 &returnClosestRoadParkingLanePosition) {
	float closestRoadWithRoadParkingLaneParameter;
	float closestRoadWithRoadParkingLaneDistanceSquared;
	MAv4 closestRoadWithRoadParkingLanePosition;
	Class *closestRoadWithRoadParkingLanePtr;
	uint128_t t1;
	uint128_t t2;
}
