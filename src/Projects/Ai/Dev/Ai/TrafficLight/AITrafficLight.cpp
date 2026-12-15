// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Ai/Dev/Ai/TrafficLight/AITrafficLight.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/TrafficLight/AITrafficLight.cpp
#include "dpl.h"
#include "ps2_data.h"

// R5900 `divu`: on division by zero LO = 0xffffffff, HI = dividend (no trap).
static uint32_t divuLo(uint32_t dividend, uint32_t divisor) {
	return divisor != 0 ? dividend / divisor : 0xffffffffu;
}

static uint32_t divuHi(uint32_t dividend, uint32_t divisor) {
	return divisor != 0 ? dividend % divisor : dividend;
}

// 0x317068 AI::TrafficLight::Junction::Class::import
void AI__TrafficLight__Junction__Class::import(unsigned int base) {
	this->m_trafficLightArray = this->m_trafficLightArray + base;   // PS2 in-place 32-bit pointer
}

// 0x317078 AI::TrafficLight::Junction::Class::step
void AI__TrafficLight__Junction__Class::step(unsigned int ui8DonatedGreenTime, unsigned int ui8DonatedAmberTime) {
	uint32_t amberSteps = 0x78;
	uint32_t greenSteps = 0xd2;
	if (ui8DonatedGreenTime != 0 && ui8DonatedAmberTime != 0) {
		amberSteps = ui8DonatedAmberTime * 0x1e;
		greenSteps = ui8DonatedGreenTime * 0x1e;
	}
	uint32_t size = this->m_trafficLightArraySize;
	uint32_t cycleLength = greenSteps + amberSteps;
	uint32_t stateCount = AI__TrafficLight__AITrafficLightManager::GetGlobalStateCount();
	uint32_t remainder = divuHi(stateCount, size * cycleLength);
	uint32_t lightIndex = divuLo(remainder, cycleLength);
	uint32_t step = divuHi(remainder, cycleLength);
	// size is re-read after the call and on every loop pass, as in the asm: a store into the array can alias it
	if (!(lightIndex < this->m_trafficLightArraySize)) {
		AI__TrafficLight__AITrafficLightManager::SetGlobalStateCount(0);
		lightIndex = 0;
		step = 0;
	}
	Enum__8_14926 state = (greenSteps < step) ? PrepareToStop : Go;
	for (uint32_t index = 0; index < this->m_trafficLightArraySize; index++) {
		dpl_ptr32<struct Class__8_15720>(this->m_trafficLightArray)[index].m_state = Stop;
	}
	dpl_ptr32<struct Class__8_15720>(this->m_trafficLightArray)[lightIndex].m_state = state;
}
