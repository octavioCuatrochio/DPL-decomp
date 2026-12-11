// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Source/CDriver4.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Source/CDriver4.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bdb20 CDriver4::~CDriver4
CDriver4::~CDriver4() {
	// locals in the PS2 build (incl. inlined callees):
	// struct link_ITimeFrame_ri__chain__impl__DefaultGroupId_ &what;


  this->m_prev->m_next = this->m_next;
  this->m_next->m_prev = this->m_prev;
  this->m_prev = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;

  this->m_next = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
  return;
}

// 0x3bdb88 CDriver4::StartGame
void CDriver4::StartGame() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  hamster__CreateCageObject(ECageType_InputMaps,0x32);
  hamster__CreateCageObject(ECageType_HamsterInputMaps,10);
  hamster__CreateCageObject(ECageType_Movies,1);
  hamster__CreateCageObject(ECageType_MoviePlayer,1);
  hamster__CreateCageObject(ECageType_Subtitles,2);
  _7hamster_g_aSingletons[EStateType_Main] = hamster__CreateObject(EStateType_Main);
  ((CState_Main *)(_7hamster_g_aSingletons[EStateType_Main]))->OnEnterState();
  ((CLoop *)(_7hamster_g_aSingletons[EObjectType_Loop]))->AddTimeFrame((ITimeFrame *)this, 120.0f);
  return;
}

// 0x3bdc28 CDriver4::EndGame
void CDriver4::EndGame() {
  ((CState_Main *)(_7hamster_g_aSingletons[EStateType_Main]))->OnLeaveState();
  ((CLoop *)(_7hamster_g_aSingletons[EObjectType_Loop]))->RemoveTimeFrame((ITimeFrame *)this);
  void_hamster__DeleteSingletonObjectVar_IState_(EStateType_Main);
  hamster__DeleteCageObject(ECageType_Subtitles);
  hamster__DeleteCageObject(ECageType_MoviePlayer);
  hamster__DeleteCageObject(ECageType_Movies);
  hamster__DeleteCageObject(ECageType_HamsterInputMaps);
  hamster__DeleteCageObject(ECageType_InputMaps);
  return;
}

// 0x3bdcb0 CDriver4::Step
void CDriver4::Step() {
  ((CState_Main *)(_7hamster_g_aSingletons[EStateType_Main]))->Step();
  return;
}

// 0x3bdce0 CDriver4::TimeUpdate
void CDriver4::TimeUpdate(struct difference diff) {
  bool bVar1;
  long lVar2;
  
  lVar2 = ((CState_Main *)(_7hamster_g_aSingletons[EStateType_Main]))->GetCurrentState();
  bVar1 = false;
  if (lVar2 == 0x84) {
    lVar2 = ((CControllerStateTree *)(_7hamster_g_aSingletons[ESingletonType_ControllerStateTree]))->GetCurrentState();
    bVar1 = false;
    if (lVar2 == 0x8d) {
      lVar2 = ((CState_Game *)(_7hamster_g_aSingletons[EStateType_Game]))->GetCurrentState();
      bVar1 = false;
      if (lVar2 == 0x91) {
        lVar2 = ((CState_Spooling *)(_7hamster_g_aSingletons[EStateType_Spooling]))->GetCurrentState();
        bVar1 = false;
        if (lVar2 == 0x93) {
          lVar2 = ((CState_Main *)(_7hamster_g_aSingletons[EStateType_Main]))->CheckForStateChange();
          bVar1 = false;
          if (lVar2 == 0) {
            lVar2 = ((CControllerStateTree *)(_7hamster_g_aSingletons[ESingletonType_ControllerStateTree]))->CheckForStateChange();
            bVar1 = false;
            if (lVar2 == 0) {
              lVar2 = ((CState_Game *)(_7hamster_g_aSingletons[EStateType_Game]))->CheckForStateChange();
              bVar1 = false;
              if (lVar2 == 0) {
                lVar2 = ((CState_Spooling *)(_7hamster_g_aSingletons[EStateType_Spooling]))->CheckForStateChange();
                bVar1 = lVar2 == 0;
              }
            }
          }
        }
      }
    }
  }
  if (bVar1) {
    HackyTimeframeUpdater(diff);
  }
  return;
}

