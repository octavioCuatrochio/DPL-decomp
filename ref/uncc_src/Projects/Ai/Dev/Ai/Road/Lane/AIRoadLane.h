// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ROAD_LANE_AIROADLANE_H
#define PROJECTS_AI_DEV_AI_ROAD_LANE_AIROADLANE_H

struct OffsetClass {
private:
	float m_positionChangeS;
	float m_positionChangeT;
	
public:
	OffsetClass& operator=();
	OffsetClass();
	OffsetClass();
	void import();
	MAv2 positionChange();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	short int m_scaledOffsetPositionS;
	short int m_scaledOffsetPositionT;
	short unsigned int m_roadIndex;
	unsigned char m_offsetArraySize;
	unsigned char m_offsetIndex;
	
public:
	Class& operator=(Class &_ctor_arg);
	Class(MAv2 &position, float bottomHeight, float topHeight, float radius);
	Class();
	void import(unsigned int base);
	MAv2 offsetPosition();
	MAv2 offsetPosition();
	unsigned char offsetArraySize();
	OffsetClass* offsetArray();
	OffsetClass& offset(unsigned char index);
	Class* roadPtr(unsigned int index);
	float length();
	float reciprocalLength();
	MAv4 position(AIExtremityEnum extremity);
	MAv4 position();
	MAv4 tangentDirectionUnit(AIExtremityEnum extremity);
	MAv4 tangentDirectionUnit();
	MAv4 normalDirectionUnit(AIExtremityEnum extremity);
	MAv4 normalDirectionUnit();
	MAv4 binormalDirectionUnit(AIExtremityEnum extremity);
	MAv4 binormalDirectionUnit();
	void coordinateFrame(AIExtremityEnum extremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit);
	void coordinateFrame();
	float closestParameter(MAv4 &position, float &returnClosestDistanceSquared, MAv4 &returnClosestPosition, unsigned char &returnClosestLineIndex, float &returnClosestLineParameter, MAv4 &returnClosestLineStartPosition);
	Enum splineCurvature();
};

extern OffsetClass *AI::Road::Lane::theOffsetArray;
extern Class *AI::Road::Lane::theRoadArray;


#endif // PROJECTS_AI_DEV_AI_ROAD_LANE_AIROADLANE_H
