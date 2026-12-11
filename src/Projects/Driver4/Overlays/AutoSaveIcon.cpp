// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Overlays/AutoSaveIcon.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/AutoSaveIcon.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1eeb28 AutoSaveIcon::UpdateDraw
void AutoSaveIcon::UpdateDraw(struct CAutoPtr_IViewport_Draw_int_ piViewport, bool bPaused) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bBusy;
	// bool bError;
	// MAreal x;
  byte bVar1;
  EAutoSaveHandlerStatus autoSaveStatus;
  byte bVar3;
  float x;
  
  if (!bPaused) {
    x = this->m_fFlashValue + 0.1f;
    this->m_fFlashValue = x;
    if (1.0f <= x) {
      this->m_fFlashValue = -1.0f;
    }
    if (this->m_bOverrideStatus == false) {
      autoSaveStatus = ((CAutoSaveHandler *)(_7hamster_g_aSingletons[ESingletonType_AutoSaveHandler]))->GetAutoSaveStatus();
      if (autoSaveStatus == EAutoSaveHandlerStatus_Error) {
        bVar1 = 0;
        bVar3 = 1;
      }
      else if (((int)autoSaveStatus < 2) || (autoSaveStatus != EAutoSaveHandlerStatus_Busy)) {
        bVar1 = 0;
        bVar3 = 0;
      }
      else {
        bVar1 = 1;
        bVar3 = 0;
      }
    }
    else {
      bVar3 = this->m_bErrorIcon;
      bVar1 = bVar3 ^ 1;
    }
    if ((bVar1 != 0) && (this->m_pBusySpec != nullptr)) {
      *(float *)(this->m_pBusySpec->buffer + 0xc) = ABS(this->m_fFlashValue);
      ((COverlays *)(this->m_pcOverlays))->DrawOverlay(piViewport, this->m_pBusySpec);
    }
    if ((bVar3 != 0) && (this->m_pErrorSpec != nullptr)) {
      *(float *)(this->m_pErrorSpec->buffer + 0xc) = ABS(this->m_fFlashValue);
      ((COverlays *)(this->m_pcOverlays))->DrawOverlay(piViewport, this->m_pErrorSpec);
    }
  }
  return;
}

// 0x1eec58 AutoSaveIcon::Initialise
void AutoSaveIcon::Initialise(struct COverlays *pcOverlays, int *pIDs) {
  SGameOverlaySpec *pSVar1;
  
  this->m_pcOverlays = pcOverlays;
  pSVar1 = pcOverlays->GetOverlay(*pIDs, 1);
  this->m_pBusySpec = pSVar1;
  pSVar1 = pcOverlays->GetOverlay(pIDs[1], 1);
  this->m_pErrorSpec = pSVar1;
  this->m_fFlashValue = 0.0f;
  this->m_bOverrideStatus = false;
  this->m_bErrorIcon = false;
  if (this->m_pBusySpec != nullptr) {
    this->m_pBusySpec->enabled = '\0';
  }
  if (this->m_pErrorSpec != nullptr) {
    this->m_pErrorSpec->enabled = '\0';
  }
  return;
}

// 0x1eece0 AutoSaveIcon::Override
void AutoSaveIcon::Override(bool bOverride, bool bErrorIcon) {
  this->m_bErrorIcon = bErrorIcon;
  this->m_bOverrideStatus = bOverride;
  return;
}

