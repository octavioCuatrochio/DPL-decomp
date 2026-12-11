// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/Flash/LifeNode_HUDItemFlash.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/Flash/LifeNode_HUDItemFlash.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c04a8 CLifeNode_HUDItemFlash::OnEnable
void CLifeNode_HUDItemFlash::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  CGameOverlay *this_00;
  
  this_00 = (*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer);
  if (this_00 != nullptr) {
    if (this->m_iActivity == 1) {
      if (this->m_iItem == 1) {
        this_00->ActivateSpeedoFlash();
        wireToFire = eWire_Success;
      }
      else if (this->m_iItem == 2) {
        this_00->ActivateMinimapFlash();
        wireToFire = eWire_Success;
      }
      else {
        wireToFire = eWire_Success;
      }
    }
    else if (this->m_iActivity == 2) {
      if (this->m_iItem == 1) {
        this_00->DeactivateSpeedoFlash();
        wireToFire = eWire_Success;
      }
      else if (this->m_iItem == 2) {
        this_00->DeactivateMinimapFlash();
        wireToFire = eWire_Success;
      }
      else {
        wireToFire = eWire_Success;
      }
    }
    else {
      wireToFire = eWire_Success;
    }
    enabled = false;
  }
  return;
}

// 0x1c05b8 CLifeNode_HUDItemFlash::OnInitialise
void CLifeNode_HUDItemFlash::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  this->m_iItem = 0;
  this->m_iActivity = 0;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Item", this->m_iItem);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", this->m_iActivity);
  return;
}

// 0x1c0618 CLifeNode_HUDItemFlash::OnDisable
void CLifeNode_HUDItemFlash::OnDisable() {
  return;
}

