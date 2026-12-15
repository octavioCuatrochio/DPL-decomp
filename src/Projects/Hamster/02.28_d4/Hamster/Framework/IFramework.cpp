// STATUS: PORTED untested: 0x2bc840(PS2 crashes) 0x2bc9e0(PS2 crashes) 0x2bcb90(PS2 crashes) 0x2bd6b0(PS2 never returns). Tester gap: m_piHamsterInitialisationData garbage pointer remap on set_up/EnableLoopPause/DisableLoopPause (only that field differs) | untested 0x2bc840/0x2bc9e0/0x2bcb90/0x2bd6b0 asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Framework/IFramework.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Framework/IFramework.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bc748 IFramework::~IFramework
IFramework::~IFramework() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  IRendererHandler *pIVar1;
  
                    /* end of inlined section */

  void_hamster__DeleteSingletonObjectVar_IOSControl_(ESingletonType_OSControl);
  void_hamster__DeleteSingletonObjectVar_IStatusText_(ESingletonType_StatusText);
  void_hamster__DeleteSingletonObjectVar_IUserMenu_(EObjectType_UserMainMenu);
  void_hamster__DeleteSingletonObjectVar_IMouseControl_(EObjectType_MouseControl);
  (this->m_piHamsterInitialisationData).m_pPointer = (IInterface *)0x0;
  void_hamster__DeleteSingletonObjectVar_IInterface_(EObjectType_HamsterInitialisation);
  if ((this->m_piMainRenderer).m_pPointer != (IRenderer *)0x0) {
    pIVar1 = (this->m_piRendererHandler).m_pPointer;
    (pIVar1)->DeleteRenderer(this->m_piMainRenderer);
  }
  void_hamster__DeleteSingletonObjectVar_IUserCommandProxy_(EObjectType_UserCommandProxy);
  (this->m_piRendererHandler).m_pPointer = (IRendererHandler *)0x0;
  void_hamster__DeleteSingletonObjectVar_IRendererHandler_(EObjectType_RendererHandler);
  (this->m_piLoop).m_pPointer = (CLoop *)0x0;
  void_hamster__DeleteSingletonObjectVar_CLoop_(EObjectType_Loop);
  void_hamster__DeleteSingletonObjectVar_ITaskManager_(ESingletonType_TaskManager);
  hamster__DeleteCageObject(ECageType_Files);
  ((CFileSystemPS2 *)(_7hamster_g_aSingletons[2]))->Release();
  void_hamster__DeleteSingletonObjectVar_IFileSystem_(ESingletonType_FileSystem);

  return;
}

// 0x2bc840 IFramework::Initialise
bool IFramework::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// bool result;
	// creator_function_return_type p;
	ESingletonType userCommandProxyID = EObjectType_UserCommandProxy;
	_7hamster_g_aSingletons[EObjectType_UserCommandProxy] = hamster__CreateObject(userCommandProxyID);
	((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->Initialise();
	_7hamster_g_aSingletons[ESingletonType_FileSystem] = hamster__CreateObject(ESingletonType_FileSystem);
	IFileSystem *pFileSystem = (IFileSystem *)_7hamster_g_aSingletons[ESingletonType_FileSystem];
	char *szPath = ((ISystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig])->GetApplicationPath();
	pFileSystem->Initialise(szPath);
	hamster__CreateCageObject(ECageType_Files, 0x23);
	_7hamster_g_aSingletons[ESingletonType_TaskManager] = hamster__CreateObject(ESingletonType_TaskManager);
	((ISystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig])->ReadGameConfig();
	_7hamster_g_aSingletons[EObjectType_Loop] = hamster__CreateObject(EObjectType_Loop);
	this->m_piLoop.m_pPointer = (CLoop *)_7hamster_g_aSingletons[EObjectType_Loop];
	IRendererHandler *pHandler = (IRendererHandler *)hamster__CreateObject(EObjectType_RendererHandler);
	_7hamster_g_aSingletons[EObjectType_RendererHandler] = pHandler;
	this->m_piRendererHandler.m_pPointer = pHandler;
	pHandler->Initialise();
	CAutoPtr_IRenderer_int_ piRenderer = this->m_piRendererHandler.m_pPointer->CreateRenderer();
	this->m_bAllowPause = true;
	this->m_piMainRenderer.m_pPointer = piRenderer.m_pPointer;
	_7hamster_g_aSingletons[EObjectType_MouseControl] = hamster__CreateObject(EObjectType_MouseControl);
	((IMouseControl *)_7hamster_g_aSingletons[EObjectType_MouseControl])->Initialise();
	_7hamster_g_aSingletons[EObjectType_UserMainMenu] = hamster__CreateObject(EObjectType_UserMainMenu);
	((IUserMainMenu *)_7hamster_g_aSingletons[EObjectType_UserMainMenu])->Initialise();
	_7hamster_g_aSingletons[ESingletonType_StatusText] = hamster__CreateObject(ESingletonType_StatusText);
	((IStatusText *)_7hamster_g_aSingletons[ESingletonType_StatusText])->Initialise();
	_7hamster_g_aSingletons[ESingletonType_OSControl] = hamster__CreateObject(ESingletonType_OSControl);
	return piRenderer.m_pPointer != (IRenderer *)0x0;
}

// 0x2bc9e0 IFramework::Run
void IFramework::Run() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	IGame *pGame = (IGame *)hamster__CreateObject(ESingletonType_Game);
	_7hamster_g_aSingletons[ESingletonType_Game] = pGame;
	pGame->StartGame();
	this->Run_impl();
	pGame->EndGame();
	void_hamster__DeleteSingletonObjectVar_IGame_(ESingletonType_Game);
}

// 0x2bca58 framework_abort_detail::set_up
void framework_abort_detail__set_up(struct IFramework *pFramework) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IViewport_int_ piViewport;
	// struct IFramework *pToCopy;
	// struct IFramework *from;
	// struct IFramework *p;
	// struct IDrawToViewport *from;
	CAutoPtr_IDrawToViewport_int_ piDrawToViewport;
	piDrawToViewport.m_pPointer = static_cast<IDrawToViewport *>(pFramework);
	CAutoPtr_IViewport_int_ piViewport = ((IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer])->TheyThinkItsAllOver(piDrawToViewport);
	CPS2Viewport *pViewport = (CPS2Viewport *)piViewport.m_pPointer;
	pViewport->SetDrawInterface(piDrawToViewport);
	pViewport->SetViewportPosition(0.0f, 0.0f);
	pViewport->SetViewportSize(1.0f, 1.0f);
}

// 0x2bcad8 IFramework::Draw
void IFramework::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs fs;
	// uint128_t t2;
	// uint128_t t1;
	FontSpecs fs;
	AP_SET4(fs.colour.m_Vector, 1.0f, 1.0f, 0.7f, 1.0f);
	fs.fontType = 0;
	fs.textType = 0;
	fs.x = 0.15f;
	fs.y = 0.4f;
	fs.w = 0.7f;
	fs.xScale = 1.0f;
	fs.yScale = 1.0f;
	fs.spacing = 0.0f;
	fs.justify = EJustify_Centered;
	fs.flags = 0;
	((CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager])->DebugPrint(piViewport, fs, (UTF16 *)_22framework_abort_detail_string);
}

// 0x2bcb90 IFramework::Run_impl
void IFramework::Run_impl() {
	// locals in the PS2 build (incl. inlined callees):
	// struct time previous;
	// bool bQuit;
	// bool bPause;
	// bool bWasPaused;
	// struct difference diff;
	// struct time result;
	bool bQuit = false;
	bool bPause = false;
	uint32_t previous = AP_COP0_COUNT();
	bool bWasPaused = false;
	do {
		if (this->m_bAllowPause == false || bPause == false) {
			uint32_t now = AP_COP0_COUNT();
			int32_t delta = (int32_t)(now - previous);
			difference diff;
			diff.difference_ = (delta > 0x1c20000 || delta < 0) ? 0x1c20000 : delta;
			previous = now;
			this->m_piLoop.m_pPointer->DoLoopIteration(diff);
		}
		this->SystemProcessing(bQuit, bPause);
		bool bNewPause = false;
		if (bPause != false) {
			bNewPause = this->m_bAllowPause != false;
		}
		bPause = bNewPause;
		if (!bWasPaused) {
			if (bNewPause) {
				CAutoPtr_IUserCommand_int_ noObserver = {};
				((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"framework_pause", noObserver);
			}
		} else if (!bNewPause) {
			CAutoPtr_IUserCommand_int_ noObserver = {};
			((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"framework_unpause", noObserver);
		}
		bWasPaused = bNewPause;
	} while (bQuit == false);
}

// 0x2bd698 IFramework::EnableLoopPause
void IFramework::EnableLoopPause() {
  this->m_bAllowPause = true;
  return;
}

// 0x2bd6a8 IFramework::DisableLoopPause
void IFramework::DisableLoopPause() {
  this->m_bAllowPause = false;
  return;
}

// 0x2bd6b0 IFramework::Abort
void IFramework::Abort(UTF16 *epitaph) {
  _22framework_abort_detail_string = epitaph;
  framework_abort_detail__set_up(this);
  do {
    ((IRenderer *)(_7hamster_g_aSingletons[EObjectType_MainRenderer]))->DrawIfReady();
  } while( true );
}

