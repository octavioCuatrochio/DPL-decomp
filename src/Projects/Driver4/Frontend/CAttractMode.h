// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Frontend/CAttractMode.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Frontend/CAttractMode.h
#include <cstring>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a9460 CAttractModeTimer::~CAttractModeTimer
CAttractModeTimer::~CAttractModeTimer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAttractModeTimer *pToCopy;
	// struct CAttractModeTimer *from;
	// struct CAttractModeTimer *p;
	// struct IUserCommand *from;
	// int __in_chrg;
	// PS2: vtable pointer stores (CAttractModeTimer, then IInterface) have no PC equivalent;
	// `__in_chrg & 1 -> delete` is C++ delete's job.
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = static_cast<IUserCommand *>(this);
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->UnregisterCommand(userCommand); // vtable[4]
}

// 0x3a94d8 CAttractModeTimer::ProcessCommand
void CAttractModeTimer::ProcessCommand(char *unused0, char *szCommand) {
	// asm: the FIRST string argument ($5) is the command name compared
	if (strcmp(unused0, "reset_attractmode") == 0) {
		this->m_timer = 0;
	}
}

