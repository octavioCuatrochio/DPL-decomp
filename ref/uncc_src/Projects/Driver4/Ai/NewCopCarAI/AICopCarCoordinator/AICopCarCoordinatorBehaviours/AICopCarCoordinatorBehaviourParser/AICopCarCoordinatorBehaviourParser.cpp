// STATUS: NOT STARTED

#include "AICopCarCoordinatorBehaviourParser.h"

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AICopCarCoordinatorSatelliteEnum,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AICopCarCoordinatorSatelliteEnum& operator*();
	AICopCarCoordinatorSatelliteEnum* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void AICopCarCoordinatorBehaviourParserClass::ParseBehaviour(AICopCarCoordinatorSatelliteEnum currentSatellite, AICopCarCoordinatorBehaviourClass &inBehaviour, AICopCarCoordinatorBehaviourScriptClass &outBehaviourScript) {
	AICopCarCoordinatorBehaviourPlanClass behaviourPlan;
	AICopCarCoordinatorSatelliteOffsetEnum triggerSatelliteOffset;
	fixed_list<AICopCarCoordinatorSatelliteEnum,6,ri::fuz_container_failure_policy> manouvreSatelliteEnumList;
	AICopCarCoordinatorSatelliteOffsetEnum crossSatelliteOffset;
	AICopCarCoordinatorBehaviourStepClass cruxBehaviourStep;
	AICopCarCoordinatorBehaviourClass *this;
	AICopCarCoordinatorBehaviourClass *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorSatelliteEnum,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	AICopCarCoordinatorBehaviourStepClass currentManouvreBehaviourStep;
	AICopCarCoordinatorBehaviourScriptClass *this;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AICopCarCoordinatorBehaviourClass *this;
	AICopCarCoordinatorBehaviourClass *this;
	AICopCarCoordinatorBehaviourClass *this;
	AICopCarCoordinatorBehaviourScriptClass *this;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AICopCarCoordinatorBehaviourClass *this;
	AICopCarCoordinatorBehaviourScriptClass *this;
}

void AICopCarCoordinatorBehaviourParserClass::ParseStrategy(AICopCarCoordinatorBehaviourStrategyEnum inStrategyEnum, AICopCarCoordinatorBehaviourDirectionEnum inBehaviourDirection, AICopCarCoordinatorBehaviourStrengthEnum inBehaviourStrength, AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration, AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition, fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> &outBehaviourList) {
	AICopCarCoordinatorBehaviourStrategyClass theBehaviourStrategy;
	uint32 currentChaseCarPosAsInt;
	AICopCarCoordinatorBehaviourClass newBehaviour;
	ChaseCarPosEnum eChaseCarPos;
	AICopCarCoordinatorBehaviourDirectionEnum eBehaviourDirection;
	AICopCarCoordinatorBehaviourStrengthEnum eBehaviourStrength;
	AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration;
	AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition;
	fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorBehaviourClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICopCarCoordinatorBehaviourClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AICopCarCoordinatorBehaviourClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AICopCarCoordinatorBehaviourClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> *this;
	fixed_list<AICopCarCoordinatorBehaviourClass,3,ri::fuz_container_failure_policy> *this;
}

AICopCarCoordinatorBehaviourParserClass* AICopCarCoordinatorBehaviourParserClass::AICopCarCoordinatorBehaviourParserClass() {}
