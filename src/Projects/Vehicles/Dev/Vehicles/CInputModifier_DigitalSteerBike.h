// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/CInputModifier_DigitalSteerBike.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/CInputModifier_DigitalSteerBike.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3cbc80 CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput>::Step
void CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float maxSlew;
	// float fValue;
  // PS2 asm: the curve is x*(x*0.8) + x*0.2 (this association, not (x*x)*0.8)
  float fDelta = ((this->stick).m_input.m_plus.impl_.m_pPointer)->value_ -
                 ((this->stick).m_input.m_minus.impl_.m_pPointer)->value_;
  float fClamped = fDelta * (this->stick).m_fScale;
  (this->stick).m_input.m_fValue = fDelta;
  if (1.0f < fClamped) {
    fClamped = 1.0f;
  }
  else if (fClamped < -1.0f) {
    fClamped = -1.0f;
  }
  this->m_fValue = fClamped;
  if (fClamped < 0.0f) {
    this->m_fValue = -fClamped;
  }
  float fCurve = this->m_fValue;
  fCurve = fCurve * (fCurve * 0.8f) + fCurve * 0.2f;
  this->m_fValue = fCurve;
  if (fClamped < 0.0f) {
    this->m_fValue = -fCurve;
  }
  // slew limit: NaN-safe as the PS2 (`!(diff < -0.4)` keeps the value, not `-0.4 <= diff`)
  float fDiff = this->m_fValue - this->m_fPreviousValue;
  if (0.4f < fDiff) {
    this->m_fValue = this->m_fPreviousValue + 0.4f;
  }
  else if (fDiff < -0.4f) {
    this->m_fValue = this->m_fPreviousValue - 0.4f;
  }
  this->m_fPreviousValue = this->m_fValue;
  return;
}

// 0x3d9268 CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> InputModifier_DigitalSteerBike<RemappedInput, RemappedInput>
struct CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_ CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput__InputModifier_DigitalSteerBike_RemappedInput__RemappedInput_(struct RemappedInput &left, struct RemappedInput &right) {
	// locals in the PS2 build (incl. inlined callees):
	// float fValue;
	// PS2 asm: the RemappedInput pointers are copied as raw words (no CAutoPtr work), then Step() runs twice
	struct CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_ result;
	result.stick.m_input.m_minus.impl_.m_pPointer = left.impl_.m_pPointer;
	result.stick.m_input.m_plus.impl_.m_pPointer = right.impl_.m_pPointer;
	result.stick.m_input.m_fValue = 0.0f;
	result.stick.m_fScale = 2.0f;
	float fSeed = result.stick.m_input.m_fValue;
	fSeed = fSeed + fSeed;
	if (1.0f < fSeed) {
		fSeed = 1.0f;
	}
	else if (fSeed < -1.0f) {
		fSeed = -1.0f;
	}
	result.m_fValue = fSeed;
	result.m_fPreviousValue = result.m_fValue;
	result.Step();
	result.Step();
	return result;
}

