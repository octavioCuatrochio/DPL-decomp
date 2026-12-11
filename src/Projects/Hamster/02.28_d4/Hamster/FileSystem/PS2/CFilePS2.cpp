// STATUS: PORTED (PS2-only FileSeek/FileRead/FileReadIOP/FileBusy translated, all PASS)
// note (retest 2026-12-11, ticked per policy): IssueCommand/QueueRequest/HandleCommand 1-3 garbage trials: untyped <bytes> object layout, garbage queue size, literal not mapped back
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/FileSystem/PS2/CFilePS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/FileSystem/PS2/CFilePS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"

// 0x2b7360 CFilePS2::CFilePS2
CFilePS2::CFilePS2() {
  void *pvVar1;
  
                    /* end of inlined section */

  pvVar1 = _7hamster_g_aSingletons[2];
  (this->cmd).cmd = CMD_NONE;
  (this->pFileSys).m_pPointer = (struct CFileSystemPS2 *)(pvVar1);
  this->nFilesOpened = 0;
  this->bFileOpen = false;
  this->bBusy = false;
  this->bCommandWaiting = false;
  this->bDiscError = false;
  this->bHighPriority = false;
  this->fileLSN = 0;
  _8CFilePS2_rMode.trycount = '\x04';
  _8CFilePS2_rMode.spindlctrl = '\x01';
  _8CFilePS2_rMode.datapattern = '\0';
}

// 0x2b73c0 CFilePS2::HandleCommand
bool CFilePS2::HandleCommand() {
  byte bVar1;
  FileCmdType FVar2;
  bool bVar3;
  char cVar4;
  CFileSystemPS2 *pCVar5;
  
  if (this->bFileOpen == false) {
    return true;
  }
  if (this->bBusy == false) {
    return true;
  }
  if (this->bCommandWaiting == false) {
    cVar4 = this->bDiscError;
  }
  else {
    this->IssueCommand();
    cVar4 = this->bDiscError;
  }
  if (cVar4 != '\0') {
    CAutoPtr_IUserCommand_int_ noSender{nullptr};
    ((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"filesys_error", noSender); // vtable[5]
    this->bDiscError = false;
    this->ReIssueCommand();
  }
  if (this->bCommandWaiting == false) {
    if (this->bDiscError == false) {
      bVar3 = this->FileBusy(this->fileHandle);
      this->bBusy = bVar3;
      cVar4 = this->bBusy;
    }
    else {
      cVar4 = this->bBusy;
    }
  }
  else {
    cVar4 = this->bBusy;
  }
  if (cVar4 != '\0') {
    bVar1 = this->bBusy;
    goto LAB_002b74a4;
  }
  FVar2 = (this->cmd).cmd;
  if ((int)FVar2 < 4) {
    if (1 < (int)FVar2) {
      this->filePos = this->filePos + (this->cmd).length;
      goto LAB_002b7498;
    }
    pCVar5 = (this->pFileSys).m_pPointer;
  }
  else {
LAB_002b7498:
    pCVar5 = (this->pFileSys).m_pPointer;
  }
  pCVar5->m_bBusy = false;
  bVar1 = this->bBusy;
LAB_002b74a4:
  return (bool)(bVar1 ^ 1);
}

// 0x2b74b8 CFilePS2::MakeFilename
void CFilePS2::MakeFilename(char *out, char *in) {
	// locals in the PS2 build (incl. inlined callees):
	// char temp[260];
	char temp[260];
	strcpy(temp, in);
	for (char *c = temp; *c != '\0'; c++) { // strupr
		if (*c >= 'a' && *c <= 'z') {
			*c = (char)(*c - 'a' + 'A');
		}
	}
	CSystemConfig *config = (CSystemConfig *)_7hamster_g_aSingletons[8];
	if (strncasecmp(temp, "TERR:", 5) == 0) {
		CFileSystemPS2 *fs = this->pFileSys.m_pPointer;
		char *territory = config->GetTerritoryString(); // vtable[20]
		sprintf(out, "%sTERRITORY\\%s\\%s", fs->m_imgPath, territory, temp + 5);
	}
	else if (strncasecmp(temp, "LANG:", 5) == 0) {
		CFileSystemPS2 *fs = this->pFileSys.m_pPointer;
		char *territory = config->GetTerritoryString();
		char *language = config->GetTextLanguageString(); // vtable[23]
		sprintf(out, "%sTERRITORY\\%s\\LOCALE\\%s\\%s", fs->m_imgPath, territory, language, temp + 5);
	}
	else if (strncasecmp(temp, "AUDIO:", 6) == 0) {
		CFileSystemPS2 *fs = this->pFileSys.m_pPointer;
		char *territory = config->GetTerritoryString();
		char *language = config->GetAudioLanguageString(); // vtable[27]
		sprintf(out, "%sTERRITORY\\%s\\LOCALE\\%s\\%s", fs->m_imgPath, territory, language, temp + 6);
	}
	else {
		sprintf(out, "%s%s", this->pFileSys.m_pPointer->m_imgPath, temp);
	}
}

// 0x2b7898 CFilePS2::~CFilePS2
CFilePS2::~CFilePS2() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  if (this->bFileOpen != false) {
    this->Close();
  }
  (this->pFileSys).m_pPointer = nullptr;

  return;
}

// 0x2b7900 CFilePS2::Open
bool CFilePS2::Open(char *szName, OPENMODE mode) {
  bool bVar1;
  int fileOpen2;
  
  bVar1 = false;
  if (this->bBusy == false) {
    fileOpen2 = this->FileOpen(szName, mode);
    this->fileHandle = fileOpen2;
    if (fileOpen2 < 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
      this->bFileOpen = true;
    }
  }
  return bVar1;
}

// 0x2b7950 CFilePS2::Read
bool CFilePS2::Read(void *addr, uint32 length) {
  int filePos2;
  bool bVar2;
  uint uVar3;
  
  bVar2 = false;
  if ((this->bFileOpen != false) && (bVar2 = false, this->bBusy == false)) {
    uVar3 = length + 0x7ff & 0xfffff800;
    if (uVar3 == 0) {
      bVar2 = true;
    }
    else {
      filePos2 = this->filePos;
      if (this->fileSize < filePos2 + uVar3) {
        bVar2 = false;
      }
      else {
        (this->cmd).cmd = CMD_READ;
        (this->cmd).offset = (long)filePos2 & 0xfffffffffffff800;
        (this->cmd).addr = addr;
        (this->cmd).length = uVar3;
        this->QueueRequest();
        bVar2 = true;
      }
    }
  }
  return bVar2;
}

// 0x2b79e0 CFilePS2::ReadIOP
bool CFilePS2::ReadIOP(void *addr, uint32 length) {
  int filePos2;
  bool bVar2;
  uint uVar3;
  
  bVar2 = false;
  if ((this->bFileOpen != false) && (bVar2 = false, this->bBusy == false)) {
    filePos2 = this->filePos;
    uVar3 = length + 0x7ff & 0xfffff800;
    if (this->fileSize < filePos2 + uVar3) {
      bVar2 = false;
    }
    else {
      (this->cmd).cmd = CMD_READ_IOP;
      (this->cmd).offset = (long)filePos2 & 0xfffffffffffff800;
      (this->cmd).addr = addr;
      (this->cmd).length = uVar3;
      this->QueueRequest();
      bVar2 = true;
    }
  }
  return bVar2;
}

// 0x2b7a60 CFilePS2::Seek
int32 CFilePS2::Seek(int32 offset, SEEKMODE mode) {
	// locals in the PS2 build (incl. inlined callees):
	// SEEKMODE m1;
  int iVar1;
  SEEKMODE SVar2;
  
  iVar1 = -1;
  if ((this->bFileOpen != false) && (iVar1 = -1, this->bBusy == false)) {
    SVar2 = (SEEKMODE)(mode & SEEKMODE_MASK);
    if (SVar2 == SEEKMODE_CUR) {
      this->filePos = this->filePos + offset;
    }
    else if (SVar2 == SEEKMODE_SET) {
      this->filePos = offset;
    }
    else {
      if (SVar2 != SEEKMODE_END) {
        return -1;
      }
      this->filePos = this->fileSize - offset;
    }
    if (this->filePos < 0) {
      this->filePos = 0;
    }
    if (this->fileSize < (uint)this->filePos) {
      this->filePos = this->fileSize;
    }
    iVar1 = this->filePos;
    if (mode < SEEKMODE_SET) {
      (this->cmd).cmd = CMD_SEEK;
      (this->cmd).addr = 0;
      (this->cmd).length = 0;
      (this->cmd).offset = (long)iVar1 & 0xfffffffffffff800;
      this->QueueRequest();
      iVar1 = this->filePos;
    }
  }
  return iVar1;
}

// 0x2b7b38 CFilePS2::Close
bool CFilePS2::Close() {
  bool bVar1;
  
  if (this->bFileOpen == false) {
    bVar1 = false;
  }
  else {
    while (bVar1 = (this)->HasIOCompleted(), !bVar1) {
    }
    this->FileClose(this->fileHandle);
    this->bFileOpen = false;
    this->fileHandle = -1;
    bVar1 = true;
  }
  return bVar1;
}

// 0x2b7ba8 CFilePS2::GetSize
int32 CFilePS2::GetSize() {
  if (this->bFileOpen == false) {
    return -1;
  }
  return this->fileSize;
}

// 0x2b7bc8 CFilePS2::HasIOCompleted
bool CFilePS2::HasIOCompleted() {
  byte bVar1;
  
  if (this->bFileOpen == false) {
    bVar1 = 1;
  }
  else {
    ((CFileSystemPS2 *)((this->pFileSys).m_pPointer))->HandleRequests();
    bVar1 = this->bBusy ^ 1;
  }
  return (bool)bVar1;
}

// 0x2b7c08 CFilePS2::QueueRequest
void CFilePS2::QueueRequest() {
  ((CFileSystemPS2 *)((this->pFileSys).m_pPointer))->QueueRequest(this, this->bHighPriority);
  this->bBusy = true;
  this->bCommandWaiting = true;
  return;
}

// 0x2b7c48 CFilePS2::IssueCommand
void CFilePS2::IssueCommand() {
  this->bCommandWaiting = false;
  ((this->pFileSys).m_pPointer)->m_bBusy = true;
  this->ReIssueCommand();
  return;
}

// 0x2b7c78 CFilePS2::ReIssueCommand
void CFilePS2::ReIssueCommand() {
  FileCmdType FVar1;
  bool bVar2;
  
  FVar1 = (this->cmd).cmd;
  if (FVar1 == CMD_READ) {
    bVar2 = this->FileRead(this->fileHandle, (uint)(this->cmd).offset, (this->cmd).length, (this->cmd).addr);
  }
  else {
    if ((int)FVar1 < 3) {
      if (FVar1 != CMD_SEEK) {
        return;
      }
      bVar2 = this->FileSeek(this->fileHandle, (uint)(this->cmd).offset);
      if (bVar2) {
        return;
      }
      this->bDiscError = true;
      return;
    }
    if (FVar1 != CMD_READ_IOP) {
      return;
    }
    bVar2 = this->FileReadIOP(this->fileHandle, (uint)(this->cmd).offset, (this->cmd).length, (this->cmd).addr);
  }
  if (bVar2 == false) {
    this->bDiscError = true;
  }
  return;
}

// 0x2b7d40 CFilePS2::EndOfFile
bool CFilePS2::EndOfFile() {
  return this->actualFileSize <= (uint)this->filePos;
}

// 0x2b7d58 CFilePS2::SetHighPriority
void CFilePS2::SetHighPriority() {
  this->bHighPriority = true;
  return;
}

// 0x2b7d68 CFilePS2::FileOpen
int CFilePS2::FileOpen(char *szName, OPENMODE unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FILEINFO fi;
	// char filename[280];
  bool bVar1;
  int iVar2;
  FILEINFO fi;
  char filename [280];
  
  this->MakeFilename(filename, szName);
  bVar1 = ((CFileSystemPS2 *)((this->pFileSys).m_pPointer))->CFileSystemPS2::SearchFile(filename, fi);
  if (bVar1) {
    iVar2 = this->nFilesOpened;
    this->fileLSN = (uint32)((fi.offset << 0x15) >> 0x20);
    this->nFilesOpened = iVar2 + 1;
    this->fileSize = fi.size + 0x7ff & 0xfffff800;
    this->bFileOpen = true;
    this->actualFileSize = fi.size;
    this->filePos = 0;
  }
  else {
    iVar2 = -1;
  }
  return iVar2;
}

// 0x2b7e08 CFilePS2::FileSeek
bool CFilePS2::FileSeek(int handle, uint offset) {
	return sceCdSeek(offset >> 0xb) != 0;
}

// 0x2b7e28 CFilePS2::FileRead
bool CFilePS2::FileRead(int handle, uint offset, uint length, void *addr) {
	return sceCdRead(this->fileLSN + (offset >> 0xb), length >> 0xb, addr, &CFilePS2::rMode) != 0;
}

// 0x2b7e60 CFilePS2::FileReadIOP
bool CFilePS2::FileReadIOP(int handle, uint offset, uint length, void *iopAddr) {
	return sceCdReadIOPm(this->fileLSN + (offset >> 0xb), length >> 0xb, iopAddr, &CFilePS2::rMode) != 0;
}

// 0x2b7e98 CFilePS2::FileBusy
bool CFilePS2::FileBusy(int handle) {
	if (sceCdSync(1) != 0) return true; // still reading
	int err;
	do {
		err = sceCdGetError();
	} while (err == -1);
	if (err == 0) return false;
	this->bDiscError = true;
	return true;
}

// 0x2b7f10 CFilePS2::FileClose
bool CFilePS2::FileClose(int handle) {
  return true;
}

