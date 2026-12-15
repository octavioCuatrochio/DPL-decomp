// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x1dc5d0 0x1dc778 0x1dd808 (PS2 crashes on random input; reviewed vs asm) | 0x1dc778 asm-reviewed 2026-12-12 ("PS2D" built by sb stores)
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/MCBasePS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/MCBasePS2.cpp
#include <cstring>
#include <cstdio>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// Inlined UTF16 string ops shared by SetActiveFilePrefix / SetActiveFile: uname = m_utfDirectoryName + utfName.
static void buildTitle(CMemoryUnitBase *mu, unsigned short *uname, UTF16 *utfName) {
	UTF16 *src = mu->m_utfDirectoryName;
	unsigned short *dst = uname;
	while (*src != 0) {
		*dst++ = *src++;
	}
	*dst = 0;
	dst = uname;
	while (*dst != 0) {
		dst++;
	}
	while (*utfName != 0) {
		*dst++ = *utfName++;
	}
	*dst = 0;
}

// m_utfFileTitle = utfName (skipped when they are the same buffer)
static void copyFileTitle(CMemoryUnitBase *mu, UTF16 *utfName) {
	if (mu->m_utfFileTitle != utfName) {
		unsigned short *title = mu->m_utfFileTitle;
		while (*utfName != 0) {
			*title++ = *utfName++;
		}
		*title = 0;
	}
}

// Inlined "free the temp buffer" (IRenderer vtable[24] WereAllDoomed)
static void freeTempBuffer(CMemoryUnitBase *mu) {
	if (mu->m_pTempBuffer != nullptr) {
		((IRenderer *)_7hamster_g_aSingletons[4])->WereAllDoomed(mu->m_pTempBuffer);
		mu->m_pTempBuffer = nullptr;
	}
}

// 0x1dc548 CMemoryUnitBase::CMemoryUnitBase
CMemoryUnitBase::CMemoryUnitBase() {

  this->m_uTRCSize = 0xffffffff;
  this->m_saveState = eSaveState_Failed;
  this->m_deleteState = eDeleteState_Failed;
  this->m_formatState = eFormatState_Failed;
  this->m_saveFileState = eSaveFileState_Failed;
  (this->m_piMU).m_pPointer = nullptr;
  this->m_utfFileTitle[0] = 0;
  this->m_pIconData = 0;
  this->m_uIconSize = 0xffffffff;
  this->m_uSysSize = 0xffffffff;
  this->m_szDirectory[0] = '\0';
  this->m_nFiles = 0;
  this->m_pageIndex = 0;
  this->m_uTitleBreak = 0;
  this->m_utfDirectoryName = nullptr;
  this->m_loadState = eLoadState_Failed;
  this->m_loadFileState = eLoadFileState_Failed;
  this->m_szTRCFile[0] = '\0';
  this->m_pTempBuffer = 0;
  this->m_pFileList = nullptr;
  this->m_nFilesInList = 0;
  this->m_uCurrentFile = 0;
}

// 0x1dc5d0 CMemoryUnitBase::SetActiveFilePrefix
void CMemoryUnitBase::SetActiveFilePrefix(char *szDirectoryPrefix, UTF16 *utfName) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned short uname[32];
	// char fname[16];
	// char directory[32];
	// UTF16 *dest;
	// UTF16 *src;
	// char *dest;
	// UTF16 c;
	unsigned short uname[32];
	char fname[16];
	char directory[32];
	buildTitle(this, uname, utfName);
	this->SetTitle(uname, this->m_uTitleBreak);
	// ASCII file name from utfName: characters >= 0x80 become '?'
	char *out = fname;
	UTF16 *in = utfName;
	while (*in != 0) {
		unsigned short c = *in++;
		*out++ = (char)(c < 0x80 ? c : 0x3f);
	}
	*out = '\0';
	sprintf(directory, "%s%s", szDirectoryPrefix, fname);
	this->SetDirectory(directory);
	copyFileTitle(this, utfName);
}

// 0x1dc778 CMemoryUnitBase::SetTitle
void CMemoryUnitBase::SetTitle(UTF16 *szTitle, uint32 offsetLF) {
	// locals in the PS2 build (incl. inlined callees):
	// int bgColours[4][4];
	// float lightDirs[3][4];
	// float lightCols[3][4];
	// _iconVu0FVECTOR ambientCol;
	// char ascii[33];
	// char *dest;
	// UTF16 *utf;
	// UTF16 c;
	// local initialisers copied from .rodata 0x43b5d8..0x43b687 (values read from the PS2 ELF)
	static const int bgColours[4][4] = {{100, 100, 100, 0}, {0, 0, 0, 0}, {100, 100, 100, 0}, {0, 0, 0, 0}};
	static const float lightDirs[3][4] = {{-1.0f, 1.0f, -1.0f, 0.0f}, {1.0f, 0.0f, 1.0f, 0.0f}, {0.0f, -1.0f, 0.0f, 0.0f}};
	static const float lightCols[3][4] = {{1.0f, 1.0f, 0.5f, 0.0f}, {0.4f, 0.4f, 1.0f, 0.0f}, {0.4f, 0.3f, 0.3f, 0.0f}};
	static const float ambientCol[4] = {0.4f, 0.4f, 0.4f, 0.0f};
	memset(&this->m_sys, 0, 0x3c4);
	memcpy(this->m_sys.Head, "PS2D", 4);
	this->m_sys.OffsLF = (unsigned short)(offsetLF << 1); // UTF16 offset in bytes
	this->m_sys.TransRate = 0x60;
	for (int row = 0; row < 4; row++) {
		for (int i = 0; i < 4; i++) {
			this->m_sys.BgColor[row][i] = bgColours[row][i];
		}
	}
	for (int row = 0; row < 3; row++) {
		for (int i = 0; i < 4; i++) {
			this->m_sys.LightDir[row][i] = lightDirs[row][i];
		}
	}
	for (int row = 0; row < 3; row++) {
		for (int i = 0; i < 4; i++) {
			this->m_sys.LightColor[row][i] = lightCols[row][i];
		}
	}
	for (int i = 0; i < 4; i++) {
		this->m_sys.Ambient[i] = ambientCol[i];
	}
	// ASCII title (characters >= 0x80 become '?'), converted to Shift-JIS
	char ascii[33];
	char *out = ascii;
	while (*szTitle != 0) {
		unsigned short c = *szTitle++;
		*out++ = (char)(c < 0x80 ? c : 0x3f);
	}
	*out = '\0';
	ASCII2SJIS((uint16 *)this->m_sys.TitleName, ascii);
	memcpy(this->m_sys.FnameView, "icon.ico", 9);
	memcpy(this->m_sys.FnameCopy, "icon.ico", 9);
	memcpy(this->m_sys.FnameDel, "icon.ico", 9);
}

// 0x1dcb78 CMemoryUnitBase::LoadData
int CMemoryUnitBase::LoadData() {
	// locals in the PS2 build (incl. inlined callees):
	// int ret;
	// int result;
  IMemoryUnitPS2 *pIVar1;
  bool validateData;
  SFileData *pSVar4;
  int iVar5;
  uint uVar6;
  long isBusy;
  
  switch(this->m_loadState) {
  case eLoadState_Start:
    pIVar1 = (this->m_piMU).m_pPointer;
    isBusy = (pIVar1)->IsBusy();
    if (isBusy != 0) {
      return 1;
    }
    validateData = this->ValidateData();
    if (validateData) goto LAB_001dcc60;
    goto LAB_001dcc94;
  case eLoadState_Read:
    this->m_loadFileState = eLoadFileState_Start;
    this->m_loadState = eLoadState_ReadFile;
    this->CleanupAfterError();
  case eLoadState_ReadFile:
    pSVar4 = this->m_pFileList + this->m_uCurrentFile;
    iVar5 = this->LoadFile(pSVar4->szFilename, pSVar4->pData, pSVar4->uDataSize, true, false);
    if (iVar5 == 0) {
      uVar6 = this->m_uCurrentFile + 1;
      this->m_uCurrentFile = uVar6;
      if (uVar6 < this->m_nFilesInList) {
LAB_001dcc60:
        this->m_loadState = eLoadState_Read;
      }
      else {
        this->m_loadState = eLoadState_Done;
      }
    }
    else {
      if (-1 < iVar5) {
        return 1;
      }
      if (iVar5 == -1) {
        this->m_loadState = eLoadState_Failed;
      }
      else {
        if (iVar5 != -2) {
          return 1;
        }
LAB_001dcc94:
        this->m_loadState = eLoadState_Corrupt;
      }
    }
    iVar5 = 1;
    break;
  default:
    iVar5 = -1;
    break;
  case eLoadState_Corrupt:
    iVar5 = -2;
    break;
  case eLoadState_Done:
    iVar5 = 0;
  }
  return iVar5;
}

// 0x1dccc8 CMemoryUnitBase::SaveData
int CMemoryUnitBase::SaveData() {
	// locals in the PS2 build (incl. inlined callees):
	// int ret;
	// int result;
  IMemoryUnitPS2 *pIVar1;
  SFileData *pSVar3;
  uint uVar4;
  ESaveState EVar5;
  int iVar6;
  long lVar7;
  ESaveState EVar8;
  ESaveState EVar9;
  
  switch(this->m_saveState) {
  case eSaveState_Start:
  case eSaveState_Start_AS:
    pIVar1 = (this->m_piMU).m_pPointer;
    lVar7 = (pIVar1)->IsBusy();
    if (lVar7 != 0) {
      return 1;
    }
    EVar5 = this->m_saveState;
    EVar8 = eSaveState_Write_AS;
    EVar9 = eSaveState_Write;
    goto LAB_001dcdc4;
  case eSaveState_Write:
  case eSaveState_Write_AS:
    EVar5 = eSaveState_WriteFile_AS;
    this->m_saveFileState = eSaveFileState_Start;
    if (this->m_saveState == eSaveState_Write) {
      EVar5 = eSaveState_WriteFile;
    }
    this->m_saveState = EVar5;
    this->CleanupAfterError();
  case eSaveState_WriteFile:
  case eSaveState_WriteFile_AS:
    pSVar3 = this->m_pFileList + this->m_uCurrentFile;
    iVar6 = this->SaveFile(pSVar3->szFilename, pSVar3->pData, pSVar3->uDataSize, true);
    if (iVar6 == 0) {
      uVar4 = this->m_uCurrentFile + 1;
      this->m_uCurrentFile = uVar4;
      if (uVar4 < this->m_nFilesInList) {
        EVar5 = this->m_saveState;
        EVar8 = eSaveState_Write_AS;
        EVar9 = eSaveState_Write;
      }
      else {
        EVar5 = this->m_saveState;
        EVar8 = eSaveState_Done;
        EVar9 = eSaveState_TRC;
        this->m_saveFileState = eSaveFileState_Start;
      }
      EVar5 = (ESaveState)(EVar5 ^ eSaveState_WriteFile);
LAB_001dcdc4:
      if (EVar5 == eSaveState_Start) {
        EVar8 = EVar9;
      }
      this->m_saveState = EVar8;
      return 1;
    }
    break;
  case eSaveState_Icon:
    iVar6 = this->SaveFile((char *)"icon.ico", this->m_pIconData, this->m_uIconSize, false);
    if (iVar6 == 0) {
      EVar5 = eSaveState_Sys;
LAB_001dce50:
      this->m_saveFileState = eSaveFileState_Start;
      this->m_saveState = EVar5;
      return 1;
    }
    break;
  case eSaveState_TRC:
    iVar6 = this->SaveFile(this->m_szTRCFile, this->m_pFileList->pData, this->m_uTRCSize, false);
    if (iVar6 == 0) {
      EVar5 = eSaveState_Icon;
      goto LAB_001dce50;
    }
    break;
  case eSaveState_Sys:
    iVar6 = this->SaveFile((char *)"icon.sys", &this->m_sys, this->m_uSysSize, false);
    if (iVar6 == 0) {
      EVar5 = eSaveState_Done;
      goto LAB_001dce50;
    }
    break;
  default:
    return -1;
  case eSaveState_Done:
    return 0;
  }
  if (iVar6 < 0) {
    this->m_saveState = eSaveState_Failed;
  }
  return 1;
}

// 0x1dce98 CMemoryUnitBase::DeleteData
int CMemoryUnitBase::DeleteData() {
	// locals in the PS2 build (incl. inlined callees):
	// char files[18][33];
	// int nEntries;
	// int nIndex;
	// struct MUEntry entry;
	// RI_HMUFILE handle;
	char (&files)[18][33] = CMemoryUnitBase__DeleteData__files;
	int &nEntries = CMemoryUnitBase__DeleteData__nEntries;
	int &nIndex = CMemoryUnitBase__DeleteData__nIndex;
	struct MUEntry entry;
	RI_HMUFILE handle;
	IMemoryUnitPS2 *mu;
	switch ((unsigned int)this->m_deleteState) {
	case eDeleteState_Start:
		if (this->m_piMU.m_pPointer->IsBusy()) {
			return 1;
		}
		mu = this->m_piMU.m_pPointer;
		nIndex = 0;
		nEntries = 0;
		handle = mu->FindFirstFile(entry);
		if (handle == -1) {
			this->m_deleteState = eDeleteState_DeleteDir;
			return 1;
		}
		do {
			int slot = nEntries;
			nEntries = nEntries + 1;
			strcpy(files[slot], entry.szFilename);
			if (nEntries == 0x12) {
				break;
			}
		} while (this->m_piMU.m_pPointer->FindNextFile(handle, entry));
		this->m_piMU.m_pPointer->FindNextFileClose(handle);
		this->m_deleteState = eDeleteState_Delete;
		return 1;
	case eDeleteState_Delete: {
		int slot = nIndex;
		nIndex = nIndex + 1;
		if (this->m_piMU.m_pPointer->DeleteFile(files[slot])) {
			this->m_deleteState = eDeleteState_Deleting;
			return 1;
		}
		break;
	}
	case eDeleteState_Deleting:
		if (!this->m_piMU.m_pPointer->HasIOCompleted()) {
			return 1;
		}
		if (!this->m_piMU.m_pPointer->GetResult()) {
			break;
		}
		if (nIndex == nEntries) {
			this->m_deleteState = eDeleteState_DeleteDir;
			return 1;
		}
		this->m_deleteState = eDeleteState_Delete;
		return 1;
	case eDeleteState_DeleteDir:
		if (this->m_piMU.m_pPointer->DeleteFile(nullptr)) { // null = the directory itself
			this->m_deleteState = eDeleteState_DeletingDir;
			return 1;
		}
		break;
	case eDeleteState_DeletingDir:
		if (!this->m_piMU.m_pPointer->HasIOCompleted()) {
			return 1;
		}
		if (this->m_piMU.m_pPointer->GetResult()) {
			this->m_deleteState = eDeleteState_Done;
			return 1;
		}
		break;
	case eDeleteState_Done:
		return 0;
	default:
		return -1;
	}
	this->m_deleteState = eDeleteState_Failed;
	return 1;
}

// 0x1dd130 CMemoryUnitBase::Format
int CMemoryUnitBase::Format() {
  IMemoryUnitPS2 *pIVar1;
  long lVar3;
  
  switch(this->m_formatState) {
  case eFormatState_Start:
    pIVar1 = (this->m_piMU).m_pPointer;
    lVar3 = (pIVar1)->IsBusy();
    if (lVar3 != 0) {
      return 1;
    }
    pIVar1 = (this->m_piMU).m_pPointer;
    lVar3 = (pIVar1)->Format();
    if (lVar3 != 0) {
      this->m_formatState = eFormatState_Formatting;
      return 1;
    }
    break;
  case eFormatState_Formatting:
    pIVar1 = (this->m_piMU).m_pPointer;
    lVar3 = (pIVar1)->HasIOCompleted();
    if (lVar3 == 0) {
      return 1;
    }
    pIVar1 = (this->m_piMU).m_pPointer;
    lVar3 = (pIVar1)->GetResult();
    if (lVar3 != 0) {
      this->m_formatState = eFormatState_WaitForIdle;
      return 1;
    }
    break;
  case eFormatState_WaitForIdle:
    pIVar1 = (this->m_piMU).m_pPointer;
    lVar3 = (pIVar1)->IsBusy();
    if (lVar3 == 0) {
      this->m_formatState = eFormatState_Done;
      return 1;
    }
    return 1;
  case eFormatState_Done:
    return 0;
  default:
    return -1;
  }
  this->m_formatState = eFormatState_Failed;
  return 1;
}

// 0x1dd258 CMemoryUnitBase::LoadFile
int CMemoryUnitBase::LoadFile(char *szFilename, void *pBuffer, uint32 dataSize, bool bCalcCRC, bool bVerifying) {
	switch ((unsigned int)this->m_loadFileState) {
	case eLoadFileState_Start: {
		void *buffer = ((IRenderer *)_7hamster_g_aSingletons[4])->OhMyGod(dataSize); // vtable[23]: temp alloc
		this->m_pTempBuffer = buffer;
		if (buffer == nullptr) {
			if (bVerifying) {
				this->m_loadFileState = eLoadFileState_Done;
				return 1;
			}
		} else if (this->m_piMU.m_pPointer->ReadFile(szFilename, buffer, dataSize)) {
			this->m_loadFileState = eLoadFileState_Reading;
			return 1;
		}
		break;
	}
	case eLoadFileState_Reading:
		if (!this->m_piMU.m_pPointer->HasIOCompleted()) {
			return 1;
		}
		if (!this->m_piMU.m_pPointer->GetResult()) {
			break;
		}
		if (bCalcCRC) {
			this->m_loadFileState = eLoadFileState_Verify;
			return 1;
		}
		memcpy(pBuffer, this->m_pTempBuffer, dataSize);
		this->m_loadFileState = eLoadFileState_Done;
		return 1;
	case eLoadFileState_Verify:
		if (!this->VerifyCRC(this->m_pTempBuffer, dataSize)) {
			this->m_loadFileState = eLoadFileState_Corrupt;
			return 1;
		}
		memcpy(pBuffer, this->m_pTempBuffer, dataSize);
		this->m_loadFileState = eLoadFileState_Done;
		return 1;
	case eLoadFileState_Failed:
		freeTempBuffer(this);
		return -1;
	case eLoadFileState_Corrupt:
		freeTempBuffer(this);
		return -2;
	case eLoadFileState_Done:
		freeTempBuffer(this);
		return 0;
	default:
		return 1;
	}
	this->m_loadFileState = eLoadFileState_Failed;
	return 1;
}

// 0x1dd478 CMemoryUnitBase::SaveFile
int CMemoryUnitBase::SaveFile(char *szFilename, void *pBuffer, uint32 dataSize, bool bCalcCRC) {
	// locals in the PS2 build (incl. inlined callees):
	// int ret;
	// int result;
	switch ((unsigned int)this->m_saveFileState) {
	case eSaveFileState_Start:
		if (bCalcCRC) {
			uint32 crc = this->CalcCRC(pBuffer, dataSize);
			memcpy(pBuffer, &crc, sizeof crc); // the CRC lives in the buffer's first word
		}
		if (this->m_piMU.m_pPointer->WriteFile(szFilename, pBuffer, dataSize)) {
			this->m_saveFileState = eSaveFileState_Writing;
			return 1;
		}
		break;
	case eSaveFileState_Writing:
		if (!this->m_piMU.m_pPointer->HasIOCompleted()) {
			return 1;
		}
		if (this->m_piMU.m_pPointer->GetResult()) {
			this->m_loadFileState = eLoadFileState_Start;
			this->m_saveFileState = eSaveFileState_Verify;
			return 1;
		}
		break;
	case eSaveFileState_Verify: {
		int result = this->LoadFile(szFilename, pBuffer, dataSize, bCalcCRC, true);
		if (result == 0) {
			this->m_saveFileState = eSaveFileState_Done;
			return 1;
		}
		if (result >= 0) {
			return 1;
		}
		break;
	}
	case eSaveFileState_Failed:
		freeTempBuffer(this);
		return -1;
	case eSaveFileState_Done:
		freeTempBuffer(this);
		return 0;
	default:
		return 1;
	}
	this->m_saveFileState = eSaveFileState_Failed;
	return 1;
}

// 0x1dd620 CMemoryUnitBase::ValidateData
bool CMemoryUnitBase::ValidateData() {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HMUFILE handle;
	// struct MUEntry entry;
	// bool bFoundTRC;
	// bool bFoundSys;
	// bool bFoundIcon;
	// uint uFoundFiles;
	// uint32 i;
	struct MUEntry entry;
	RI_HMUFILE handle = this->m_piMU.m_pPointer->FindFirstFile(entry);
	if (handle == -1) {
		return false;
	}
	bool foundTRC = false;
	bool foundSys = false;
	bool foundIcon = false;
	uint32 nDataFiles = 0;
	do {
		if (strcmp(entry.szFilename, this->m_szTRCFile) == 0) {
			if (entry.size == this->m_uTRCSize) {
				foundTRC = true;
			}
		} else if (strcmp(entry.szFilename, "icon.sys") == 0) {
			if (entry.size == this->m_uSysSize) {
				foundSys = true;
			}
		} else if (strcmp(entry.szFilename, "icon.ico") == 0) {
			if (entry.size == this->m_uIconSize) {
				foundIcon = true;
			}
		} else {
			for (uint32 i = 0; i < this->m_nFilesInList; i++) {
				if (strcmp(entry.szFilename, this->m_pFileList[i].szFilename) == 0 &&
				    entry.size == this->m_pFileList[i].uDataSize) {
					nDataFiles++;
					break;
				}
			}
		}
	} while (this->m_piMU.m_pPointer->FindNextFile(handle, entry));
	this->m_piMU.m_pPointer->FindNextFileClose(handle);
	return foundTRC && foundSys && foundIcon && nDataFiles == this->m_nFilesInList;
}

// 0x1dd808 CMemoryUnitBase::SetActiveFile
void CMemoryUnitBase::SetActiveFile(char *szDirectory, UTF16 *utfName) {
	unsigned short uname[32];
	buildTitle(this, uname, utfName);
	this->SetTitle(uname, this->m_uTitleBreak);
	this->SetDirectory(szDirectory);
	copyFileTitle(this, utfName);
}

// 0x1dd938 CMemoryUnitBase::SetDirectory
void CMemoryUnitBase::SetDirectory(char *szDirectory) {
	this->m_piMU.m_pPointer->SetDirectory(szDirectory);
	strcpy(this->m_szDirectory, szDirectory);
	char *productCode = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetProductCode(); // vtable[16]
	sprintf(this->m_szTRCFile, "%s%s", productCode, szDirectory);
}

// 0x1dd9d0 CMemoryUnitBase::InitLoad
void CMemoryUnitBase::InitLoad(uint32 nFilesInList, struct SFileData *pFileList) {
  this->m_pFileList = pFileList;
  this->m_nFilesInList = nFilesInList;
  this->m_loadState = eLoadState_Start;
  this->m_uCurrentFile = 0;
  return;
}

// 0x1dd9e8 CMemoryUnitBase::InitSave
void CMemoryUnitBase::InitSave(uint32 nFilesInList, struct SFileData *pFileList) {
  this->m_pFileList = pFileList;
  this->m_nFilesInList = nFilesInList;
  this->m_saveState = eSaveState_Start;
  this->m_uCurrentFile = 0;
  return;
}

// 0x1dda00 CMemoryUnitBase::InitAutoSave
void CMemoryUnitBase::InitAutoSave(uint32 nFilesInList, struct SFileData *pFileList) {
  this->m_pFileList = pFileList;
  this->m_saveState = eSaveState_Start_AS;
  this->m_nFilesInList = nFilesInList;
  this->m_uCurrentFile = 0;
  return;
}

// 0x1dda18 CMemoryUnitBase::InitDelete
void CMemoryUnitBase::InitDelete() {
  this->m_deleteState = eDeleteState_Start;
  return;
}

// 0x1dda20 CMemoryUnitBase::InitFormat
void CMemoryUnitBase::InitFormat() {
  this->m_formatState = eFormatState_Start;
  return;
}

// 0x1dda28 CMemoryUnitBase::CleanupAfterError
void CMemoryUnitBase::CleanupAfterError() {
	freeTempBuffer(this);
}

// 0x1dda70 CMemoryUnitBase::VerifyCRC
bool CMemoryUnitBase::VerifyCRC(void *pBuffer, int dataSize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 crc;
  uint32 uVar1;
  uint32 calcCRC;
  
  uVar1 = *(uint32 *)pBuffer;
  calcCRC = this->CalcCRC(pBuffer, dataSize);
  return uVar1 == calcCRC;
}

// 0x1ddaa0 CMemoryUnitBase::CalcCRC
uint32 CMemoryUnitBase::CalcCRC(void *pBuffer, int dataSize) {
	// NOTE: flagged PS2-ONLY by the classifier, but this is plain game maths (no hardware access): the seed
	// 0x1f8ac471 merely looks like an IOP register address. Checksum = seed + sum of the signed bytes after
	// the leading CRC word.
	uint32 crc = 0x1f8ac471;
	if (4 < dataSize) {
		signed char *p = (signed char *)pBuffer + 4;
		for (int n = dataSize - 4; n != 0; n--) {
			crc += (int)*p++;
		}
	}
	return crc;
}

