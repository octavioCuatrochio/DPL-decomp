// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ROAD_PAVEMENTLANE_JUNCTION_AIROADPAVEMENTLANEJUNCTION_H
#define PROJECTS_AI_DEV_AI_ROAD_PAVEMENTLANE_JUNCTION_AIROADPAVEMENTLANEJUNCTION_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	short unsigned int m_fromPavementLaneIndexAndFromExtremity;
	short unsigned int m_toPavementLaneIndexAndToExtremity;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	short unsigned int fromPavementLaneIndex();
	short unsigned int toPavementLaneIndex();
	Class* fromPavementLanePtr();
	AIExtremityEnum fromExtremity();
	Class* toPavementLanePtr();
	AIExtremityEnum toExtremity();
};

extern Class *AI::Road::PavementLane::Junction::Exit::thePavementLaneArray;


#endif // PROJECTS_AI_DEV_AI_ROAD_PAVEMENTLANE_JUNCTION_AIROADPAVEMENTLANEJUNCTION_H
