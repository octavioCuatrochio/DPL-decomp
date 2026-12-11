// STATUS: NOT STARTED

#include "AISearchRouteFinderState.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

AISearchRouteFinderStateClass* AISearchRouteFinderStateClass::AISearchRouteFinderStateClass() {}

AISearchRouteFinderStateClass* AISearchRouteFinderStateClass::AISearchRouteFinderStateClass(Class *roadIn, Class *laneIn, Class *junctionExitIn, ConnectorClass *connectorIn, AIExtremityEnum extremityIn) {}

AISearchRouteFinderStateClass* AISearchRouteFinderStateClass::AISearchRouteFinderStateClass(Class *roadIn, Class *laneIn, Class *junctionExitIn, ConnectorClass *connectorIn, MAreal startTimeIn, MAreal endTimeIn) {}

AISearchRouteFinderStateClass* AISearchRouteFinderStateClass::AISearchRouteFinderStateClass(AISearchRouteFinderStateClass &rhs) {
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
}

Class* AISearchRouteFinderStateClass::GetRoad() {}

Class* AISearchRouteFinderStateClass::GetLane() {}

Class* AISearchRouteFinderStateClass::GetJunctionExit() {}

ConnectorClass* AISearchRouteFinderStateClass::GetConnector() {}

AIExtremityEnum AISearchRouteFinderStateClass::GetRoadExtremity() {}

AIVector2FloatClass AISearchRouteFinderStateClass::GetNearRoadEndPosition() {
	MAv4 temp;
	MAreal result;
	MAreal result;
	AIVector2FloatClass *this;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetNearLaneEndPosition() {
	MAv4 temp;
	AIVector2FloatClass *this;
	float s;
	float t;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetfarRoadEndPosition() {
	MAv4 temp;
	AIExtremityEnum extremity;
	MAreal result;
	MAreal result;
	AIVector2FloatClass *this;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetfarLaneEndPosition() {
	MAv4 temp;
	AIExtremityEnum extremity;
	AIExtremityEnum extremity;
	AIVector2FloatClass *this;
	float s;
	float t;
}

MAreal AISearchRouteFinderStateClass::GetfarRoadEndOutboundHeadingAngle() {
	MAv4 temp;
	AIExtremityEnum extremity;
}

MAreal AISearchRouteFinderStateClass::GetfarLaneEndOutboundHeadingAngle() {
	MAv4 temp;
	AIExtremityEnum extremity;
}

MAreal AISearchRouteFinderStateClass::GetNearRoadEndInboundHeadingAngle() {
	MAv4 temp;
}

MAreal AISearchRouteFinderStateClass::GetNearLaneEndInboundHeadingAngle() {
	MAv4 temp;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetStartTimeRoadPosition() {
	MAv4 temp;
	MAreal result;
	MAreal result;
	AIVector2FloatClass *this;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetStartTimeLanePosition() {
	MAv4 temp;
	AIVector2FloatClass *this;
	float s;
	float t;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetEndTimeRoadPosition() {
	MAv4 temp;
	MAreal result;
	MAreal result;
	AIVector2FloatClass *this;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetEndTimeLanePosition() {
	MAv4 temp;
	AIVector2FloatClass *this;
	float s;
	float t;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetStartTimeRoadInboundHeadingVector() {
	MAv4 temp;
	AIVector2FloatClass *this;
	float s;
	float t;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetStartTimeLaneInboundHeadingVector() {
	MAv4 temp;
	AIVector2FloatClass *this;
	float s;
	float t;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetEndTimeRoadOutboundHeadingVector() {
	MAv4 temp;
	AIVector2FloatClass *this;
	float s;
	float t;
}

AIVector2FloatClass AISearchRouteFinderStateClass::GetEndTimeLaneOutboundHeadingVector() {
	MAv4 temp;
	AIVector2FloatClass *this;
	float s;
	float t;
}

MAreal AISearchRouteFinderStateClass::GetStartTimeRoadInboundHeadingAngle() {
	MAv4 temp;
}

MAreal AISearchRouteFinderStateClass::GetStartTimeLaneInboundHeadingAngle() {
	MAv4 temp;
}

MAreal AISearchRouteFinderStateClass::GetEndTimeRoadOutboundHeadingAngle() {
	MAv4 temp;
}

MAreal AISearchRouteFinderStateClass::GetEndTimeLaneOutboundHeadingAngle() {
	MAv4 temp;
}

void AISearchRouteFinderStateClass::SetRoad(Class *inRoadPtr) {}

void AISearchRouteFinderStateClass::SetLane(Class *inLanePtr) {}

bool AISearchRouteFinderStateClass::IsSameState(AISearchRouteFinderStateClass &rhs) {
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
}

void AISearchRouteFinderStateClass::ToggleExtremity() {
	AIExtremityEnum extremity;
}
