// STATUS: PORTED untested: 0x1fbd20(PS2 crashed every trial; reviewed against asm)
// note (regression 2026-12-11): LoadScript port crash = real (ticked) fileOpen -> CGrandioseFileWrapper::get -> hamster::CreateObject calls the factory leaf() pointer from the singleton registry, never registered in the test (null on PC; tester-filled on PS2)
// bucket: auto   PS2 file: Projects/Driver4/Settings/ActionMaps.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Settings/ActionMaps.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1fb378 ActionMaps::LoadScript
bool ActionMaps::LoadScript(EActionMap eMap, char *szFilename) {
	char szToken[32];
	char *buffer;
	int actionCount = 0;
	buffer = this->m_fileParser.OpenFile(szFilename);
	if (buffer == NULL) {
		return false;
	}
	while (!this->m_fileParser.AreYouDoneYet()) {
	}
	this->m_fileParser.SkipWhiteSpace(buffer);
	while (this->m_fileParser.GetCharCode(buffer) != CC_EOF) {
		this->m_fileParser.ScanWord(szToken, buffer, 0x20);
		if (strcasecmp(szToken, "ACTION") != 0) {
			this->m_fileParser.SkipWhiteSpace(buffer);
			continue;
		}
		if (!this->m_fileParser.ScanWord(szToken, buffer, 0x20)) {
			break;
		}
		DataUnion *pAction = this->FindAction(eMap, szToken);
		if (pAction == NULL) {
			continue;
		}
		if (!this->m_fileParser.ScanWord(szToken, buffer, 0x20)) {
			continue;
		}
		if (strcasecmp(szToken, "BUTTON") == 0) {
			pAction[0].a.is_signed = 0;
			pAction[0].a.number_of_inputs = 2;
			pAction[1].i.enum_value = 0x11;
			pAction[1].i.type = 1;
			pAction[1].i.direction = 0;
			pAction[2].i.enum_value = 0x12;
		} else {
			if (strcasecmp(szToken, "AXIS") != 0) {
				continue;
			}
			pAction[0].a.is_signed = 1;
			pAction[0].a.number_of_inputs = 2;
			pAction[1].i.enum_value = 0x11;
			pAction[1].i.type = 1;
			pAction[1].i.direction = 0;
			pAction[2].i.enum_value = 0x11;
		}
		pAction[2].i.type = 1;
		pAction[2].i.direction = 0;
		int bIndex = 0;
		while (true) {
			this->m_fileParser.ScanWord(szToken, buffer, 0x20);
			if (strcasecmp(szToken, "END") == 0) {
				break;
			}
			if (strncasecmp(szToken, "BUTTON_", 7) == 0 ||
			    (szToken[0] == '!' && strncasecmp(szToken + 1, "BUTTON_", 7) == 0)) {
				bool bNot = (szToken[0] == '!');
				uint16 button = this->FindButton(szToken + 7 + (int)bNot);
				if (bIndex >= 2 || button == 0xffff) {
					goto skip;
				}
				pAction[bIndex + 1].i.direction = bNot;
				pAction[bIndex + 1].i.enum_value = button;
				pAction[bIndex + 1].i.type = 1;
				bIndex++;
			} else if ((szToken[0] == '-' || szToken[0] == '+') &&
			           strncasecmp(szToken + 1, "STICK_", 6) == 0) {
				uint16 stick = this->FindStick(szToken + 7);
				if (bIndex >= 2 || stick == 0xffff) {
					goto skip;
				}
				pAction[bIndex + 1].i.enum_value = stick;
				pAction[bIndex + 1].i.type = 0;
				pAction[bIndex + 1].i.direction = (szToken[0] == '+');
				bIndex++;
			} else {
				if (strncasecmp(szToken, "NULL", 4) != 0 || bIndex >= 2) {
					goto skip;
				}
				pAction[bIndex + 1].i.direction = 0;
				pAction[bIndex + 1].i.type = 1;
				pAction[bIndex + 1].i.enum_value = 0x11;
				bIndex++;
			}
		}
		if (bIndex != 0) {
			actionCount++;
		}
skip:
		this->m_fileParser.SkipWhiteSpace(buffer);
	}
	this->m_fileParser.Close();
	return 0 < actionCount;
}

// 0x1fbc38 ActionMaps::Initialise
void ActionMaps::Initialise(EActionMap eMap, union DataUnion *pArray, EInputAction eStart, EInputAction eEnd) {
	DataUnion *pCursor = pArray;
	int count = eEnd - eStart;
	this->m_maps[eMap].pArray = pArray;
	this->m_maps[eMap].eStart = eStart;
	this->m_maps[eMap].eEnd = eEnd;
	this->MakeHeader(pCursor, count);
	if ((int)eStart < (int)eEnd) {
		do {
			this->MakeButton(pCursor, BUTTON_ALWAYS_ZERO, BUTTON_ALWAYS_ONE);
			count = count - 1;
		} while (count != 0);
	}
}

// 0x1fbcd8 ActionMaps::GetActionMappings
union DataUnion *ActionMaps::GetActionMappings(EActionMap eMap, EInputAction &start) {
  start = this->m_maps[eMap].eStart;
  return this->m_maps[eMap].pArray;
}

// 0x1fbd08 ActionMaps::MakeHeader
void ActionMaps::MakeHeader(union DataUnion *&pArray, int count) {
  (pArray->h).number_of_actions = count;
  pArray = pArray + 1;
  return;
}

// 0x1fbd20 ActionMaps::MakeButton
void ActionMaps::MakeButton(union DataUnion *&pArray, GAMEPAD_BUTTON b1, GAMEPAD_BUTTON b2) {
	DataUnion *p = pArray;
	p[0].a.is_signed = 0;
	p[0].a.number_of_inputs = 2;
	p[1].i.type = 1;
	p[1].i.enum_value = (uint16)b1;
	p[2].i.type = 1;
	p[2].i.enum_value = (uint16)b2;
	pArray = p + 3;
}

// 0x1fbd80 ActionMaps::FindAction
union DataUnion *ActionMaps::FindAction(EActionMap eMap, char *szAction) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  long lVar1;
  EInputAction *pEVar2;
  EInputAction *pEVar3;
  EInputAction EVar4;
  char **ppcVar5;
  
  pEVar2 = &this->m_maps[eMap].eStart;
  pEVar3 = &this->m_maps[eMap].eEnd;
  EVar4 = *pEVar2;
  if ((int)EVar4 < (int)*pEVar3) {
    ppcVar5 = _10ActionMaps_m_actionNames + EVar4;
    do {
      lVar1 = strcasecmp(*ppcVar5,szAction);
      if (lVar1 == 0) {
        return this->m_maps[eMap].pArray + (EVar4 - *pEVar2) * 3 + 1;
      }
      EVar4 = (EInputAction)(EVar4 + EInputAction_NoController);
      ppcVar5 = ppcVar5 + 1;
    } while ((int)EVar4 < (int)*pEVar3);
  }
  return (DataUnion *)0x0;
}

// 0x1fbe68 ActionMaps::FindButton
uint16 ActionMaps::FindButton(char *szButton) {
	uint16 i = 0;
	do {
		if (strcasecmp(_10ActionMaps_m_buttonNames[i], szButton) == 0) {
			return i;
		}
		i = (uint16)(i + 1);
	} while (i < 19);
	return 0xffff;
}

// 0x1fbee0 ActionMaps::FindStick
uint16 ActionMaps::FindStick(char *szStick) {
	uint16 i = 0;
	do {
		if (strcasecmp(_10ActionMaps_m_stickNames[i], szStick) == 0) {
			return i;
		}
		i = (uint16)(i + 1);
	} while (i < 8);
	return 0xffff;
}

