// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ROAD_NORMALLANE_JUNCTION_AIROADNORMALLANEJUNCTION_H
#define PROJECTS_AI_DEV_AI_ROAD_NORMALLANE_JUNCTION_AIROADNORMALLANEJUNCTION_H

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	None = 0,
	Semi = 1,
	Full = 2,
	NumberOf = 3
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	Left = 0,
	Right = 1,
	StraightOn = 2,
	NumberOf = 3
};

// warning: multiple differing types with the same name (size not equal)
struct Class : Class {
private:
	unsigned int m_intersectedByIndexArraySizeAndIntersectedByIndexArrayIndexAndFromExtremityAndToExtremityAndRightOfWayAndCorner;
	short unsigned int m_fromNormalLaneIndex;
	short unsigned int m_toNormalLaneIndex;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	Class* fromNormalLanePtr();
	AIExtremityEnum fromExtremity();
	Class* toNormalLanePtr();
	AIExtremityEnum toExtremity();
	unsigned char intersectedByIndexArraySize();
	short unsigned int intersectedByIndexArrayIndex();
	short unsigned int* intersectedByIndexArray();
	Class& intersectedBy(unsigned char index);
	Enum rightOfWay();
	Enum corner();
	MAv4 position();
	MAv4 position();
	MAv4 tangentDirectionUnit();
	MAv4 tangentDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 binormalDirectionUnit();
	MAv4 binormalDirectionUnit();
	void coordinateFrame();
	void coordinateFrame();
	float closestParameter();
};

extern Class *AI::Road::NormalLane::Junction::Exit::theArray;
extern short unsigned int *AI::Road::NormalLane::Junction::Exit::theIndexArray;
extern Class *AI::Road::NormalLane::Junction::Exit::theNormalLaneArray;


#endif // PROJECTS_AI_DEV_AI_ROAD_NORMALLANE_JUNCTION_AIROADNORMALLANEJUNCTION_H
