// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourStep/AICopCarCoordinatorBehaviourStep.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourStep/AICopCarCoordinatorBehaviourStep.cpp
#include "dpl.h"

// 0x123038 AICopCarCoordinatorBehaviourStepClass::AICopCarCoordinatorBehaviourStepClass
AICopCarCoordinatorBehaviourStepClass::AICopCarCoordinatorBehaviourStepClass(AICopCarCoordinatorSatelliteEnum inSatelliteEnum, MAreal inThrustOverride, MAreal inSteerOverride, uint32 inGainTimeLimit, uint32 inAtTimeLimit) {
	this->m_eSatelliteEnum = inSatelliteEnum;
	this->m_rThrustOverride = inThrustOverride;
	this->m_rSteerOverride = inSteerOverride;
	this->m_ui32GainTimeLimit = inGainTimeLimit;
	this->m_ui32AtTimeLimit = inAtTimeLimit;
}
