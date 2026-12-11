// STATUS: PORTED untested: 0x1dbc80(SetAutoSaveFile: PS2 crashes on every random input - needs a 0-terminated UTF16 title; reviewed twice vs asm: strcpy dir, title copy, 0x17c-byte entry copy, lineBreak, active, state Start)
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/CAutoSavePS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/CAutoSavePS2.cpp
#include <cstring>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1dba98 CMUAutoSave::GetAutoSaveFileStatus
EAutoSaveStatus CMUAutoSave::GetAutoSaveFileStatus() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MUEntry entry;
	// RI_HMUFILE handle;
	IMemoryUnitPS2 *memoryUnit = (IMemoryUnitPS2 *)_7hamster_g_aSingletons[0x21];
	EState__398_9731 state = this->m_state;
	if (state == eState_Searching) {
		if (memoryUnit->IsBusy()) {
			return eAutoSaveStatus_Searching;
		}
		this->m_state = eState_NotFound;
		struct MUEntry entry;
		RI_HMUFILE handle = memoryUnit->FindFirstFile(entry);
		if (handle == -1) {
			return eAutoSaveStatus_Searching;
		}
		do {
			if (strcmp(entry.szFilename, this->m_activeFile.szFilename) == 0) {
				if (entry == this->m_activeFile) {
					this->m_state = eState_Found;
				}
				break;
			}
		} while (memoryUnit->FindNextFile(handle, entry));
		memoryUnit->FindNextFileClose(handle);
		return eAutoSaveStatus_Searching;
	}
	if ((int)state >= 2) {
		if (state == eState_Found) {
			return eAutoSaveStatus_Found;
		}
		if (state == eState_NotFound) {
			return eAutoSaveStatus_NotFound;
		}
		return eAutoSaveStatus_Searching;
	}
	if (state != eState_Start) {
		return eAutoSaveStatus_Searching;
	}
	if (memoryUnit->IsBusy()) {
		return eAutoSaveStatus_Searching;
	}
	memoryUnit->SetDirectory(this->m_szDirectory);
	this->m_state = eState_Searching;
	return eAutoSaveStatus_Searching;
}

// 0x1dbc60 CMUAutoSave::SetAutoSaveFile
void CMUAutoSave::SetAutoSaveFile() {
  this->m_szDirectory[0] = '\0';
  this->m_state = eState_NotFound;
  this->m_utfTitle[0] = 0;
  this->m_uLineBreak = 0;
  this->m_bFileActive = false;
  return;
}

// 0x1dbc80 CMUAutoSave::SetAutoSaveFile
void CMUAutoSave::SetAutoSaveFile(char *szDirectory, struct MUEntry *pEntry, UTF16 *utfTitle, uint lineBreak) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *dest;
	// UTF16 *src;
	strcpy(this->m_szDirectory, szDirectory);
	unsigned short *dst = this->m_utfTitle;
	while (*utfTitle != 0) {
		*dst++ = *utfTitle++;
	}
	*dst = 0;
	this->m_activeFile = *pEntry; // PS2: inlined 0x17c-byte block copy
	this->m_uLineBreak = lineBreak;
	this->m_bFileActive = true;
	this->m_state = eState_Start;
}

// 0x1dbde0 CMUAutoSave::ScanForAutoSaveFile
void CMUAutoSave::ScanForAutoSaveFile() {
  if (this->m_bFileActive == false) {
    this->m_state = eState_NotFound;
    return;
  }
  this->m_state = eState_Start;
  return;
}

