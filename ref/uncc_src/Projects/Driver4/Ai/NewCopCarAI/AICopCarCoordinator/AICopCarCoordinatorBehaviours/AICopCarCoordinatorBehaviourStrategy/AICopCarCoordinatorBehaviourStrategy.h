// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSTRATEGY_AICOPCARCOORDINATORBEHAVIOURSTRATEGY_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSTRATEGY_AICOPCARCOORDINATORBEHAVIOURSTRATEGY_H

struct AICopCarCoordinatorBehaviourStrategyClass {
private:
	AICopCarCoordinatorBehaviourClass m_BehaviourArray[3];
	uint8 m_ui8NumParticipants;
	MAreal m_rRiskRating;
	MAreal m_rObstructionRating;
	MAreal m_rAggressionRating;
	
public:
	AICopCarCoordinatorBehaviourStrategyClass& operator=();
	AICopCarCoordinatorBehaviourStrategyClass();
	AICopCarCoordinatorBehaviourStrategyClass();
	AICopCarCoordinatorBehaviourStrategyClass();
	AICopCarCoordinatorBehaviourClass& GetChaseCarBehaviour();
	void SetChaseCarBehaviour();
	uint8 GetNumParticipants();
	void SetNumParticipants();
	MAreal GetRiskRating();
	void SetRiskRating();
	MAreal GetObstructionRating();
	void SetObstructionRating();
	MAreal GetAggressionRating();
	void SetAggressionRating();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSTRATEGY_AICOPCARCOORDINATORBEHAVIOURSTRATEGY_H
