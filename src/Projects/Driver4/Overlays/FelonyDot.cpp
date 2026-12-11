// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Overlays/FelonyDot.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/FelonyDot.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f5638 CFelonyDot::Initialise
void CFelonyDot::Initialise(struct SGameOverlaySpec *pSpec) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  if (pSpec == nullptr) {
    this->m_pOverlay = nullptr;
  }
  else {
    this->m_pOverlay = pSpec;
    pSpec->buffer[0] = '\0';
    pSpec->buffer[1] = '\0';
    pSpec->buffer[2] = '\0';
    pSpec->buffer[3] = '\0';
    pSpec->buffer[4] = '\0';
    pSpec->buffer[5] = '\0';
    pSpec->buffer[6] = '\0';
    pSpec->buffer[7] = '\0';
    pSpec->buffer[8] = '\0';
    pSpec->buffer[9] = '\0';
    pSpec->buffer[10] = '\0';
    pSpec->buffer[0xb] = '\0';
    pSpec->buffer[0xc] = '\0';
    pSpec->buffer[0xd] = '\0';
    pSpec->buffer[0xe] = '\0';
    pSpec->buffer[0xf] = '\0';
  }
  this->m_bActive = false;
  this->m_colourFraction = 0.0f;
  AP_SET4((this->m_colourTo).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_colourFrom).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  return;
}

// 0x1f5688 CFelonyDot::Activate
void CFelonyDot::Activate(MAv4ref colourFrom, MAv4ref colourTo, float fSeconds) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
  SGameOverlaySpec *pSVar1;
  
  pSVar1 = this->m_pOverlay;
  if (pSVar1 != nullptr) {
    AP_COPY4((this->m_colourTo).m_Vector, colourTo.m_Vector);
    AP_COPY4((this->m_colourFrom).m_Vector, colourFrom.m_Vector);
    this->m_colourFraction = -ABS(fSeconds);
    pSVar1->enabled = '\x01';
    pSVar1 = this->m_pOverlay;
    *(float *)pSVar1->buffer = AP_F4(colourFrom.m_Vector)[0];
    *(float *)(pSVar1->buffer + 4) = AP_F4(colourFrom.m_Vector)[1];
    *(float *)(pSVar1->buffer + 8) = AP_F4(colourFrom.m_Vector)[2];
    *(float *)(pSVar1->buffer + 0xc) = AP_F4(colourFrom.m_Vector)[3];
    this->m_bActive = true;
  }
  return;
}

// 0x1f56c0 CFelonyDot::Deactivate
void CFelonyDot::Deactivate() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  SGameOverlaySpec *pOverlay;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  pOverlay = this->m_pOverlay;
  if ((pOverlay != nullptr) && (this->m_bActive != false)) {
    fVar2 = *(float *)pOverlay->buffer;
    fVar3 = *(float *)(pOverlay->buffer + 4);
    fVar4 = *(float *)(pOverlay->buffer + 8);
    fVar5 = *(float *)(pOverlay->buffer + 0xc);
    this->m_colourFraction = 0.0f;
    AP_SET4((this->m_colourFrom).m_Vector, fVar2, fVar3, fVar4, fVar5);
    AP_SET4((this->m_colourTo).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    this->m_bActive = false;
  }
  return;
}

// 0x1f5710 CFelonyDot::Update
void CFelonyDot::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal y;
	// MAint dummy;
  SGameOverlaySpec *pOverlay;
  float fVar2;
  float colourTo_y;
  float colourTo_z;
  float colourTo_w;
  float colourFrom_x;
  float colourFrom_y;
  float colourFrom_z;
  float colourFrom_w;
  
  pOverlay = this->m_pOverlay;
  if (pOverlay != nullptr) {
    fVar2 = this->m_colourFraction;
    fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar2 < 1.0f) | (uint)(fVar2 >= 1.0f) * 0x3f800000);
    colourFrom_x = AP_F4((this->m_colourFrom).m_Vector)[0];
    colourFrom_y = AP_F4((this->m_colourFrom).m_Vector)[1];
    colourFrom_z = AP_F4((this->m_colourFrom).m_Vector)[2];
    colourFrom_w = AP_F4((this->m_colourFrom).m_Vector)[3];
    fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(0.0f < fVar2));
    colourTo_y = AP_F4((this->m_colourTo).m_Vector)[1];
    colourTo_z = AP_F4((this->m_colourTo).m_Vector)[2];
    colourTo_w = AP_F4((this->m_colourTo).m_Vector)[3];
    *(float *)pOverlay->buffer =
         (colourFrom_x * 1.0f - colourFrom_x * fVar2) + AP_F4((this->m_colourTo).m_Vector)[0] * fVar2;
    *(float *)(pOverlay->buffer + 4) = (colourFrom_y * 1.0f - colourFrom_y * fVar2) + colourTo_y * fVar2;
    *(float *)(pOverlay->buffer + 8) = (colourFrom_z * 1.0f - colourFrom_z * fVar2) + colourTo_z * fVar2;
    *(float *)(pOverlay->buffer + 0xc) = (colourFrom_w * 1.0f - colourFrom_w * fVar2) + colourTo_w * fVar2;
    this->m_colourFraction = this->m_colourFraction + 0.05f;
  }
  return;
}

