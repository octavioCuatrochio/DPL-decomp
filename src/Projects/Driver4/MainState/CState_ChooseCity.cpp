// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/MainState/CState_ChooseCity.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_ChooseCity.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d8d68 CState_ChooseCity::OnEnterState
void CState_ChooseCity::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CState_ChooseCity *pToCopy;
	// struct CState_ChooseCity *from;
	// struct CState_ChooseCity *p;
	((CLoadingScreen *)_7hamster_g_aSingletons[ESingletonType_LoadingScreen])->Deactivate();
	((CFrontendMusic *)_7hamster_g_aSingletons[ESingletonType_FrontendMusic])->Play();
	int moodInt = 1;
	unsigned char moodByte;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	renderer->SetMoodPrivate((ERendererMood)5, &moodInt);
	moodByte = 1;
	renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	renderer->SetMoodPrivate((ERendererMood)4, &moodByte);
	((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->ActivateMenu((EMenu)1);   // vtable slot 10
	this->m_activeMenu = (EMenu)1;
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
}

// 0x1d8e70 CState_ChooseCity::OnLeaveState
void CState_ChooseCity::OnLeaveState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CState_ChooseCity *pToCopy;
	// struct CState_ChooseCity *from;
	// struct CState_ChooseCity *p;
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->DeActivateMenu(this->m_activeMenu);   // vtable slot 11
}

// 0x1d8ee0 CState_ChooseCity::Step
void CState_ChooseCity::Step() {
  ((CMenuManager *)(_7hamster_g_aSingletons[ESingletonType_MenuManager]))->Step(this->m_activeMenu);
  ((CFrontendMusic *)(_7hamster_g_aSingletons[ESingletonType_FrontendMusic]))->Step();
  return;
}

// 0x1d8f28 CState_ChooseCity::EnterAttractMode
void CState_ChooseCity::EnterAttractMode() {
  return;
}

// 0x1d8f30 CState_ChooseCity::ProcessCommand
void CState_ChooseCity::ProcessCommand(char *unused0, char *szCommand) {
  return;
}

// 0x3a9320 CState_ChooseCity::CState_ChooseCity
CState_ChooseCity::CState_ChooseCity() {
	// vtable stores have no PC equivalent; m_attractMode's fields are not initialised on the PS2 either
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(&this->m_attractMode)});
}

// 0x3a9398 CState_ChooseCity::~CState_ChooseCity
CState_ChooseCity::~CState_ChooseCity() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
	// vtable stores and the __in_chrg delete have no PC equivalent. The UnregisterCommand(&m_attractMode) the PS2
	// does here is the inlined member destructor ~CAttractModeTimer, which C++ runs after this body.
	// empty in original (apart from the inlined member destructor)
}

