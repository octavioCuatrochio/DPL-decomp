// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/SpeedOverlay.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/SpeedOverlay.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1fb068 SpeedOverlay::SpeedOverlay
SpeedOverlay::SpeedOverlay(struct COverlays *pcOverlays, int *pIDs, float fScalar, int *pIDs2, int count, float fDivider, float fMax) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
		static const char kFile[] = "z:/Projects/Driver4/Overlays/SpeedOverlay.cpp";
	void *p = operator_new(sizeof(IntegerArray), (char *)kFile, 0x14);
	IntegerArray *pValue = new (p) IntegerArray(pcOverlays, pIDs, fScalar, fMax);
	this->m_nOverlays = count;
	this->m_pcValue = pValue;
	this->m_pOverlays = (SGameOverlaySpec **)operator_new___((unsigned int)(count << 2), (char *)kFile, 0x18);
	if (0 < count) {
		int n = count;
		for (int i = 0; n != 0; i++, n--) {
			SGameOverlaySpec *pOvl = pcOverlays->GetOverlay(*pIDs2, -1);
			pIDs2++;
			this->m_pOverlays[i] = pOvl;
		}
	}
	this->m_fDivider = fDivider;
}

// 0x1fb188 SpeedOverlay::~SpeedOverlay
SpeedOverlay::~SpeedOverlay() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  IntegerArray *pcValue;

  if (this->m_pOverlays != nullptr) {
    __builtin_vec_delete(this->m_pOverlays);
  }
  pcValue = this->m_pcValue;
  if (pcValue != nullptr) {
    delete (pcValue);
  }

  return;
}

// 0x1fb210 SpeedOverlay::Initialise
void SpeedOverlay::Initialise(float value) {
  (this->m_pcValue)->Initialise(value);
  return;
}

// 0x1fb240 SpeedOverlay::AddValue
void SpeedOverlay::AddValue(float fValue) {
  (this->m_pcValue)->AddValue(fValue);
  return;
}

// 0x1fb270 SpeedOverlay::SetValue
void SpeedOverlay::SetValue(float fValue) {
  (this->m_pcValue)->SetValue(fValue);
  return;
}

// 0x1fb2a0 SpeedOverlay::GetValue
float SpeedOverlay::GetValue() {
  float value2;
  value2 = (this->m_pcValue)->GetValue();
  return value2;
}

// 0x1fb2d0 SpeedOverlay::Update
void SpeedOverlay::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// int num;
	// int i;
		this->m_pcValue->Update();
	float fValue = this->GetValue();
	float fDivider = this->m_fDivider;
	float q = fValue / fDivider;
	// PS2 FPU: cvt.w.s truncates and saturates
	int num;
	if (q >= 2147483648.0f) {
		num = 0x7fffffff;
	} else if (q <= -2147483648.0f) {
		num = (int)0x80000000;
	} else {
		num = (int)q;
	}
	for (int i = 0; i < this->m_nOverlays; i++) {
		SGameOverlaySpec *pOvl = this->m_pOverlays[i];
		if (pOvl != nullptr) {
			pOvl->enabled = i < num;
		}
	}
}

