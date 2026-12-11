// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURPLAN_AICOPCARCOORDINATORBEHAVIOURPLAN_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURPLAN_AICOPCARCOORDINATORBEHAVIOURPLAN_H

enum AICopCarCoordinatorSatelliteLevelEnum {
	E_SATLVL_BEHIND = 0,
	E_SATLVL_BEHIND_OVERLAP = 1,
	E_SATLVL_WITH = 2,
	E_SATLVL_AHEAD_OVERLAP = 3,
	E_SATLVL_AHEAD = 4,
	E_SATLVL_NUM_OF = 5,
	E_SATLVL_NONE = 6
};

struct AICopCarCoordinatorBehaviourPlanClass {
private:
	AICopCarCoordinatorSatelliteLevelEnum m_eTriggerSatelliteLevel;
	AICopCarCoordinatorSatelliteLevelEnum m_eCrossSatelliteLevel;
	
public:
	AICopCarCoordinatorBehaviourPlanClass& operator=();
	AICopCarCoordinatorBehaviourPlanClass(AICopCarCoordinatorSatelliteLevelEnum inTriggerSatelliteLevel, AICopCarCoordinatorSatelliteLevelEnum inCrossSatelliteLevel);
	AICopCarCoordinatorBehaviourPlanClass();
	AICopCarCoordinatorBehaviourPlanClass();
	void Initialise(AICopCarCoordinatorSatelliteLevelEnum inTriggerSatelliteLevel, AICopCarCoordinatorSatelliteLevelEnum inCrossSatelliteLevel);
	AICopCarCoordinatorSatelliteLevelEnum GetTriggerSatelliteLevel();
	AICopCarCoordinatorSatelliteLevelEnum GetCrossSatelliteLevel();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURPLAN_AICOPCARCOORDINATORBEHAVIOURPLAN_H
