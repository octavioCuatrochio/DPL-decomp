// STATUS: PORTED untested: 0x2ba7b0 0x2ba870 (PS2 crashes on random input); ~CTextManager fixed (array loop) | untested asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Font/CTextManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Font/CTextManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2ba7b0 CTextManager::LoadText
RI_HTEXT CTextManager::LoadText(char *szFilename) {
	// asm: one pointer walks &m_piTextArray[i] (4 bytes a slot on the PS2); the failure path deletes that slot
	for (uint i = 0; i < 10; i++) {
		CAutoPtr_ITextStrings_int_ &slot = this->m_piTextArray[i];
		if (slot.m_pPointer != nullptr) {
			continue;
		}
		ITextStrings *strings = (ITextStrings *)(hamster__CreateObject(EFactoryType_TextStrings));
		hamster__GetFactoryName(EFactoryType_TextStrings);
		slot.m_pPointer = strings;
		if (strings->LoadTextFile(szFilename)) {
			return i;
		}
		void_hamster__SHamsterDelete d = void_hamster__SHamsterDelete();
		d(slot.m_pPointer);
		slot.m_pPointer = nullptr;
		return -1;
	}
	return -1;
}

// 0x2ba870 CTextManager::LoadTextFromMemory
RI_HTEXT CTextManager::LoadTextFromMemory(UTF16 *pData) {
	// asm: one pointer walks &m_piTextArray[i] (4 bytes a slot on the PS2); the failure path deletes that slot
	for (uint i = 0; i < 10; i++) {
		CAutoPtr_ITextStrings_int_ &slot = this->m_piTextArray[i];
		if (slot.m_pPointer != nullptr) {
			continue;
		}
		ITextStrings *strings = (ITextStrings *)(hamster__CreateObject(EFactoryType_TextStrings));
		hamster__GetFactoryName(EFactoryType_TextStrings);
		slot.m_pPointer = strings;
		if (strings->LoadTextFromMemory(pData)) {
			return i;
		}
		void_hamster__SHamsterDelete d = void_hamster__SHamsterDelete();
		d(slot.m_pPointer);
		slot.m_pPointer = nullptr;
		return -1;
	}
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

