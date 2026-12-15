// STATUS: PORTED untested: 0x2baa78 LoadTextFile (tester: reference result) 0x2bbca8 0x2bbeb8 (PS2 crashes on random input); reviewed
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Font/CTextStrings.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Font/CTextStrings.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <stdlib.h>
#include <string.h>

// newlib _ctype_[1 + c] & _N (digit). c >= 0x100 indexes past the 256-byte table on the PS2 (unknown data): treated as not a digit.
static bool ts_isdigit(UTF16 c) {
	return c >= '0' && c <= '9';
}

static const char ts_text_file[] = "z:/Projects/Hamster/02.28_d4/Hamster/Font/CTextStrings.cpp";

// 0x2ba930 CTextStrings::Release
void CTextStrings::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// UTF16 *pt;
	// UTF16 *string;
	// unsigned int len;
	while (this->m_handle != -1) {
		((CTaskManager *)(_7hamster_g_aSingletons[9]))->Step();
	}
	UTF16 *p;
	if (this->m_pStrings == nullptr) {
		p = this->m_pLangBuf;
	} else {
		if (this->m_bAllocated == false && this->m_uStringCount != 0) {
			uint i = 0;
			while (true) {
				UTF16 *string = this->m_pStrings[i];
				if (string != nullptr) {
					uint len = 0;
					while (string[len] != 0) {
						len++;
					}
					this->m_pStrings[i][len] = 0x3c;
				}
				if (this->m_uStringCount <= i + 1) {
					break;
				}
				i++;
			}
		}
		free_dbg(this->m_pStrings);
		this->m_pStrings = nullptr;
		p = this->m_pLangBuf;
	}
	if (p == nullptr) {
		this->m_uStringCount = 0;
	} else {
		if (this->m_bAllocated == false) {
			this->m_pLangBuf = nullptr;
		} else {
			free_dbg(p);
			this->m_pLangBuf = nullptr;
		}
		this->m_uStringCount = 0;
	}}

// 0x2baa78 CTextStrings::LoadTextFile
bool CTextStrings::LoadTextFile(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 fLen;
	// struct CTextStrings *pToCopy;
	// struct CTextStrings *from;
	// struct CTextStrings *p;
	// struct ITask *from;
  RI_HFILE iHandle;
  int32 iSize;
  UTF16 *pUVar1;
  
  (this)->Release();
  iHandle = fileOpen(szFilename,0);
  this->m_handle = iHandle;
  if (iHandle != -1) {
    iSize = fileSize(iHandle);
    pUVar1 = (UTF16 *)(memalign_dbg(0x40,iSize + 2U,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/Font/CTextStrings.cpp",0x7d));
    this->m_pLangBuf = pUVar1;
    if (pUVar1 != (UTF16 *)0x0) {
      memset(pUVar1,0,iSize + 2U);
      fileRead(this->m_handle,this->m_pLangBuf,iSize);
      this->m_bAllocated = true;
      ((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{(decltype(CAutoPtr_ITask_int_::m_pPointer))(this)});
      return true;
    }
    fileClose(this->m_handle);
    this->m_handle = -1;
  }
  return false;
}

// 0x2bab70 CTextStrings::AreYouDoneYet
bool CTextStrings::AreYouDoneYet() {
	if (this->m_handle == -1) {
		return true;
	}
	if (fileIsBusy(this->m_handle)) {
		return false;
	}
	fileClose(this->m_handle);
	this->m_handle = -1;
	if (*this->m_pLangBuf == 0xfeff) {
		uint32 count = this->Scan(this->m_pLangBuf + 1, nullptr);
		this->m_uStringCount = count;
		if (count != 0) {
			this->m_pStrings = (UTF16 **)malloc_dbg(count * sizeof(UTF16 *), (char *)ts_text_file, 0xc2);
			memset(this->m_pStrings, 0, this->m_uStringCount * sizeof(UTF16 *));
			this->Scan(this->m_pLangBuf + 1, this->m_pStrings);
		}
	} else {
		this->Release();
	}
	return true;}

// 0x2bac50 CTextStrings::Scan
uint32 CTextStrings::Scan(UTF16 *pt, UTF16 **pStrings) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 count;
	// UTF16 *pLine;
	// char num[6];
	// uint32 id;
	uint32 count = 0;
	while (true) {
		if (pt == nullptr) {
			return count + 1;
		}
		if (*pt == 0) {
			return count + 1;
		}
		UTF16 *pLine = this->ustrstr(pt, (char *)"<ID");
		if (pLine == nullptr) {
			return count + 1;
		}
		if (this->ustrncmp(pLine, (char *)"<ID", 3) != 0) {
			pt = pLine + 3;
			continue;
		}
		pLine = this->ustrstr(pLine, (char *)">");
		if (pLine == nullptr) {
			return count + 1;
		}
		char num[6];
		pt = pLine + 1;
		bool digits = true;
		for (int k = 0; k < 5; k++) {
			if (!ts_isdigit(*pt)) {
				digits = false;
				break;
			}
			num[k] = (char)*pt;
			pt = pLine + 2 + k;
		}
		if (!digits) {
			continue;
		}
		num[5] = '\0';
		uint32 id = (uint32)atoi(num);
		pt = this->ustrstr(pLine + 6, (char *)"</ID");
		if (pt == nullptr) {
			return count + 1;
		}
		if (count < id) {
			count = id;
		}
		if (pStrings == nullptr) {
			continue;
		}
		pLine = this->ustrstr(pt, (char *)"<TEXT");
		if (pLine == nullptr) {
			return count + 1;
		}
		pLine = this->ustrstr(pLine, (char *)">");
		if (pLine == nullptr) {
			return count + 1;
		}
		UTF16 *pEnd = this->ustrstr(pLine, (char *)"</TEXT");
		if (pEnd == nullptr) {
			return count + 1;
		}
		*pEnd = 0;
		pStrings[id] = pLine + 1;
		this->TranslateSpecialCodes(pLine + 1);
		pt = this->ustrstr(pEnd + 1, (char *)">");
	}}

// 0x2bbb50 CTextStrings::~CTextStrings
CTextStrings::~CTextStrings() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  this->Release();

  return;
}

// 0x2bbba8 CTextStrings::LoadTextFromMemory
bool CTextStrings::LoadTextFromMemory(UTF16 *pData) {
	this->Release();
	if (*pData != 0xfeff) {
		return false;
	}
	this->m_pLangBuf = pData;
	this->m_bAllocated = false;
	uint32 count = this->Scan(pData + 1, nullptr);
	this->m_uStringCount = count;
	if (count != 0) {
		this->m_pStrings = (UTF16 **)malloc_dbg(count * sizeof(UTF16 *), (char *)ts_text_file, 0xa5);
		memset(this->m_pStrings, 0, this->m_uStringCount * sizeof(UTF16 *));
		this->Scan(this->m_pLangBuf + 1, this->m_pStrings);
	}
	return true;}

// 0x2bbc60 CTextStrings::GetString
UTF16 *CTextStrings::GetString(uint32 textID) {
	if (textID < this->m_uStringCount) {
		UTF16 *string = this->m_pStrings[textID];
		if (string != nullptr) {
			return string;
		}
	}
	// PS2 returns the char "" at 0x44ab40 read as UTF16: an empty UTF16 string (u16 0). A 1-byte
	// char "" read as UTF16 picks up the next PC rodata byte, so use a 2-byte empty literal.
	return (UTF16 *)u"";}

// 0x2bbca0 CTextStrings::GetStringCount
uint32 CTextStrings::GetStringCount() {
  return this->m_uStringCount;
}

// 0x2bbca8 CTextStrings::TranslateSpecialCodes
void CTextStrings::TranslateSpecialCodes(UTF16 *pString) {
	// "$^X" with 'A'..'P' (0x41..0x50) or 'a'..'p' (0x61..0x70): replace the '$' by X + 0x241f and drop the next two characters
	if (pString[0] == 0 || pString[1] == 0 || pString[2] == 0) {
		return;
	}
	while (true) {
		if (pString[0] == 0x24 && pString[1] == 0x5e) {
			UTF16 code = pString[2];
			if (code >= 0x41 && code < 0x51) {
				pString[0] = (UTF16)(code + 0x241f);
				this->utfcpy(pString + 1, pString + 3);
			} else if (code >= 0x61 && code < 0x71) {
				pString[0] = (UTF16)(code + 0x241f);
				this->utfcpy(pString + 1, pString + 3);
			}
		}
		if (pString[1] == 0) {
			return;
		}
		pString = pString + 1;
		if (pString[1] == 0) {
			return;
		}
		if (pString[2] == 0) {
			return;
		}
	}
}

// 0x2bbdf8 CTextStrings::ustrstr
UTF16 *CTextStrings::ustrstr(UTF16 *string, char *text) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  ushort *puVar1;
  char *pcVar2;
  ushort *puVar3;
  int i;
  
  if (*string != 0) {
    puVar3 = (ushort *)string;
    do {
      i = 0;
      if ((long)*text == 0) {
        return string;
      }
      pcVar2 = text;
      if ((ulong)*puVar3 == (long)*text) {
        puVar1 = (ushort *)string;
        do {
          pcVar2 = pcVar2 + 1;
          puVar1 = puVar1 + 1;
          i = i + 1;
          if ((long)*pcVar2 == 0) {
            return (UTF16 *)(ushort *)string;
          }
        } while ((ulong)*puVar1 == (long)*pcVar2);
        pcVar2 = text + i;
      }
      puVar3 = puVar3 + 1;
      if (*pcVar2 == '\0') {
        return (UTF16 *)(ushort *)string;
      }
      string = string + 1;
    } while (*puVar3 != 0);
  }
  return nullptr;
}

// 0x2bbe78 CTextStrings::ustrncmp
int CTextStrings::ustrncmp(UTF16 *string, char *text, int count) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  int i;
  
  i = 0;
  if (0 < count) {
    do {
      if ((long)*text == 0) {
        return 0;
      }
      i = i + 1;
      if ((ulong)(ushort)*string != (long)*text) {
        return -1;
      }
      text = text + 1;
      string = string + 1;
    } while (i < count);
  }
  return 0;
}

// 0x2bbeb8 CTextStrings::utfcpy
void CTextStrings::utfcpy(UTF16 *dest, UTF16 *src) {
  short sVar1;
  UTF16 *pUVar2;
  
  sVar1 = *src;
  pUVar2 = dest;
  while (sVar1 != 0) {
    *dest = sVar1;
    src = src + 1;
    dest = dest + 1;
    pUVar2 = pUVar2 + 1;
    sVar1 = *src;
  }
  *pUVar2 = 0;
  return;
}

