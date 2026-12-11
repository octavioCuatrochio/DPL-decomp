// STATUS: PORTED untested: 0x2ba7b0 0x2ba870 (PS2 crashes on random input); ~CTextManager fixed (array loop)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Font/CTextManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Font/CTextManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2ba7b0 CTextManager::LoadText
RI_HTEXT CTextManager::LoadText(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// creator_function_return_type p;
	// struct void_hamster__SHamsterDelete d;
  CTextManager *this_l = this;
  bool bVar1;
  ITextStrings *pIVar2;
  CTextManager *pCVar3;
  uint i;
  void_hamster__SHamsterDelete d;
  
  i = 0;
  pCVar3 = this_l;
                    /* end of inlined section */
  do {
    pCVar3 = (CTextManager *)pCVar3->m_piTextArray;
    if (((CAutoPtr_ITextStrings_int_ *)pCVar3)->m_pPointer == (ITextStrings *)0x0) {
      pIVar2 = (ITextStrings *)(hamster__CreateObject(EFactoryType_TextStrings));
      hamster__GetFactoryName(EFactoryType_TextStrings);
      ((CAutoPtr_ITextStrings_int_ *)pCVar3)->m_pPointer = pIVar2;
      bVar1 = (pIVar2)->LoadTextFile(szFilename);
      if (bVar1) {
        return i;
      }
      d = void_hamster__SHamsterDelete();
      (&d)->operator()(this_l->m_piTextArray[0].m_pPointer);
      ((CAutoPtr_ITextStrings_int_ *)pCVar3)->m_pPointer = (ITextStrings *)0x0;
      return -1;
    }
    i = i + 1;
    this_l = (CTextManager *)this_l->m_piTextArray;
  } while (i < 10);
  return -1;
}

// 0x2ba870 CTextManager::LoadTextFromMemory
RI_HTEXT CTextManager::LoadTextFromMemory(UTF16 *pData) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// creator_function_return_type p;
	// struct void_hamster__SHamsterDelete d;
  CTextManager *this_l = this;
  bool bVar1;
  ITextStrings *pIVar2;
  CTextManager *pCVar3;
  uint i;
  void_hamster__SHamsterDelete d;
  
  i = 0;
  pCVar3 = this_l;
  do {
    pCVar3 = (CTextManager *)pCVar3->m_piTextArray;
    if (((CAutoPtr_ITextStrings_int_ *)pCVar3)->m_pPointer == (ITextStrings *)0x0) {
      pIVar2 = (ITextStrings *)(hamster__CreateObject(EFactoryType_TextStrings));
      hamster__GetFactoryName(EFactoryType_TextStrings);
      ((CAutoPtr_ITextStrings_int_ *)pCVar3)->m_pPointer = pIVar2;
      bVar1 = (pIVar2)->LoadTextFromMemory(pData);
      if (bVar1) {
        return i;
      }
      d = void_hamster__SHamsterDelete();
      (&d)->operator()(this_l->m_piTextArray[0].m_pPointer);
      ((CAutoPtr_ITextStrings_int_ *)pCVar3)->m_pPointer = (ITextStrings *)0x0;
      return -1;
    }
    i = i + 1;
    this_l = (CTextManager *)this_l->m_piTextArray;
  } while (i < 10);
  return -1;
}

// 0x2bb9f0 CTextManager::~CTextManager
CTextManager::~CTextManager() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  void_hamster__SHamsterDelete d;
  for (uint32 i = 0; i < 10; i++) {
    if (this->m_piTextArray[i].m_pPointer != nullptr) {
      d = void_hamster__SHamsterDelete();
      (&d)->operator()(this->m_piTextArray[i].m_pPointer);
    }
  }
  hamster__DeleteCageObject(ECageType_TextStrings);

  return;
}

// 0x2bba90 CTextManager::UnloadText
void CTextManager::UnloadText(RI_HTEXT hText) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ITextStrings_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_ITextStrings_int_ &r;
  void_hamster__SHamsterDelete d;
  
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(this->m_piTextArray[hText].m_pPointer);
  this->m_piTextArray[hText].m_pPointer = nullptr;
  return;
}

// 0x2bbad8 CTextManager::GetString
UTF16 *CTextManager::GetString(RI_HTEXT hText, uint32 textID) {
  ITextStrings *pPointer;
  UTF16 *string2;
  
  pPointer = this->m_piTextArray[hText].m_pPointer;
  string2 = (pPointer)->GetString(textID);
  return string2;
}

// 0x2bbb10 CTextManager::GetStringCount
uint32 CTextManager::GetStringCount(RI_HTEXT hText) {
  ITextStrings *pPointer;
  uint32 stringCount;
  
  pPointer = this->m_piTextArray[hText].m_pPointer;
  stringCount = (pPointer)->GetStringCount();
  return stringCount;
}

