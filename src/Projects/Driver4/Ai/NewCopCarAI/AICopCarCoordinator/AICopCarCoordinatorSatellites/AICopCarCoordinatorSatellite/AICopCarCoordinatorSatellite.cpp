// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorSatellites/AICopCarCoordinatorSatellite/AICopCarCoordinatorSatellite.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorSatellites/AICopCarCoordinatorSatellite/AICopCarCoordinatorSatellite.cpp
#include "dpl.h"

// 0x123ee8 AICopCarCoordinatorSatelliteClass::AICopCarCoordinatorSatelliteClass
AICopCarCoordinatorSatelliteClass::AICopCarCoordinatorSatelliteClass(AICopCarCoordinatorSatelliteLevelEnum inSatelliteLevel, AICopCarCoordinatorSatelliteOffsetEnum inSatelliteOffset) {
	this->m_eSatelliteLevel = inSatelliteLevel;
	this->m_eSatelliteOffset = inSatelliteOffset;
}
