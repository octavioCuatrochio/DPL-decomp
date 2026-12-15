// STATUS: PORTED (pThis = the dpl.h global since 2026-12-13: all 7 functions tested, PASS)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/FileChunker/AsyncFileAccess.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/FileChunker/AsyncFileAccess.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// CGrandioseFileWrapper::pThis is the dpl.h global _21CGrandioseFileWrapper_pThis (the PS2 symbol): the PC game
// loads its value from the ELF and the tester sets it; a C++ class static here was a separate variable

// 0x2b5370 fileClose
void fileClose(RI_HFILE iHandle) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE iHandle;
	// int i;
	// struct void_hamster__SHamsterDelete d;
  IFile *pPointer;
  CAutoPtr_IFile_int_ *pFile2;
  CGrandioseFileWrapper *p;
  CGrandioseFileWrapper *pCVar4;
  int i;
  void_hamster__SHamsterDelete d;
  
                    /* end of inlined section */
  pCVar4 = CGrandioseFileWrapper::get();
  if (pCVar4->bInUse[iHandle] != false) {
    pPointer = pCVar4->pFile[iHandle].m_pPointer;
    (pPointer)->Close();
    pCVar4->bInUse[iHandle] = false;
    pCVar4->nFilesInUse = pCVar4->nFilesInUse + -1;
  }
  p = _21CGrandioseFileWrapper_pThis;
  if (pCVar4->nFilesInUse == 0) {
    if (_21CGrandioseFileWrapper_pThis != nullptr) {
      i = 0x1f;
      pCVar4 = _21CGrandioseFileWrapper_pThis;
      do {
        d = void_hamster__SHamsterDelete();
        i = i + -1;
        pFile2 = pCVar4->pFile;
        pCVar4 = (CGrandioseFileWrapper *)(pCVar4->pFile + 1);
        (&d)->operator()(pFile2->m_pPointer);
      } while (-1 < i);
      __builtin_delete(p);
    }
    _21CGrandioseFileWrapper_pThis = nullptr;
  }
  return;
}

// 0x2b6d00 fileOpen
RI_HFILE fileOpen(char *strFilename, int32 iAccess) {
	// locals in the PS2 build (incl. inlined callees):
	// char *strFilename;
	// int32 iAccess;
	// int i;
  IFile *pPointer;
  bool open;
  CGrandioseFileWrapper *get2;
  int iVar5;
  CGrandioseFileWrapper *pCVar6;
  bool *pbVar7;
  int iVar8;
  
  get2 = CGrandioseFileWrapper::get();
  if ((iAccess == 0) || (iAccess != 1)) {
    iVar5 = 0;
    iVar8 = 0;
    pbVar7 = get2->bInUse;
    pCVar6 = get2;
    do {
      iVar5 = iVar5 + 1;
      if (*pbVar7 == false) {
        pPointer = pCVar6->pFile[0].m_pPointer;
        open = (pPointer)->Open(strFilename, OPEN_READ);
        if (open) {
          *pbVar7 = true;
          get2->nFilesInUse = get2->nFilesInUse + 1;
          return iVar8;
        }
        return -1;
      }
      iVar8 = iVar8 + 1;
      pCVar6 = (CGrandioseFileWrapper *)(pCVar6->pFile + 1);
      pbVar7 = pbVar7 + 1;
    } while (iVar5 < 0x20);
  }
  return -1;
}

// 0x2b6dd8 fileRead
void fileRead(RI_HFILE iHandle, void *lpData, int32 iSize) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE iHandle;
	// void *lpData;
	// int32 iSize;
  IFile *pPointer;
  CGrandioseFileWrapper *get2;
  
  get2 = CGrandioseFileWrapper::get();
  pPointer = get2->pFile[iHandle].m_pPointer;
  (pPointer)->Read(lpData, iSize);
  return;
}

// 0x2b6e48 fileSize
int32 fileSize(RI_HFILE iHandle) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE iHandle;
  IFile *pPointer;
  CGrandioseFileWrapper *get2;
  int32 size;
  
  get2 = CGrandioseFileWrapper::get();
  pPointer = get2->pFile[iHandle].m_pPointer;
  size = (pPointer)->GetSize();
  return size;
}

// 0x2b6e90 fileSeek
int32 fileSeek(RI_HFILE iHandle, uint32 uiOffsetFromStart) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE iHandle;
	// uint32 uiOffsetFromStart;
  IFile *pPointer;
  CGrandioseFileWrapper *get2;
  int32 seek;
  
  get2 = CGrandioseFileWrapper::get();
  pPointer = get2->pFile[iHandle].m_pPointer;
  seek = (pPointer)->Seek(uiOffsetFromStart, SEEKMODE_SET);
  return seek;
}

// 0x2b6ee8 fileIsBusy
bool fileIsBusy(RI_HFILE iHandle) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE iHandle;
  IFile *pPointer;
  bool hasIOCompleted;
  CGrandioseFileWrapper *get2;
  
  get2 = CGrandioseFileWrapper::get();
  pPointer = get2->pFile[iHandle].m_pPointer;
  hasIOCompleted = (pPointer)->HasIOCompleted();
  return !hasIOCompleted;
}

// 0x3c77b8 CGrandioseFileWrapper::get
struct CGrandioseFileWrapper *CGrandioseFileWrapper::get() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  bool bVar1;
  CGrandioseFileWrapper *pCVar2;
  int iVar3;
  IFile *pIVar4;
  bool *pbVar5;
  bool *pbVar6;
  CGrandioseFileWrapper *pCVar7;
  
  if (_21CGrandioseFileWrapper_pThis == (CGrandioseFileWrapper *)0x0) {
    pCVar2 = (CGrandioseFileWrapper *)(operator_new(sizeof(CGrandioseFileWrapper),(char *)"z:/Projects/Hamster/02.28_d4/Hamster/FileChunker/AsyncFileAccess.cpp",0x25));
    iVar3 = 0x1e;
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
    pbVar5 = pCVar2->bInUse;
    pCVar7 = pCVar2;
    pbVar6 = pbVar5;
    do {
      pbVar5 = pbVar5 + 1;
      pIVar4 = (IFile *)(hamster__CreateObject(EFactoryType_File));
      hamster__GetFactoryName(EFactoryType_File);
      pCVar7->pFile[0].m_pPointer = pIVar4;
      *pbVar6 = false;
      pCVar7 = (CGrandioseFileWrapper *)(pCVar7->pFile + 1);
      pbVar6 = pbVar6 + 1;
    } while ((uintptr_t)(pbVar5) < (uintptr_t)(&pCVar2->nFilesInUse));
    _21CGrandioseFileWrapper_pThis = pCVar2;
    pCVar2->nFilesInUse = 0;
  }
  return _21CGrandioseFileWrapper_pThis;
}

