// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ROAD_JUNCTION_AIROADJUNCTION_H
#define PROJECTS_AI_DEV_AI_ROAD_JUNCTION_AIROADJUNCTION_H

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	short unsigned int m_roadIndexAndExtremity;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	Class* roadPtr();
	AIExtremityEnum extremity();
};

extern Class *AI::Road::Junction::Exit::theRoadArray;


#endif // PROJECTS_AI_DEV_AI_ROAD_JUNCTION_AIROADJUNCTION_H
