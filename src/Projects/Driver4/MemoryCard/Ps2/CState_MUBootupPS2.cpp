// STATUS: PORTED untested: 0x1dbe90(ctor: PS2 CreateObject(MUBootupFlow) never returns in the emulator; reviewed twice vs asm: singleton[0xbb] = CreateObject(0xbb), m_piFlow = it, m_bNoController = false)
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/CState_MUBootupPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/CState_MUBootupPS2.cpp
#include <cstring>
#include <cstdlib>
#include <strings.h>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1dbe90 CState_MUBootup::CState_MUBootup
CState_MUBootup::CState_MUBootup() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;


  _7hamster_g_aSingletons[0xbb] = hamster__CreateObject(ESingletonType_MUBootupFlow);
  (this->m_piFlow).m_pPointer = (struct IMemoryUnitFlow *)(_7hamster_g_aSingletons[0xbb]);
  this->m_bNoController = false;
}

// 0x1dbee8 CState_MUBootup::OnLeaveState
void CState_MUBootup::OnLeaveState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CState_MUBootup *pToCopy;
	// struct CState_MUBootup *from;
	// struct CState_MUBootup *p;
	// uint32 t;
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = static_cast<IUserCommand *>(this); // null-safe base adjust, as on the PS2
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->UnregisterCommand(userCommand); // vtable[4]
	// seed rand() from the time spent in this state (COP0 Count cycles -> seconds * 12345)
	int elapsed = (int)(AP_COP0_COUNT() - (uint32)(this->m_timeOnEntry).time_);
	float seed = (float)elapsed * 3.390842e-09f /* 0x31690453 */ * 12345.0f;
	srand((int)seed); // cvt.w.s: truncation toward zero
}

// 0x1dbf78 CState_MUBootup::Step
void CState_MUBootup::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	CMenuManager *menuManager;
	switch ((unsigned int)this->m_state) {
	case EState_LoadMenus: {
		void *menuMovie = hamster__CreateObject(ESingletonType_MenuMovie);
		_7hamster_g_aSingletons[0x53] = menuMovie;
		((CMenuMovie *)menuMovie)->Initialise(); // vtable[2]
		this->m_state = EState_LoadingMenus;
		break;
	}
	case EState_LoadingMenus:
		((CMenuManager *)_7hamster_g_aSingletons[0x4f])->ActivateMenu((EMenu)3); // vtable[10]
		if (this->HowManyTextLanguagesSupported() == 1) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)3, "ASWarn", 0); // vtable[24]
		}
		this->m_state = EState_BootupMenu;
		// fall through
	case EState_BootupMenu:
		((CMenuMovie *)_7hamster_g_aSingletons[0x53])->Step(); // vtable[4]
		if (!this->m_bNoController &&
		    ((CGamepad *)_7hamster_g_aSingletons[0x20])->IsPressed(GAMEPAD1, BUTTON_NOCONTROLLER) &&
		    ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->m_iProgressiveCount < 1) {
			menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
			strcpy(this->m_strPrevScr, menuManager->GetScreenTag((EMenu)3)); // vtable[16]
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)3, "NoContr", 0);
			this->m_bNoController = true;
		}
		((CMenuManager *)_7hamster_g_aSingletons[0x4f])->Step((EMenu)3); // vtable[3]
		break;
	case EState_MemCardGUI: {
		if (this->m_piFlow.m_pPointer->Step()) {
			return;
		}
		this->m_piFlow.m_pPointer->Release();
		CTaskManager *taskManager = (CTaskManager *)_7hamster_g_aSingletons[9];
		void *releaser = hamster__CreateObject(EFactoryType_MenuMovieReleaser);
		hamster__GetFactoryName(EFactoryType_MenuMovieReleaser);
		CAutoPtr_ITask_int_ task;
		task.m_pPointer = (ITask *)releaser;
		taskManager->AddTask_Adopt(task); // vtable[4]
		this->m_state = EState__400_11321__EState_Exit;
	}
		// fall through
	case EState__400_11321__EState_Exit:
		if (((CMenuManager *)_7hamster_g_aSingletons[0x4f])->AreYouDoneYet()) { // vtable[4]
			this->GetParentStateHandler()->SetNextState(EStateType_Intro); // vtable[2], handler vtable[11]
		}
		break;
	default: // jump table bound 5
		break;
	}
}

// 0x1dc218 CState_MUBootup::ProcessCommand
void CState_MUBootup::ProcessCommand(char *unused0, char *szCommand) {
	// asm: the command name is the FIRST string argument ($5)
	char *command = unused0;
	if (this->m_state == EState_BootupMenu) {
		if (strcmp(command, "bu_continue") == 0) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->DeActivateMenu((EMenu)3); // vtable[11]
			this->m_piFlow.m_pPointer->Initialise();
			this->m_state = EState_MemCardGUI;
		} else if (strcmp(command, "ctrl_insert") == 0) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)3, this->m_strPrevScr, 0); // vtable[24]
			this->m_bNoController = false;
		} else if (strcmp(command, "stat_territory") == 0) {
			IGameMenuLink_Actions *menuLink = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
			ETerritory territory = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetTerritory(); // vtable[19]
			if (territory == 1) {
				menuLink->SetState((EMenuState)1); // vtable[8]
			} else if ((int)territory >= 2 && (int)territory < 4) {
				menuLink->SetState((EMenuState)2);
			} else {
				menuLink->SetState((EMenuState)0);
			}
		}
	}
	if (strncasecmp("Movie=", command, 6) == 0) {
		((CMenuMovie *)_7hamster_g_aSingletons[0x53])->SetActiveMovie(command + 6); // vtable[5]
	}
}

// 0x1dc3f8 CState_MUBootup::~CState_MUBootup
CState_MUBootup::~CState_MUBootup() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  (this->m_piFlow).m_pPointer = nullptr;

  void_hamster__DeleteSingletonObjectVar_IMemoryUnitFlow_(ESingletonType_MUBootupFlow);

  return;
}

// 0x1dc468 CState_MUBootup::OnEnterState
void CState_MUBootup::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 t;
	// struct CState_MUBootup *pToCopy;
	// struct CState_MUBootup *from;
	// struct CState_MUBootup *p;
	(this->m_timeOnEntry).time_ = AP_COP0_COUNT();
	this->m_state = EState_LoadMenus;
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = static_cast<IUserCommand *>(this);
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->RegisterCommand(userCommand); // vtable[3]
}

// 0x1dc4b0 CState_MUBootup::HowManyTextLanguagesSupported
uint32 CState_MUBootup::HowManyTextLanguagesSupported() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 nCount;
	// int i;
	uint32 count = 0;
	for (int language = 0; language < 0xe; language++) {
		if (((CSystemConfig *)(_7hamster_g_aSingletons[8]))->IsTextLanguageSupported((ELanguage)language)) {
			count++;
		}
	}
	return count;
}

