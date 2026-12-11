// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSTEP_AICOPCARCOORDINATORBEHAVIOURSTEP_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSTEP_AICOPCARCOORDINATORBEHAVIOURSTEP_H

struct AICopCarCoordinatorBehaviourStepClass {
private:
	AICopCarCoordinatorSatelliteEnum m_eSatelliteEnum;
	MAreal m_rThrustOverride;
	MAreal m_rSteerOverride;
	uint32 m_ui32GainTimeLimit;
	uint32 m_ui32AtTimeLimit;
	
public:
	AICopCarCoordinatorBehaviourStepClass& operator=();
	AICopCarCoordinatorBehaviourStepClass(AICopCarCoordinatorSatelliteEnum inSatelliteEnum, MAreal inThrustOverride, MAreal inSteerOverride, uint32 inGainTimeLimit, uint32 inAtTimeLimit);
	AICopCarCoordinatorBehaviourStepClass();
	AICopCarCoordinatorBehaviourStepClass();
	AICopCarCoordinatorSatelliteEnum GetSatelliteEnum();
	MAreal GetThrustOverride();
	MAreal GetSteerOverride();
	uint32 GetGainTimeLimit();
	uint32 GetAtTimeLimit();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSTEP_AICOPCARCOORDINATORBEHAVIOURSTEP_H
