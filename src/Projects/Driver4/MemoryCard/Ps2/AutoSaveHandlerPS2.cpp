// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/AutoSaveHandlerPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/AutoSaveHandlerPS2.cpp
#include <cstring>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1db408 CAutoSaveHandler::CAutoSaveHandler
CAutoSaveHandler::CAutoSaveHandler() {
	void *memoryUnit = _7hamster_g_aSingletons[0x21];
	(this->m_piMU).m_pPointer = (struct IMemoryUnitPS2 *)memoryUnit;
	((CMemoryUnitPS2 *)memoryUnit)->SetCopyProtection(0);
	this->m_eState = EState_Idle;
	(this->m_piAS).m_pPointer = (struct IAutoSave *)_7hamster_g_aSingletons[0xb9];
  this->m_iBusyCounter = 0;
  this->m_iErrorCounter = 0;
  this->m_bAutoSaveQueued = false;
  this->m_pIconData = 0;
  this->m_uSysSize = 0;
  this->m_uTRCSize = 0;
}

// 0x1db490 CAutoSaveHandler::Step
void CAutoSaveHandler::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned short uname[32];
	// int ret;
	// UTF16 *string;
	// unsigned int len;
	// UTF16 *dest;
	// UTF16 *src;
	// int result;
	// RI_HMUFILE handle;
	// struct MUEntry entry;
	unsigned short uname[32];
	struct MUEntry entry;
	RI_HMUFILE handle;
	EState__387_10305 state = this->m_eState;
	if (state != EState_Idle) {
		this->m_iBusyCounter = this->m_iBusyCounter - 1;
		this->m_piMU.m_pPointer->Update();
		if (this->m_piMU.m_pPointer->HasChanged()) {
			this->m_piMU.m_pPointer->ClearChanged();
			this->m_eState = EState_Error;
		}
		switch ((unsigned int)this->m_eState) {
		case EState_AutoSave: {
			EAutoSaveStatus status = this->m_piAS.m_pPointer->GetAutoSaveFileStatus();
			if (status == eAutoSaveStatus_Found) {
				UTF16 *directoryName = ((CGenericStringManager *)_7hamster_g_aSingletons[0xa3])->GetString(EGenericTextID_MU, 0);
				this->m_utfDirectoryName = directoryName;
				uint32 length = 0;
				for (UTF16 *c = directoryName; *c != 0; c++) {
					length++;
				}
				this->m_uTitleBreak = length;
				// m_utfFileTitle = GetAutoSaveTitle() (unbounded UTF16 copy, as on the PS2)
				UTF16 *title = this->m_piAS.m_pPointer->GetAutoSaveTitle();
				unsigned short *dst = this->m_utfFileTitle;
				while (*title != 0) {
					*dst++ = *title++;
				}
				*dst = 0;
				// uname = m_utfDirectoryName + m_utfFileTitle
				UTF16 *src = this->m_utfDirectoryName;
				dst = uname;
				while (*src != 0) {
					*dst++ = *src++;
				}
				*dst = 0;
				dst = uname;
				while (*dst != 0) {
					dst++;
				}
				unsigned short *fileTitle = this->m_utfFileTitle;
				while (*fileTitle != 0) {
					*dst++ = *fileTitle++;
				}
				*dst = 0;
				this->SetTitle(uname, this->m_uTitleBreak);
				this->m_eState = EState__387_10305__EState_Save;
			} else if (status == eAutoSaveStatus_NotFound) {
				this->m_eState = EState_Error;
			}
			break;
		}
		case EState__387_10305__EState_Save:
			this->InitAutoSave(this->m_nFileData, this->m_sFileData);
			this->m_eState = EState__387_10305__EState_Saving;
			break;
		case EState__387_10305__EState_Saving: {
			int result = this->SaveData();
			if (result == 0) {
				this->m_eState = EState_Saved;
			} else if (result < 0) {
				this->m_eState = EState_Error;
			}
			break;
		}
		case EState_Saved:
			if (!this->m_piMU.m_pPointer->IsBusy()) {
				this->m_eState = EState_Error;
				handle = this->m_piMU.m_pPointer->FindFirstFile(entry);
				if (handle != -1) {
					do {
						// PS2: length 0, so this always matches the first file found
						if (strncmp(entry.szDisplayname, "ProfileData", 0) == 0) {
							this->m_piAS.m_pPointer->SetAutoSaveFile(this->m_szDirectory, &entry, this->m_utfFileTitle, this->m_uTitleBreak);
							this->m_eState = EState_Done;
							break;
						}
					} while (this->m_piMU.m_pPointer->FindNextFile(handle, entry));
					this->m_piMU.m_pPointer->FindNextFileClose(handle);
				}
			}
			break;
		case EState_Done:
			if (this->m_iBusyCounter <= 0) {
				this->m_eState = EState_Idle;
			}
			break;
		case EState_Error: {
			int errorCounter = this->m_iErrorCounter - 1;
			this->m_iErrorCounter = errorCounter;
			if (errorCounter < 1) {
				this->m_piAS.m_pPointer->SetAutoSaveFile();
				this->m_eState = EState_Idle;
				this->m_bAutoSaveQueued = false;
			}
			break;
		}
		default: // EState_Idle and out-of-range values (jump table bound 7)
			break;
		}
		state = this->m_eState;
	}
	if (state == EState_Idle && this->m_bAutoSaveQueued) {
		this->m_bAutoSaveQueued = false;
		this->RequestAutoSave(this->m_eQueuedType);
	}
}

// 0x1db890 CAutoSaveHandler::RequestAutoSave
bool CAutoSaveHandler::RequestAutoSave(EAutoSaveType eType) {
  if (!(this->m_piAS).m_pPointer->IsAutoSaveEnabled()) {
    return false;
  }
  if (this->m_eState != EState_Idle) {
    if (this->m_bAutoSaveQueued == false) {
      this->m_eQueuedType = eType;
      this->m_bAutoSaveQueued = true;
      return true;
    }
    if (this->m_eQueuedType == EAutoSaveType_All || eType != EAutoSaveType_All) {
      return true;
    }
    this->m_eQueuedType = EAutoSaveType_All;
    return true;
  }
  (this->m_piAS).m_pPointer->ScanForAutoSaveFile();
  this->m_sFileData[0].szFilename = (char *)"ProfileData";
  this->m_sFileData[0].pData = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::GetBackupProfileDataPointer(this->m_sFileData[0].uDataSize);
  this->m_sFileData[1].szFilename = (char *)"VEditData";
  this->m_sFileData[1].pData = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::GetBackupVEditDataPointer(this->m_sFileData[1].uDataSize);
  if (eType == EAutoSaveType_Settings) {
    ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::BackupCurrentSettings();
    this->m_nFileData = 1;
  }
  else if (eType == EAutoSaveType_All) {
    garage_store__SaveModVehicleDamage();
    ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::BackupCurrentSettings();
    ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::BackupCurrentVEdit();
    this->m_nFileData = 2;
  }
  this->m_eState = EState_AutoSave;
  this->m_iErrorCounter = 600;
  this->m_iBusyCounter = 0xf0;
  return true;
}

// 0x1dba20 CAutoSaveHandler::~CAutoSaveHandler
CAutoSaveHandler::~CAutoSaveHandler() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x1dba50 CAutoSaveHandler::GetAutoSaveStatus
EAutoSaveHandlerStatus CAutoSaveHandler::GetAutoSaveStatus() {
  if (this->m_eState == EState_Idle) {
    return EAutoSaveHandlerStatus_Idle;
  }
  if (this->m_eState == EState_Error) {
    return EAutoSaveHandlerStatus_Error;
  }
  return EAutoSaveHandlerStatus_Busy;
}

