// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/CInputModifier_AnalogueSteer.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/CInputModifier_AnalogueSteer.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3cf480 CInputModifier_AnalogueSteer<RemappedInput> InputModifier_AnalogueSteer<RemappedInput>
struct CInputModifier_AnalogueSteer_RemappedInput_ CInputModifier_AnalogueSteer_RemappedInput__InputModifier_AnalogueSteer_RemappedInput_(struct RemappedInput &stick) {
	// PS2: m_steer = copy of stick's pointer; the current value is the float at the input's value_;
	// the same value is stored in m_fValue and m_fPreviousValue. Returns the new object.
	struct CInputModifier_AnalogueSteer_RemappedInput_ result;
	result.m_steer.impl_.m_pPointer = stick.impl_.m_pPointer;
	float value = stick.impl_.m_pPointer->value_;
	result.m_fValue = value;
	result.m_fPreviousValue = value;
	return result;
}
