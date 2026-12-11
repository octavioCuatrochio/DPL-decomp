// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviour/AICopCarCoordinatorBehaviour.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviour/AICopCarCoordinatorBehaviour.cpp
#include "dpl.h"

// 0x122938 AICopCarCoordinatorBehaviourClass::AICopCarCoordinatorBehaviourClass
AICopCarCoordinatorBehaviourClass::AICopCarCoordinatorBehaviourClass() {
	this->m_eBehaviourType = E_BTYPE_NONE;
	this->m_eBehaviourDirection = E_BDIR_NONE;
	this->m_eBehaviourStrength = E_BSTR_NONE;
	this->m_eBehaviourDuration = E_BDUR_NONE;
	this->m_eBehaviourRepetition = E_BREP_NONE;
	this->m_eBehaviourEnd = E_BEND_NONE;
}

// 0x122968 AICopCarCoordinatorBehaviourClass::AICopCarCoordinatorBehaviourClass
AICopCarCoordinatorBehaviourClass::AICopCarCoordinatorBehaviourClass(AICopCarCoordinatorBehaviourTypeEnum inBehaviourType, AICopCarCoordinatorBehaviourDirectionEnum inBehaviourDirection, AICopCarCoordinatorBehaviourStrengthEnum inBehaviourStrength, AICopCarCoordinatorBehaviourDurationEnum inBehaviourDuration, AICopCarCoordinatorBehaviourRepetitionEnum inBehaviourRepetition, AICopCarCoordinatorBehaviourEndEnum inBehaviourEnd) {
	this->m_eBehaviourType = inBehaviourType;
	this->m_eBehaviourDirection = inBehaviourDirection;
	this->m_eBehaviourStrength = inBehaviourStrength;
	this->m_eBehaviourDuration = inBehaviourDuration;
	this->m_eBehaviourRepetition = inBehaviourRepetition;
	this->m_eBehaviourEnd = inBehaviourEnd;
}
