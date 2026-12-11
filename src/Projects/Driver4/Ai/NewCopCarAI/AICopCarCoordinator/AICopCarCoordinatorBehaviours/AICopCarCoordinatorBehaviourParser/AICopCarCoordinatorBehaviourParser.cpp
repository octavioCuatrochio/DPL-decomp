// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourParser/AICopCarCoordinatorBehaviourParser.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourParser/AICopCarCoordinatorBehaviourParser.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// PS2 size_t is 32-bit: counters wrap at 32 bits.
static inline size_t Inc32(size_t v) { return (size_t)(uint32_t)((uint32_t)v + 1u); }
static inline size_t Dec32(size_t v) { return (size_t)(uint32_t)((uint32_t)v - 1u); }

// Inlined fuz::fixed_list<T,N>::push_back (drops nothing: the PS2 code does not check for full).
template <class List, class Node, class Value>
static void FixedListPushBack(List &list, const Value &val) {
	fixed_list_node_pointers *p = list.m_allocator.m_next_free;
	if (list.m_allocator.m_num_freed == 0) {
		((Node *)p)->value = val;
		list.m_allocator.m_next_free = (fixed_list_node_pointers *)(((Node *)p) + 1);
	} else {
		fixed_list_node_pointers *nf = p->prev;
		((Node *)p)->value = val;
		list.m_allocator.m_next_free = nf;
		list.m_allocator.m_num_freed = Dec32(list.m_allocator.m_num_freed);
	}
	fixed_list_node_pointers *last = list.m_end.prev;
	list.m_allocator.m_size = Inc32(list.m_allocator.m_size);
	p->prev = last;
	p->next = &list.m_end;
	list.m_end.prev->next = p;
	list.m_end.prev = p;
}

// 0x122990 AICopCarCoordinatorBehaviourParserClass::ParseBehaviour
void AICopCarCoordinatorBehaviourParserClass::ParseBehaviour(AICopCarCoordinatorSatelliteEnum currentSatellite, struct AICopCarCoordinatorBehaviourClass &inBehaviour, struct AICopCarCoordinatorBehaviourScriptClass &outBehaviourScript) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AICopCarCoordinatorBehaviourPlanClass behaviourPlan;
	// AICopCarCoordinatorSatelliteOffsetEnum triggerSatelliteOffset;
	// struct fixed_list_AICopCarCoordinatorSatelliteEnum_6_ri__fuz_container_failure_policy_ manouvreSatelliteEnumList;
	// AICopCarCoordinatorSatelliteOffsetEnum crossSatelliteOffset;
	// struct AICopCarCoordinatorBehaviourStepClass cruxBehaviourStep;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorSatelliteEnum_6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct AICopCarCoordinatorBehaviourStepClass currentManouvreBehaviourStep;
	// struct fixed_node_AICopCarCoordinatorBehaviourStepClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AICopCarCoordinatorBehaviourStepClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	AICopCarCoordinatorBehaviourPlanClass &planRef = m_TheBehaviourPlanLibrary.GetBehaviourPlan(inBehaviour.m_eBehaviourType);
	AICopCarCoordinatorBehaviourDirectionEnum satelliteOffsetEnum = inBehaviour.m_eBehaviourDirection;
	AICopCarCoordinatorBehaviourPlanClass behaviourPlan = planRef;
	AICopCarCoordinatorSatelliteEnum triggerSatellite = m_TheSatellitesLibrary.GetSatelliteFromSatelliteLevelAndOffset(behaviourPlan.m_eTriggerSatelliteLevel, (AICopCarCoordinatorSatelliteOffsetEnum)satelliteOffsetEnum);
	fixed_list_AICopCarCoordinatorSatelliteEnum_6_ri__fuz_container_failure_policy_ manouvreSatelliteEnumList;
	// inlined fuz::fixed_list ctor
	manouvreSatelliteEnumList.m_allocator.m_next_free = (fixed_list_node_pointers *)&manouvreSatelliteEnumList;
	manouvreSatelliteEnumList.m_allocator.m_num_freed = 0;
	manouvreSatelliteEnumList.m_allocator.m_size = 0;
	manouvreSatelliteEnumList.m_end.prev = &manouvreSatelliteEnumList.m_end;
	manouvreSatelliteEnumList.m_end.next = &manouvreSatelliteEnumList.m_end;
	m_TheSatellitesLibrary.GenerateSatelliteManouvreList(currentSatellite, triggerSatellite, manouvreSatelliteEnumList);
	for (fixed_list_node_pointers *it = manouvreSatelliteEnumList.m_end.next; it != &manouvreSatelliteEnumList.m_end; it = it->next) {
		AICopCarCoordinatorSatelliteEnum sat = ((fixed_list_node_AICopCarCoordinatorSatelliteEnum_ *)it)->value;
		AICopCarCoordinatorBehaviourStepClass currentManouvreBehaviourStep(sat, 2.0f, 1.0f, 999999999, 10);
		FixedListPushBack<fuz__fixed_list_AICopCarCoordinatorBehaviourStepClass__6__ri__fuz_container_failure_policy_, fixed_list_node_AICopCarCoordinatorBehaviourStepClass_>(outBehaviourScript.m_BehaviourStepList, currentManouvreBehaviourStep);
	}
	AICopCarCoordinatorSatelliteOffsetEnum crossSatelliteOffset = E_SATOFF_WITH;
	if (satelliteOffsetEnum != E_BDIR_MIDDLE) {
		crossSatelliteOffset = E_SATOFF_RIGHT;
		if (inBehaviour.m_eBehaviourStrength == E_BSTR_SOFT) {
			crossSatelliteOffset = E_SATOFF_WITH;
		} else if (satelliteOffsetEnum != E_BDIR_LEFT) {
			crossSatelliteOffset = E_SATOFF_LEFT;
		}
	}
	AICopCarCoordinatorSatelliteEnum crossSatellite = m_TheSatellitesLibrary.GetSatelliteFromSatelliteLevelAndOffset(behaviourPlan.m_eCrossSatelliteLevel, crossSatelliteOffset);
	MAreal thrust = 1.0f;
	if (satelliteOffsetEnum == E_BDIR_MIDDLE) thrust = 2.0f;
	MAreal steer = 1.5f;
	if (satelliteOffsetEnum == E_BDIR_MIDDLE) steer = 1.0f;
	uint32 gainTimeLimit = 0xf0;
	uint32 atTimeLimit = 999999999;
	if (inBehaviour.m_eBehaviourDuration != E_BDUR_SHORT) gainTimeLimit = 600;
	if (inBehaviour.m_eBehaviourEnd == E_BEND_ABORT) atTimeLimit = 0;
	AICopCarCoordinatorBehaviourStepClass cruxBehaviourStep(crossSatellite, thrust, steer, gainTimeLimit, atTimeLimit);
	FixedListPushBack<fuz__fixed_list_AICopCarCoordinatorBehaviourStepClass__6__ri__fuz_container_failure_policy_, fixed_list_node_AICopCarCoordinatorBehaviourStepClass_>(outBehaviourScript.m_BehaviourStepList, cruxBehaviourStep);
	uint32 repeat = 5;
	if (inBehaviour.m_eBehaviourRepetition != E_BREP_REPEAT) repeat = 1;
	outBehaviourScript.m_uiRepeatCounter = repeat;
}

// 0x122c88 AICopCarCoordinatorBehaviourParserClass::ParseStrategy
void AICopCarCoordinatorBehaviourParserClass::ParseStrategy(AICopCarCoordinatorBehaviourStrategyEnum inStrategyEnum, AICopCarCoordinatorBehaviourDirectionEnum inBehaviourDirection, AICopCarCoordinatorBehaviourStrengthEnum inBehaviourStrength, AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration, AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition, struct fixed_list_AICopCarCoordinatorBehaviourClass_3_ri__fuz_container_failure_policy_ &outBehaviourList) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AICopCarCoordinatorBehaviourStrategyClass theBehaviourStrategy;
	// uint32 currentChaseCarPosAsInt;
	// struct AICopCarCoordinatorBehaviourClass newBehaviour;
	// ChaseCarPosEnum eChaseCarPos;
	// AICopCarCoordinatorBehaviourDirectionEnum eBehaviourDirection;
	// AICopCarCoordinatorBehaviourStrengthEnum eBehaviourStrength;
	// AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration;
	// AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition;
	// struct fixed_node_AICopCarCoordinatorBehaviourClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AICopCarCoordinatorBehaviourClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	AICopCarCoordinatorBehaviourStrategyClass theBehaviourStrategy = m_TheBehaviourStrategyLibrary.GetBehaviourStrategy(inStrategyEnum);
	const AICopCarCoordinatorBehaviourClass *src = theBehaviourStrategy.m_BehaviourArray;
	for (uint32 i = 0; i < theBehaviourStrategy.m_ui8NumParticipants; i++, src++) {
		AICopCarCoordinatorBehaviourClass newBehaviour = *src;
		if (newBehaviour.m_eBehaviourDirection == E_BDIR_NONE) newBehaviour.m_eBehaviourDirection = inBehaviourDirection;
		if (newBehaviour.m_eBehaviourStrength == E_BSTR_NONE) newBehaviour.m_eBehaviourStrength = inBehaviourStrength;
		if (newBehaviour.m_eBehaviourDuration == E_BDUR_NONE) newBehaviour.m_eBehaviourDuration = inBehaviourDuration;
		if (newBehaviour.m_eBehaviourRepetition == E_BREP_NONE) newBehaviour.m_eBehaviourRepetition = inBehaviourRepetition;
		FixedListPushBack<fixed_list_AICopCarCoordinatorBehaviourClass_3_ri__fuz_container_failure_policy_, fixed_list_node_AICopCarCoordinatorBehaviourClass_>(outBehaviourList, newBehaviour);
	}
}

// 0x122ee8 AICopCarCoordinatorBehaviourParserClass::AICopCarCoordinatorBehaviourParserClass
AICopCarCoordinatorBehaviourParserClass::AICopCarCoordinatorBehaviourParserClass() {
  new ((void *)(&this->m_TheBehaviourPlanLibrary)) AICopCarCoordinatorBehaviourPlanLibraryClass();
  new ((void *)(&this->m_TheBehaviourStrategyLibrary)) AICopCarCoordinatorBehaviourStrategyLibraryClass();
  new ((void *)(&this->m_TheSatellitesLibrary)) AICopCarCoordinatorSatelliteLibraryClass();
}

