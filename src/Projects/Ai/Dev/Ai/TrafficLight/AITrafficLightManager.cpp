// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/TrafficLight/AITrafficLightManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/TrafficLight/AITrafficLightManager.cpp
#include "dpl.h"

// 0x30ad90 AI::TrafficLight::AITrafficLightManager::initialise
void AI__TrafficLight__AITrafficLightManager::initialise(unsigned int uiTrafficLightJunctionArraySize, struct AI__TrafficLight__Junction__Class *pAITrafficLightJunctionArray, struct Class__8_15720 *pAITrafficLightArray) {
	this->m_uiSTEP = 4;
	this->m_uiTrafficLightJunctionArraySize = uiTrafficLightJunctionArraySize;
	this->m_pAITrafficLightJunctionArray = pAITrafficLightJunctionArray;
	this->m_pAITrafficLightArray = pAITrafficLightArray;
	_Q32AI12TrafficLight21AITrafficLightManager_m_GlobalTimeStep = 0;
}

// 0x30adb0 AI::TrafficLight::AITrafficLightManager::GetGlobalStateCount
uint32 AI__TrafficLight__AITrafficLightManager::GetGlobalStateCount() {
	return _Q32AI12TrafficLight21AITrafficLightManager_m_GlobalTimeStep;
}

// 0x30adc0 AI::TrafficLight::AITrafficLightManager::SetGlobalStateCount
void AI__TrafficLight__AITrafficLightManager::SetGlobalStateCount(uint32 ui32Count) {
	_Q32AI12TrafficLight21AITrafficLightManager_m_GlobalTimeStep = ui32Count;
}

// 0x30add8 AI::TrafficLight::AITrafficLightManager::getTrafficlightState
Enum__8_14926 AI__TrafficLight__AITrafficLightManager::getTrafficlightState(uint16 ui16JunctionIndex, uint16 ui16LightIndex) {
	if (this->m_uiTrafficLightJunctionArraySize < (unsigned int)ui16JunctionIndex) {
		return PrepareToStop;
	}
	Enum__8_14926 state = this->m_pAITrafficLightArray[ui16LightIndex].m_state;
	if ((int)state < 3 && (int)state >= 0) {
		return state;
	}
	return PrepareToStop;
}

// 0x30ae20 AI::TrafficLight::AITrafficLightManager::step
void AI__TrafficLight__AITrafficLightManager::step(unsigned int ui8DonatedGreenTime, unsigned int ui8DonatedAmberTime) {
	uint8_t stepCount = (uint8_t)(this->m_uiSTEP + 0xff);
	this->m_uiSTEP = stepCount;
	if (stepCount == 0) {
		this->m_uiSTEP = 4;
		_Q32AI12TrafficLight21AITrafficLightManager_m_GlobalTimeStep = _Q32AI12TrafficLight21AITrafficLightManager_m_GlobalTimeStep + 1;
		for (unsigned int index = 0; index < this->m_uiTrafficLightJunctionArraySize; index++) {
			this->m_pAITrafficLightJunctionArray[index].step(ui8DonatedGreenTime, ui8DonatedAmberTime);
		}
	}
}
