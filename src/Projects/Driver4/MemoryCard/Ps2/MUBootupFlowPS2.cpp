// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x1ddae0 0x1ddec8 0x1ddf98 (PS2 crashes on random input; reviewed vs asm)
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/MUBootupFlowPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/MUBootupFlowPS2.cpp
#include <cstring>
#include <cstdlib>
#include <strings.h>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Inlined CMUBootupFlow::SetState (the PS2 compiler pasted it into ProcessCommand / HandleButtonMessages)
static void inlineSetState(CMUBootupFlow *flow, EState state) {
	flow->m_lastState = flow->m_currState;
	flow->m_currState = state;
}

// Inlined CMUBootupFlow::SetScreen
static void inlineSetScreen(CMUBootupFlow *flow, EScreenID screen) {
	if (flow->m_currScreen != screen) {
		((CMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)4, flow->m_screenIDs[screen], 0); // vtable[24]
		flow->m_lastScreen = flow->m_currScreen;
		flow->m_currScreen = screen;
		flow->m_screenDelay = 0;
		if (screen == SCREEN_LOADSAVEDELETE) {
			flow->m_mode = EMode__402_9728__EMode_None;
		}
	}
}

static void goTo(CMUBootupFlow *flow, EState state, EScreenID screen) {
	inlineSetState(flow, state);
	inlineSetScreen(flow, screen);
}

// 0x1ddae0 CMUBootupFlow::Initialise
void CMUBootupFlow::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *string;
	// unsigned int len;
	// struct CMUBootupFlow *pToCopy;
	// struct CMUBootupFlow *from;
	// struct CMUBootupFlow *p;
	IMemoryUnitPS2 *mu = (IMemoryUnitPS2 *)_7hamster_g_aSingletons[0x21];
	this->m_piMU.m_pPointer = mu;
	mu->SetCopyProtection(false); // vtable[6]
	this->m_piMU.m_pPointer->Update();
	this->m_piMU.m_pPointer->ClearChanged();
	this->m_screenIDs[0] = MUDictionary[6];
	this->m_screenIDs[1] = MUDictionary[0x2f];
	this->m_screenIDs[2] = MUDictionary[1];
	this->m_screenIDs[4] = MUDictionary[1];
	this->m_screenIDs[3] = MUDictionary[0x30];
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
	this->m_screenIDs[0x1b] = MUDictionary[0x36];
	this->m_screenIDs[0x1c] = MUDictionary[0x33];
	this->m_currScreen = (EScreenID)~SCREEN_CHECKING;
	this->m_lastScreen = (EScreenID)~SCREEN_CHECKING;
	this->m_screenIDs[0x1d] = MUDictionary[0x34];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	profile->BackupCurrentSettings();
	profile->BackupCurrentVEdit();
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
	this->m_bAutoLoadOn = true;
	this->m_nFiles = 0;
	this->m_pageIndex = 0;
	this->m_mode = EMode__402_9728__EMode_None;
	this->m_bFirstRun = true;
	this->m_bInserted = false;
	this->m_bFormatted = false;
	this->m_freeSpace = 0;
	this->m_requiredSpace = this->m_requiredSpace / blockSize + 3; // divu (PS2: no trap on 0)
	UTF16 *string = ((CGenericStringManager *)_7hamster_g_aSingletons[0xa3])->GetString(EGenericTextID_MU, 0);
	this->m_utfDirectoryName = string;
	unsigned int len = 0;
	while (*string != 0) {
		string++;
		len++;
	}
	this->m_uTitleBreak = len;
	this->m_utfFileTitle[0] = 0;
	this->m_bNotSaveAfterSetup = false;
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->ActivateMenu((EMenu)4); // vtable[10]
	this->SetState(EState_Check);
	this->SetScreen(SCREEN_CHECKING);
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
}

// 0x1ddec8 CMUBootupFlow::Release
void CMUBootupFlow::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CMUBootupFlow *pToCopy;
	// struct CMUBootupFlow *from;
	// struct CMUBootupFlow *p;
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->DeActivateMenu((EMenu)4); // vtable[11]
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

// 0x1ddf98 CMUBootupFlow::Step
bool CMUBootupFlow::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// int ret;
	// RI_HMUFILE handle;
	// struct MUEntry entry;
	// UTF16 *dest;
	// int result;
	// EState state;
	// EScreenID screen;
	struct MUEntry entry;
	RI_HMUFILE handle;
	CProfileSettings *profile;
	int result;
	this->m_piMU.m_pPointer->Update();
	this->m_screenDelay = this->m_screenDelay + 1;
	if (this->m_currState != EState_NoController) {
		if (this->m_piMU.m_pPointer->HasChanged()) {
			this->m_piMU.m_pPointer->ClearChanged();
			this->CleanupAfterError();
			this->m_bFirstRun = true;
			switch ((unsigned int)this->m_currState) {
			case EState_Load:
			case EState_Loading:
				this->m_bAutoLoadOn = false;
				this->SetState(EState_Failed);
				this->SetScreen(SCREEN_LOAD_FAILED);
				break;
			case EState_Save:
			case EState_Saving:
				this->SetState(EState_Failed);
				this->SetScreen(SCREEN_SAVE_FAILED);
				break;
			case EState_Delete:
			case EState_Deleting:
				this->SetState(EState_Failed);
				this->SetScreen(SCREEN_DELETE_FAILED);
				break;
			case EState_Format:
			case EState_Formatting:
				this->SetState(EState_Failed);
				this->SetScreen(SCREEN_FORMAT_FAILED);
				break;
			case EState_Success:
			case EState_Failed:
			case EState_Corrupt:
			case EState_SetAutoSave:
			case EState_Exit:
				break;
			case EState_Setup:
			case EState_ASIcon1:
			case EState_ASIcon2:
				this->m_bAutoLoadOn = false;
				this->SetState(EState_Check);
				this->SetScreen(SCREEN_CHECKING);
				break;
			default:
				this->SetState(EState_Check);
				this->SetScreen(SCREEN_CHECKING);
				break;
			}
		}
		if (((CGamepad *)_7hamster_g_aSingletons[0x20])->IsPressed(GAMEPAD1, BUTTON_NOCONTROLLER)) {
			switch ((unsigned int)this->m_currState) {
			case EState_NoCard:
			case EState_NoFiles:
			case EState_NoSpace:
			case EState_LoadSaveDelete:
			case EState_SelectFile:
			case EState_EnterName:
			case EState_InvalidName:
			case EState_FileExists:
			case EState_Load_YesNo:
			case EState_Overwrite_YesNo:
			case EState_Delete_YesNo:
			case EState_Format_YesNo:
			case EState_Success:
			case EState_Failed:
			case EState_Corrupt:
			case EState_AutoSaveOff_YesNo:
			case EState_Setup:
			case EState_ASIcon1:
			case EState_ASIcon2:
				this->SetState(EState_NoController);
				this->SetScreen(SCREEN_NOCONTROLLER);
				break;
			default:
				break;
			}
		}
	}
	switch ((unsigned int)this->m_currState) {
	case EState_Check:
		if (this->m_piMU.m_pPointer->IsBusy()) {
			this->SetState(EState_Checking);
		}
		break;
	case EState_Checking:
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
						struct SEntry &file = CMemoryUnitBase::m_fileList[this->m_nFiles];
						strcpy(file.szDirectoryName, entry.szDisplayname);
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
			this->SetState(EState_WaitAfterCheck);
		}
		break;
	case EState_WaitAfterCheck:
		if (this->m_screenDelay < 0x28) {
			break;
		}
		if (!this->m_bInserted) {
			this->SetState(EState_NoCard);
			this->SetScreen(SCREEN_NOCARD);
			break;
		}
		if (this->m_nFiles == 0) {
			if (!this->m_bFormatted || this->m_requiredSpace <= this->m_freeSpace) {
				this->SetState(EState_NoFiles);
				this->SetScreen(SCREEN_NOFILES);
			} else {
				this->SetState(EState_NoSpace);
				this->SetScreen(SCREEN_NOSPACE);
			}
			break;
		}
		if (this->m_nFiles == 1 && this->m_bFirstRun) {
			if (this->m_bAutoLoadOn) {
				struct SEntry &file = CMemoryUnitBase::m_fileList[0];
				this->SetActiveFile(file.szDirectoryName, file.utfDisplayName);
				unsigned short *dst = this->m_utfFileTitle;
				unsigned short *src = file.utfDisplayName;
				while (*src != 0) {
					*dst++ = *src++;
				}
				*dst = 0;
				this->m_mode = EMode__402_9728__EMode_Load;
				this->SetState(EState_Load);
				this->SetScreen(SCREEN_LOADING);
				this->m_bFirstRun = false;
				break;
			}
			this->m_mode = EMode__402_9728__EMode_None;
		}
		this->SetState(EState_LoadSaveDelete);
		this->SetScreen(SCREEN_LOADSAVEDELETE);
		break;
	case EState_Load:
		this->InitLoad(2, this->m_sFileData);
		this->SetState(EState_Loading);
		// fall through
	case EState_Loading:
		result = this->LoadData();
		if (result == 0) {
			if (this->m_screenDelay < 0x3c) {
				break;
			}
			if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->m_current.version == 0x10013) {
				this->SetState(EState_SetAutoSave);
				break;
			}
		} else {
			if (result >= 0) {
				break;
			}
			this->m_bAutoLoadOn = false;
		}
		profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		profile->RestoreBackupSettings();
		profile->RestoreBackupVEdit();
		this->SetState(EState_Failed);
		this->SetScreen(SCREEN_LOAD_FAILED);
		break;
	case EState_Save:
		this->InitSave(2, this->m_sFileData);
		this->SetState(EState_Saving);
		// fall through
	case EState_Saving:
		result = this->SaveData();
		if (result != 0) {
			if (result < 0) {
				this->SetState(EState_Failed);
				this->SetScreen(SCREEN_SAVE_FAILED);
			}
			break;
		}
		if (this->m_screenDelay < 0x3c) {
			break;
		}
		this->SetState(EState_SetAutoSave);
		break;
	case EState_Delete:
		this->InitDelete();
		this->SetState(EState_Deleting);
		// fall through
	case EState_Deleting:
		result = this->DeleteData();
		if (result == 0) {
			if (0x3b < this->m_screenDelay) {
				this->SetState(EState_Success);
				this->SetScreen(SCREEN_DELETE_SUCCESS);
			}
		} else if (result < 0) {
			this->SetState(EState_Failed);
			this->SetScreen(SCREEN_DELETE_FAILED);
		}
		break;
	case EState_Format:
		this->InitFormat();
		this->SetState(EState_Formatting);
		// fall through
	case EState_Formatting:
		result = this->Format();
		if (result == 0) {
			this->SetState(EState_Save);
			this->SetScreen(SCREEN_SAVING);
		} else if (result < 0) {
			this->SetState(EState_Failed);
			this->SetScreen(SCREEN_FORMAT_FAILED);
		}
		break;
	case EState_SetAutoSave:
		if (!this->m_piMU.m_pPointer->IsBusy()) {
			IMemoryUnitPS2 *mu = this->m_piMU.m_pPointer;
			EState newState = EState_Failed;
			EScreenID screen = (this->m_lastState == EState_Loading) ? SCREEN_LOAD_FAILED : SCREEN_SAVE_FAILED;
			handle = mu->FindFirstFile(entry);
			if (handle == -1) {
				profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
				profile->RestoreBackupSettings();
				profile->RestoreBackupVEdit();
				newState = EState_Failed;
			} else {
				do {
					if (strcmp(entry.szFilename, "ProfileData") == 0) {
						newState = EState_Success;
						profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
						profile->ApplyCurrentSettings();
						profile->ApplyCurrentVEdit();
						((IAutoSave *)_7hamster_g_aSingletons[0xb9])->SetAutoSaveFile(this->m_szDirectory, &entry, this->m_utfFileTitle, this->m_uTitleBreak); // vtable[3]
						screen = (this->m_lastState == EState_Loading) ? SCREEN_LOAD_SUCCESS : SCREEN_SAVE_SUCCESS;
						break;
					}
				} while (this->m_piMU.m_pPointer->FindNextFile(handle, entry));
				this->m_piMU.m_pPointer->FindNextFileClose(handle);
			}
			this->SetState(newState);
			this->SetScreen(screen);
		}
		break;
	case EState_Exit:
		return false;
	default:
		break;
	}
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->Step((EMenu)4); // vtable[3]
	((CMenuMovie *)_7hamster_g_aSingletons[0x53])->Step(); // vtable[4]
	return true;
}

// 0x1de870 CMUBootupFlow::ProcessCommand
void CMUBootupFlow::ProcessCommand(char *unused0, char *szCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// EState state;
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
	case SCREEN_NOCONTROLLER:
		if (strcmp(cmd, MUDictionary[8]) == 0) {
			// controller back: return to the previous state and screen
			EState lastState = this->m_lastState;
			EScreenID lastScreen = this->m_lastScreen;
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
	case SCREEN_NOCARD:
	case SCREEN_NOSPACE:
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, EState_AutoSaveOff_YesNo, SCREEN_AUTOSAVEOFF_YESNO);
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, EState_Check, SCREEN_CHECKING);
		}
		return;
	case SCREEN_NOFILES:
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			this->m_utfFileTitle[0] = 0;
			this->m_cNameEntry.Initialise(this->m_utfFileTitle, 8);
			this->m_mode = EMode__402_9728__EMode_Save;
			goTo(this, EState_EnterName, SCREEN_ENTERNAME);
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, EState_AutoSaveOff_YesNo, SCREEN_AUTOSAVEOFF_YESNO);
		}
		return;
	case SCREEN_LOADSAVEDELETE:
		if (strcasecmp(cmd, MUDictionary[0x26]) == 0) {
			this->m_mode = EMode__402_9728__EMode_Load;
			goTo(this, EState_SelectFile, SCREEN_SELECTFILE);
		} else if (strcasecmp(cmd, MUDictionary[0x2b]) == 0) {
			this->m_mode = EMode__402_9728__EMode_Save;
			goTo(this, EState_SelectFile, SCREEN_SELECTFILE);
		} else if (strcasecmp(cmd, MUDictionary[0x24]) == 0) {
			this->m_mode = EMode__402_9728__EMode_Delete;
			goTo(this, EState_SelectFile, SCREEN_SELECTFILE);
		} else if (strcasecmp(cmd, MUDictionary[0x25]) == 0) {
			goTo(this, EState_AutoSaveOff_YesNo, SCREEN_AUTOSAVEOFF_YESNO);
		}
		return;
	case SCREEN_SELECTFILE:
		if (strncasecmp(cmd, MUDictionary[0x39], 7) == 0) {
			uint32 index = (this->m_pageIndex + atoi(cmd + 7)) - 1;
			if (this->m_mode != EMode__402_9728__EMode_Load || this->m_nFiles <= index) {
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
			goTo(this, EState_Load_YesNo, SCREEN_LOAD_YESNO);
			return;
		}
		if (strcasecmp(cmd, MUDictionary[0x22]) == 0) {
			if (this->m_pageIndex != 0 && this->m_nFiles - this->m_pageIndex < 10) {
				this->m_pageIndex = this->m_pageIndex - 1;
			}
			goTo(this, EState_LoadSaveDelete, SCREEN_LOADSAVEDELETE);
			return;
		}
		if (strcmp(cmd, MUDictionary[0x2a]) == 0) {
			if (this->m_pageIndex == 0) {
				return;
			}
			this->m_pageIndex = this->m_pageIndex - 1;
		} else if (strcmp(cmd, MUDictionary[0x29]) == 0) {
			uint32 nEntries = this->m_nFiles;
			if (this->m_mode == EMode__402_9728__EMode_Save && nEntries < 100) {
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
	case SCREEN_ENTERNAME:
		if (strcmp(cmd, MUDictionary[5]) == 0) {
			this->m_cNameEntry.AddCharacter(0x20);
			return;
		}
		if (strcmp(cmd, MUDictionary[4]) == 0) {
			this->m_cNameEntry.DeleteCharacter();
			return;
		}
		if (strcmp(cmd, MUDictionary[3]) == 0) {
			if (!this->m_cNameEntry.Accept()) {
				goTo(this, EState_InvalidName, SCREEN_INVALIDNAME);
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
					goTo(this, EState_FileExists, SCREEN_FILEEXISTS);
					return;
				}
			}
			if (!this->m_bFormatted) {
				goTo(this, EState_Format_YesNo, SCREEN_FORMAT_YESNO);
			} else {
				goTo(this, EState_Setup, SCREEN_SETUP);
			}
			return;
		}
		if (strncmp(cmd, MUDictionary[0x3d], 5) == 0) {
			this->m_cNameEntry.AddCharacter((UTF16)(short)(signed char)cmd[5]);
			return;
		}
		if (strcmp(cmd, MUDictionary[0x22]) == 0) {
			if (this->m_nFiles == 0) {
				goTo(this, EState_NoFiles, SCREEN_NOFILES);
			} else {
				goTo(this, EState_SelectFile, SCREEN_SELECTFILE);
			}
		}
		return;
	case SCREEN_INVALIDNAME:
	case SCREEN_FILEEXISTS:
		if (strcmp(cmd, MUDictionary[0x22]) == 0 || strcmp(cmd, MUDictionary[0x23]) == 0) {
			goTo(this, EState_EnterName, SCREEN_ENTERNAME);
		} else if (strcmp(cmd, MUDictionary[0x28]) == 0) {
			goTo(this, EState_Save, SCREEN_SAVING);
		}
		return;
	case SCREEN_LOAD_YESNO:
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, EState_Load, SCREEN_LOADING);
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, EState_SelectFile, SCREEN_SELECTFILE);
		}
		return;
	case SCREEN_OVERWRITE_YESNO:
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, EState_Save, SCREEN_SAVING);
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, EState_SelectFile, SCREEN_SELECTFILE);
		}
		return;
	case SCREEN_DELETE_YESNO:
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, EState_Delete, SCREEN_DELETING);
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, EState_SelectFile, SCREEN_SELECTFILE);
		}
		return;
	case SCREEN_FORMAT_YESNO:
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			goTo(this, EState_Format, SCREEN_FORMATTING);
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			goTo(this, EState_AutoSaveOff_YesNo, SCREEN_AUTOSAVEOFF_YESNO);
		}
		return;
	case SCREEN_LOAD_SUCCESS:
	case SCREEN_SAVE_SUCCESS:
		if (strcmp(cmd, MUDictionary[0x23]) == 0) {
			inlineSetState(this, EState_Exit);
		}
		return;
	case SCREEN_DELETE_SUCCESS:
	case SCREEN_SAVE_FAILED:
	case SCREEN_DELETE_FAILED:
	case SCREEN_FORMAT_FAILED:
	case SCREEN_LOAD_FAILED:
	case SCREEN_CORRUPT:
		if (strcmp(cmd, MUDictionary[0x23]) == 0) {
			goTo(this, EState_Check, SCREEN_CHECKING);
		}
		return;
	case SCREEN_AUTOSAVEOFF_YESNO:
		if (strcmp(cmd, MUDictionary[0x2c]) == 0) {
			this->m_bNotSaveAfterSetup = true;
			goTo(this, EState_Setup, SCREEN_SETUP);
		} else if (strcmp(cmd, MUDictionary[0x27]) == 0) {
			this->m_bNotSaveAfterSetup = false;
			goTo(this, EState_Check, SCREEN_CHECKING);
		}
		return;
	case SCREEN_SETUP:
		if (strcmp(cmd, MUDictionary[0x35]) == 0) {
			goTo(this, EState_ASIcon1, SCREEN_ASICON1);
		} else if (strcmp(cmd, MUDictionary[2]) == 0) {
			// note: state Checking, screen Checking
			this->m_bNotSaveAfterSetup = false;
			goTo(this, EState_Checking, SCREEN_CHECKING);
		}
		return;
	case SCREEN_ASICON1:
		if (strcmp(cmd, MUDictionary[0x3f]) == 0) {
			goTo(this, EState_ASIcon2, SCREEN_ASICON2);
		} else if (strcmp(cmd, MUDictionary[0x40]) == 0) {
			goTo(this, EState_Setup, SCREEN_SETUP);
		}
		return;
	case SCREEN_ASICON2:
		if (strcmp(cmd, MUDictionary[0x3f]) == 0) {
			if (this->m_bNotSaveAfterSetup) {
				inlineSetState(this, EState_Exit);
			} else {
				goTo(this, EState_Save, SCREEN_SAVING);
			}
		} else if (strcmp(cmd, MUDictionary[0x40]) == 0) {
			goTo(this, EState_ASIcon1, SCREEN_ASICON1);
		}
		return;
	default:
		return;
	}
}

// 0x1dfa20 CMUBootupFlow::HandleButtonMessages
bool CMUBootupFlow::HandleButtonMessages(char *szCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// uint file;
	// uint nFiles;
	// Feeds menu button states / values to the menu link; always returns false.
	CGameMenuLink *link = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	int mode = (int)this->m_mode;
	if (strcmp(szCommand, MUDictionary[0x16]) == 0) {
		link->SetState((EMenuState)0);
	} else if (strcmp(szCommand, MUDictionary[0x1b]) == 0) {
		link->SetState((EMenuState)2);
	} else if (strcmp(szCommand, MUDictionary[0x1d]) == 0) {
		if (this->m_currScreen == SCREEN_NOCARD) {
			link->SetState((EMenuState)1);
		} else if (this->m_currScreen == SCREEN_NOSPACE) {
			link->SetState((EMenuState)0);
		} else if (mode == EMode__402_9728__EMode_Save) {
			link->SetState((EMenuState)1);
		} else if (mode == EMode__402_9728__EMode_Delete) {
			link->SetState((EMenuState)2);
		} else if (mode == EMode__402_9728__EMode_None || mode == EMode__402_9728__EMode_Load) {
			link->SetState((EMenuState)0);
		}
	} else if (strcmp(szCommand, MUDictionary[0x41]) == 0) {
		link->SetState((EMenuState)(mode == EMode__402_9728__EMode_Save ? 0 : 2));
	} else if (strcmp(szCommand, MUDictionary[0x1e]) == 0) {
		link->SetValue((int32)this->m_freeSpace);
	} else if (strcmp(szCommand, MUDictionary[0x21]) == 0) {
		link->SetValue((int32)this->m_requiredSpace);
	} else if (strcmp(szCommand, MUDictionary[0x1f]) == 0) {
		link->SetValue((int32)this->m_freeSpace, (int32)this->m_requiredSpace);
	} else if (strcmp(szCommand, MUDictionary[0x20]) == 0) {
		link->SetValue((int32)(this->m_requiredSpace - this->m_freeSpace));
	} else if (strncmp(szCommand, MUDictionary[0x3a], 10) == 0) {
		uint32 index = (this->m_pageIndex + atoi(szCommand + 10)) - 1;
		if (index < this->m_nFiles) {
			link->SetText(CMemoryUnitBase::m_fileList[index].utfDisplayName); // vtable[9]
		}
	} else if (strncmp(szCommand, MUDictionary[0x3b], 0xb) == 0) {
		uint32 nEntries = this->m_nFiles;
		uint32 index = (this->m_pageIndex + atoi(szCommand + 0xb)) - 1;
		if (mode == EMode__402_9728__EMode_Save) {
			if (nEntries < 100) {
				nEntries = nEntries + 1;
			}
		} else if (mode < 0 || mode > EMode__402_9728__EMode_Delete) {
			return false;
		}
		if (index >= nEntries) {
			link->SetState((EMenuState)2);
		}
	} else if (strcmp(szCommand, MUDictionary[0x18]) == 0) {
		if (mode == EMode__402_9728__EMode_Load) {
			link->SetState((EMenuState)0);
		}
	} else if (strcmp(szCommand, MUDictionary[0x1c]) == 0 || strcmp(szCommand, MUDictionary[0x17]) == 0) {
		link->SetState((EMenuState)2);
	} else if (strcmp(szCommand, MUDictionary[0x1a]) == 0) {
		link->SetState((EMenuState)(this->m_pageIndex != 0 ? 0 : 2));
	} else if (strcmp(szCommand, MUDictionary[0x19]) == 0) {
		uint32 nEntries = this->m_nFiles;
		if (mode == EMode__402_9728__EMode_Save && nEntries < 100) {
			nEntries = nEntries + 1;
		}
		link->SetState((EMenuState)(nEntries <= this->m_pageIndex + 10 ? 2 : 0));
	} else if (strcmp(szCommand, MUDictionary[0x38]) == 0) {
		link->SetText(this->m_utfFileTitle);
	}
	return false;
}

// 0x1dfe70 CMUBootupFlow::SetState
void CMUBootupFlow::SetState(EState state) {
  EState currState;
  
  currState = this->m_currState;
  this->m_currState = state;
  this->m_lastState = currState;
  return;
}

// 0x1dfe80 CMUBootupFlow::SetScreen
void CMUBootupFlow::SetScreen(EScreenID screen) {
  EScreenID EVar1;
  
  if (this->m_currScreen != screen) {
    ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->SetScreen((EMenu)(4), this->m_screenIDs[screen], 0);
    EVar1 = this->m_currScreen;
    this->m_currScreen = screen;
    this->m_lastScreen = EVar1;
    this->m_screenDelay = 0;
    if (screen == SCREEN_LOADSAVEDELETE) {
      this->m_mode = (EMode__402_9728)(EMode_None);
    }
  }
  return;
}

