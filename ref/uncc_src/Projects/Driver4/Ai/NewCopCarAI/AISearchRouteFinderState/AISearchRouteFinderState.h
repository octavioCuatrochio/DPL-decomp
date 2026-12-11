// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDERSTATE_AISEARCHROUTEFINDERSTATE_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDERSTATE_AISEARCHROUTEFINDERSTATE_H

struct AISearchRouteFinderStateClass {
private:
	Class *m_pRoad;
	Class *m_pLane;
	Class *m_pJunctionExit;
	ConnectorClass *m_pConnector;
	AIExtremityEnum m_eRoadExtremity;
	MAreal m_rStartTime;
	MAreal m_rEndTime;
	
public:
	AISearchRouteFinderStateClass& operator=();
	AISearchRouteFinderStateClass(AISearchRouteFinderStateClass &rhs);
	AISearchRouteFinderStateClass();
	AISearchRouteFinderStateClass();
	AISearchRouteFinderStateClass();
	Class* GetRoad();
	Class* GetLane();
	Class* GetJunctionExit();
	ConnectorClass* GetConnector();
	AIExtremityEnum GetRoadExtremity();
	AIVector2FloatClass GetNearRoadEndPosition();
	AIVector2FloatClass GetNearLaneEndPosition();
	AIVector2FloatClass GetfarRoadEndPosition();
	AIVector2FloatClass GetfarLaneEndPosition();
	MAreal GetfarRoadEndOutboundHeadingAngle();
	MAreal GetfarLaneEndOutboundHeadingAngle();
	MAreal GetNearRoadEndInboundHeadingAngle();
	MAreal GetNearLaneEndInboundHeadingAngle();
	AIVector2FloatClass GetStartTimeRoadPosition();
	AIVector2FloatClass GetStartTimeLanePosition();
	AIVector2FloatClass GetEndTimeRoadPosition();
	AIVector2FloatClass GetEndTimeLanePosition();
	AIVector2FloatClass GetStartTimeRoadInboundHeadingVector();
	AIVector2FloatClass GetStartTimeLaneInboundHeadingVector();
	AIVector2FloatClass GetEndTimeRoadOutboundHeadingVector();
	AIVector2FloatClass GetEndTimeLaneOutboundHeadingVector();
	MAreal GetStartTimeRoadInboundHeadingAngle();
	MAreal GetStartTimeLaneInboundHeadingAngle();
	MAreal GetEndTimeRoadOutboundHeadingAngle();
	MAreal GetEndTimeLaneOutboundHeadingAngle();
	void SetRoad(Class *inRoadPtr);
	void SetLane(Class *inLanePtr);
	bool IsSameState(AISearchRouteFinderStateClass &rhs);
	void ToggleExtremity();
	void SetStartTime();
	MAreal GetStartTime();
	void SetEndTime();
	MAreal GetEndTime();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDERSTATE_AISEARCHROUTEFINDERSTATE_H
