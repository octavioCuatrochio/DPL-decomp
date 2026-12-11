// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_ROAD_LANE_JUNCTION_AIROADLANEJUNCTION_H
#define PROJECTS_AI_DEV_AI_ROAD_LANE_JUNCTION_AIROADLANEJUNCTION_H

enum AIExtremityEnum {
	AIExtremityStart = 0,
	AIExtremityEnd = 1,
	AIExtremityNumberOf = 2
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	Straight = 0,
	Wobble = 1,
	Corner = 2,
	NumberOf = 3
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_controlPointPosition1XAndHiControlPointPosition1Y;
	unsigned int m_controlPointPosition1ZAndLowControlPointPosition1Y;
	short int m_controlPointPosition2XDelta;
	short int m_controlPointPosition2Y;
	short int m_controlPointPosition2ZDelta;
	short int m_splineCurvatureAndLength;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	int scaledControlPointPosition1X();
	float controlPointPosition1X();
	int scaledControlPointPosition1Y();
	float controlPointPosition1Y();
	int scaledControlPointPosition1Z();
	float controlPointPosition1Z();
	MAv4 controlPointPosition1();
	MAv4 controlPointPosition2();
	Enum splineCurvature();
	float length();
	float reciprocalLength();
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

extern DataListClass AI::Road::Lane::Junction::Exit::ClosestParameter::dataList;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<16>::value;

void fuz::fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass, 7, ri::fuz_container_failure_policy>::push_back(DataClass &val);
void _GLOBAL_$I$z__Projects_Ai_Dev_Ai_Road_Lane_Junction_AIRoadLaneJunction.cppJMaaaa();

#endif // PROJECTS_AI_DEV_AI_ROAD_LANE_JUNCTION_AIROADLANEJUNCTION_H
