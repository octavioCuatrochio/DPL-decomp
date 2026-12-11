// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: auto   PS2 file: Projects/Shared-All/Source/CrossPlatform/IO/FileChunker/FileChunker.cpp
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Source/CrossPlatform/IO/FileChunker/FileChunker.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <alloca.h>

// 0x2b5448 CAsyncChunkLoader::SeekAndLoad
void CAsyncChunkLoader::SeekAndLoad(RI_HFILE iFileHandle, uint32 uiFileOffset, uint32 uiReadSize, void *lpDataOUT) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiOffsetFromStart;
  int uiOffsetFromStart;
  IFile *pIVar2;
  bool bVar4;
  CGrandioseFileWrapper *pCVar5;
  
                    /* end of inlined section */
  uiOffsetFromStart = this->m_iFileHandle;
  if (uiOffsetFromStart != -1) {
    if (this->m_uiStage != 2) {
      this->m_uiReadSize = uiReadSize;
      goto LAB_002b54ec;
    }
    pCVar5 = CGrandioseFileWrapper::get();
    pIVar2 = pCVar5->pFile[uiOffsetFromStart].m_pPointer;
    bVar4 = (pIVar2)->HasIOCompleted();
    if (!bVar4) {
      this->m_uiReadSize = uiReadSize;
      goto LAB_002b54ec;
    }
    this->m_iFileHandle = -1;
    this->m_uiStage = 2;
    this->m_uiReadSize = 0;
    this->m_pDestData = 0;
  }
  this->m_uiReadSize = uiReadSize;
LAB_002b54ec:
  this->m_pDestData = lpDataOUT;
  this->m_iFileHandle = iFileHandle;
  pCVar5 = CGrandioseFileWrapper::get();
  pIVar2 = pCVar5->pFile[iFileHandle].m_pPointer;
  (pIVar2)->Seek(uiFileOffset, SEEKMODE_SET);
  this->m_uiStage = 1;
  bVar4 = this->IsBusy();
  if (!bVar4) {
    this->m_uiStage = 2;
    this->m_iFileHandle = -1;
    this->m_uiReadSize = 0;
    this->m_pDestData = 0;
  }
  return;
}

// 0x2b5580 CAsyncChunkLoader::IsBusy
bool CAsyncChunkLoader::IsBusy() {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE iHandle;
	// void *lpData;
	// int32 iSize;
  IFile *pIVar1;
  void *addr;
  uint32 length;
  bool bVar3;
  CGrandioseFileWrapper *pCVar4;
  int iVar5;
  
  iVar5 = this->m_iFileHandle;
  bVar3 = false;
  if (iVar5 != -1) {
    pCVar4 = CGrandioseFileWrapper::get();
    pIVar1 = pCVar4->pFile[iVar5].m_pPointer;
    bVar3 = (pIVar1)->HasIOCompleted();
    iVar5 = this->m_iFileHandle;
    if ((bVar3) && (this->m_uiStage == 1)) {
      addr = this->m_pDestData;
      length = this->m_uiReadSize;
      pCVar4 = CGrandioseFileWrapper::get();
      pIVar1 = pCVar4->pFile[iVar5].m_pPointer;
      (pIVar1)->Read(addr, length);
      this->m_uiStage = 2;
      iVar5 = this->m_iFileHandle;
    }
    pCVar4 = CGrandioseFileWrapper::get();
    pIVar1 = pCVar4->pFile[iVar5].m_pPointer;
    bVar3 = (pIVar1)->HasIOCompleted();
    if ((!bVar3) || (bVar3 = false, this->m_uiStage != 2)) {
      bVar3 = true;
    }
  }
  return bVar3;
}

// 0x2b56a0 CFileChunker::Release
void CFileChunker::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t iChunks;
	// size_t iChunk;
	// size_t index;
	// size_t size;
	if (this->m_iFile == -1) {
		size_t iChunks = this->GetChunkCount();
		for (size_t iChunk = 0; iChunk < iChunks; iChunk++) {
			if (this->m_achChunks.m_array[iChunk].m_uiCopyType != 1) {
				free_dbg(this->m_apChunkData.m_array[iChunk]);
			}
			this->m_apChunkData.m_array[iChunk] = nullptr;
		}
	} else {
		fileClose(this->m_iFile);
		this->m_AsyncLoader.m_iFileHandle = -1;
		this->m_AsyncLoader.m_uiStage = 2;
		this->m_iFile = -1;
		this->m_AsyncLoader.m_uiReadSize = 0;
		this->m_AsyncLoader.m_pDestData = nullptr;
	}
	this->m_bCompressed = false;
	this->m_apChunkData.m_size = 0;
	this->m_achChunks.m_size = 0;
}

// 0x2b57c8 CFileChunker::GetChunkData
void *CFileChunker::GetChunkData(size_t iChunk, void *lpDestDataOUT, CHUNKCOPYTYPE cct) {
	// locals in the PS2 build (incl. inlined callees):
	// uintptr uiSizeToRead;
	// uintptr uiAdditionalOffset;
	// void *lpSourceData;
	// uintptr uiSizeToAlloc;
	// size_t index;
	// RI_HFILE iHandle;
	// struct CLzw lzw;
	// uint32 uiUnpackedSize;
	// uint32 uiPackedSize;
	// uintptr totalChunkSize;
	uint32 uiSizeToRead = this->GetSectorChunkSize(iChunk, 0);
	uint32 uiAdditionalOffset = 0;
	uint8 *lpSourceData = (uint8 *)lpDestDataOUT;
	if (this->m_bCompressed) {
		uint32 uiPackedSize;
		if (iChunk + 1 < this->m_achChunks.m_size) {
			uiPackedSize = this->m_achChunks.m_array[(int32_t)(iChunk + 1)].m_uiOffset - this->m_achChunks.m_array[(int32_t)iChunk].m_uiOffset;
		} else {
			CGrandioseFileWrapper *wrapper = CGrandioseFileWrapper::get();
			int32 fileSize = wrapper->pFile[this->m_iFile].m_pPointer->GetSize();
			uiPackedSize = (uint32)fileSize - this->m_achChunks.m_array[(int32_t)iChunk].m_uiOffset;
		}
		uiAdditionalOffset = uiSizeToRead - uiPackedSize;
		uiSizeToRead = uiPackedSize;
		lpSourceData = (uint8 *)lpDestDataOUT + (int32)uiAdditionalOffset;
	}
	this->m_AsyncLoader.SeekAndLoad(this->m_iFile, this->m_achChunks.m_array[(int32_t)iChunk].m_uiOffset, uiSizeToRead, lpSourceData);
	if (this->m_bCompressed) {
		while (this->m_AsyncLoader.IsBusy()) {
		}
		CLzw lzw;
		uint32 uiUnpackedSize = lzw.GetUnpackedSize(lpSourceData);
		uint32 uiPackedSize = lzw.GetPackedSize(lpSourceData);
		uintptr totalChunkSize = this->CalcChunkIOSize(iChunk);
		if (uiUnpackedSize == (uint32)totalChunkSize) {
			lzw.Decompress(lpSourceData, uiPackedSize, (uint8 *)lpDestDataOUT, &uiUnpackedSize);
		} else if (uiAdditionalOffset != 0) {
			memmove(lpDestDataOUT, lpSourceData, (uint32)totalChunkSize);
		}
	}
	if (cct == CCT_REFERENCE) {
		this->m_apChunkData.m_array[(int32_t)iChunk] = lpDestDataOUT;
	}
	return lpDestDataOUT;
}

// 0x2b59a8 CFileChunker::SetChunk
void CFileChunker::SetChunk(size_t uiChunk, void *lpData, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t uiChunk;
	// void *lpData;
	// uintptr iSize;
	// uint32 alignment;
	// size_t index;
	// void *lpChunkData;
	void **slot = &this->m_apChunkData.m_array[(int32_t)uiChunk];
	if (cctCopyType == CCT_COPY) {
		if (*slot != nullptr) {
			free_dbg(*slot);
			*slot = nullptr;
			this->m_achChunks.m_array[(int32_t)uiChunk].m_uiDescStringSize = 0;
		}
		this->SetChunkCommon(uiChunk, iSize, CCT_COPY, alignment);
		if (lpData != nullptr) {
			void *lpChunkData = malloc_dbg((unsigned int)iSize, (char *)"z:/Projects/Shared-All/Source/CrossPlatform/IO/FileChunker/FileChunker.cpp", 0x1c8);
			memcpy(lpChunkData, lpData, (uint32)iSize);
			*slot = lpChunkData;
		}
	} else {
		if (*slot != nullptr) {
			free_dbg(*slot);
			*slot = nullptr;
			this->m_achChunks.m_array[(int32_t)uiChunk].m_uiDescStringSize = 0;
		}
		this->SetChunkCommon(uiChunk, iSize, cctCopyType, alignment);
		*slot = lpData;
	}
}

// 0x2b5ae0 CFileChunker::ReadFileChunkData3
bool CFileChunker::ReadFileChunkData3(struct FILECHUNKIO *pFileIO, CHUNKCOPYTYPE cctCopyType) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t iChunks;
	// size_t size;
	// struct CHUNKHEADER &val;
	// size_t index;
	// struct CHUNKHEADER &from;
	// size_t iChunk;
	if (pFileIO->uiFileChunkID != 0x4b4e4843) {
		return false;
	}
	uint32 iChunks = pFileIO->iChunkCount;
	struct CHUNKHEADER emptyHeader;
	memset(&emptyHeader, 0, 0x10);
	// m_achChunks.resize(iChunks, empty header)
	if (iChunks < this->m_achChunks.m_size) {
		this->m_achChunks.m_size = iChunks;
	} else if (this->m_achChunks.m_size < iChunks) {
		for (size_t index = this->m_achChunks.m_size; index < iChunks; index++) {
			this->m_achChunks.m_array[index] = emptyHeader;
		}
		this->m_achChunks.m_size = iChunks;
	}
	// m_apChunkData.resize(iChunks, 0)
	if (iChunks < this->m_apChunkData.m_size) {
		this->m_apChunkData.m_size = iChunks;
	} else if (this->m_apChunkData.m_size < iChunks) {
		for (size_t index = this->m_apChunkData.m_size; index < iChunks; index++) {
			this->m_apChunkData.m_array[index] = nullptr;
		}
		this->m_apChunkData.m_size = iChunks;
	}
	memcpy(&this->m_achChunks.m_array[0], pFileIO->chHeaders, iChunks << 4);
	for (size_t iChunk = 0; iChunk < iChunks; iChunk++) {
		struct CHUNKHEADER &header = this->m_achChunks.m_array[iChunk];
		uint32 uiDataSize = header.m_uiDataSize;
		this->SetChunk(iChunk, (char *)pFileIO + header.m_uiOffset, uiDataSize + header.m_uiDescStringSize, cctCopyType, 1u << (header.m_uiAlignment & 0x1f));
		this->m_achChunks.m_array[iChunk].m_uiDataSize = uiDataSize;
	}
	return true;
}

// 0x2b5d10 CFileChunker::OpenChunks
bool CFileChunker::OpenChunks(char *strFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// uintptr iHeaderSize;
	// char *strFilename;
	// int i;
	// struct FILECHUNKIO *pfcFileHeader;
	// uintptr iFileChunkerHeaderReadSize;
	// int32 iVersion;
	// RI_HFILE iHandle;
	// void *lpData;
	// int32 iSize;
	// RI_HFILE uiHandle;
	// struct FILECHUNKIO *pFileIO;
	// size_t size;
	// struct CHUNKHEADER &val;
	// size_t index;
	// struct CHUNKHEADER &from;
	// uintptr uiAllocSize;
	// struct CHUNKHEADER *pchHeader;
	// size_t bytes;
	// inlined fileOpen(strFilename, OPEN_READ)
	int iHandle = 0;
	CGrandioseFileWrapper *wrapper = CGrandioseFileWrapper::get();
	{
		int i = 0;
		bool found = false;
		do {
			i = i + 1;
			if (wrapper->bInUse[i - 1] == false) {
				bool opened = wrapper->pFile[i - 1].m_pPointer->Open(strFilename, OPEN_READ);
				if (opened) {
					wrapper->bInUse[i - 1] = true;
					wrapper->nFilesInUse = wrapper->nFilesInUse + 1;
				} else {
					iHandle = -1;
				}
				found = true;
				break;
			}
			iHandle = iHandle + 1;
		} while (i < 0x20);
		if (!found) {
			iHandle = -1;
		}
	}
	this->m_iFile = iHandle;
	if (iHandle == -1) {
		return false;
	}
	uint32 uiFileSize = (uint32)CGrandioseFileWrapper::get()->pFile[iHandle].m_pPointer->GetSize();
	if (uiFileSize < 0x20) {
		fileClose(this->m_iFile);
		this->m_iFile = -1;
		return false;
	}
	// 2 KB aligned scratch buffer for the file header
	alignas(2048) uint8_t headerBuffer[0x800];
	int *addr = (int *)headerBuffer;
	uint32 length = 0x800;
	if (uiFileSize < 0x801) {
		length = uiFileSize;
	}
	CGrandioseFileWrapper::get()->pFile[this->m_iFile].m_pPointer->Read(addr, length);
	while (!CGrandioseFileWrapper::get()->pFile[this->m_iFile].m_pPointer->HasIOCompleted()) {
	}
	uint32 iVersion = 0xffffffff;
	if (addr[0] == 0x4b4e4843 && ((uint32)addr[3] & 0x7fffffffu) - 1 < 3) {
		iVersion = (uint32)addr[3];
	}
	if ((int32_t)iVersion < 0) {
		this->m_bCompressed = true;
		iVersion = iVersion & 0x7fffffff;
	}
	if (iVersion != 3) {
		fileClose(this->m_iFile);
		this->m_iFile = -1;
		return false;
	}
	struct CHUNKHEADER emptyHeader;
	memset(&emptyHeader, 0, 0x10);
	uint32 iChunks = (uint32)addr[2];
	// m_achChunks.resize(iChunks, empty header)
	if (iChunks < this->m_achChunks.m_size) {
		this->m_achChunks.m_size = iChunks;
	} else if (this->m_achChunks.m_size < iChunks) {
		for (size_t index = this->m_achChunks.m_size; index < iChunks; index++) {
			this->m_achChunks.m_array[index] = emptyHeader;
		}
		this->m_achChunks.m_size = iChunks;
	}
	iChunks = (uint32)addr[2];
	// m_apChunkData.resize(iChunks, 0)
	if (iChunks < this->m_apChunkData.m_size) {
		this->m_apChunkData.m_size = iChunks;
	} else if (this->m_apChunkData.m_size < iChunks) {
		for (size_t index = this->m_apChunkData.m_size; index < iChunks; index++) {
			this->m_apChunkData.m_array[index] = nullptr;
		}
		this->m_apChunkData.m_size = iChunks;
	}
	uint32 iHeaderCount = (uint32)addr[2];
	int iFile = this->m_iFile;
	uint32 uiHeaderBytes = iHeaderCount << 4;
	uint32 uiHeaderRoundedSize = (uiHeaderBytes + 0x7ff) & 0xfffff800u;
	uint32 uiAllocSize = uiHeaderRoundedSize + 0x800;
	// 2 KB aligned buffer for the chunk header table (one 2 KB sector of padding, file header at +0)
	uint8_t *rawBuffer = (uint8_t *)alloca((size_t)uiHeaderRoundedSize + 0x1000);
	uint8_t *pchHeader = (uint8_t *)(((uintptr_t)rawBuffer + 0x7ff) & ~(uintptr_t)0x7ff);
	CGrandioseFileWrapper::get()->pFile[iFile].m_pPointer->Seek(0, SEEKMODE_SET);
	while (!CGrandioseFileWrapper::get()->pFile[this->m_iFile].m_pPointer->HasIOCompleted()) {
	}
	CGrandioseFileWrapper::get()->pFile[this->m_iFile].m_pPointer->Read(pchHeader, uiAllocSize);
	while (!CGrandioseFileWrapper::get()->pFile[this->m_iFile].m_pPointer->HasIOCompleted()) {
	}
	memcpy(&this->m_achChunks.m_array[0], pchHeader + 0x10, uiHeaderBytes);
	return true;
}

// 0x2b6f40 CFileChunker::CFileChunker
CFileChunker::CFileChunker() {
  (this->m_achChunks).m_size = 0;
  (this->m_apChunkData).m_size = 0;

  ((CAsyncChunkLoader *)(&this->m_AsyncLoader))->Reset();
  this->m_iFile = -1;
  this->m_bCompressed = false;
}

// 0x2b6f90 CFileChunker::~CFileChunker
CFileChunker::~CFileChunker() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  size_t sVar1;
  int iVar2;

  this->Release();
  sVar1 = (this->m_achChunks).m_size;
  if (sVar1 != 0) {
    for (iVar2 = sVar1 - 2; iVar2 != -1; iVar2 = iVar2 + -1) {
    }
  }
  return;
}

// 0x2b7028 CFileChunker::GetChunkCount
size_t CFileChunker::GetChunkCount() {
  return (this->m_achChunks).m_size;
}

// 0x2b7030 CFileChunker::GetChunkContext
uint32 CFileChunker::GetChunkContext(size_t iChunk) {
	return this->m_achChunks.m_array[(int32_t)iChunk].m_uiContext;   // 32-bit index wrap, as the PS2 address maths
}

// 0x2b7040 CFileChunker::GetChunkVersion
uint8 CFileChunker::GetChunkVersion(size_t iChunk) {
  return this->m_achChunks.m_array[(int32_t)iChunk].m_uiChunkVersion;   // 32-bit index wrap, as the PS2 address maths
}

// 0x2b7050 CFileChunker::GetChunkData
void *CFileChunker::GetChunkData(size_t iChunk) {
  return this->m_apChunkData.m_array[(int32_t)iChunk];   // 32-bit index wrap, as the PS2 address maths
}

// 0x2b7060 CFileChunker::IsBusy
bool CFileChunker::IsBusy() {
  bool isBusy;
  
  isBusy = ((CAsyncChunkLoader *)(&this->m_AsyncLoader))->IsBusy();
  return isBusy;
}

// 0x2b7080 CFileChunker::GetChunkSize
uintptr CFileChunker::GetChunkSize(size_t iChunk) {
	return this->m_achChunks.m_array[(int32_t)iChunk].m_uiDataSize;   // 32-bit index wrap, as the PS2 address maths
}

// 0x2b7090 CFileChunker::GetSectorChunkSize
uintptr CFileChunker::GetSectorChunkSize(size_t iChunk, size_t sectorSize) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t alignment;
  uintptr calcChunkIOSize;
  
  if (sectorSize == 0) {
    CGrandioseFileWrapper::get();
    sectorSize = ((CFileSystemPS2 *)(_7hamster_g_aSingletons[ESingletonType_FileSystem]))->GetSectorSize();
  }
  calcChunkIOSize = this->CalcChunkIOSize(iChunk);
  return (calcChunkIOSize + sectorSize) - 1 & -sectorSize;
}

// 0x2b7128 CFileChunker::ReadFileChunkData
bool CFileChunker::ReadFileChunkData(struct FILECHUNKIO *pFileIO, CHUNKCOPYTYPE cctCopyType) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 uiVersion;
	// struct FILECHUNKIO *pFileIO;
  bool bVar1;
  uint uiVersion;
  
  this->Release();
  uiVersion = 0xffffffff;
  if ((pFileIO->uiFileChunkID == 0x4b4e4843) && ((pFileIO->uiFileChunkVer & 0x7fffffff) - 1 < 3)) {
    uiVersion = pFileIO->uiFileChunkVer;
  }
  if ((uiVersion == 0xffffffff) || (uiVersion != 3)) {
    bVar1 = false;
  }
  else {
    bVar1 = this->ReadFileChunkData3(pFileIO, cctCopyType);
  }
  return bVar1;
}

// 0x2b71c8 CFileChunker::CloseChunks
void CFileChunker::CloseChunks() {
  this->Release();
  return;
}

// 0x2b71e8 CFileChunker::CalcChunkIOSize
uintptr CFileChunker::CalcChunkIOSize(size_t uiChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t bytes;
	struct CHUNKHEADER &chunk = this->m_achChunks.m_array[(int32_t)uiChunk];   // 32-bit index wrap, as the PS2 address maths
	uint32 uiAlignment = 1u << (chunk.m_uiAlignment & 0x1f);
	uint32 uiSize = chunk.m_uiDataSize + ((chunk.m_uiDescStringSize + 3u) & 0xfc) + uiAlignment;
	return (uintptr)(uint32)((uiSize - 1) & (0u - uiAlignment));
}

// 0x2b7228 CFileChunker::SetChunkCommon
void CFileChunker::SetChunkCommon(size_t uiChunk, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// int n;
	// int8 res;
	struct CHUNKHEADER &chunk = this->m_achChunks.m_array[(int32_t)uiChunk];   // 32-bit index wrap, as the PS2 address maths
	chunk.m_uiDataSize = (uint32)iSize;
	chunk.m_uiCopyType = (uint8)cctCopyType;
	// res = floor(log2(alignment)) with signed compares / arithmetic shifts, as the PS2 code
	int32_t value = (int32_t)alignment;
	int8_t res = 0;
	if (0xffff < value) {
		res = 16;
		value = value >> 16;
	}
	if (value >= 0x100) {
		res = (int8_t)(res + 8);
		value = value >> 8;
	}
	if (value >= 0x10) {
		res = (int8_t)(res + 4);
		value = value >> 4;
	}
	if (value >= 4) {
		res = (int8_t)(res + 2);
		value = value >> 2;
	}
	if (value >= 2) {
		res = (int8_t)(res + 1);
	}
	chunk.m_uiAlignment = (uint8)res;
	this->m_apChunkData.m_array[(int32_t)uiChunk] = nullptr;
}

