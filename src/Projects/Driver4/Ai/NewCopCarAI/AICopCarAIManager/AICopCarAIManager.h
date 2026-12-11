// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarAIManager/AICopCarAIManager.h
#include "dpl.h"

// 0x38fa80 AICopCarAIManagerClass::UpdateCellMapData
void AICopCarAIManagerClass::UpdateCellMapData() {
	theAISearchMacroPathFinderCellMap.InitCellMapDataArray();
	theAISearchMicroPathFinderCellMap.InitCellMapDataArray();
}

// 0x38fab8 AICopCarAIManagerClass::GetNumChaseTargets
uint32 AICopCarAIManagerClass::GetNumChaseTargets() {
	uint32 totalNumChaseTargets = 0;
	for (uint32 currentChaseCarTypeAsInt = 0; currentChaseCarTypeAsInt < 3; currentChaseCarTypeAsInt++) {
		totalNumChaseTargets += m_theAIChaseManagerArray[currentChaseCarTypeAsInt].m_theChaseCarCoordinatorMap.m_list.m_allocator.m_size;
	}
	return totalNumChaseTargets;
}

// 0x38fae8 AICopCarAIManagerClass::GetNumChaseCoordinators
uint32 AICopCarAIManagerClass::GetNumChaseCoordinators() {
	uint32 totalNumChaseCoordinators = 0;
	for (uint32 currentChaseCarTypeAsInt = 0; currentChaseCarTypeAsInt < 3; currentChaseCarTypeAsInt++) {
		totalNumChaseCoordinators += m_theAIChaseManagerArray[currentChaseCarTypeAsInt].m_ui8NumChaseCoordinators;
	}
	return totalNumChaseCoordinators;
}

// 0x38fb18 AICopCarAIManagerClass::StartChaseAI
void AICopCarAIManagerClass::StartChaseAI(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	m_theAIChaseManagerArray[chaseCarType].StartChaseAI(piPursuer);
}

// 0x38fb40 AICopCarAIManagerClass::StopChaseAI
void AICopCarAIManagerClass::StopChaseAI(struct CAutoPtr_AIChasePursuerClass_int_ piPursuer, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	m_theAIChaseManagerArray[chaseCarType].StopChaseAI(piPursuer);
}

// 0x38fb68 AICopCarAIManagerClass::GetNumChasePursuers
uint32 AICopCarAIManagerClass::GetNumChasePursuers() {
	uint32 totalNumChasePursuers = 0;
	for (uint32 currentChaseCarTypeAsInt = 0; currentChaseCarTypeAsInt < 3; currentChaseCarTypeAsInt++) {
		totalNumChasePursuers += m_theAIChaseManagerArray[currentChaseCarTypeAsInt].m_theChaseCarAIMap.m_list.m_allocator.m_size;
	}
	return totalNumChasePursuers;
}

// 0x38fb98 AICopCarAIManagerClass::GetNumChasePursuers
uint32 AICopCarAIManagerClass::GetNumChasePursuers(AIFelonySystemChaseCarTypeEnum currentChaseCarType) {
	return m_theAIChaseManagerArray[currentChaseCarType].m_theChaseCarAIMap.m_list.m_allocator.m_size;
}

// 0x38fbb0 AICopCarAIManagerClass::GetChasePursuerPtr
struct CAutoPtr_AIChasePursuerClass_int_ AICopCarAIManagerClass::GetChasePursuerPtr(uint32 chasePurserIndex, AIFelonySystemChaseCarTypeEnum currentChaseCarType) {
	return m_theAIChaseManagerArray[currentChaseCarType].GetChasePursuerPtr(chasePurserIndex);
}

// 0x38fbd8 AICopCarAIManagerClass::GetNearestChasePursuer
struct CAutoPtr_const_AIChasePursuerClass_int_ AICopCarAIManagerClass::GetNearestChasePursuer(struct MAv3 &positionToCheck, MAreal &outDistanceSquared, AIFelonySystemChaseCarTypeEnum chaseCarType) {
	return m_theAIChaseManagerArray[chaseCarType].GetNearestChasePursuer(positionToCheck, outDistanceSquared);
}
