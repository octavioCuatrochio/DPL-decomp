// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourPlan/AICopCarCoordinatorBehaviourPlan.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourPlan/AICopCarCoordinatorBehaviourPlan.cpp
#include "dpl.h"

// 0x122f28 AICopCarCoordinatorBehaviourPlanClass::AICopCarCoordinatorBehaviourPlanClass
AICopCarCoordinatorBehaviourPlanClass::AICopCarCoordinatorBehaviourPlanClass(AICopCarCoordinatorSatelliteLevelEnum inTriggerSatelliteLevel, AICopCarCoordinatorSatelliteLevelEnum inCrossSatelliteLevel) {
	this->m_eTriggerSatelliteLevel = inTriggerSatelliteLevel;
	this->m_eCrossSatelliteLevel = inCrossSatelliteLevel;
}
