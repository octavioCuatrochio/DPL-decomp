// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Overlays/FloatArray.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/FloatArray.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f68c8 FloatArray::Update
void FloatArray::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// float fV;
	// float v10000;
	// float v01000;
	// float v00100;
	// float v00010;
	// float v00001;
	// float vr;
	// int val;
  bool bVar1;
  CNumberSlew *cValue;
  SGameOverlayGraphic *pOvl;
  float fVar3;
  int val;
  float fVar5;
  float value;
  float value_00;
  float value_01;
  float value_02;
  
  fVar3 = (this->m_cValue).value;
  fVar5 = (this->m_cValue).target;
  cValue = &this->m_cValue;
  if (fVar3 < fVar5) {
    fVar3 = fVar3 + (this->m_cValue).incStep;
    bVar1 = fVar5 < fVar3;
    (this->m_cValue).value = fVar3;
LAB_001f6934:
    if (bVar1) {
      (this->m_cValue).value = fVar5;
    }
    fVar3 = cValue->value;
  }
  else {
    if (fVar5 < fVar3) {
      fVar3 = fVar3 - (this->m_cValue).decStep;
      bVar1 = fVar3 < fVar5;
      (this->m_cValue).value = fVar3;
      goto LAB_001f6934;
    }
    fVar3 = cValue->value;
  }
  fVar5 = (this->m_cValue).minVal;
  if (fVar5 <= fVar3) {
    fVar5 = (this->m_cValue).maxVal;
    if (fVar3 <= fVar5) {
      fVar3 = this->m_fFactor;
      goto LAB_001f6970;
    }
    cValue->value = fVar5;
  }
  else {
    cValue->value = fVar5;
  }
  fVar3 = this->m_fFactor;
LAB_001f6970:
  fVar3 = cValue->value * fVar3;
  val = (int)(fVar3);
  fVar3 = fVar3 - (float)val;
  value_01 = (float)(val % 10);
  value_02 = (float)((val / 10) % 10);
  fVar5 = (float)((val / 10000) % 10);
  value_00 = (float)((val / 1000) % 10);
  value = (float)((val / 100) % 10);
  if (0.0f <= fVar3) {
    if (9.0f <= value_01) {
      if (9.0f <= value_02) {
        if (9.0f <= value) {
          if (9.0f <= value_00) {
            fVar5 = fVar5 + fVar3;
          }
          value_00 = value_00 + fVar3;
        }
        value = value + fVar3;
      }
      value_02 = value_02 + fVar3;
    }
    value_01 = value_01 + fVar3;
    pOvl = this->m_pOvl[0];
  }
  else {
    pOvl = this->m_pOvl[0];
  }
  this->SetNumber(pOvl, fVar5);
  this->SetNumber(this->m_pOvl[1], value_00);
  this->SetNumber(this->m_pOvl[2], value);
  this->SetNumber(this->m_pOvl[3], value_02);
  this->SetNumber(this->m_pOvl[4], value_01);
  return;
}

// 0x1f6af8 FloatArray::FloatArray
FloatArray::FloatArray(struct COverlays *pcOvl, int *pIDs, float fFactor, float fMax, float fIncSpeed, float fDecSpeed, bool bRoundToInt) {
	// locals in the PS2 build (incl. inlined callees):
	// float tUp;
	// float tDn;
	// float tMax;
  int id;
  SGameOverlayGraphic *overlayGraphic;
  FloatArray *pFVar2;
  int *piVar3;
  int *piVar4;
  
  piVar4 = pIDs + 5;

  (this->m_cValue).target = 0.0f;
  (this->m_cValue).value = 0.0f;
  (this->m_cValue).incStep = 0.0f;
  (this->m_cValue).decStep = 0.0f;
  (this->m_cValue).maxVal = 0.0f;
  (this->m_cValue).minVal = 0.0f;
  piVar3 = pIDs;
  pFVar2 = this;
  do {
    pFVar2 = (FloatArray *)pFVar2->m_pOvl;
    id = *piVar3;
    pIDs = pIDs + 1;
    piVar3 = piVar3 + 1;
    overlayGraphic = pcOvl->GetOverlayGraphic(id);
    *(SGameOverlayGraphic **)pFVar2 = overlayGraphic;
  } while ((uintptr_t)(pIDs) < (uintptr_t)(piVar4));
  this->m_fFactor = fFactor;
  this->m_bRoundToInt = bRoundToInt;
  (this->m_cValue).incStep = fIncSpeed;
  (this->m_cValue).decStep = fDecSpeed;
  (this->m_cValue).maxVal = fMax;
  (this->m_cValue).target = 0.0f;
  (this->m_cValue).value = 0.0f;
  (this->m_cValue).minVal = 0.0f;
}

// 0x1f6c00 FloatArray::Initialise
void FloatArray::Initialise(float value) {
	// locals in the PS2 build (incl. inlined callees):
	// float t;
  float t;
  
  t = (this->m_cValue).minVal;
  if (t <= value) {
    t = (this->m_cValue).maxVal;
    if (t < value) {
      (this->m_cValue).target = t;
    }
    else {
      (this->m_cValue).target = value;
    }
  }
  else {
    (this->m_cValue).target = t;
  }
  (this->m_cValue).value = (this->m_cValue).target;
  return;
}

// 0x1f6c38 FloatArray::AddValue
void FloatArray::AddValue(float value) {
  float fVar1;
  float fVar2;
  
  fVar1 = (this->m_cValue).minVal;
  fVar2 = (this->m_cValue).target + value;
  if ((fVar1 <= fVar2) && (fVar1 = (this->m_cValue).maxVal, fVar2 <= fVar1)) {
    (this->m_cValue).target = fVar2;
    return;
  }
  (this->m_cValue).target = fVar1;
  return;
}

// 0x1f6c78 FloatArray::SetValue
void FloatArray::SetValue(float value) {
	// locals in the PS2 build (incl. inlined callees):
	// float old;
	// float t;
  float fVar1;
  float fVar2;
  
  fVar2 = (this->m_cValue).value;
  if (((this->m_bRoundToInt != false) && (0.0f < value)) && (value = floorf(value), value < 1.0f)) {
    value = 1.0f;
  }
  if (fVar2 != value) {
    fVar1 = (this->m_cValue).minVal;
    fVar2 = ABS(value - fVar2) * 0.4f;
    fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(0.04f < fVar2) | (uint)(0.04f >= fVar2) * 0x3d23d70a);
    (this->m_cValue).decStep = fVar2;
    (this->m_cValue).incStep = fVar2;
    if (value < fVar1) {
      (this->m_cValue).target = fVar1;
    }
    else {
      fVar2 = (this->m_cValue).maxVal;
      if (fVar2 < value) {
        (this->m_cValue).target = fVar2;
      }
      else {
        (this->m_cValue).target = value;
      }
    }
  }
  return;
}

// 0x1f6d58 FloatArray::SetNumber
void FloatArray::SetNumber(struct SGameOverlayGraphic *pOvl, float value) {
	// locals in the PS2 build (incl. inlined callees):
	// int number;
	// float rem;
  float fVar1;
  float fVar2;
  
  if (pOvl != nullptr) {
    fVar1 = (float)((int)(value) * 0xb) * 0.0078125f;
    fVar2 = 0.5f - (value - (float)(int)(value)) * 0.5f;
    pOvl->fU0 = fVar1;
    pOvl->fV0 = fVar2;
    pOvl->fU1 = fVar1 + 0.078125f;
    pOvl->fV1 = fVar2 + 0.5f;
  }
  return;
}

