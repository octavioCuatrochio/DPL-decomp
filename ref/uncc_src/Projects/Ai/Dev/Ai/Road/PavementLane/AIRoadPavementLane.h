// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ROAD_PAVEMENTLANE_AIROADPAVEMENTLANE_H
#define PROJECTS_AI_DEV_AI_ROAD_PAVEMENTLANE_AIROADPAVEMENTLANE_H

struct ConnectorClass {
private:
	short unsigned int m_indexAndExtremity;
	
public:
	ConnectorClass& operator=();
	ConnectorClass(short unsigned int index, AIExtremityEnum extremity);
	ConnectorClass();
	void import(Class *array);
	Class* ptr();
	AIExtremityEnum extremity();
};

extern Class *AI::Road::PavementLane::theArray;
extern ConnectorClass *AI::Road::PavementLane::theConnectorArray;
extern Class *AI::Road::PavementLane::theJunctionExitArray;


#endif // PROJECTS_AI_DEV_AI_ROAD_PAVEMENTLANE_AIROADPAVEMENTLANE_H
