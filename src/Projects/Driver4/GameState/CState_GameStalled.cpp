// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/GameState/CState_GameStalled.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CState_GameStalled.cpp
#include "dpl.h"

// 0x16fa58 CState_GameStalled::Step
void CState_GameStalled::Step() {
  int stepCount;
  SpoolStatus status;
  IStateHandler *parentStateHandler;

  stepCount = this->m_iStalledStepCount + 1;
  this->m_iStalledStepCount = stepCount;
  if (((stepCount == 0x3c) && ((*(char *)&((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->m_bActive) == '\0')) && ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer) != nullptr)) {
    ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::ActivateDiscIcon();
  }
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->Step(false);
  status = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->GetStatus();
  if (status != SpoolStatus_RequiredDataNotPresent) {
    parentStateHandler = (this)->GetParentStateHandler();
    (parentStateHandler)->GoToPreviouslySetState();
  }
  return;
}

// 0x16fb40 CState_GameStalled::OnEnterState
void CState_GameStalled::OnEnterState() {
  this->m_iStalledStepCount = 0x3b;
  return;
}

// 0x16fb50 CState_GameStalled::OnLeaveState
void CState_GameStalled::OnLeaveState() {
  if ((*(char *)&((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->m_bActive) == '\0') {
    if ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer) != nullptr) {
      ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::DeactivateDiscIcon();
    }
  }
  else {
    ((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->Deactivate();
  }
  return;
}

// 0x39cf38 CState_GameStalled::~CState_GameStalled
CState_GameStalled::~CState_GameStalled() {

  return;
}

