// STATUS: PORTED note: GetCharCode/SkipWhiteSpace differ on 1 trial each where the char* cursor points outside every test object (native side gets null); matches asm
// bucket: manual   PS2 file: Projects/Driver4/Life/TextFileParser.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/TextFileParser.cpp
#include "dpl.h"
#include "ps2_softfp.h"   // atof / sscanf %f: the PS2 rounds them to nearest
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x18ff88 CTextFileParser::GetCharCode
CHAR_CODE CTextFileParser::GetCharCode(char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char character;
	unsigned char character;
	char *p = file;
	// signed 32-bit compare of the (truncated) pointer difference with the file size
	if ((int32_t)((uint32_t)(uintptr_t)p - (uint32_t)(uintptr_t)this->m_buffer) < (int32_t)this->m_fileSize) {
		character = (unsigned char)*p;
		if (character != 0) {
			if ((unsigned)(character - 0x21) >= 0x5f) {
				return CC_WHITESPACE;
			}
			if ((unsigned)(character - 0x30) < 10 || character == 0x2d || character == 0x2b) {
				return CC_NUMERIC;
			}
			if ((unsigned)(character - 0x61) < 0x1a || (unsigned)(character - 0x41) < 0x1a) {
				return CC_CHARACTER;
			}
			if (character == 0x2e) {
				return CC_DECIMALPOINT;
			}
			if (character == 0x5f) {
				return CC_CHARACTER;
			}
			if (character == 0x22) {
				return CC_QUOTE;
			}
			if (character == 0x2c) {
				return CC_SEPARATOR;
			}
			if (character == 0x23) {
				return CC_COMMENT;
			}
			return character == 0x21 ? CC_EXCLAMATIONMARK : CC_SPECIAL;
		}
	}
	return CC_EOF;
}

// 0x190070 CTextFileParser::CTextFileParser
CTextFileParser::CTextFileParser() {
  this->m_buffer = nullptr;
}

// 0x190088 CTextFileParser::~CTextFileParser
CTextFileParser::~CTextFileParser() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  this->Close();

  return;
}

// 0x1900e0 CTextFileParser::Close
void CTextFileParser::Close() {
  if (this->m_buffer != nullptr) {
    __builtin_vec_delete(this->m_buffer);
  }
  this->m_buffer = nullptr;
  this->m_fileHandle = -1;
  return;
}

// 0x190120 CTextFileParser::AreYouDoneYet
bool CTextFileParser::AreYouDoneYet() {
  return true;
}

// 0x190128 CTextFileParser::OpenFile
char *CTextFileParser::OpenFile(char *filename) {
	this->m_fileHandle = fileOpen(filename, 0);
	if (this->m_fileHandle != -1) {
		this->m_fileSize = fileSize(this->m_fileHandle);
		char *lpData = (char *)operator_new___(this->m_fileSize, (char *)"z:/Projects/Driver4/Life/TextFileParser.cpp", 0x58);
		this->m_buffer = lpData;
		fileRead(this->m_fileHandle, lpData, this->m_fileSize);
		while (fileIsBusy(this->m_fileHandle)) {
		}
		fileClose(this->m_fileHandle);
	}
	return this->m_buffer;
}

// 0x1901c0 CTextFileParser::ScanString
bool CTextFileParser::ScanString(char *pszTarget, char *&file, uint32 uMaxLength) {
	// locals in the PS2 build (incl. inlined callees):
	// CHAR_CODE code;
	auto *file__p = &file;
  bool bVar1;
  CHAR_CODE CVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  
  iVar5 = uMaxLength - 1;
  this->SkipWhiteSpace(*(file__p));
  CVar2 = this->GetCharCode(*(file__p));
  if (CVar2 == CC_QUOTE) {
    *file__p = *file__p + 1;
    if (iVar5 == 0) {
LAB_00190290:
      *pszTarget = '\0';
      this->SkipWhiteSpace(*(file__p));
LAB_001902a0:
      bVar1 = true;
    }
    else {
      pcVar3 = *file__p;
      pcVar4 = pszTarget;
      while( true ) {
        iVar5 = iVar5 + -1;
        pszTarget = pszTarget + 1;
        *pcVar4 = *pcVar3;
        *file__p = pcVar3 + 1;
        pcVar4 = pcVar4 + 1;
        CVar2 = this->GetCharCode(*(file__p));
        if (CVar2 == CC_EOF) break;
        if (CVar2 == CC_QUOTE) {
          *file__p = *file__p + 1;
          this->SkipWhiteSpace(*(file__p));
          *pszTarget = '\0';
          goto LAB_001902a0;
        }
        if (iVar5 == 0) goto LAB_00190290;
        pcVar3 = *file__p;
      }
      bVar1 = false;
    }
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x1902c8 CTextFileParser::ScanWord
bool CTextFileParser::ScanWord(char *pszTarget, char *&file, uint32 uMaxLength) {
	// locals in the PS2 build (incl. inlined callees):
	// CHAR_CODE code;
	auto *file__p = &file;
  bool bVar1;
  CHAR_CODE CVar2;
  char *pcVar3;
  int iVar4;
  char *pcVar5;
  
  iVar4 = uMaxLength - 1;
  this->SkipWhiteSpace(*(file__p));
  CVar2 = this->GetCharCode(*(file__p));
  bVar1 = false;
  if (CVar2 != CC_EOF) {
    if (iVar4 != 0) {
      pcVar3 = *file__p;
      pcVar5 = pszTarget;
      while( true ) {
        iVar4 = iVar4 + -1;
        pszTarget = pszTarget + 1;
        *pcVar5 = *pcVar3;
        *file__p = pcVar3 + 1;
        pcVar5 = pcVar5 + 1;
        CVar2 = this->GetCharCode(*(file__p));
        if ((CVar2 != CC_CHARACTER && CVar2 != CC_NUMERIC) || (iVar4 == 0)) break;
        pcVar3 = *file__p;
      }
    }
    this->SkipWhiteSpace(*(file__p));
    *pszTarget = '\0';
    bVar1 = true;
  }
  return bVar1;
}

// 0x1903b0 CTextFileParser::ScanFloat
bool CTextFileParser::ScanFloat(MAreal *pTarget, char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// char text[32];
	// int count;
	// CHAR_CODE code;
	auto *file__p = &file;
  char *pcVar1;
  CHAR_CODE CVar2;
  double dVar3;
  char *pcVar4;
  int count;
  char text [32];
  
  count = 0;
  this->SkipWhiteSpace(*(file__p));
  CVar2 = this->GetCharCode(*(file__p));
  if (CVar2 != CC_NUMERIC) goto LAB_00190438;
  do {
    do {
      CVar2 = this->GetCharCode(*(file__p));
      pcVar1 = *file__p;
      pcVar4 = text + count;
      count = count + 1;
      *pcVar4 = *pcVar1;
      *file__p = pcVar1 + 1;
    } while (CVar2 == CC_NUMERIC);
LAB_00190438:
  } while (CVar2 == CC_DECIMALPOINT);
  if (0 < count) {
    if (CVar2 == CC_SEPARATOR) {
      count = count + -1;
    }
    text[count] = '\0';
    {
      ps2_round_nearest rn;   // PS2 newlib atof + __truncdfsf2 (soft-fp): round to nearest
      dVar3 = atof(text);
      *pTarget = ps2_double_to_float(dVar3);
    }
    this->SkipWhiteSpace(*(file__p));
  }
  return 0 < count;
}

// 0x190498 CTextFileParser::ScanMAv4
bool CTextFileParser::ScanMAv4(struct MAv4 *pTarget, char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// float value;
	// int i;
	// char *&file;
	// CHAR_CODE code;
	// int count;
	// char text[32];
	// MAint i;
	auto *file__p = &file;
  char *pcVar1;
  CHAR_CODE CVar2;
  double dVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char text [32];
  float value;
  
  iVar6 = 0;
  do {
    this->SkipWhiteSpace(*(file__p));
    iVar5 = 0;
    CVar2 = this->GetCharCode(*(file__p));
    iVar7 = iVar6 + 1;
    while ((CVar2 == CC_NUMERIC || (CVar2 == CC_DECIMALPOINT))) {
      CVar2 = this->GetCharCode(*(file__p));
      pcVar1 = *file__p;
      pcVar4 = text + iVar5;
      iVar5 = iVar5 + 1;
      *pcVar4 = *pcVar1;
      *file__p = pcVar1 + 1;
    }
    if (0 < iVar5) {
      if (CVar2 == CC_SEPARATOR) {
        iVar5 = iVar5 + -1;
      }
      text[iVar5] = '\0';
      {
        ps2_round_nearest rn;   // PS2 newlib atof + __truncdfsf2 (soft-fp): round to nearest
        dVar3 = atof(text);
        value = ps2_double_to_float(dVar3);
      }
      this->SkipWhiteSpace(*(file__p));
    }
    if (0 < iVar5) {
      AP_F4(pTarget->m_Vector)[iVar6] = value;
    }
    iVar6 = iVar7;
  } while (iVar7 < 4);
  return true;
}

// 0x1905e0 CTextFileParser::ScanUINT
bool CTextFileParser::ScanUINT(uint *pTarget, char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// char text[32];
	// int count;
	auto *file__p = &file;
  char *pcVar1;
  CHAR_CODE CVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  char text [32];
  
  pcVar4 = text;
  iVar5 = 0;
  this->SkipWhiteSpace(*(file__p));
  CVar2 = this->GetCharCode(*(file__p));
  if (CVar2 == CC_NUMERIC) {
    do {
      CVar2 = this->GetCharCode(*(file__p));
      iVar5 = iVar5 + 1;
      pcVar1 = *file__p;
      *pcVar4 = *pcVar1;
      *file__p = pcVar1 + 1;
      pcVar4 = pcVar4 + 1;
    } while (CVar2 == CC_NUMERIC);
  }
  if (0 < iVar5) {
    text[iVar5] = '\0';
    uVar3 = atoi(text);
    *pTarget = uVar3;
    this->SkipWhiteSpace(*(file__p));
  }
  return 0 < iVar5;
}

// 0x1906b0 CTextFileParser::SkipWhiteSpace
void CTextFileParser::SkipWhiteSpace(char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bContinue;
	auto *file__p = &file;
  char *pcVar1;
  bool bContinue;
  CHAR_CODE CVar3;
  
  bContinue = true;
  do {
    while ((CVar3 = this->GetCharCode(*(file__p)), CVar3 == CC_WHITESPACE || (CVar3 = this->GetCharCode(*(file__p)), CVar3 == CC_SPECIAL))) {
      *file__p = *file__p + 1;
    }
    CVar3 = this->GetCharCode(*(file__p));
    if (CVar3 == CC_COMMENT) {
      do {
        CVar3 = this->GetCharCode(*(file__p));
        if (CVar3 == CC_EOF) break;
        pcVar1 = *file__p;
        *file__p = pcVar1 + 1;
      } while (pcVar1[1] != '\n');
    }
    else {
      bContinue = false;
    }
    if (!bContinue) {
      return;
    }
  } while( true );
}

// 0x190798 CTextFileParser::SkipLine
void CTextFileParser::SkipLine(char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// char *&file;
	// bool bContinue;
	auto *file__p = &file;
  char cVar1;
  char *pcVar2;
  bool bContinue;
  CHAR_CODE CVar4;
  
  cVar1 = **file__p;
  pcVar2 = *file__p;
  while (cVar1 != '\n') {
    *file__p = pcVar2 + 1;
    cVar1 = pcVar2[1];
    pcVar2 = pcVar2 + 1;
  }
  pcVar2 = *file__p;
  bContinue = true;
  do {
    *file__p = pcVar2 + 1;
    while ((CVar4 = this->GetCharCode(*(file__p)), CVar4 != CC_WHITESPACE && (CVar4 = this->GetCharCode(*(file__p)), CVar4 != CC_SPECIAL))) {
      CVar4 = this->GetCharCode(*(file__p));
      if (CVar4 == CC_COMMENT) {
        do {
          CVar4 = this->GetCharCode(*(file__p));
          if (CVar4 == CC_EOF) break;
          pcVar2 = *file__p;
          *file__p = pcVar2 + 1;
        } while (pcVar2[1] != '\n');
      }
      else {
        bContinue = false;
      }
      if (!bContinue) {
        return;
      }
    }
    pcVar2 = *file__p;
  } while( true );
}

