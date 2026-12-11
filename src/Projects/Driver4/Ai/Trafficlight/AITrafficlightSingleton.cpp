// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/Trafficlight/AITrafficlightSingleton.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Trafficlight/AITrafficlightSingleton.cpp
#include "dpl.h"

// 0x15a660 AITrafficlightSingletonClass::step
void AITrafficlightSingletonClass::step() {
	m_AITrafficLightManager.step(0, 0);
}

// 0x15a680 AITrafficlightSingletonClass::getTrafficlightState
Enum__8_14926 AITrafficlightSingletonClass::getTrafficlightState(uint32 indexCode) {
	if (indexCode == 0xffffffff) {
		return PrepareToStop;
	}
	uint16 ui16JunctionIndex = 0;
	uint16 ui16LightIndex = 0;
	GetTrafficJunctionLightIndicesFrom32(indexCode, ui16JunctionIndex, ui16LightIndex);
	return m_AITrafficLightManager.getTrafficlightState(ui16JunctionIndex, ui16LightIndex);
}

// 0x15a6e0 AITrafficlightSingletonClass::GetTrafficJunctionLightIndicesFrom32
void AITrafficlightSingletonClass::GetTrafficJunctionLightIndicesFrom32(uint32 ui32IndexCode, uint16 &ui16JunctionIndex, uint16 &ui16LightIndex) {
	ui16JunctionIndex = (uint16)(ui32IndexCode >> 16);
	ui16LightIndex = (uint16)ui32IndexCode;
}
