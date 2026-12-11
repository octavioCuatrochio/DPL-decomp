// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSCRIPT_AICOPCARCOORDINATORBEHAVIOURSCRIPT_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSCRIPT_AICOPCARCOORDINATORBEHAVIOURSCRIPT_H

struct AICopCarCoordinatorBehaviourScriptClass {
private:
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> m_BehaviourStepList;
	uint32 m_uiRepeatCounter;
	
public:
	AICopCarCoordinatorBehaviourScriptClass& operator=();
	AICopCarCoordinatorBehaviourScriptClass();
	AICopCarCoordinatorBehaviourScriptClass(AICopCarCoordinatorBehaviourScriptClass*, int, void);
	AICopCarCoordinatorBehaviourScriptClass();
	AICopCarCoordinatorBehaviourScriptClass();
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy>& GetBehaviourStepList();
	uint32 GetRepeatCounter();
	void SetRepeatCounter();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATORBEHAVIOURS_AICOPCARCOORDINATORBEHAVIOURSCRIPT_AICOPCARCOORDINATORBEHAVIOURSCRIPT_H
