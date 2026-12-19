// STATUS: PORTED untested: 0x1f8e30(ctor: PS2 crashes on every random input; hand-reviewed twice vs asm)
// bucket: vecmath   PS2 file: Projects/Driver4/Overlays/NitroOverlay.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/NitroOverlay.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>

// PS2 FPU div.s: a divide by zero gives the largest float with the sign of the quotient (no Inf/NaN).
static float nitro_div(float a, float b) {
	if (b == 0.0f) {
		return (__builtin_signbit(a) != __builtin_signbit(b)) ? vu0_from_bits(0xff7fffffu) : vu0_from_bits(0x7f7fffffu);
	}
	return a / b;
}
// PS2 cvt.w.s: truncate, saturating.
static int nitro_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x1f8e30 NitroOverlay::NitroOverlay
NitroOverlay::NitroOverlay(struct COverlays *pcOverlays, int *pIDs, float fScalar, int *pIDs2, int count, float fDivider, float fMax, bool bAnalogue) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// uint128_t t1;
	// uint128_t t2;
	if (bAnalogue) {
		FloatArray *pFloat = (FloatArray *)operator_new(sizeof(FloatArray), (char *)"z:/Projects/Driver4/Overlays/NitroOverlay.cpp", 0x17);
		new (pFloat) FloatArray(pcOverlays, pIDs, fScalar, fMax, 0.25f, 0.25f, false);
		this->m_pcValue = pFloat;
	} else {
		IntegerArray *pInteger = (IntegerArray *)operator_new(sizeof(IntegerArray), (char *)"z:/Projects/Driver4/Overlays/NitroOverlay.cpp", 0x1b);
		new (pInteger) IntegerArray(pcOverlays, pIDs, fScalar, fMax);
		this->m_pcValue = pInteger;
	}
	SGameOverlaySpec *led = pcOverlays->GetOverlay(pIDs[5], 1);
	this->m_bEnabled = false;
	this->m_nOverlays = count;
	this->m_pLED = led;
	this->m_pOverlays = (SGameOverlayGraphic **)operator_new___((unsigned int)count * sizeof(SGameOverlayGraphic *), (char *)"z:/Projects/Driver4/Overlays/NitroOverlay.cpp", 0x24);
	MAv4 *colours = (MAv4 *)operator_new___((unsigned int)count * sizeof(MAv4), (char *)"z:/Projects/Driver4/Overlays/NitroOverlay.cpp", 0x26);
	this->m_pColours = colours;
	if (0 < count) {
		for (int i = 0; i < count; ++i) {
			SGameOverlayGraphic *graphic = pcOverlays->GetOverlayGraphic(pIDs2[i]);
			this->m_pOverlays[i] = graphic;
			if (graphic == nullptr) {
				float one[4] = {1.0f, 1.0f, 1.0f, 1.0f};
				memcpy(&this->m_pColours[i], one, sizeof(MAv4));
			} else {
				this->m_pColours[i] = graphic->vColour;
			}
		}
	}
	this->m_fDivider = fDivider;
}

// 0x1f9020 NitroOverlay::Update
void NitroOverlay::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// int num;
	// int i;
	// uint128_t t1;
	// uint128_t t2;
	this->m_pcValue->Update();
	if (this->m_pLED != nullptr) {
		this->m_pLED->enabled = this->m_bEnabled;
	}
	float value = this->m_pcValue->GetValue();
	int num = nitro_f2i(nitro_div(value, this->m_fDivider));
	for (int i = 0; i < this->m_nOverlays; ++i) {
		SGameOverlayGraphic *graphic = this->m_pOverlays[i];
		if (graphic != nullptr) {
			if (i < num) {
				float lit[4] = {0.5f, 1.0f, 1.0f, 1.0f};
				memcpy(&graphic->vColour, lit, sizeof(MAv4));
			} else {
				graphic->vColour = this->m_pColours[i];
			}
		}
	}
}

// 0x1f9110 NitroOverlay::~NitroOverlay
NitroOverlay::~NitroOverlay() {
  if (this->m_pColours != nullptr) {
    __builtin_vec_delete(this->m_pColours);
  }
  if (this->m_pOverlays != nullptr) {
    __builtin_vec_delete(this->m_pOverlays);
  }
  if (this->m_pcValue != nullptr) {
    delete (this->m_pcValue);
  }
  return;
}

// 0x1f91a0 NitroOverlay::SetValues
void NitroOverlay::SetValues(bool bInUse, float fAmount) {
  
  this->m_bEnabled = bInUse;
  (this->m_pcValue)->SetValue(fAmount);
  return;
}

