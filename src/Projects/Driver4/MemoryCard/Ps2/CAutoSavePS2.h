// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/CAutoSavePS2.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/CAutoSavePS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aaf48 CMUAutoSave::~CMUAutoSave
CMUAutoSave::~CMUAutoSave() {
	// empty in original (behaviourally)
	// PS2: two IInterface vtable pointer stores (both bases) and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3aaf80 CMUAutoSave::GetAutoSaveDirectory
char *CMUAutoSave::GetAutoSaveDirectory() {
  return this->m_szDirectory;
}

// 0x3aaf88 CMUAutoSave::IsAutoSaveEnabled
bool CMUAutoSave::IsAutoSaveEnabled() {
  return this->m_bFileActive;
}

// 0x3aaf90 CMUAutoSave::GetAutoSaveTitle
UTF16 *CMUAutoSave::GetAutoSaveTitle() {
  return this->m_utfTitle;
}

// 0x3aaf98 CMUAutoSave::GetAutoSaveTitleBreak
uint32 CMUAutoSave::GetAutoSaveTitleBreak() {
  return this->m_uLineBreak;
}

