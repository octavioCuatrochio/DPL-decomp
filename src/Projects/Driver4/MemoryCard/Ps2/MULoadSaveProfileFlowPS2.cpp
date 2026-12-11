// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x1dff20 0x1e03a8 0x1e1f78 (PS2 crashes on random input; reviewed vs asm)
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/MULoadSaveProfileFlowPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/MULoadSaveProfileFlowPS2.cpp
#include <cstdlib>
#include <cstring>
#include <strings.h>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// short names for this class's enums
#define ST(x) EState__403_9727__EState_##x
#define SC(x) EScreenID__403_9726__SCREEN_##x

// Inlined SetState / SetScreen (pasted by the PS2 compiler into ProcessCommand)
static void inlineSetScreen(CMULoadSaveProfileFlow *flow, EScreenID__403_9726 screen) {
	if (flow->m_currScreen != screen) {
		((CMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)4, flow->m_screenIDs[screen], 0); // vtable[24]
		flow->m_lastScreen = flow->m_currScreen;
		flow->m_currScreen = screen;
		flow->m_screenDelay = 0;
		if (screen == SC(LOADSAVEDELETE)) {
			flow->m_mode = EMode_None;
		}
	}
}

static void inlineSetState(CMULoadSaveProfileFlow *flow, EState__403_9727 state) {
	flow->m_lastState = flow->m_currState;
	flow->m_currState = state;
}

static void goTo(CMULoadSaveProfileFlow *flow, EState__403_9727 state, EScreenID__403_9726 screen) {
	inlineSetState(flow, state);
	inlineSetScreen(flow, screen);
}

// 0x1dff20 CMULoadSaveProfileFlow::Initialise
void CMULoadSaveProfileFlow::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *string;
	// unsigned int len;
	// struct CMULoadSaveProfileFlow *pToCopy;
	// struct CMULoadSaveProfileFlow *from;
	// struct CMULoadSaveProfileFlow *p;
	IMemoryUnitPS2 *mu = (IMemoryUnitPS2 *)_7hamster_g_aSingletons[0x21];
	this->m_piMU.m_pPointer = mu;
	mu->SetCopyProtection(false); // vtable[6]
	this->m_piMU.m_pPointer->Update();
	this->m_piMU.m_pPointer->ClearChanged();
	this->m_screenIDs[0] = MUDictionary[6];
	this->m_screenIDs[1] = MUDictionary[0x2f];
	this->m_screenIDs[2] = MUDictionary[0x31];
	this->m_screenIDs[3] = MUDictionary[9];
	this->m_screenIDs[4] = MUDictionary[0x2e];
	this->m_screenIDs[5] = MUDictionary[0x11];
	this->m_screenIDs[6] = MUDictionary[0x12];
	this->m_screenIDs[7] = MUDictionary[0x2d];
	this->m_screenIDs[8] = MUDictionary[0xe];
	this->m_screenIDs[9] = MUDictionary[10];
	this->m_screenIDs[10] = MUDictionary[0xf];
	this->m_screenIDs[0xb] = MUDictionary[0x10];
	this->m_screenIDs[0xc] = MUDictionary[0x10];
	this->m_screenIDs[0xd] = MUDictionary[0xc];
	this->m_screenIDs[0xe] = MUDictionary[0x14];
	this->m_screenIDs[0xf] = MUDictionary[0x14];
	this->m_screenIDs[0x10] = MUDictionary[0x14];
	this->m_screenIDs[0x11] = MUDictionary[0xd];
	this->m_screenIDs[0x12] = MUDictionary[0x15];
	this->m_screenIDs[0x13] = MUDictionary[0x15];
	this->m_screenIDs[0x14] = MUDictionary[0x15];
	this->m_screenIDs[0x15] = MUDictionary[0x13];
	this->m_screenIDs[0x16] = MUDictionary[0x13];
	this->m_screenIDs[0x17] = MUDictionary[0x13];
	this->m_screenIDs[0x18] = MUDictionary[0xb];
	this->m_screenIDs[0x19] = MUDictionary[7];
	this->m_screenIDs[0x1a] = MUDictionary[0];
	this->m_currScreen = (EScreenID__403_9726)~SC(CHECKING);
	this->m_lastScreen = (EScreenID__403_9726)~SC(CHECKING);
	((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->BackupCurrentSettings();
	this->m_sFileData[0].szFilename = (char *)"ProfileData";
	this->m_sFileData[0].pData = ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->GetProfileDataPointer(this->m_sFileData[0].uDataSize);
	this->m_sFileData[1].szFilename = (char *)"VEditData";
	this->m_sFileData[1].pData = ((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->GetVEditDataPointer(this->m_sFileData[1].uDataSize);
	this->m_pIconData = ((CMemoryCardIconPS2 *)_7hamster_g_aSingletons[0xbf])->GetProfileIcon(this->m_uIconSize);
	this->m_uSysSize = 0x3c4;
	this->m_uTRCSize = this->m_piMU.m_pPointer->GetBlockSize();
	this->m_requiredSpace = this->m_piMU.m_pPointer->CalcFileSize(this->m_sFileData[0].uDataSize);
	this->m_requiredSpace += this->m_piMU.m_pPointer->CalcFileSize(this->m_sFileData[1].uDataSize);
	this->m_requiredSpace += this->m_piMU.m_pPointer->CalcFileSize(this->m_uIconSize);
	this->m_requiredSpace += this->m_piMU.m_pPointer->CalcFileSize(this->m_uSysSize);
	this->m_requiredSpace += this->m_piMU.m_pPointer->CalcFileSize(this->m_uTRCSize);
	this->m_requiredSpace = this->m_piMU.m_pPointer->CalcSpaceRequired(5, this->m_requiredSpace);
	uint32 blockSize = this->m_piMU.m_pPointer->GetBlockSize();
	this->m_nFiles = 0;
	this->m_pageIndex = 0;
	this->m_mode = EMode_None;
	this->m_bInserted = false;
	this->m_bFormatted = false;
	this->m_freeSpace = 0;
	this->m_requiredSpace = this->m_requiredSpace / blockSize + 3; // divu
	UTF16 *string = ((CGenericStringManager *)_7hamster_g_aSingletons[0xa3])->GetString(EGenericTextID_MU, 0);
	this->m_utfDirectoryName = string;
	unsigned int len = 0;
	while (*string != 0) {
		string++;
		len++;
	}
	this->m_uTitleBreak = len;
	this->m_utfFileTitle[0] = 0;
	this->m_bDataWasLoaded = false;
	if (g_bNewGameRequestCreate) {
		((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->SetGameDefaults();
		this->m_utfFileTitle[0] = 0;
		this->m_mode = EMode_NewGame;
		this->m_cNameEntry.Initialise(this->m_utfFileTitle, 8);
	}
	this->SetState(ST(Check));
	this->SetScreen(SC(CHECKING));
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
}

// 0x1e02f8 CMULoadSaveProfileFlow::Release
void CMULoadSaveProfileFlow::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CMULoadSaveProfileFlow *pToCopy;
	// struct CMULoadSaveProfileFlow *from;
	// struct CMULoadSaveProfileFlow *p;
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	while (this->m_piMU.m_pPointer->IsBusy()) {
		this->m_piMU.m_pPointer->Update();
	}
	void *icon = this->m_pIconData;
	this->m_piMU.m_pPointer = nullptr;
	if (icon != nullptr) {
		((CMemoryCardIconPS2 *)_7hamster_g_aSingletons[0xbf])->ReleaseProfileIcon(icon);
		this->m_pIconData = nullptr;
	}
}

// 0x1e03a8 CMULoadSaveProfileFlow::Step
bool CMULoadSaveProfileFlow::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// int ret;
	// RI_HMUFILE handle;
	// struct MUEntry entry;
	// UTF16 *dest;
	// int result;
	// EState__403_9727 state;
	// EScreenID__403_9726 screen;
	struct MUEntry entry;
	RI_HMUFILE handle;
	CProfileSettings *profile;
	int result;
	this->m_piMU.m_pPointer->Update();
	if (!this->IsScreenLoaded()) {
		return true;
	}
	this->m_screenDelay = this->m_screenDelay + 1;
	if (this->m_currState != ST(NoController)) {
		if (this->m_piMU.m_pPointer->HasChanged()) {
			this->m_piMU.m_pPointer->ClearChanged();
			this->CleanupAfterError();
			switch ((unsigned int)this->m_currState) {
			case ST(Load):
			case ST(Loading):
				this->SetState(ST(Failed));
				this->SetScreen(SC(LOAD_FAILED));
				break;
			case ST(Save):
			case ST(Saving):
				this->SetState(ST(Failed));
				this->SetScreen(SC(SAVE_FAILED));
				break;
			case ST(Delete):
			case ST(Deleting):
				this->SetState(ST(Failed));
				this->SetScreen(SC(DELETE_FAILED));
				break;
			case ST(Format):
			case ST(Formatting):
				this->SetState(ST(Failed));
				this->SetScreen(SC(FORMAT_FAILED));
				break;
			case ST(Success):
			case ST(Failed):
			case ST(Corrupt):
			case ST(SetAutoSave):
			case ST(Exit):
				break;
			default:
				this->SetState(ST(Check));
				this->SetScreen(SC(CHECKING));
				break;
			}
		}
		if (((CGamepad *)_7hamster_g_aSingletons[0x20])->IsPressed(GAMEPAD1, BUTTON_NOCONTROLLER)) {
			int state = (int)this->m_currState; // signed compares (slti)
			if ((state >= 4 && state < 0x10) || (state >= 0x18 && state < 0x1b)) {
				this->SetState(ST(NoController));
				this->SetScreen(SC(NOCONTROLLER));
			}
		}
	}
	switch ((unsigned int)this->m_currState) {
	case ST(Check):
		if (this->m_piMU.m_pPointer->IsBusy()) {
			this->SetState(ST(Checking));
		}
		break;
	case ST(Checking):
		if (!this->m_piMU.m_pPointer->IsBusy()) {
			this->m_bInserted = this->m_piMU.m_pPointer->IsPresent();
			this->m_bFormatted = this->m_piMU.m_pPointer->IsFormatted();
			this->m_freeSpace = this->m_piMU.m_pPointer->GetBlocksFree();
			this->m_nFiles = 0;
			this->m_pageIndex = 0;
			if (this->m_bInserted && this->m_bFormatted) {
				handle = this->m_piMU.m_pPointer->FindFirstDirectory(entry);
				if (handle != -1) {
					while (true) {
						strcpy(CMemoryUnitBase::m_fileList[this->m_nFiles].szDirectoryName, entry.szDisplayname);
						unsigned short *dst = CMemoryUnitBase::m_fileList[this->m_nFiles].utfDisplayName;
						unsigned short *src = entry.utfDisplayname;
						while (*src != 0) {
							*dst++ = *src++;
						}
						*dst = 0;
						this->m_nFiles = this->m_nFiles + 1;
						if (this->m_nFiles == 100 || !this->m_piMU.m_pPointer->FindNextDirectory(handle, entry)) {
							break;
						}
					}
					this->m_piMU.m_pPointer->FindNextDirectoryClose(handle);
				}
			}
			this->SetState(ST(WaitAfterCheck));
		}
		break;
	case ST(WaitAfterCheck):
		if (this->m_screenDelay < 0x28) {
			break;
		}
		if (!this->m_bInserted) {
			this->SetState(ST(NoCard));
			this->SetScreen(SC(NOCARD));
		} else if (this->m_mode == EMode_NewGame) {
			this->SetState(ST(SelectFile));
			this->SetScreen(SC(SELECTFILE));
		} else {
			this->SetState(ST(LoadSaveDelete));
			this->SetScreen(SC(LOADSAVEDELETE));
		}
		break;
	case ST(Success):
		// jump table 0x43b9f0 (read from the ELF): entry 24 (Success) = 0x1e07e0; table 0x43b9b0 checked too
		if (this->m_mode == EMode_NewGame) {
			CAutoPtr_IUserCommand_int_ noCommand;
			noCommand.m_pPointer = nullptr;
			((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand(MUDictionary[0x32], noCommand); // vtable[5]
			this->SetState(ST(Exit));
		}
		break;
	case ST(Load):
		this->InitLoad(2, this->m_sFileData);
		this->SetState(ST(Loading));
		// fall through
	case ST(Loading):
		result = this->LoadData();
		if (result == 0) {
			if (this->m_screenDelay < 0x3c) {
				break;
			}
			if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->m_current.version == 0x10013) {
				this->SetState(ST(SetAutoSave));
				break;
			}
		} else if (result >= 0) {
			break;
		}
		profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		profile->RestoreBackupSettings();
		profile->RestoreBackupVEdit();
		this->SetState(ST(Failed));
		this->SetScreen(SC(LOAD_FAILED));
		break;
	case ST(Save):
		this->InitSave(2, this->m_sFileData);
		this->SetState(ST(Saving));
		// fall through
	case ST(Saving):
		result = this->SaveData();
		if (result == 0) {
			if (this->m_screenDelay >= 0x3c) {
				this->SetState(ST(SetAutoSave));
			}
		} else if (result < 0) {
			this->SetState(ST(Failed));
			this->SetScreen(SC(SAVE_FAILED));
		}
		break;
	case ST(Delete):
		this->InitDelete();
		this->SetState(ST(Deleting));
		// fall through
	case ST(Deleting):
		result = this->DeleteData();
		if (result == 0) {
			if (this->m_screenDelay >= 0x3c) {
				this->SetState(ST(Success));
				this->SetScreen(SC(DELETE_SUCCESS));
			}
		} else if (result < 0) {
			this->SetState(ST(Failed));
			this->SetScreen(SC(DELETE_FAILED));
		}
		break;
	case ST(Format):
		this->InitFormat();
		this->SetState(ST(Formatting));
		// fall through
	case ST(Formatting):
		result = this->Format();
		if (result == 0) {
			this->SetState(ST(Save));
			this->SetScreen(SC(SAVING));
		} else if (result < 0) {
			this->SetState(ST(Failed));
			this->SetScreen(SC(FORMAT_FAILED));
		}
		break;
	case ST(SetAutoSave):
		if (!this->m_piMU.m_pPointer->IsBusy()) {
			IMemoryUnitPS2 *mu = this->m_piMU.m_pPointer;
			EScreenID__403_9726 screen = (this->m_lastState == ST(Loading)) ? SC(LOAD_FAILED) : SC(SAVE_FAILED);
			EState__403_9727 newState = ST(Failed);
			handle = mu->FindFirstFile(entry);
			if (handle == -1) {
				profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
				profile->RestoreBackupSettings();
				profile->RestoreBackupVEdit();
			} else {
				do {
					if (strcmp(entry.szFilename, "ProfileData") == 0) {
						if (this->m_lastState == ST(Loading)) {
							garage_store__SeverModVehicleConnectionToProfile();
							profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
							profile->ApplyCurrentSettings();
							profile->ApplyCurrentVEdit();
						}
						((IAutoSave *)_7hamster_g_aSingletons[0xb9])->SetAutoSaveFile(this->m_szDirectory, &entry, this->m_utfFileTitle, this->m_uTitleBreak); // vtable[3]
						newState = ST(Success);
						screen = (this->m_lastState == ST(Loading)) ? SC(LOAD_SUCCESS) : SC(SAVE_SUCCESS);
						break;
					}
				} while (this->m_piMU.m_pPointer->FindNextFile(handle, entry));
				this->m_piMU.m_pPointer->FindNextFileClose(handle);
			}
			this->SetState(newState);
			this->SetScreen(screen);
		}
		break;
	case ST(Exit):
		return false;
	default:
		break;
	}
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->Step((EMenu)4); // vtable[3]
	return true;
}

// 0x1e0bf8 CMULoadSaveProfileFlow::ProcessCommand
void CMULoadSaveProfileFlow::ProcessCommand(char *unused0, char *szCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// EState__403_9727 state;
	// uint file;
	// UTF16 *dest;
	// UTF16 *src;
	// uint nFiles;
	// uint i;
	// UTF16 c2;
	// UTF16 c1;
	// The command compared is the FIRST string ($5, named unused0 in dpl.h).
	char *cmd = unused0;
	if (this->HandleButtonMessages(cmd)) {
		return;
	}
	switch ((unsigned int)this->m_currScreen) {
	case SC(NOCONTROLLER):
		if (strcmp(cmd, MUDictionary[8]) == 0) {
			EState__403_9727 lastState = this->m_lastState;
			EScreenID__403_9726 lastScreen = this->m_lastScreen;
			this->m_lastState = this->m_currState;
			this->m_currState = lastState;
			inlineSetScreen(this, lastScreen);
			return;
		}
		if (strcmp(cmd, MUDictionary[0x37]) == 0) {
			CGameMenuLink *link = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
			int territory = (int)((CSystemConfig *)_7hamster_g_aSingletons[8])->GetTerritory(); // vtable[19]
			int menuState;
			if (territory == 1) {
				menuState = 1;
			} else if (territory < 2) {
				menuState = 0;
			} else if (territory < 4) {
				menuState = 2;
			} else {
				menuState = 0;
			}
			link->SetState((EMenuState)menuState); // vtable[8]
		}
		return;
	case SC(NOCARD):
		if (strcmp(cmd, MUDictionary[0x23]) == 0 || strcmp(cmd, MUDictionary[0x22]) == 0) {
			inlineSetState(this, ST(Exit));
		}
		return;
	case SC(NOFILES):
		if (strcmp(cmd, MUDictionary[0x23]) == 0 || strcmp(cmd, MUDictionary[0x22]) == 0) {
			goTo(this, ST(LoadSaveDelete), SC(LOADSAVEDELETE));
		}
		return;
	case SC(NOSPACE):
		if (strcmp(cmd, MUDictionary[0x23]) == 0 || strcmp(cmd, MUDictionary[0x22]) == 0) {
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		}
		return;
	case SC(LOADSAVEDELETE):
		if (strcmp(cmd, MUDictionary[0x26]) == 0) {
			if (this->m_nFiles == 0) {
				goTo(this, ST(NoFiles), SC(NOFILES));
				return;
			}
			this->m_mode = EMode_Load;
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		} else if (strcmp(cmd, MUDictionary[0x2b]) == 0) {
			this->m_mode = EMode_Save;
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		} else if (strcmp(cmd, MUDictionary[0x24]) == 0) {
			if (this->m_nFiles == 0) {
				goTo(this, ST(NoFiles), SC(NOFILES));
				return;
			}
			this->m_mode = EMode_Delete;
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		} else if (strcmp(cmd, MUDictionary[0x25]) == 0) {
			inlineSetState(this, ST(Exit));
		}
		return;
	case SC(SELECTFILE):
		if (strncmp(cmd, MUDictionary[0x39], 7) == 0) {
			uint32 index = (this->m_pageIndex + atoi(cmd + 7)) - 1;
			switch ((unsigned int)this->m_mode) {
			case EMode_Load: {
				if (this->m_nFiles <= index) {
					return;
				}
				struct SEntry &file = CMemoryUnitBase::m_fileList[index];
				this->SetActiveFile(file.szDirectoryName, file.utfDisplayName);
				unsigned short *dst = this->m_utfFileTitle;
				unsigned short *src = file.utfDisplayName;
				while (*src != 0) {
					*dst++ = *src++;
				}
				*dst = 0;
				goTo(this, ST(Load_YesNo), SC(LOAD_YESNO));
				return;
			}
			case EMode_Save:
			case EMode_NewGame:
				if (index < this->m_nFiles) {
					struct SEntry &file = CMemoryUnitBase::m_fileList[index];
					this->SetActiveFile(file.szDirectoryName, file.utfDisplayName);
					goTo(this, ST(Overwrite_YesNo), SC(OVERWRITE_YESNO));
				} else if (this->m_freeSpace < this->m_requiredSpace) {
					goTo(this, ST(NoSpace), SC(NOSPACE));
				} else {
					this->m_utfFileTitle[0] = 0;
					this->m_cNameEntry.Initialise(this->m_utfFileTitle, 8);
					goTo(this, ST(EnterName), SC(ENTERNAME));
				}
				return;
			case EMode_Delete:
				if (this->m_nFiles <= index) {
					return;
				}
				this->SetActiveFile(CMemoryUnitBase::m_fileList[index].szDirectoryName, CMemoryUnitBase::m_fileList[index].utfDisplayName);
				goTo(this, ST(Delete_YesNo), SC(DELETE_YESNO));
				return;
			default:
				return;
			}
		}
		if (strcmp(cmd, MUDictionary[0x22]) == 0) {
			if (this->m_mode == EMode_NewGame) {
				inlineSetState(this, ST(Exit));
				return;
			}
			if (this->m_pageIndex != 0 && this->m_nFiles - this->m_pageIndex < 10) {
				this->m_pageIndex = this->m_pageIndex - 1;
			}
			goTo(this, ST(LoadSaveDelete), SC(LOADSAVEDELETE));
			return;
		}
		if (strcmp(cmd, MUDictionary[0x2a]) == 0) {
			if (this->m_pageIndex == 0) {
				return;
			}
			this->m_pageIndex = this->m_pageIndex - 1;
		} else if (strcmp(cmd, MUDictionary[0x29]) == 0) {
			uint32 nEntries = this->m_nFiles;
			if ((this->m_mode == EMode_Save || this->m_mode == EMode_NewGame) && nEntries < 100) {
				nEntries = nEntries + 1; // the "new file" slot
			}
			if (nEntries <= this->m_pageIndex + 10) {
				return;
			}
			this->m_pageIndex = this->m_pageIndex + 1;
		} else {
			return;
		}
		((CMenuSound *)_7hamster_g_aSingletons[0x52])->PlaySample((EMenuSample)0, false); // vtable[3]
		return;
	case SC(ENTERNAME):
		if (strcmp(cmd, MUDictionary[5]) == 0) {
			this->m_cNameEntry.AddCharacter(0x20);
			return;
		}
		if (strcmp(cmd, MUDictionary[4]) == 0) {
			this->m_cNameEntry.DeleteCharacter();
			return;
		}
		if (strcmp(cmd, MUDictionary[3]) != 0) {
			if (strncmp(cmd, MUDictionary[0x3d], 5) == 0) {
				this->m_cNameEntry.AddCharacter((UTF16)(short)(signed char)cmd[5]);
			} else if (strcmp(cmd, MUDictionary[0x22]) == 0) {
				goTo(this, ST(SelectFile), SC(SELECTFILE));
			}
			return;
		}
		if (!this->m_cNameEntry.Accept()) {
			goTo(this, ST(InvalidName), SC(INVALIDNAME));
			return;
		}
		this->SetActiveFilePrefix((char *)"", this->m_utfFileTitle);
		for (uint32 i = 0; i < this->m_nFiles; i++) {
			// inlined case-insensitive UTF16 compare (a-z folded to upper case)
			unsigned short *a = CMemoryUnitBase::m_fileList[i].utfDisplayName;
			unsigned short *b = this->m_utfFileTitle;
			int cmp;
			while (true) {
				unsigned int ca = *a++;
				unsigned int cb = *b++;
				if (ca == 0) {
					cmp = (cb == 0) ? 0 : -1;
					break;
				}
				if (cb == 0) {
					cmp = -1;
					break;
				}
				if (ca - 0x61 < 0x1a) {
					ca = (ca - 0x20) & 0xffff;
				}
				if (cb - 0x61 < 0x1a) {
					cb = (cb - 0x20) & 0xffff;
				}
				if (ca != cb) {
					cmp = 1;
					break;
				}
			}
			if (cmp == 0) {
				goTo(this, ST(FileExists), SC(FILEEXISTS));
				return;
			}
		}
		if (!this->m_bFormatted) {
			goTo(this, ST(Format_YesNo), SC(FORMAT_YESNO));
		} else {
			goTo(this, ST(Save), SC(SAVING));
		}
		return;
	case SC(INVALIDNAME):
	case SC(FILEEXISTS):
		if (strcmp(cmd, MUDictionary[0x22]) == 0 || strcmp(cmd, MUDictionary[0x23]) == 0) {
			goTo(this, ST(EnterName), SC(ENTERNAME));
		} else if (strcmp(cmd, MUDictionary[0x28]) == 0) {
			goTo(this, ST(Save), SC(SAVING));
		}
		return;
	case SC(LOAD_YESNO):
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, ST(Load), SC(LOADING));
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		}
		return;
	case SC(OVERWRITE_YESNO):
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, ST(Save), SC(SAVING));
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		}
		return;
	case SC(DELETE_YESNO):
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, ST(Delete), SC(DELETING));
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		}
		return;
	case SC(FORMAT_YESNO):
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, ST(Format), SC(FORMATTING));
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, ST(SelectFile), SC(SELECTFILE));
		}
		return;
	case SC(LOAD_SUCCESS):
		if (strcmp(cmd, MUDictionary[0x23]) == 0) {
			this->m_bDataWasLoaded = true;
			inlineSetState(this, ST(Exit));
		}
		return;
	case SC(SAVE_SUCCESS):
	case SC(DELETE_SUCCESS):
	case SC(LOAD_FAILED):
	case SC(SAVE_FAILED):
	case SC(DELETE_FAILED):
	case SC(FORMAT_FAILED):
	case SC(CORRUPT):
		if (strcmp(cmd, MUDictionary[0x23]) == 0) {
			goTo(this, ST(Check), SC(CHECKING));
		}
		return;
	default:
		return;
	}
}

// 0x1e19f8 CMULoadSaveProfileFlow::HandleButtonMessages
bool CMULoadSaveProfileFlow::HandleButtonMessages(char *szCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// uint file;
	// uint nFiles;
	// Feeds menu button states / values to the menu link; always returns false.
	CGameMenuLink *link = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	unsigned int mode = (unsigned int)this->m_mode;
	bool saving = (mode == EMode_Save || mode == EMode_NewGame);
	if (strcmp(szCommand, MUDictionary[0x16]) == 0) {
		link->SetState((EMenuState)0);
	} else if (strcmp(szCommand, MUDictionary[0x1b]) == 0) {
		link->SetState((EMenuState)2);
	} else if (strcmp(szCommand, MUDictionary[0x1d]) == 0) {
		if (this->m_currScreen == SC(NOCARD)) {
			link->SetState((EMenuState)1);
		} else if (mode == EMode_None || mode == EMode_Load) {
			link->SetState((EMenuState)0);
		} else if (saving) {
			link->SetState((EMenuState)1);
		} else if (mode == EMode_Delete) {
			link->SetState((EMenuState)2);
		}
	} else if (strncmp(szCommand, MUDictionary[0x3a], 10) == 0) {
		uint32 index = (this->m_pageIndex + atoi(szCommand + 10)) - 1;
		if (index < this->m_nFiles) {
			link->SetText(CMemoryUnitBase::m_fileList[index].utfDisplayName); // vtable[9]
		}
	} else if (strcmp(szCommand, MUDictionary[0x41]) == 0) {
		link->SetState((EMenuState)(mode == EMode_Save ? 0 : 2));
	} else if (strcmp(szCommand, MUDictionary[0x1e]) == 0) {
		link->SetValue((int32)this->m_freeSpace);
	} else if (strcmp(szCommand, MUDictionary[0x21]) == 0) {
		link->SetValue((int32)this->m_requiredSpace);
	} else if (strcmp(szCommand, MUDictionary[0x1f]) == 0) {
		link->SetValue((int32)this->m_freeSpace, (int32)this->m_requiredSpace);
	} else if (strcmp(szCommand, MUDictionary[0x20]) == 0) {
		link->SetValue((int32)(this->m_requiredSpace - this->m_freeSpace));
	} else if (strncmp(szCommand, MUDictionary[0x3b], 0xb) == 0) {
		uint32 nEntries = this->m_nFiles;
		uint32 index = (this->m_pageIndex + atoi(szCommand + 0xb)) - 1;
		if (saving) {
			if (nEntries < 100) {
				nEntries = nEntries + 1;
			}
		} else if (mode != EMode_None && mode != EMode_Load && mode != EMode_Delete) {
			return false;
		}
		if (index >= nEntries) {
			link->SetState((EMenuState)2);
		}
	} else if (strcmp(szCommand, MUDictionary[0x18]) == 0) {
		if (mode == EMode_Load) {
			link->SetState((EMenuState)0);
		}
	} else if (strcmp(szCommand, MUDictionary[0x1c]) == 0) {
		if (g_bMissionFailed) {
			link->SetState((EMenuState)2);
		} else if (saving) {
			link->SetState((EMenuState)0);
		}
	} else if (strcmp(szCommand, MUDictionary[0x17]) == 0) {
		if (g_bMissionFailed) {
			link->SetState((EMenuState)2);
		} else if (mode == EMode_Delete) {
			link->SetState((EMenuState)0);
		}
	} else if (strcmp(szCommand, MUDictionary[0x1a]) == 0) {
		link->SetState((EMenuState)(this->m_pageIndex != 0 ? 0 : 2));
	} else if (strcmp(szCommand, MUDictionary[0x19]) == 0) {
		uint32 nEntries = this->m_nFiles;
		if (saving && nEntries < 100) {
			nEntries = nEntries + 1;
		}
		link->SetState((EMenuState)(this->m_pageIndex + 10 < nEntries ? 0 : 2));
	} else if (strcmp(szCommand, MUDictionary[0x3e]) == 0) {
		link->SetValue((int32)0);
	} else if (strcmp(szCommand, MUDictionary[0x38]) == 0) {
		link->SetText(this->m_utfFileTitle);
	} else if (strncasecmp(MUDictionary[0x3c], szCommand, 6) == 0) {
		((CMenuMovie *)_7hamster_g_aSingletons[0x53])->SetActiveMovie(szCommand + 6); // vtable[5]
	}
	return false;
}

// 0x1e1f68 CMULoadSaveProfileFlow::SetState
void CMULoadSaveProfileFlow::SetState(EState__403_9727 state) {
  EState__403_9727 currState;
  
                    /* end of inlined section */
  currState = this->m_currState;
  this->m_currState = state;
  this->m_lastState = currState;
  return;
}

// 0x1e1f78 CMULoadSaveProfileFlow::SetScreen
void CMULoadSaveProfileFlow::SetScreen(EScreenID__403_9726 screen) {
  EScreenID__403_9726 EVar1;
  
  if (this->m_currScreen != screen) {
    ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->SetScreen((EMenu)(4), this->m_screenIDs[screen], 0);
    EVar1 = this->m_currScreen;
    this->m_currScreen = screen;
    this->m_lastScreen = EVar1;
    this->m_screenDelay = 0;
    if (screen == SCREEN_LOADSAVEDELETE) {
      this->m_mode = EMode_None;
    }
  }
  return;
}

// 0x1e1ff8 CMULoadSaveProfileFlow::IsScreenLoaded
bool CMULoadSaveProfileFlow::IsScreenLoaded() {
  uint8_t uVar1;
  
  if (_7hamster_g_aSingletons[ESingletonType_Simulation] == 0) {
    uVar1 = 1;
  }
  else {
    uVar1 = ((CMenuScreenLoader *)(_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader]))->IsMaterialsLoaded(this->m_screenIDs[this->m_currScreen]);
  }
  return (bool)uVar1;
}

