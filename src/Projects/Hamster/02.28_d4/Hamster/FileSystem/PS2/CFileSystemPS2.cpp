// STATUS: PORTED untested: 0x2b76a0 0x2b7f88 0x2b81d8(PS2 spins: sceCdGetDiskType stub never returns 0x14) | all untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/FileSystem/PS2/CFileSystemPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/FileSystem/PS2/CFileSystemPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <string.h>

// 0x2b76a0 CFileSystemPS2::ReadDirectoryListing
void CFileSystemPS2::ReadDirectoryListing() {
	// IMGHDR (not in dpl.h): 16-byte header of DRIVER4.IMG
	struct {
		char id[4];       // "IMG4"
		uint32 nFiles;    // 0x4
		uint32 unknown8;  // 0x8
		uint32 dirSize;   // 0xc
	} hdr;
	char fn[64];
	struct sceCdlFILE fp;
	while (sceCdSearchFile(&fp, this->m_imgFilename) == 0) {
		this->WaitForDiscReady();
	}
	this->m_dirLSN = fp.lsn;
	sprintf(fn, "cdrom0:%s", this->m_imgFilename);
	int fd;
	while ((fd = sceOpen(fn, 1)) < 0) {
		this->WaitForDiscReady();
	}
	while (sceRead(fd, &hdr, 0x10) != 0x10) {
		this->WaitForDiscReady();
	}
	if (strncmp(hdr.id, "IMG4", 4) != 0) return;
	if (hdr.nFiles == 0) return;
	uint32 len = hdr.dirSize;
	this->m_dirListing = (DIRLISTING *)memalign_dbg(0x40, len, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/FileSystem/PS2/CFileSystemPS2.cpp", 0xcd);
	this->m_nFiles = hdr.nFiles;
	while ((uint32)sceRead(fd, this->m_dirListing, (int)len) != len) {
		this->WaitForDiscReady();
	}
	while (0xfff00000u < (uint32)sceLseek(fd, 0, 2)) { // sltu: retry on error codes
	}
	while (sceClose(fd) < 0) {
		this->WaitForDiscReady();
	}
	sceCdSync(0);
	this->DecryptDirectories((uint8 *)this->m_dirListing, (int)len);
}

// 0x2b7f18 CFileSystemPS2::~CFileSystemPS2
CFileSystemPS2::~CFileSystemPS2() {
	this->Release();
	sceCdBreak();
	sceCdSync(0);
	sceCdInit(5);
}

// 0x2b7f88 CFileSystemPS2::Initialise
bool CFileSystemPS2::Initialise(char *szPath) {
  this->m_fileHandle = -1;
  this->m_dirListing = nullptr;
  this->m_nFiles = 0;
  this->m_fileQueueSize = 0;
  this->m_bBusy = false;
  this->m_imgPath[0] = '\0'; // first byte of "" (0x4528f8)
  sprintf(this->m_imgFilename,(char *)"%s;1",szPath);
  this->ReadDirectoryListing();
  return true;
}

// 0x2b7ff0 CFileSystemPS2::Release
void CFileSystemPS2::Release() {
  this->FreeDirectoryListing();
  return;
}

// 0x2b8010 CFileSystemPS2::SearchFile
bool CFileSystemPS2::SearchFile(char *szName, struct FILEINFO &info) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 hash;
	// uint32 i;
	uint32 hash = this->HashFilename(szName);
	// DIRLISTING (opaque in dpl.h) = 12-byte records of three uint32: name hash, LSN offset, byte size
	uint32 *listing = (uint32 *)this->m_dirListing;
	for (uint32 i = 0; i < this->m_nFiles; i++) {
		uint32 *entry = &listing[i * 3];
		if (hash == entry[0]) {
			info.offset = (uint64)(uint32)(this->m_dirLSN + entry[1]) << 11; // sectors of 0x800 bytes
			info.size = (entry[2] + 0x7ff) & 0xfffff800;
			return true;
		}
	}
	return false;
}

// 0x2b80c0 CFileSystemPS2::FreeDirectoryListing
void CFileSystemPS2::FreeDirectoryListing() {
  if (this->m_dirListing != nullptr) {
    __builtin_vec_delete(this->m_dirListing);
    this->m_nFiles = 0;
    this->m_dirListing = nullptr;
  }
  return;
}

// 0x2b8100 CFileSystemPS2::QueueRequest
void CFileSystemPS2::QueueRequest(struct CFilePS2 *piFile, bool bHighPriority) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  uint fileQueueSize;
  uint32 fileQueueSize2;
  CFilePS2 **ppCVar3;
  int iVar4;
  
  fileQueueSize = this->m_fileQueueSize;
  if ((bHighPriority) && (1 < fileQueueSize)) {
    iVar4 = fileQueueSize - 1;
    if (iVar4 != 0) {
      ppCVar3 = this->m_fileQueue + fileQueueSize;
      do {
        iVar4 = iVar4 + -1;
        *ppCVar3 = ppCVar3[-1];
        ppCVar3 = ppCVar3 + -1;
      } while (iVar4 != 0);
    }
    fileQueueSize2 = this->m_fileQueueSize;
    this->m_fileQueue[1] = piFile;
    this->m_fileQueueSize = fileQueueSize2 + 1;
    return;
  }
  this->m_fileQueue[fileQueueSize] = piFile;
  this->m_fileQueueSize = fileQueueSize + 1;
  return;
}

// 0x2b8170 CFileSystemPS2::HandleRequests
void CFileSystemPS2::HandleRequests() {
  bool handleCommand;
  uint32 uVar2;
  
  while( true ) {
    if (this->m_fileQueueSize == 0) {
      return;
    }
    handleCommand = ((CFilePS2 *)(this->m_fileQueue[0]))->HandleCommand();
    if (!handleCommand) break;
    uVar2 = this->m_fileQueueSize - 1;
    this->m_fileQueueSize = uVar2;
    // memcpy(m_fileQueue, m_fileQueue + 1, n * 4): forward copy of n pointers
    for (uint32 i = 0; i < uVar2; i++) {
      this->m_fileQueue[i] = this->m_fileQueue[i + 1];
    }
  }
  return;
}

// 0x2b81d8 CFileSystemPS2::WaitForDiscReady
void CFileSystemPS2::WaitForDiscReady() {
	sceCdDiskReady(0);
	while (sceCdGetDiskType() != 0x14) {
		sceCdDiskReady(0);
	}
}

// 0x2b8220 CFileSystemPS2::DecryptDirectories
void CFileSystemPS2::DecryptDirectories(uint8 *pt, int size) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 c;
	// int i;
  uint8 uVar1;
  uint i;
  char cVar3;
  
  cVar3 = '\x1b';
  i = 0;
  if (0 < size) {
    uVar1 = *pt;
    while( true ) {
      *pt = uVar1 - cVar3;
      pt = pt + 1;
      if ((i & 0x1f) < 7) {
        cVar3 = cVar3 + '\x15';
      }
      else {
        cVar3 = cVar3 + '\v';
      }
      i = i + 1;
      if (size <= (int)i) break;
      uVar1 = *pt;
    }
  }
  return;
}

// 0x2b8270 CFileSystemPS2::HashFilename
uint32 CFileSystemPS2::HashFilename(char *szKey) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 hash;
  char cVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = 0;
  cVar2 = *szKey;
  cVar1 = *szKey;
  while (cVar1 != '\0') {
    szKey = szKey + 1;
    iVar3 = (int)cVar2;
    cVar2 = *szKey;
    uVar4 = (uVar4 + iVar3) * 0x401;
    uVar4 = uVar4 ^ uVar4 >> 6;
    cVar1 = *szKey;
  }
  return (uVar4 * 9 ^ uVar4 * 9 >> 0xb) * 0x8001;
}

