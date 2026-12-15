// STATUS: PORTED untested: 0x1f70c0(PS2 crashed on random inputs; reviewed by hand vs asm)
// bucket: auto   PS2 file: Projects/Driver4/Overlays/HealthOverlay.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/HealthOverlay.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f6f58 HealthOverlay::Update
void HealthOverlay::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
  bool bVar2;
  SGameOverlayGraphic *pSVar3;
  float x;
  (this->m_pcValue)->Update();
  if (this->m_pLight == nullptr) {
    return;
  }
  x = (this->m_pcValue)->GetValue();
  if (x <= 10.0f) {
    x = this->m_fAlpha - 0.2f;
    this->m_fAlpha = x;
    if (x < -1.0f) {
      this->m_fAlpha = x + 2.0f;
    }
    if (this->m_bAnalogue == false) {
      AP_F4((this->m_pLight->vColour).m_Vector)[3] = ABS(this->m_fAlpha);
      return;
    }
    bVar2 = 0.0f <= this->m_fAlpha;
    pSVar3 = this->m_pLight;
  }
  else {
    if (this->m_fAlpha <= 0.0f) {
      AP_F4((this->m_pLight->vColour).m_Vector)[3] = 0.0f;
      return;
    }
    x = this->m_fAlpha - 0.1f;
    this->m_fAlpha = x;
    if (this->m_bAnalogue == false) {
      AP_F4((this->m_pLight->vColour).m_Vector)[3] =
           BITCAST(float,BITCAST(int,x - 0.05f) * (uint)(0.0f < x - 0.05f));
      return;
    }
    bVar2 = 0.0f < x;
    pSVar3 = this->m_pLight;
  }
  if (bVar2) {
    AP_F4((pSVar3->vColour).m_Vector)[3] = 1.0f;
  }
  else {
    AP_F4((pSVar3->vColour).m_Vector)[3] = 0.0f;
  }
  return;
}

// 0x1f70c0 HealthOverlay::HealthOverlay
HealthOverlay::HealthOverlay(struct COverlays *pcOverlays, int *pIDs, float fScalar, float fMax, bool bAnalogue, float fIncVal, float fDecVal) {
  FloatArray *pFVar1;
  IntegerArray *pIVar2;
  SGameOverlayGraphic *pSVar3;
  
  if (bAnalogue) {
    pFVar1 = (FloatArray *)(operator_new(sizeof(FloatArray),(char *)"z:/Projects/Driver4/Overlays/HealthOverlay.cpp",0x13));
    pFVar1 = new ((void *)(pFVar1)) FloatArray(pcOverlays, pIDs, fScalar, fMax, fIncVal, fDecVal, true);
    this->m_pcValue = (NumberArray *)pFVar1;
  }
  else {
    pIVar2 = (IntegerArray *)(operator_new(sizeof(IntegerArray),(char *)"z:/Projects/Driver4/Overlays/HealthOverlay.cpp",0x17));
    pIVar2 = new ((void *)(pIVar2)) IntegerArray(pcOverlays, pIDs, fScalar, fMax);
    this->m_pcValue = (NumberArray *)pIVar2;
  }
  this->m_bAnalogue = bAnalogue;
  pSVar3 = ((COverlays *)(pcOverlays))->COverlays::GetOverlayGraphic(pIDs[5]);
  this->m_pLight = pSVar3;
  this->m_fAlpha = 0.0f;
}

// 0x1f71c8 HealthOverlay::~HealthOverlay
HealthOverlay::~HealthOverlay() {
  NumberArray *pcValue;
  
  pcValue = this->m_pcValue;
  if (pcValue != nullptr) {
    delete (pcValue);
  }
  return;
}

// 0x1f7230 HealthOverlay::SetValue
void HealthOverlay::SetValue(float fValue) {
  NumberArray *pNVar2;
  float value2;
  value2 = (this->m_pcValue)->GetValue();
  if (fValue < value2) {
    this->m_fAlpha = 1.0f;
    pNVar2 = this->m_pcValue;
  }
  else {
    pNVar2 = this->m_pcValue;
  }
  (pNVar2)->SetValue(fValue);
  return;
}

