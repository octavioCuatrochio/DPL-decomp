// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ATLAS_AIATLAS_H
#define PROJECTS_AI_DEV_AI_ATLAS_AIATLAS_H

struct RoadIteratorClass {
private:
	Class *m_ptr;
	short unsigned int m_index;
	
public:
	RoadIteratorClass& operator=();
	RoadIteratorClass();
	RoadIteratorClass();
	Class& spatialUnit();
	short unsigned int index();
	bool operator!=();
	RoadIteratorClass& operator--();
	RoadIteratorClass& operator++();
	RoadIteratorClass operator--();
	RoadIteratorClass operator++();
	Class& operator*();
	Class* operator->();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_roadArraySize;
	Class *m_roadArray;
	int m_minimumSpatialUnitS;
	int m_minimumSpatialUnitT;
	int m_spatialUnitRangeS;
	int m_spatialUnitRangeT;
	unsigned int m_spatialUnitArraySize;
	Class *m_spatialUnitArray;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	unsigned int roadArraySize();
	Class* roadArray();
	Class& road();
	int minimumSpatialUnitS();
	int minimumSpatialUnitT();
	int maximumSpatialUnitS();
	int maximumSpatialUnitT();
	int spatialUnitRangeS();
	int spatialUnitRangeT();
	unsigned int spatialUnitArraySize();
	Class* spatialUnitArray();
	Class& spatialUnit();
	unsigned int index(int s, int t);
	bool validIndex2D(int s, int t);
	Class* closestRoadPtr(MAv4 &position, float &returnClosestRoadParameter, float &returnClosestRoadDistanceSquared, MAv4 &returnClosestRoadPosition, bool considerHelicopterRouteFindRoads, bool considerVehicleRouteFindRoads);
	Class* closestRoadPtr();
	Class* closestRoadPtr();
	Class* closestRoadLanePtr(MAv4 &position, float &returnClosestRoadLaneParameter, float &returnClosestRoadLaneDistanceSquared, MAv4 &returnClosestRoadLanePosition, Class *&returnClosestRoadNormalLanePtr, AIDirectionEnum &returnClosestRoadNormalLaneDirection, Class *&returnClosestRoadPavementLanePtr, Class *&returnClosestRoadParkingLanePtr);
	Class* closestRoadNormalLanePtr();
	Class* closestRoadPavementLanePtr(MAv4 &position, float &returnClosestRoadPavementLaneParameter, float &returnClosestRoadPavementLaneDistanceSquared, MAv4 &returnClosestRoadPavementLanePosition);
	Class* closestRoadParkingLanePtr(MAv4 &position, float &returnClosestRoadParkingLaneParameter, float &returnClosestRoadParkingLaneDistanceSquared, MAv4 &returnClosestRoadParkingLanePosition);
};

extern Class *AI::Atlas::SpatialUnit::theRoadArray;
extern short unsigned int *AI::Atlas::SpatialUnit::theRoadIndexArray;

void AI::Atlas::SpatialUnit::index2D(MAv2 &position, int &returnS, int &returnT);
unsigned int AI::Atlas::SpatialUnit::index(int s, int t, int minimumSpatialUnitS, int minimumSpatialUnitT, int spatialUnitRangeS);
bool AI::Atlas::SpatialUnit::validIndex2D(int s, int t, int minimumSpatialUnitS, int minimumSpatialUnitT, int maximumSpatialUnitS, int maximumSpatialUnitT);
bool AI::Atlas::allRoads();
bool AI::Atlas::helicopterRouteFindRoads(Class &road);
bool AI::Atlas::vehicleRouteFindRoads(Class &road);
bool AI::Atlas::roadWithRoadNormalLane(Class &road);
bool AI::Atlas::roadWithRoadPavementLane(Class &road);
bool AI::Atlas::roadWithRoadParkingLane(Class &road);
bool AI::Atlas::roadWithRoadNormalLaneAndRoadParkingLane(Class &road);
bool AI::Atlas::roadWithRoadLane(Class &road);

#endif // PROJECTS_AI_DEV_AI_ATLAS_AIATLAS_H
