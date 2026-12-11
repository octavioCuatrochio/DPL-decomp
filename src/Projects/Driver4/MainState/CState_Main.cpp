// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/MainState/CState_Main.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_Main.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1da328 CState_Main::OnEnterState
void CState_Main::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  int32 iVar1;
  active *paVar2;
  
  VEHICLE_SELECTION_HACK__AllocateVehicleSelectionHackTable();
  ((CLevelList *)(&gs_LevelList))->CLevelList::Initialise();
  (this)->AddState(EStateType_Controller);
  (this)->AddState(EStateType_Movie);
  ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(2));
  _7hamster_g_aSingletons[10] = hamster__CreateObject(ESingletonType_FontManager);
  _7hamster_g_aSingletons[0xb] = hamster__CreateObject(ESingletonType_TextManager);
  _7hamster_g_aSingletons[0x20] = hamster__CreateObject(ESingletonType_Gamepad);
  ((CGamepad *)(_7hamster_g_aSingletons[0x20]))->CGamepad::Initialise();
  _7hamster_g_aSingletons[0x21] = hamster__CreateObject(ESingletonType_MemoryUnit);
  ((CMemoryUnitPS2 *)(_7hamster_g_aSingletons[0x21]))->Initialise((EMemoryUnitMode)(1));
  _7hamster_g_aSingletons[0xb9] = hamster__CreateObject(ESingletonType_AutoSave);
  _7hamster_g_aSingletons[0xbe] = hamster__CreateObject(ESingletonType_AutoSaveHandler);
  _7hamster_g_aSingletons[0x7f] = hamster__CreateObject(ESingletonType_GenericViewport);
  _7hamster_g_aSingletons[0x1b] = hamster__CreateObject(ESingletonType_SoundSystem);
  _7hamster_g_aSingletons[0x1d] = hamster__CreateObject(ESingletonType_MusicSystem);
  _7hamster_g_aSingletons[0xa1] = hamster__CreateObject(ESingletonType_ProfileSettings);
  ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::Initialise();
  CLifeProgression::CreateProgressionObject();
  _7hamster_g_aSingletons[0x76] = hamster__CreateObject(ESingletonType_InputManager_Frontend);
  ((FrontendInputManager *)(_7hamster_g_aSingletons[0x76]))->FrontendInputManager::Initialise();
  _7hamster_g_aSingletons[0x4e] = hamster__CreateObject(ESingletonType_InitialisationData);
  ((CInitialisationData *)(_7hamster_g_aSingletons[0x4e]))->Initialise();
  _7hamster_g_aSingletons[0x4f] = hamster__CreateObject(ESingletonType_MenuManager);
  _7hamster_g_aSingletons[0x50] = hamster__CreateObject(ESingletonType_MenuScreenLoader);
  _7hamster_g_aSingletons[0x52] = hamster__CreateObject(ESingletonType_MenuSound);
  _7hamster_g_aSingletons[0xc0] = hamster__CreateObject(ESingletonType_DebugOptions);
  _7hamster_g_aSingletons[0x51] = hamster__CreateObject(ESingletonType_GameMenuLink);
  ((CGameMenuLink *)(_7hamster_g_aSingletons[0x51]))->Initialise();
  iVar1 = ((CLevelList *)(&gs_LevelList))->CLevelList::GetForcedLevel();
  if (iVar1 != -1) {
    _7hamster_g_aSingletons[0x87] = hamster__CreateObject(EStateType_LoadEssentials);
    ((CState_LoadEssentials *)(_7hamster_g_aSingletons[0x87]))->OnEnterState();
    void_hamster__DeleteSingletonObjectVar_IState_(EStateType_LoadEssentials);
  }
  _7hamster_g_aSingletons[0x9c] = hamster__CreateObject(ESingletonType_ControllerStateTree);
  this->m_bIAmDone = true;
  paVar2 = &ri__singleton_shutdown_detail__active___get();
  paVar2->b = false;
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->CStateHandlerImpl_detail__impl::OnEnterState();
  return;
}

// 0x1da550 CState_Main::OnLeaveState
void CState_Main::OnLeaveState() {
  active *paVar1;
  
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->CStateHandlerImpl_detail__impl::OnLeaveState();
  paVar1 = &ri__singleton_shutdown_detail__active___get();
  paVar1->b = true;
  ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(3));
  void_hamster__DeleteSingletonObjectVar_IState_(ESingletonType_ControllerStateTree);
  void_hamster__DeleteSingletonObjectVar_IGameMenuLink_(ESingletonType_GameMenuLink);
  void_hamster__DeleteSingletonObjectVar_CDebugOptions_(ESingletonType_DebugOptions);
  void_hamster__DeleteSingletonObjectVar_IMenuSound_(ESingletonType_MenuSound);
  void_hamster__DeleteSingletonObjectVar_IMenuScreenLoader_(ESingletonType_MenuScreenLoader);
  void_hamster__DeleteSingletonObjectVar_IMenuManager_(ESingletonType_MenuManager);
  void_hamster__DeleteSingletonObjectVar_ITask_(ESingletonType_GlobalTextures);
  void_hamster__DeleteSingletonObjectVar_ITask_(ESingletonType_RendererTextures);
  void_hamster__DeleteSingletonObjectVar_IInitialisationData_(ESingletonType_InitialisationData);
  void_hamster__DeleteSingletonObjectVar_IInputManager_detail_(ESingletonType_InputManager_Frontend);
  CLifeProgression::DeleteProgressionObject();
  ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::Release();
  void_hamster__DeleteSingletonObjectVar_CProfileSettings_(ESingletonType_ProfileSettings);
  void_hamster__DeleteSingletonObjectVar_CMusicSystem_(ESingletonType_MusicSystem);
  ((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->CSoundSystem::Release();
  void_hamster__DeleteSingletonObjectVar_CSoundSystem_(ESingletonType_SoundSystem);
  void_hamster__DeleteSingletonObjectVar_CLoadingScreen_(ESingletonType_LoadingScreen);
  void_hamster__DeleteSingletonObjectVar_IGenericViewport_(ESingletonType_GenericViewport);
  void_hamster__DeleteSingletonObjectVar_CAutoSaveHandler_(ESingletonType_AutoSaveHandler);
  void_hamster__DeleteSingletonObjectVar_IAutoSave_(ESingletonType_AutoSave);
  ((CMemoryUnitPS2 *)(_7hamster_g_aSingletons[0x21]))->Release();
  void_hamster__DeleteSingletonObjectVar_IMemoryUnit_(ESingletonType_MemoryUnit);
  void_hamster__DeleteSingletonObjectVar_CGamepad_(ESingletonType_Gamepad);
  void_hamster__DeleteSingletonObjectVar_CGenericStringManager_(ESingletonType_GenericStringManager);
  ((CFontManager *)(_7hamster_g_aSingletons[10]))->Release();
  void_hamster__DeleteSingletonObjectVar_ITextManager_(ESingletonType_TextManager);
  void_hamster__DeleteSingletonObjectVar_IFontManager_(ESingletonType_FontManager);
  (this)->RemoveState(EStateType_Movie);
  (this)->RemoveState(EStateType_Controller);
  VEHICLE_SELECTION_HACK__FreeVehicleSelectionHackTable();
  return;
}

// 0x1da6e0 CState_Main::Step
void CState_Main::Step() {
  char cVar1;
  bool bVar2;
  int32 namedOptionValueI32;
  GameCamera *pGVar4;
  float fVar5;
  
  ((CGamepad *)(_7hamster_g_aSingletons[ESingletonType_Gamepad]))->Update();
  ((CAutoSaveHandler *)(_7hamster_g_aSingletons[ESingletonType_AutoSaveHandler]))->Step();
  ((CDebugOptions *)(_7hamster_g_aSingletons[ESingletonType_DebugOptions]))->Step();
  namedOptionValueI32 = ((CDebugOptions *)(_7hamster_g_aSingletons[ESingletonType_DebugOptions]))->GetNamedOptionValueI32((char *)"PAD2 R3 toggles simulation");
  if ((((namedOptionValueI32 != 0) && (_7hamster_g_aSingletons[EStateType_GameRunning] != 0)) && (fVar5 = speed__GetMasterSpeedMultiplier(), fVar5 == 0.0f)) && (pGVar4 = GameCamera::GetInstance(), pGVar4 != nullptr)) {
    pGVar4 = GameCamera::GetInstance();
    pGVar4->Step();
  }
  ((InputManager *)(((InputManager *)&((FrontendInputManager *)(_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend]))->m_manager)))->InputManager::Step();
  ((CTaskManager *)(_7hamster_g_aSingletons[ESingletonType_TaskManager]))->Step();
  do {
    bVar2 = (bool)((CTaskManager *)(_7hamster_g_aSingletons[ESingletonType_TaskManager]))->AreYouDoneYet();
    this->m_bIAmDone = bVar2;
    if (bVar2 == false) {
      cVar1 = this->m_bIAmDone;
      goto LAB_001da7ec;
    }
    bVar2 = ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->CheckForStateChange();
  } while (bVar2);
  cVar1 = this->m_bIAmDone;
LAB_001da7ec:
  if (cVar1 != '\0') {
    ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->Step();
  }
  return;
}

// 0x3a98f0 CState_Main::~CState_Main
CState_Main::~CState_Main() {

  return;
}

