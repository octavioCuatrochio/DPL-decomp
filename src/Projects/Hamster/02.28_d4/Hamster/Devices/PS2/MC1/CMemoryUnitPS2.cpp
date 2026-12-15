// STATUS: PORTED untested: 0x2b2408(PS2 crashes: m_pAccess garbage) (PS2-only bodies translated; Initialise FAIL is a tester gap, see todo) | untested asm-reviewed line by line 2026-12-12
// note (retest 2026-12-11, ticked per policy): Initialise: 72-char file literal not mapped back + operator new PC size (PS2 0x18 vs 40)
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <new>

// inlined copy of one directory entry into an MUEntry
static void copyEntry(struct MUEntry &info, struct sceMcTblGetDir &e) {
	strcpy(info.szFilename, (char *)e.EntryName);
	strcpy(info.szDisplayname, (char *)e.EntryName);
	// ASCII -> UTF16 (sign-extended chars)
	unsigned short *out = info.utfDisplayname;
	for (unsigned char *in = e.EntryName; (signed char)*in != 0; in++) {
		*out++ = (unsigned short)(short)(signed char)*in;
	}
	*out = 0;
	info.size = e.FileSizeByte;
	info.attributes = e.AttrFile;
	info.created.sec = e._Create.Sec;
	info.created.min_ = e._Create.Min;
	info.created.hour = e._Create.Hour;
	info.created.day = e._Create.Day;
	info.created.month = e._Create.Month;
	info.created.year = e._Create.Year;
	info.modified.sec = e._Modify.Sec;
	info.modified.min_ = e._Modify.Min;
	info.modified.hour = e._Modify.Hour;
	info.modified.day = e._Modify.Day;
	info.modified.month = e._Modify.Month;
	info.modified.year = e._Modify.Year;
}

// 0x2b2208 CMemoryUnitPS2::Initialise
bool CMemoryUnitPS2::Initialise(EMemoryUnitMode mode) {
	if (sceMcInit() != 0) return false;
	this->m_pDirList = (struct sceMcTblGetDir *)memalign_dbg(0x40, 0x500, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.cpp", 0x3e);
	this->m_pDirEntry = (struct sceMcTblGetDir *)memalign_dbg(0x40, 0x40, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.cpp", 0x3f);
	this->m_path[0] = 0;
	this->m_eMode = mode;
	this->m_port = 0;
	this->m_slot = 0;
	this->m_phase = MU_PHASE_IDLE;
	this->m_lastError = MUOK;
	this->m_idleDelay = 0;
	this->m_bCmdSuccess = false;
	this->m_bInserted = false;
	this->m_bChanged = false;
	this->m_bFormatted = 0;
	this->m_lastType = 0;
	this->m_deviceType = 0;
	this->m_freeClusters = 0;
	this->m_entriesFree = 0;
	this->m_bDirValid = false;
	this->m_byteCount = 0;
	this->m_nFiles = 0;
	this->m_nUserFiles = 0;
	if (mode == EMemoryUnitMode_Asynchronous) {
		// CMUAsynchronous::CMUAsynchronous(this) inlined
		CMUAsynchronous *pAccess = new (operator_new(sizeof(CMUAsynchronous), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.cpp", 0x5d)) CMUAsynchronous;
		pAccess->m_cmd.handle = -1;
		this->m_pAccess = pAccess;
		pAccess->m_pSys = this;
		pAccess->m_cmd.command = (ECmd)0;
		pAccess->m_cmd.address = nullptr;
		pAccess->m_cmd.length = 0;
		pAccess->m_lastRes = 0;
		pAccess->m_port = 0;
		pAccess->m_slot = 0;
		pAccess->m_bReadWriteSuccess = false;
	} else if (mode == EMemoryUnitMode_Synchronous) {
		// CMUSynchronous::CMUSynchronous(this) inlined
		CMUSynchronous *pAccess = new (operator_new(sizeof(CMUSynchronous), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.cpp", 0x58)) CMUSynchronous;
		pAccess->m_status = -1;
		this->m_pAccess = pAccess;
		pAccess->m_pSys = this;
		pAccess->m_lastRes = 0;
		pAccess->m_port = 0;
		pAccess->m_slot = 0;
	} else if (mode == EMemoryUnitMode_MCProtectionSystem) {
		this->m_port = 1;
		// CMUSynchronous::CMUSynchronous(this, m_port) inlined
		CMUSynchronous *pAccess = new (operator_new(sizeof(CMUSynchronous), (char *)"z:/Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/CMemoryUnitPS2.cpp", 100)) CMUSynchronous;
		pAccess->m_status = -1;
		pAccess->m_port = this->m_port;
		this->m_pAccess = pAccess;
		pAccess->m_pSys = this;
		pAccess->m_lastRes = 0;
		pAccess->m_slot = 0;
	} else {
		this->m_pAccess = nullptr;
		this->Release();
		return false;
	}
	this->SetCopyProtection(false);
	this->m_bInitialised = true;
	return true;
}

// 0x2b2408 CMemoryUnitPS2::Update
void CMemoryUnitPS2::Update() {
	if (this->m_pAccess->IsBusy()) return;
	bool bComplete = this->CheckCompletionState();
	bool bResult = this->GetResult();
	MU_PHASE next;
	switch (this->m_phase) {
	case MU_PHASE_IDLE:
		if (0 < this->m_idleDelay) {
			this->m_idleDelay = this->m_idleDelay - 1;
			return;
		}
		// fall through
	case MU_PHASE_GET_INFO:
		this->m_lastType = this->m_deviceType;
		if (sceMcGetInfo(this->m_port, this->m_slot, &this->m_deviceType, &this->m_freeClusters, &this->m_bFormatted) == 0) {
			this->m_idleDelay = 10;
			this->m_phase = MU_PHASE_GETTING_INFO;
		}
		return;
	case MU_PHASE_GETTING_INFO:
		if (!bComplete) return;
		if (!bResult || !this->IsFormatted() || this->m_bDirValid != false) {
			this->m_phase = MU_PHASE_IDLE;
			return;
		}
		next = MU_PHASE_READ_DIRECTORY;
		break;
	case MU_PHASE_GET_ENTRY_SPACE:
		next = (sceMcGetEntSpace(this->m_port, this->m_slot, this->m_path) == 0) ? MU_PHASE_GETTING_ENTRY_SPACE : MU_PHASE_GET_INFO;
		break;
	case MU_PHASE_GETTING_ENTRY_SPACE:
		if (!bComplete) return;
		if (bResult) {
			this->ProcessDirectoryListing();
			this->m_phase = MU_PHASE_IDLE;
			return;
		}
		next = MU_PHASE_GET_INFO;
		break;
	case MU_PHASE_READ_DIRECTORY: {
		this->InvalidateDirectory();
		char fname[64];
		sprintf(fname, "%s/*", this->m_path);
		next = (sceMcGetDir(this->m_port, this->m_slot, fname, 0, 0x14, this->m_pDirList) == 0) ? MU_PHASE_READING_DIRECTORY : MU_PHASE_GET_INFO;
		break;
	}
	case MU_PHASE_READING_DIRECTORY:
		if (!bComplete) return;
		next = bResult ? MU_PHASE_GET_ENTRY_SPACE : MU_PHASE_GET_INFO;
		break;
	default:
		return;
	}
	this->m_phase = next;
}

// 0x2b25d0 CMemoryUnitPS2::FindFirstFile
RI_HMUFILE CMemoryUnitPS2::FindFirstFile(struct MUEntry &info) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HMUFILE handle;
	// UTF16 *out;
	// char *in;
	// struct sceMcStDateTime &in;
	if (this->Error()) {
		return -1;
	}
	if (this->m_nUserFiles <= 0) {
		return -1;
	}
	// skip the entries whose Reserve1 is 0x1f1f ("." / ".." style)
	for (int i = 0; i < this->m_nFiles; i++) {
		struct sceMcTblGetDir &e = this->m_pDirList[i];
		if (e.Reserve1 != 0x1f1f) {
			copyEntry(info, e);
			return i + 1;
		}
	}
	return -1;
}

// 0x2b2770 CMemoryUnitPS2::FindNextFile
bool CMemoryUnitPS2::FindNextFile(RI_HMUFILE &handle, struct MUEntry &info) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *out;
	// char *in;
	// struct sceMcStDateTime &in;
	if (this->Error()) {
		return false;
	}
	int i = handle;
	while (i < this->m_nFiles) {
		i = i + 1;
		if (this->m_pDirList[i - 1].Reserve1 != 0x1f1f) {
			copyEntry(info, this->m_pDirList[handle]); // handle == i - 1 here
			handle = handle + 1;
			return true;
		}
		handle = i;
	}
	return false;
}

// 0x2b2948 CMemoryUnitPS2::FindNextDirectory
bool CMemoryUnitPS2::FindNextDirectory(RI_HMUFILE &handle, struct MUEntry &info) {
	if (this->WaitForIdle() != 0) return false;
	char *szProductCode = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetProductCode(); // vtable[16]
	char search[64];
	sprintf(search, "%s*", szProductCode);
	if (!this->GetDir(search, handle, 1, this->m_pDirEntry)) return false;
	int cmds = 0;
	int rslt = 0;
	sceMcSync(0, &cmds, &rslt);
	if (rslt < 1) return false;
	if ((this->m_pDirEntry->AttrFile & 0x20) == 0) return false; // not a directory
	strcpy(info.szFilename, (char *)this->m_pDirEntry->EntryName);
	strcpy(info.szDisplayname, (char *)this->m_pDirEntry->EntryName + strlen(szProductCode));
	// display name without the product code, ASCII -> UTF16 (sign-extended chars)
	unsigned short *out = info.utfDisplayname;
	for (char *in = (char *)this->m_pDirEntry->EntryName + strlen(szProductCode); *in != 0; in++) {
		*out++ = (unsigned short)(short)(signed char)*in;
	}
	*out = 0;
	struct sceMcTblGetDir *e = this->m_pDirEntry;
	info.size = e->FileSizeByte;
	info.attributes = e->AttrFile;
	e = this->m_pDirEntry;
	info.created.sec = e->_Create.Sec;
	info.created.min_ = e->_Create.Min;
	info.created.hour = e->_Create.Hour;
	info.created.day = e->_Create.Day;
	info.created.month = e->_Create.Month;
	info.created.year = e->_Create.Year;
	e = this->m_pDirEntry;
	info.modified.sec = e->_Modify.Sec;
	info.modified.min_ = e->_Modify.Min;
	info.modified.hour = e->_Modify.Hour;
	info.modified.day = e->_Modify.Day;
	info.modified.month = e->_Modify.Month;
	info.modified.year = e->_Modify.Year;
	handle = handle + 1;
	return true;
}

// 0x2b2b38 CMemoryUnitPS2::DeleteFile
bool CMemoryUnitPS2::DeleteFile(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// char filename[64];
	// int res;
  CMUAccess *pCVar1;
  bool bVar2;
  int res;
  char filename [64];
  
  res = this->WaitForIdle();
  bVar2 = false;
  if (res == 0) {
    if (szFilename == nullptr) {
      sprintf(filename,(char *)"%s",this->m_path);
      pCVar1 = this->m_pAccess;
    }
    else {
      sprintf(filename,(char *)"%s/%s",this->m_path,szFilename);
      pCVar1 = this->m_pAccess;
    }
    res = (pCVar1)->DeleteFile(filename);
    if (res == 0) {
      this->InvalidateDirectory();
      bVar2 = true;
    }
    else {
      if (res < -9) {
        if (this->m_bInserted != false) {
          this->m_bChanged = true;
        }
        this->m_bInserted = false;
      }
      else {
        if (res != -1) {
          if (res == -2) {
            this->m_bFormatted = 0;
            this->InvalidateDirectory();
            return false;
          }
          return false;
        }
        this->m_bInserted = false;
        this->m_bChanged = true;
      }
      this->InvalidateDirectory();
      bVar2 = false;
    }
  }
  return bVar2;
}

// 0x2b2c40 CMemoryUnitPS2::HasIOCompleted
bool CMemoryUnitPS2::HasIOCompleted() {
	// locals in the PS2 build (incl. inlined callees):
	// int res;
  int res;
  res = (this->m_pAccess)->Update()
  ;
  if (res == 0) {
    return false;
  }
  if (res == 1) {
    res = (this->m_pAccess)->GetResult();
    if (res < 0) {
      if (res < -9) {
        if (this->m_bInserted != false) {
          this->m_bChanged = true;
        }
        this->m_bCmdSuccess = false;
      }
      else {
        if (res != -1) {
          this->m_bCmdSuccess = false;
          if (res == -2) {
            this->m_bFormatted = 0;
            this->InvalidateDirectory();
            return true;
          }
          return true;
        }
        this->m_bChanged = true;
        this->m_bCmdSuccess = false;
      }
      this->m_bInserted = false;
      this->InvalidateDirectory();
      return true;
    }
    this->m_bCmdSuccess = true;
  }
  else {
    if (res != -1) {
      return true;
    }
    this->WaitForIdle();
  }
  return true;
}

// 0x2b2d40 CMemoryUnitPS2::SetCompletionState
void CMemoryUnitPS2::SetCompletionState(int command, int result) {
  int iVar1;
  int iVar2;
  
  this->m_lastError = MUOK;
  this->m_bCmdSuccess = true;
  if (result < -9) {
    if (this->m_bInserted != false) {
      this->m_bChanged = true;
    }
    this->m_bInserted = false;
    this->m_bFormatted = 0;
    this->InvalidateDirectory();
  }
  if (command == 0xd) {
    if (result < 0) {
      this->m_nFiles = 0;
      this->m_lastError = MUERR_UNKNOWN;
      this->m_bCmdSuccess = false;
    }
    else {
      this->m_nFiles = result;
      this->ProcessDirectoryListing();
    }
    this->m_bDirValid = true;
    return;
  }
  if (0xd < command) {
    if (command != 0x12) {
      return;
    }
    if (result < 0) {
      this->m_bCmdSuccess = false;
      this->m_lastError = MUERR_UNKNOWN;
      return;
    }
    this->m_entriesFree = result;
    return;
  }
  if (command != 1) {
    return;
  }
  if (result < 0) {
    this->m_bCmdSuccess = false;
    this->m_lastError = MUERR_DEVICECHANGED;
    if (result == -1) {
      this->m_bCmdSuccess = true;
      if (this->m_deviceType == 2) {
        this->m_bFormatted = 1;
        this->m_nFiles = 0;
        this->m_bChanged = true;
        this->m_bInserted = true;
        this->m_bDirValid = false;
        return;
      }
    }
    else {
      if (result != -2) {
        if (result != -5) {
          return;
        }
        iVar2 = this->m_lastType;
        iVar1 = this->m_deviceType;
        this->m_bCmdSuccess = true;
        goto LAB_002b2e6c;
      }
      this->m_bCmdSuccess = true;
      if (this->m_deviceType == 2) {
        this->m_bInserted = true;
        this->m_freeClusters = 0;
        this->m_bChanged = true;
        goto LAB_002b2e80;
      }
    }
LAB_002b2e74:
    this->m_bChanged = true;
    this->m_freeClusters = 0;
  }
  else {
    if (result != 0) {
      return;
    }
    iVar2 = this->m_deviceType;
    if (iVar2 == 2) {
      this->m_bInserted = true;
      return;
    }
    iVar1 = this->m_lastType;
LAB_002b2e6c:
    if (iVar1 != iVar2) goto LAB_002b2e74;
    this->m_freeClusters = 0;
  }
  this->m_bInserted = false;
LAB_002b2e80:
  this->m_bFormatted = 0;
  this->m_bDirValid = false;
  this->m_nFiles = 0;
  return;
}

// 0x2b3cf0 CMemoryUnitPS2::~CMemoryUnitPS2
CMemoryUnitPS2::~CMemoryUnitPS2() {

  return;
}

// 0x2b3d20 CMemoryUnitPS2::Release
void CMemoryUnitPS2::Release() {
	if (this->m_pAccess != nullptr) {
		__builtin_delete(this->m_pAccess); // no destructor call on the PS2
		this->m_pAccess = nullptr;
	}
	int cmds = 0;
	int rslt = 0;
	sceMcSync(0, &cmds, &rslt);
	sceMcEnd();
	if (this->m_pDirList != nullptr) {
		free_dbg(this->m_pDirList);
		this->m_pDirList = nullptr;
	}
	if (this->m_pDirEntry != nullptr) {
		free_dbg(this->m_pDirEntry);
		this->m_pDirEntry = nullptr;
	}
	this->m_bInitialised = false;
}

// 0x2b3da8 CMemoryUnitPS2::BytesFree
uint32 CMemoryUnitPS2::BytesFree() {
  uint32 uVar1;
  
  if (2 < this->m_freeClusters) {
    return this->m_freeClusters << 10;
  }
  uVar1 = 0;
  if ((this->m_bInserted != false) && (uVar1 = 0x7d0000, this->m_bFormatted != 0)) {
    uVar1 = 0;
  }
  return uVar1;
}

// 0x2b3de0 CMemoryUnitPS2::FindFirstDirectory
RI_HMUFILE CMemoryUnitPS2::FindFirstDirectory(struct MUEntry &info) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HMUFILE handle;
	auto *info__p = &info;
  bool bVar1;
  int iVar2;
  RI_HMUFILE handle;
  
  handle = 0;
  bVar1 = (this)->FindNextDirectory(handle, *(info__p));
  if (bVar1) {
    iVar2 = handle + 1;
  }
  else {
    iVar2 = -1;
  }
  return iVar2;
}

// 0x2b3e30 CMemoryUnitPS2::ReadFile
bool CMemoryUnitPS2::ReadFile(char *szFilename, void *pData, uint32 length) {
	// locals in the PS2 build (incl. inlined callees):
	// char filename[64];
	// int res;
  int waitForIdle;
  uint32 readFile;
  char filename [64];
  
  waitForIdle = this->WaitForIdle();
  if (waitForIdle != 0) {
    return false;
  }
  sprintf(filename,(char *)"%s/%s",this->m_path,szFilename);
  readFile = (this->m_pAccess)->ReadFile(filename, pData, length);
  if (this->m_eMode == EMemoryUnitMode_Asynchronous) {
    if (readFile == 0) {
      return true;
    }
  }
  else {
    if (readFile == length) {
      return true;
    }
    if (-1 < (int)readFile) {
      this->m_lastError = MUERR_CORRUPTDATA;
      return false;
    }
  }
  if ((int)readFile < -9) {
    if (this->m_bInserted != false) {
      this->m_bChanged = true;
    }
    this->m_bInserted = false;
  }
  else {
    if (readFile != 0xffffffff) {
      if (readFile == 0xfffffffe) {
        this->m_bFormatted = 0;
        this->InvalidateDirectory();
        return false;
      }
      return false;
    }
    this->m_bInserted = false;
    this->m_bChanged = true;
  }
  this->InvalidateDirectory();
  return false;
}

// 0x2b3f60 CMemoryUnitPS2::WriteFile
bool CMemoryUnitPS2::WriteFile(char *szFilename, void *pData, uint32 length) {
	// locals in the PS2 build (incl. inlined callees):
	// char filename[64];
	// int res;
  int waitForIdle;
  uint32 writeFile;
  char filename [64];
  
  waitForIdle = this->WaitForIdle();
  if (waitForIdle != 0) {
    return false;
  }
  sprintf(filename,(char *)"%s/%s",this->m_path,szFilename);
  writeFile = (this->m_pAccess)->WriteFile(filename, pData, length);
  if (this->m_eMode == EMemoryUnitMode_Asynchronous) {
    if (writeFile != 0) {
LAB_002b400c:
      if ((int)writeFile < -9) {
        if (this->m_bInserted != false) {
          this->m_bChanged = true;
        }
        this->m_bInserted = false;
      }
      else {
        if (writeFile != 0xffffffff) {
          if (writeFile == 0xfffffffe) {
            this->m_bFormatted = 0;
            this->InvalidateDirectory();
            return false;
          }
          return false;
        }
        this->m_bInserted = false;
        this->m_bChanged = true;
      }
      this->InvalidateDirectory();
      return false;
    }
  }
  else if (writeFile != length) goto LAB_002b400c;
  this->InvalidateDirectory();
  return true;
}

// 0x2b4088 CMemoryUnitPS2::RenameFile
bool CMemoryUnitPS2::RenameFile(char *pOldName, char *pNewName) {
	// locals in the PS2 build (incl. inlined callees):
	// char filename[64];
	// int res;
  bool bVar2;
  int res;
  char filename [64];
  
  res = this->WaitForIdle();
  bVar2 = false;
  if (res == 0) {
    sprintf(filename,(char *)"%s/%s",this->m_path,pOldName);
    res = (this->m_pAccess)->RenameFile(filename, pNewName);
    if (res == 0) {
      this->InvalidateDirectory();
      bVar2 = true;
    }
    else {
      if (res < -9) {
        if (this->m_bInserted != false) {
          this->m_bChanged = true;
        }
        this->m_bInserted = false;
      }
      else {
        if (res != -1) {
          if (res == -2) {
            this->m_bFormatted = 0;
            this->InvalidateDirectory();
            return false;
          }
          return false;
        }
        this->m_bInserted = false;
        this->m_bChanged = true;
      }
      this->InvalidateDirectory();
      bVar2 = false;
    }
  }
  return bVar2;
}

// 0x2b4180 CMemoryUnitPS2::Format
bool CMemoryUnitPS2::Format() {
	// locals in the PS2 build (incl. inlined callees):
	// int res;
  bool bVar2;
  int res;
  
  res = this->WaitForIdle();
  bVar2 = false;
  if (res == 0) {
    res = (this->m_pAccess)->Format();
    if (res == 0) {
      this->InvalidateDirectory();
      bVar2 = true;
    }
    else {
      if (res < -9) {
        if (this->m_bInserted != false) {
          this->m_bChanged = true;
        }
        this->m_bInserted = false;
      }
      else {
        if (res != -1) {
          if (res == -2) {
            this->m_bFormatted = 0;
            this->InvalidateDirectory();
            return false;
          }
          return false;
        }
        this->m_bInserted = false;
        this->m_bChanged = true;
      }
      this->InvalidateDirectory();
      bVar2 = false;
    }
  }
  return bVar2;
}

// 0x2b4240 CMemoryUnitPS2::CheckCompletionState
bool CMemoryUnitPS2::CheckCompletionState() {
	int cmd = 0;
	int rslt = 0;
	int res = sceMcSync(1, &cmd, &rslt);
	if (res == -1) {
		this->m_bCmdSuccess = true;
		return true;
	}
	if (res == 0) return false;
	this->SetCompletionState(cmd, rslt);
	return true;
}

// 0x2b42b0 CMemoryUnitPS2::InvalidateDirectory
void CMemoryUnitPS2::InvalidateDirectory() {
  this->m_idleDelay = 0;
  this->m_bDirValid = false;
  this->m_nFiles = 0;
  this->m_nUserFiles = 0;
  this->m_entriesFree = 0;
  return;
}

// 0x2b42c8 CMemoryUnitPS2::Error
bool CMemoryUnitPS2::Error() {
	// locals in the PS2 build (incl. inlined callees):
	// MU_ERROR err;
  bool isBusy;
  MU_ERROR MVar2;
  
  MVar2 = MUOK;
  if (this->m_bInserted == false) {
    MVar2 = MUERR_NODEVICE;
  }
  else if (this->m_bFormatted == 0) {
    MVar2 = MUERR_UNFORMATTED;
  }
  else if (this->m_bChanged == false) {
    isBusy = (this)->IsBusy();
    if (isBusy) {
      MVar2 = MUERR_BUSY;
    }
  }
  else {
    MVar2 = MUERR_DEVICECHANGED;
  }
  this->m_lastError = MVar2;
  return MVar2 != MUOK;
}

// 0x2b4348 CMemoryUnitPS2::WaitForIdle
int CMemoryUnitPS2::WaitForIdle() {
  bool isBusy;
  
  while( true ) {
    isBusy = (this)->IsBusy();
    if (!isBusy) {
      return 0;
    }
    if (this->m_bChanged != false) break;
    if (this->m_bFormatted == 0) {
      return -2;
    }
    (this)->Update();
  }
  return -1;
}

// 0x2b43c0 CMemoryUnitPS2::ProcessDirectoryListing
void CMemoryUnitPS2::ProcessDirectoryListing() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  unsigned char *puVar1;
  long lVar2;
  int iVar3;
  int iVar4;
  
  this->m_nUserFiles = 0;
  iVar4 = 0;
  if (0 < this->m_nFiles) {
    iVar3 = 0;
    do {
      lVar2 = strcmp((const char *)(this->m_pDirList->EntryName + iVar3), (char *)".");
      if ((lVar2 == 0) || (lVar2 = strcmp((const char *)(this->m_pDirList->EntryName + iVar3), (char *)".."), lVar2 == 0) ) {
        puVar1 = this->m_pDirList->EntryName + iVar3 + -10;
        puVar1[0] = '\x1f';
        puVar1[1] = '\x1f';
      }
      else {
        puVar1 = this->m_pDirList->EntryName + iVar3 + -10;
        puVar1[0] = '\0';
        puVar1[1] = '\0';
        this->m_nUserFiles = this->m_nUserFiles + 1;
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + 0x40;
    } while (iVar4 < this->m_nFiles);
  }
  return;
}

// 0x2b4498 CMemoryUnitPS2::SetDirectory
bool CMemoryUnitPS2::SetDirectory(char *szDirectory) {
	if (!((uint32)(strlen(szDirectory) - 1) < 8)) {
		return false;
	}
	char *productCode = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetProductCode(); // vtable[16]
	sprintf(this->m_path, (char *)"%s%s", productCode, szDirectory);
	this->m_idleDelay = 0;
	this->m_bDirValid = false;
	this->m_nFiles = 0;
	this->m_nUserFiles = 0;
	this->m_entriesFree = 0;
	return true;
}

// 0x2b4548 CMemoryUnitPS2::SetDirectory
bool CMemoryUnitPS2::SetDirectory(char *szProductCode, char *szDirectory) {
  bool bVar1;
  int strlen2;
  
  strlen2 = strlen(szDirectory);
  bVar1 = strlen2 - 1U < 8;
  if (bVar1) {
    sprintf(this->m_path,(char *)"%s%s",szProductCode,szDirectory);
    this->m_idleDelay = 0;
    this->m_bDirValid = false;
    this->m_nFiles = 0;
    this->m_nUserFiles = 0;
    this->m_entriesFree = 0;
  }
  return bVar1;
}

// 0x2b45d0 CMemoryUnitPS2::SetCopyProtection
void CMemoryUnitPS2::SetCopyProtection(bool bProtected) {
  if (bProtected) {
    (this->m_attr).AttrFile = 0x2f;
    return;
  }
  (this->m_attr).AttrFile = 0x27;
  return;
}

// 0x2b45f0 CMemoryUnitPS2::CalcSpaceRequired
uint32 CMemoryUnitPS2::CalcSpaceRequired(uint32 nFiles, uint32 dataSize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 clusters;
  return ((nFiles + 1 >> 1) + 2 + (dataSize + 0x3ff >> 10)) * 0x400;
}

// 0x2b4610 CMemoryUnitPS2::CalcFileSize
uint32 CMemoryUnitPS2::CalcFileSize(uint32 dataSize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 clusters;
  return dataSize + 0x3ff & 0xfffffc00;
}

// 0x2b4620 CMemoryUnitPS2::GetFreeEntries
uint32 CMemoryUnitPS2::GetFreeEntries() {
  return this->m_entriesFree;
}

// 0x2b4628 CMemoryUnitPS2::GetDir
bool CMemoryUnitPS2::GetDir(char *szSearch, int index, int count, struct sceMcTblGetDir *listing) {
	int tries = 0;
	for (;;) {
		int res = sceMcGetDir(this->m_port, this->m_slot, szSearch, index, count, listing);
		tries = tries + 1;
		if (res == 0) return true;
		if (2 < tries) return false;
	}
}

