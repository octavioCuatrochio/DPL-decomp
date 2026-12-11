// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORSATELLITES_AICOPCARCOORDINATORSATELLITE_AICOPCARCOORDINATORSATELLITE_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORSATELLITES_AICOPCARCOORDINATORSATELLITE_AICOPCARCOORDINATORSATELLITE_H

enum AICopCarCoordinatorSatelliteOffsetEnum {
	E_SATOFF_LEFT = 0,
	E_SATOFF_WITH = 1,
	E_SATOFF_RIGHT = 2,
	E_SATOFF_NUM_OF = 3,
	E_SATOFF_NONE = 4
};

struct AICopCarCoordinatorSatelliteClass {
private:
	AICopCarCoordinatorSatelliteLevelEnum m_eSatelliteLevel;
	AICopCarCoordinatorSatelliteOffsetEnum m_eSatelliteOffset;
	
public:
	AICopCarCoordinatorSatelliteClass(AICopCarCoordinatorSatelliteLevelEnum inSatelliteLevel, AICopCarCoordinatorSatelliteOffsetEnum inSatelliteOffset);
	AICopCarCoordinatorSatelliteClass();
	AICopCarCoordinatorSatelliteClass();
	AICopCarCoordinatorSatelliteClass& operator=();
	void SetSatelliteLevel();
	AICopCarCoordinatorSatelliteLevelEnum GetSatelliteLevel();
	void SetSatelliteOffset();
	AICopCarCoordinatorSatelliteOffsetEnum GetSatelliteOffset();
};

extern AICopCarCoordinatorSatelliteLevelEnum m_eSatelliteLevel;
extern AICopCarCoordinatorSatelliteOffsetEnum m_eSatelliteOffset;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORSATELLITES_AICOPCARCOORDINATORSATELLITE_AICOPCARCOORDINATORSATELLITE_H
