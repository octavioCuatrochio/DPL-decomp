// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/GameState/CState_Release.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CState_Release.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x170098 CState_Release::Step
void CState_Release::Step() {
  bool bVar1;
  
  bVar1 = (this)->HasFinishedUnloading();
  if (bVar1) {
    ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(0));
    ((CControllerStateTree *)(_7hamster_g_aSingletons[0x9c]))->SetNextState(this->m_nextState);
  }
  return;
}

// 0x170150 CState_Release::OnEnterState
void CState_Release::OnEnterState() {
  ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(3));
  (this)->Unload();
  return;
}

// 0x39d060 CState_Release::~CState_Release
CState_Release::~CState_Release() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  void_fuz_detail__event__unregister_receiver_SReleaseStateEvent_(this->m_fuz_event_list_entry);

  return;
}

// 0x39d0c8 CState_Release::HasFinishedLoading
bool CState_Release::HasFinishedLoading() {
	// locals in the PS2 build (incl. inlined callees):
	// SpoolStatus status;
  SpoolStatus status2;
  long areYouDoneYet;
  
  areYouDoneYet = ((CDataManager *)(_7hamster_g_aSingletons[ESingletonType_DataManager]))->AreYouDoneYet();
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->Step(false);
  status2 = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->GetStatus();
  return areYouDoneYet != 0 && status2 == SpoolStatus_Idle;
}

// 0x39d140 CState_Release::Unload
void CState_Release::Unload() {
  void_hamster__DeleteSingletonObjectVar_CLifeSystemSpoolCentre_(ESingletonType_LifeSystemSpoolCentre);
  ((CDataManager *)(_7hamster_g_aSingletons[ESingletonType_DataManager]))->Unload();
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->Release();
  return;
}

// 0x39d190 CState_Release::HasFinishedUnloading
bool CState_Release::HasFinishedUnloading() {
  SpoolStatus status;
  long areYouDoneYet;
  
  areYouDoneYet = ((CDataManager *)(_7hamster_g_aSingletons[ESingletonType_DataManager]))->AreYouDoneYet();
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->Step(false);
  status = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->GetStatus();
  return status == SpoolStatus_OKToRelease && areYouDoneYet != 0;
}

