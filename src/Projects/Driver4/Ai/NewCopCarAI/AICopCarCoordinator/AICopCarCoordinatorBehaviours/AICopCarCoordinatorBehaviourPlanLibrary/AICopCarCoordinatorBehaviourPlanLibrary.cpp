// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourPlanLibrary/AICopCarCoordinatorBehaviourPlanLibrary.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourPlanLibrary/AICopCarCoordinatorBehaviourPlanLibrary.cpp
#include "dpl.h"

// 0x122fd0 AICopCarCoordinatorBehaviourPlanLibraryClass::AICopCarCoordinatorBehaviourPlanLibraryClass
AICopCarCoordinatorBehaviourPlanLibraryClass::AICopCarCoordinatorBehaviourPlanLibraryClass() {
	// empty in original
}

// 0x122fd8 AICopCarCoordinatorBehaviourPlanLibraryClass::GetBehaviourPlan
struct AICopCarCoordinatorBehaviourPlanClass &AICopCarCoordinatorBehaviourPlanLibraryClass::GetBehaviourPlan(AICopCarCoordinatorBehaviourTypeEnum inBehaviourPlanEnum) {
	return _44AICopCarCoordinatorBehaviourPlanLibraryClass_AICopCarCoordinatorBehaviourPlanLibraryArray[inBehaviourPlanEnum];
}
