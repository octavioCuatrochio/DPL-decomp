// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOUR_AICOPCARCOORDINATORBEHAVIOUR_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOUR_AICOPCARCOORDINATORBEHAVIOUR_H

enum AICopCarCoordinatorBehaviourTypeEnum {
	E_BTYPE_NUDGE = 0,
	E_BTYPE_RAM = 1,
	E_BTYPE_FISHTAIL = 2,
	E_BTYPE_BROADSIDE = 3,
	E_BTYPE_CUTUP = 4,
	E_BTYPE_HEADOFF = 5,
	E_BTYPE_NUM_OF = 6,
	E_BTYPE_NONE = 7
};

enum AICopCarCoordinatorBehaviourDirectionEnum {
	E_BDIR_LEFT = 0,
	E_BDIR_MIDDLE = 1,
	E_BDIR_RIGHT = 2,
	E_BDIR_NUM_OF = 3,
	E_BDIR_NONE = 4
};

enum AICopCarCoordinatorBehaviourStrengthEnum {
	E_BSTR_SOFT = 0,
	E_BSTR_HARD = 1,
	E_BSTR_NUM_OF = 2,
	E_BSTR_NONE = 3
};

enum AICopCarCoordinatorBehaviourDurationEnum {
	E_BDUR_SHORT = 0,
	E_BDUR_LONG = 1,
	E_BDUR_NUM_OF = 2,
	E_BDUR_NONE = 3
};

enum AICopCarCoordinatorBehaviourRepetitionEnum {
	E_BREP_ONCE = 0,
	E_BREP_REPEAT = 1,
	E_BREP_NUM_OF = 2,
	E_BREP_NONE = 3
};

enum AICopCarCoordinatorBehaviourEndEnum {
	E_BEND_ABORT = 0,
	E_BEND_STAYWITH = 1,
	E_BEND_SLOWDOWN = 2,
	E_BEND_HANDBRAKE = 3,
	E_BEND_NUM_OF = 4,
	E_BEND_NONE = 5
};

struct AICopCarCoordinatorBehaviourClass {
private:
	AICopCarCoordinatorBehaviourTypeEnum m_eBehaviourType;
	AICopCarCoordinatorBehaviourDirectionEnum m_eBehaviourDirection;
	AICopCarCoordinatorBehaviourStrengthEnum m_eBehaviourStrength;
	AICopCarCoordinatorBehaviourDurationEnum m_eBehaviourDuration;
	AICopCarCoordinatorBehaviourRepetitionEnum m_eBehaviourRepetition;
	AICopCarCoordinatorBehaviourEndEnum m_eBehaviourEnd;
	
public:
	AICopCarCoordinatorBehaviourClass& operator=();
	AICopCarCoordinatorBehaviourClass(AICopCarCoordinatorBehaviourTypeEnum inBehaviourType, AICopCarCoordinatorBehaviourDirectionEnum inBehaviourDirection, AICopCarCoordinatorBehaviourStrengthEnum inBehaviourStrength, AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration, AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition, AICopCarCoordinatorBehaviourEndEnum inBehaviourEnd);
	AICopCarCoordinatorBehaviourClass();
	AICopCarCoordinatorBehaviourClass();
	void Initialise(AICopCarCoordinatorBehaviourTypeEnum inBehaviourType, AICopCarCoordinatorBehaviourDirectionEnum inBehaviourDirection, AICopCarCoordinatorBehaviourStrengthEnum inBehaviourStrength, AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration, AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition, AICopCarCoordinatorBehaviourEndEnum inBehaviourEnd);
	AICopCarCoordinatorBehaviourTypeEnum GetBehaviourType();
	void SetBehaviourType();
	AICopCarCoordinatorBehaviourDirectionEnum GetBehaviourDirection();
	void SetBehaviourDirection();
	AICopCarCoordinatorBehaviourStrengthEnum GetBehaviourStrength();
	void SetBehaviourStrength();
	AICopCarCoordinatorBehaviourDurationEnum GetBehaviourDuration();
	void SetBehaviourDuration();
	AICopCarCoordinatorBehaviourRepetitionEnum GetBehaviourRepetition();
	void SetBehaviourRepetition();
	AICopCarCoordinatorBehaviourEndEnum GetBehaviourEnd();
	void SetBehaviourEnd();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOUR_AICOPCARCOORDINATORBEHAVIOUR_H
