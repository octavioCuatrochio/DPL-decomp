// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: broken   PS2 file: Projects/Driver4/Overlays/RaceLamps.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/RaceLamps.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1fab20 RaceLamps::SetState
void RaceLamps::SetState(int state) {
  int iVar1;
  
  if (4 < (uint)state) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch(state) {
  case 0:
    this->SetGraphic(0, 2);
    this->SetGraphic(1, 2);
    this->SetGraphic(2, 2);
    this->SetGraphic(3, 2);
    this->SetGraphic(4, 2);
    return;
  case 1:
    this->SetGraphic(0, 1);
    this->SetGraphic(1, 1);
    iVar1 = 1;
    break;
  case 2:
    this->SetGraphic(0, 1);
    this->SetGraphic(1, 1);
    iVar1 = 0;
    break;
  case 3:
    this->SetGraphic(0, 1);
    this->SetGraphic(1, 0);
    this->SetGraphic(2, 0);
    iVar1 = 0;
    goto code_r0x001fac5c;
  case 4:
    this->SetGraphic(0, 0);
    this->SetGraphic(1, 0);
    this->SetGraphic(2, 0);
    this->SetGraphic(3, 0);
    this->SetGraphic(4, 0);
    return;
  }
  this->SetGraphic(2, iVar1);
  iVar1 = 1;
code_r0x001fac5c:
  this->SetGraphic(3, iVar1);
  this->SetGraphic(4, 1);
  return;
}

// 0x1face0 RaceLamps::RaceLamps
RaceLamps::RaceLamps(struct COverlays *pcOverlays, int *pIDs, int group) {
  SGameOverlaySpec *overlay;
  RaceLamps *pRVar2;
  int *piVar3;
  int *piVar4;
  
  piVar4 = pIDs + 5;
  this->m_pcOverlays = pcOverlays;
  piVar3 = pIDs;
  pRVar2 = this;
  do {
    pRVar2 = (RaceLamps *)pRVar2->m_pGraphics;
    pIDs = pIDs + 1;
    overlay = pcOverlays->GetOverlay(*piVar3, 1);
    piVar3 = piVar3 + 1;
    *(SGameOverlaySpec **)pRVar2 = overlay;
  } while ((uintptr_t)(pIDs) < (uintptr_t)(piVar4));
  ((COverlays *)(this->m_pcOverlays))->EnableGroup(group, false);
}

// 0x1fad90 RaceLamps::Draw
void RaceLamps::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  for (int i = 0; i < 5; i++) {
    SGameOverlaySpec *spec = this->m_pGraphics[i];
    if (spec != nullptr) {
      this->m_pcOverlays->DrawOverlay(piViewport, spec);
    }
  }
  return;
}

// 0x1fadf8 RaceLamps::SetGraphic
void RaceLamps::SetGraphic(int index, int state) {
  SGameOverlaySpec *pSVar1;
  float fVar2;
  
  pSVar1 = this->m_pGraphics[index];
  if (pSVar1 != nullptr) {
    fVar2 = (float)state * 0.25f + 0.0075f;
    *(float *)(pSVar1->buffer + 0x20) = fVar2;
    *(float *)(pSVar1->buffer + 0x28) = fVar2 + 0.1796875f;
  }
  return;
}

