// STATUS: PORTED untested: 0x1e2070(Initialise: PS2 crashes on every random input - null/garbage name pointer; reviewed twice against asm: store maxLength/name, strlen into m_charOffset, m_nChars=0x25)
// bucket: auto   PS2 file: Projects/Driver4/MemoryCard/CNameEntry.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/CNameEntry.cpp
#include "dpl.h"

// 0x1e2070 CNameEntry::Initialise
void CNameEntry::Initialise(UTF16 *pName, uint32 maxLength) {
	this->m_maxLength = maxLength;
	this->m_pName = pName;
	uint32 length = 0;
	if (*pName != 0) {
		do {
			pName = pName + 1;
			length = length + 1;
		} while (*pName != 0);
	}
	this->m_charOffset = length;
	this->m_nChars = 0x25;
}

// 0x1e20b8 CNameEntry::AddCharacter
void CNameEntry::AddCharacter(UTF16 c) {
	// The PS2 classification table only flags the letters; lowercase is folded to uppercase.
	uint32 character = (uint32)(uint16)c;
	if (character >= 'a' && character <= 'z') {
		character = (character - 0x20) & 0xffff;
	}
	if (this->IsValidCharacter((UTF16)character) && this->m_charOffset < this->m_maxLength) {
		if (character == 0x20 && this->m_charOffset == 0) {
			return;
		}
		this->m_pName[this->m_charOffset] = (UTF16)character;
		this->m_charOffset = this->m_charOffset + 1;
		this->m_pName[this->m_charOffset] = 0;
	}
}

// 0x1e2170 CNameEntry::DeleteCharacter
void CNameEntry::DeleteCharacter() {
	if (this->m_charOffset != 0) {
		this->m_charOffset = this->m_charOffset - 1;
		this->m_pName[this->m_charOffset] = 0;
	}
}

// 0x1e21a0 CNameEntry::Accept
bool CNameEntry::Accept() {
	uint32 charOffset = this->m_charOffset;
	if (charOffset != 0) {
		UTF16 *pName = this->m_pName;
		uint32 i = 0;
		do {
			i = i + 1;
			if (*pName != 0x20) {
				return true;
			}
			pName = pName + 1;
		} while (i < charOffset);
	}
	return false;
}

// 0x1e21e8 CNameEntry::IsValidCharacter
bool CNameEntry::IsValidCharacter(UTF16 c) {
	for (int i = 0; i < 37; ++i) {
		if (_10CNameEntry_m_validChars[i] == c) {
			return true;
		}
	}
	return false;
}
