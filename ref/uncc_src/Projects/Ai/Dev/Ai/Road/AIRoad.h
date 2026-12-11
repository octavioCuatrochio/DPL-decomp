// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ROAD_AIROAD_H
#define PROJECTS_AI_DEV_AI_ROAD_AIROAD_H

enum AIDirectionEnum {
	AIDirectionWith = 0,
	AIDirectionAgainst = 1,
	AIDirectionNumberOf = 2
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	Slow = 0,
	Fast = 1,
	NumberOf = 2
};

extern Class *AI::Road::theArray;
extern Class *AI::Road::theSplineArray;
extern ConnectorClass *AI::Road::theConnectorArray;
extern Class *AI::Road::theJunctionExitArray;
extern Class *AI::Road::theTrafficLightArray;
extern Class *AI::Road::theTrafficLightJunctionArray;
extern Class *AI::Road::theNormalLaneArray;
extern Class *AI::Road::thePavementLaneArray;
extern Class *AI::Road::theParkingLaneArray;

Class* __Q32AI4Road5ClassUcUsfPCUcPCUsT4T5PCbQ32AI10SpeedLimit4EnumT4N34T5UcUsUcUsbN619_(unsigned char splineArraySize, short unsigned int splineIndex, float length, unsigned char *connectorArraySizeArray, short unsigned int *connectorIndexArray, unsigned char *junctionExitArraySizeArray, short unsigned int *junctionExitIndexArray, bool *culDeSacArray, Enum speedLimit, unsigned char *roadTrafficLightIndexArray, unsigned char *pedestrianTrafficLightIndexArray, unsigned char *trafficLightJunctionIndexArray, unsigned char *normalLaneArraySizeArray, short unsigned int *normalLaneIndexArray, int pavementLaneArraySize, int pavementLaneIndex, int parkingLaneArraySize, int parkingLaneIndex, bool helicopterRouteFind, bool vehicleRouteFind, bool matchesTerrain, bool duplicate, bool litter, bool seperatedLanes, bool copPing);
Class* AI::Road::NormalLane::Class * AI::Road::closestLanePtr<AI::Road::NormalLane::Class>(unsigned char laneArraySize, Class *laneArray, MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition);
Class* AI::Road::PavementLane::Class * AI::Road::closestLanePtr<AI::Road::PavementLane::Class>(unsigned char laneArraySize, Class *laneArray, MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition);
Class* AI::Road::ParkingLane::Class * AI::Road::closestLanePtr<AI::Road::ParkingLane::Class>(unsigned char laneArraySize, Class *laneArray, MAv4 &position, float &returnClosestParameter, float &returnDistanceSquared, MAv4 &returnClosestPosition);

#endif // PROJECTS_AI_DEV_AI_ROAD_AIROAD_H
