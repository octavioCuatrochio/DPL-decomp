// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/CInputModifier_DigitalSteer.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/CInputModifier_DigitalSteer.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3cbb20 CInputModifier_DigitalSteer<RemappedInput, RemappedInput>::Step
void CInputModifier_DigitalSteer_RemappedInput__RemappedInput_::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float maxSlew;
	// float fValue;
	float raw = (this->stick.m_input.m_plus.impl_.m_pPointer)->value_ -
	            (this->stick.m_input.m_minus.impl_.m_pPointer)->value_;
	float scaled = raw * this->stick.m_fScale;
	this->stick.m_input.m_fValue = raw;
	if (1.0f < scaled) {
		scaled = 1.0f;
	} else if (scaled < -1.0f) {
		scaled = -1.0f;
	}
	this->m_fValue = scaled;
	if (scaled < 0.0f) {
		this->m_fValue = -scaled;
	}
	// PS2 asm: x * (x * 0.8) + x * 0.2, in this order
	float x = this->m_fValue;
	x = x * (x * 0.8f) + x * 0.2f;
	this->m_fValue = x;
	if (scaled < 0.0f) {
		this->m_fValue = -x;
	}
	// slew limit towards the previous value
	float prev = this->m_fPreviousValue;
	float diff = this->m_fValue - prev;
	float maxSlew = 0.18f;
	if ((diff <= 0.0f) != (0.0f < prev)) {
		maxSlew = 0.09f;
	}
	if (maxSlew < diff) {
		this->m_fValue = prev + maxSlew;
	} else if (diff < -maxSlew) {
		this->m_fValue = prev - maxSlew;
	}
	this->m_fPreviousValue = this->m_fValue;
}

// 0x3cf4a0 CInputModifier_DigitalSteer<RemappedInput, RemappedInput> InputModifier_DigitalSteer<RemappedInput, RemappedInput>
struct CInputModifier_DigitalSteer_RemappedInput__RemappedInput_ CInputModifier_DigitalSteer_RemappedInput__RemappedInput__InputModifier_DigitalSteer_RemappedInput__RemappedInput_(struct RemappedInput &left, struct RemappedInput &right) {
	// locals in the PS2 build (incl. inlined callees):
	// float fValue;
	CInputModifier_DigitalSteer_RemappedInput__RemappedInput_ result{};
	// PS2 copies the two RemappedInput pointers (minus = left, plus = right)
	result.stick.m_input.m_minus.impl_.m_pPointer = left.impl_.m_pPointer;
	result.stick.m_input.m_plus.impl_.m_pPointer = right.impl_.m_pPointer;
	result.stick.m_input.m_fValue = 0.0f;
	result.stick.m_fScale = 2.0f;
	float v = result.stick.m_input.m_fValue;
	v = v + v;
	if (1.0f < v) {
		v = 1.0f;
	} else if (v < -1.0f) {
		v = -1.0f;
	}
	result.m_fValue = v;
	result.m_fPreviousValue = result.m_fValue;
	result.Step();
	result.Step();
	return result;
}
