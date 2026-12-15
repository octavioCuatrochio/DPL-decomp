// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/MemoryCard/CState_MULoadSaveProfile.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/CState_MULoadSaveProfile.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1daf90 CState_MULoadSaveProfile::OnEnterState
void CState_MULoadSaveProfile::OnEnterState() {
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	if (_7hamster_g_aSingletons[0x54] == nullptr) {
		menuManager->ActivateMenu((EMenu)4);
	} else {
		EMenu activeMenu = menuManager->GetActiveMenuID();
		this->m_szPrevScreenTag = menuManager->GetScreenTag(activeMenu);
	}
	this->m_piFlow.m_pPointer->Initialise();
}

// 0x1db040 CState_MULoadSaveProfile::Step
void CState_MULoadSaveProfile::Step() {
  IMemoryUnitFlow *pIVar1;
  bool bVar3;
  IStateHandler *pIVar4;
  long lVar5;
  
  pIVar1 = (this->m_piFlow).m_pPointer;
  bVar3 = (pIVar1)->Step();
  if (!bVar3) {
    if (_7hamster_g_aSingletons[0x54] == 0) {
      ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->DeActivateMenu((EMenu)(4));
      pIVar4 = (this)->GetParentStateHandler();
      (pIVar4)->GoToPreviouslySetState()
      ;
    }
    else {
      pIVar1 = (this->m_piFlow).m_pPointer;
      bVar3 = (pIVar1)->WasDataLoaded();
      if (bVar3) {
        gReloadLevel = 0xffffffff;
        ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"reload", CAutoPtr_IUserCommand_int_{nullptr});
      }
      else {
        lVar5 = strcmp(this->m_szPrevScreenTag,(char *)"MisFail");
        if (lVar5 == 0) {
          ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->SetScreen((EMenu)(2), (char *)"MisFail", 0);
        }
        else {
          ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->SetScreen((EMenu)(2), (char *)"Main", 0);
        }
        pIVar4 = (this)->GetParentStateHandler();
        (pIVar4)->GoToPreviouslySetState();
      }
    }
  }
  return;
}

// 0x1db208 CState_MULoadSaveProfile::~CState_MULoadSaveProfile
CState_MULoadSaveProfile::~CState_MULoadSaveProfile() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  (this->m_piFlow).m_pPointer = nullptr;

  void_hamster__DeleteSingletonObjectVar_IMemoryUnitFlow_(ESingletonType_MULoadSaveProfileFlow);

  return;
}

// 0x1db268 CState_MULoadSaveProfile::OnLeaveState
void CState_MULoadSaveProfile::OnLeaveState() {
  IMemoryUnitFlow *pIVar1;
  
  pIVar1 = (this->m_piFlow).m_pPointer;
  (pIVar1)->Release();
  return;
}

