// STATUS: PORTED untested: 0x17fac8(CompileLevel PS2 crashed on random input) 0x180130(CompileStartPoints PS2 crashed on random input); tester gaps: 0x17f8f0 Initialise and 0x180490 Shutdown (PS2 logs no __builtin_delete call), 0x180638/0x180710/0x180820/0x1808c0 (garbage index reads outside the object) | asm-reviewed line by line 2026-12-12: 0x180130 0x17fac8
// bucket: vecmath   PS2 file: Projects/Driver4/InitialisationData/LevelList.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/InitialisationData/LevelList.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <strings.h>
#include <stdlib.h>

// PS2 g_Levels[index]: 32-bit address maths (index * 4 wraps at 32 bits)
static LevelInfo *level_at(uint32 index) {
	return g_Levels[(int32_t)(index << 2) >> 2];
}

// 0x17f7e0 CLevelList::CLevelList
CLevelList::CLevelList() {
	// m_fileParser constructed by the member initialisation (jal 0x190070)
	this->m_levelStartPoints.m_size = 0;
	this->m_forcedLevel = -1;
	this->m_bInitialised = false;
	this->m_uCurrentLevel = 0;
	gs_LevelList.m_levelStartPoints.m_size = 0;
	for (int i = 0; i < 64; i++) {
		g_Levels[i] = nullptr;
	}
	this->m_uCurrentStartPoint = -1;
	(this->m_globalSettings).zoom.radius = 0.2f;
	AP_F4((this->m_globalSettings).zoom.colour.m_Vector)[3] = 1.0f;
	(this->m_globalSettings).zoom.threshold = 0.5f;
	(this->m_globalSettings).zoom.amount = 1.8f;
	this->m_uCurrentLevel = 0;
	this->m_uCurrentCharacter = 0;
	(this->m_globalSettings).zoom.shape = 0.0f;
	AP_SET3((this->m_globalSettings).zoom.colour.m_Vector, 1.0f, 1.0f, 1.0f);
	(this->m_globalSettings).zoom.override = 0.0f;
}

// 0x17f8f0 CLevelList::Initialise
void CLevelList::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uLevel;
	// char *buffer;
	// char Token[32];
	if (this->m_bInitialised != false) {
		return;
	}
	uint32 uLevel = 0;
	char Token[32];
	memset(Token, 0, sizeof(Token));
	VEHICLE_SELECTION_HACK__HACK_ConstructVehicleLookupTables();
	CTextFileParser *parser = &this->m_fileParser;
	char *buffer = parser->CTextFileParser::OpenFile((char *)"Cities\\Levels.txt");
	bool done;
	do {
		done = parser->CTextFileParser::AreYouDoneYet();
	} while (!done);
	parser->CTextFileParser::SkipWhiteSpace(buffer);
	while (parser->CTextFileParser::GetCharCode(buffer) != CC_EOF) {
		parser->CTextFileParser::ScanWord(Token, buffer, 0x20);
		if (strcasecmp(Token, "STARTPOINTS") == 0) {
			this->CompileStartPoints(buffer);
		} else if (strcasecmp(Token, "LEVEL") == 0) {
			bool ok = this->CompileLevel(buffer, uLevel);
			uLevel = uLevel + 1;
			if (!ok) {
				return;
			}
		} else if (strcasecmp(Token, "GLOBALSETTINGS") == 0) {
			this->CompileGlobalSettings(buffer);
		} else {
			if (this->m_buffer != nullptr) {
				__builtin_vec_delete(this->m_buffer);
			}
			return;
		}
		parser->CTextFileParser::SkipWhiteSpace(buffer);
	}
	this->m_uLevels = uLevel;
	if (this->m_buffer != nullptr) {
		__builtin_vec_delete(this->m_buffer);
	}
	parser->CTextFileParser::Close();
	g_selectedLevel = *level_at(this->m_uCurrentLevel);
	this->m_bInitialised = true;
}

// 0x17fac8 CLevelList::CompileLevel
bool CLevelList::CompileLevel(char *&file, uint32 uLevel) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bContinue;
	// bool bLoadOk;
	// char szToken[32];
	// char era[32];
	// char *pToken;
	// char szSeperators[2];
	// char szCompleteMissions[128];
	CTextFileParser *parser = &this->m_fileParser;
	bool bLoadOk = true;
	char acToken[32];
	char szToken[32];
	char szCompleteMissions[128];
	char szSeperators[2];
	memset(acToken, 0, sizeof(acToken));
	memset(szToken, 0, sizeof(szToken));
	memset(szCompleteMissions, 0, sizeof(szCompleteMissions));
	memset(szSeperators, 0, sizeof(szSeperators));
	LevelInfo *p = (LevelInfo *)operator_new(sizeof(LevelInfo), (char *)"z:/Projects/Driver4/InitialisationData/LevelList.cpp", 0x248);
	strncpy(p->szPauseMenu, "GUI\\PAUSE70S", 0x40);
	strncpy(p->szTRPauseMenu, "GUI\\TRPAUSE70S", 0x40);
	strncpy(p->szVEditMenu, "GUI\\VEGarage70S", 0x40);
	strncpy(p->szVEditTutorialMenu, "GUI\\VETut70S", 0x40);
	strncpy(p->szFont, "", 0x40);
	p->uFlags = 0;
	p->uCurrent = 0;
	AP_SET4((p->v4ForcedStartPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	p->szName[0] = '\0';
	p->szFilename[0] = '\0';
	p->uNumCompleteMissions = 0;
	if (!parser->CTextFileParser::ScanString(p->szName, file, 0x20)) {
		return false;
	}
	if (parser->CTextFileParser::GetCharCode(file) != CC_SEPARATOR) {
		return false;
	}
	file = file + 1;
	if (!parser->CTextFileParser::ScanString(p->szFilename, file, 0x40)) {
		return false;
	}
	bool bContinue = true;
	do {
		char *pszTarget = nullptr;
		parser->CTextFileParser::ScanWord(acToken, file, 0x20);
		if (strcasecmp(acToken, "END") == 0) {
			bContinue = false;
		} else if (strcasecmp(acToken, "PauseMenu") == 0) {
			pszTarget = p->szPauseMenu;
		} else if (strcasecmp(acToken, "TRPauseMenu") == 0) {
			pszTarget = p->szTRPauseMenu;
		} else if (strcasecmp(acToken, "VEditMenu") == 0) {
			pszTarget = p->szVEditMenu;
		} else if (strcasecmp(acToken, "VEditTutorialMenu") == 0) {
			pszTarget = p->szVEditTutorialMenu;
		} else if (strcasecmp(acToken, "Font") == 0) {
			pszTarget = p->szFont;
		} else if (strcasecmp(acToken, "StartPosition") == 0) {
			parser->CTextFileParser::ScanMAv4(&p->v4ForcedStartPosition, file);
			p->uFlags = p->uFlags | 8;
		} else if (strcasecmp(acToken, "BaseLifeEvent") == 0) {
			pszTarget = p->szBaseLifeEvent;
		} else if (strcasecmp(acToken, "LifeSpoolFile") == 0) {
			pszTarget = p->szSpoolFile;
		} else if (strcasecmp(acToken, "MissionTextPackage") == 0) {
			pszTarget = p->szMissionTextPackage;
		} else if (strcasecmp(acToken, "MOOD") == 0) {
			pszTarget = p->szMoodName;
		} else if (strcasecmp(acToken, "SpooledVehicles") == 0) {
			pszTarget = p->szSpooledVehiclesName;
		} else if (strcasecmp(acToken, "GlobalVehicleTextures") == 0) {
			pszTarget = p->szGlobalVehicleTexturesName;
		} else if (strcasecmp(acToken, "Animations") == 0) {
			pszTarget = p->szAnimationsName;
		} else if (strcasecmp(acToken, "Map") == 0) {
			pszTarget = p->szMapName;
		} else if (strcasecmp(acToken, "CharacterModels") == 0) {
			pszTarget = p->szCharacterModels;
		} else if (strcasecmp(acToken, "Sound") == 0) {
			pszTarget = p->szSoundName;
		} else if (strcasecmp(acToken, "HUD") == 0) {
			pszTarget = p->szHUDName;
		} else if (strcasecmp(acToken, "Sky") == 0) {
			pszTarget = p->szDynamicSkyName;
		} else if (strcasecmp(acToken, "Era") == 0) {
			parser->CTextFileParser::ScanString(szToken, file, 0x20);
			if (strcasecmp(szToken, "THEN") == 0) {
				p->eEra = Then;
			} else {
				p->eEra = Now;
			}
		} else if (strcasecmp(acToken, "DISABLE") == 0) {
			parser->CTextFileParser::ScanWord(szToken, file, 0x20);
			if (strcasecmp(szToken, "OLDLEVEL") == 0) {
				p->uFlags = p->uFlags & 0xfffffffe;
			} else if (strcasecmp(szToken, "PlayerCharacterOnly") == 0) {
				p->uFlags = p->uFlags & 0xfffffffb;
			} else {
				bLoadOk = false;
				bContinue = false;
			}
		} else if (strcasecmp(acToken, "ENABLE") == 0) {
			parser->CTextFileParser::ScanWord(szToken, file, 0x20);
			if (strcasecmp(szToken, "OLDLEVEL") == 0) {
				p->uFlags = p->uFlags | 1;
			} else if (strcasecmp(szToken, "PlayerCharacterOnly") == 0) {
				p->uFlags = p->uFlags | 4;
			} else if (strcasecmp(szToken, "ForceStart") == 0) {
				this->m_forcedLevel = uLevel;
			} else {
				bLoadOk = false;
				bContinue = false;
			}
		} else if (strcasecmp(acToken, "CompleteMissions") == 0) {
			parser->CTextFileParser::ScanString(szCompleteMissions, file, 0x80);
			p->uNumCompleteMissions = 0;
			szSeperators[0] = ',';
			szSeperators[1] = '\0';
			char *pToken = strtok(szCompleteMissions, szSeperators);
			while (pToken != nullptr) {
				p->pCompleteMissions[p->uNumCompleteMissions] = (unsigned short)atoi(pToken);
				p->uNumCompleteMissions = p->uNumCompleteMissions + 1;
				pToken = strtok(nullptr, szSeperators);
			}
		} else {
			bLoadOk = false;
			bContinue = false;
		}
		if (pszTarget != nullptr) {
			parser->CTextFileParser::ScanString(pszTarget, file, 0x40);
		}
	} while (bContinue);
	if (!bLoadOk) {
		__builtin_delete(p);
		return bLoadOk;
	}
	g_Levels[uLevel] = p;
	return bLoadOk;
}

// 0x180130 CLevelList::CompileStartPoints
bool CLevelList::CompileStartPoints(char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bContinue;
	// char szToken[32];
	// struct LevelStartPoints startPoint;
	// char token[64];
	CTextFileParser *parser = &this->m_fileParser;
	char szToken[32];
	char token[64];
	LevelStartPoints startPoint;
	memset(szToken, 0, sizeof(szToken));
	memset(token, 0, sizeof(token));
	memset(&startPoint, 0, sizeof(startPoint));
	AP_SET4(startPoint.v4Position.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	bool bContinue = true;
	do {
		if (parser->CTextFileParser::ScanString(token, file, 0x40)) {
			// PS2 compares szToken (not token) with ENDSTARTPOINTS here
			if (strcasecmp(szToken, "ENDSTARTPOINTS") == 0) {
				bContinue = false;
			} else {
				strcpy(startPoint.szName, token);
				parser->CTextFileParser::ScanMAv4(&startPoint.v4Position, file);
				this->m_levelStartPoints.m_array[(int32_t)this->m_levelStartPoints.m_size] = startPoint;
				this->m_levelStartPoints.m_size = this->m_levelStartPoints.m_size + 1;
			}
		} else {
			parser->CTextFileParser::ScanWord(szToken, file, 0x20);
			if (strcasecmp(szToken, "ENDSTARTPOINTS") == 0) {
				bContinue = false;
			}
		}
	} while (bContinue);
	return true;
}

// 0x1802a0 CLevelList::CompileGlobalSettings
bool CLevelList::CompileGlobalSettings(char *&file) {
	// locals in the PS2 build (incl. inlined callees):
	// char token[32];
	// struct GlobalSettings settings;
	CTextFileParser *parser = &this->m_fileParser;
	char token[32];
	GlobalSettings settings;
	memset(token, 0, sizeof(token));
	memset(&settings, 0, sizeof(settings));
	if (!parser->CTextFileParser::ScanWord(token, file, 0x20)) {
		return false;
	}
	while (true) {
		if (strcasecmp(token, "ENDGLOBALSETTINGS") == 0) {
			this->m_globalSettings = settings;
			return true;
		}
		float *floatTarget = nullptr;
		if (strcasecmp(token, "ZoomRadius") == 0) {
			floatTarget = &settings.zoom.radius;
		} else if (strcasecmp(token, "ZoomShape") == 0) {
			floatTarget = &settings.zoom.shape;
		} else if (strcasecmp(token, "ZoomColour") == 0) {
			if (!parser->CTextFileParser::ScanMAv4(&settings.zoom.colour, file)) {
				return false;
			}
			AP_F4(settings.zoom.colour.m_Vector)[3] = 1.0f;
		} else if (strcasecmp(token, "ZoomSpeedThreshold") == 0) {
			floatTarget = &settings.zoom.threshold;
		} else if (strcasecmp(token, "ZoomSpeedAmount") == 0) {
			floatTarget = &settings.zoom.amount;
		} else if (strcasecmp(token, "ZoomAmountOverride") == 0) {
			if (!parser->CTextFileParser::ScanFloat(&settings.zoom.override, file)) {
				return false;
			}
		}
		if (floatTarget != nullptr) {
			if (!parser->CTextFileParser::ScanFloat(floatTarget, file)) {
				return false;
			}
		}
		if (!parser->CTextFileParser::ScanWord(token, file, 0x20)) {
			return false;
		}
	}
}

// 0x180490 CLevelList::Shutdown
void CLevelList::Shutdown() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	this->m_bInitialised = false;
	for (int i = 0; i < 64; i++) {
		if (g_Levels[i] != nullptr) {
			__builtin_delete(g_Levels[i]);
			g_Levels[i] = nullptr;
		}
	}
	gs_LevelList.m_levelStartPoints.m_size = 0;
	gs_LevelList.m_uLevels = 0;
}

// 0x180548 CLevelList::GetBaseLifeEvent
char *CLevelList::GetBaseLifeEvent() {
  return g_selectedLevel.szBaseLifeEvent;
}

// 0x180558 CLevelList::GetMoodFilename
char *CLevelList::GetMoodFilename() {
  return g_selectedLevel.szMoodName;
}

// 0x180568 CLevelList::GetSpooledVehicleFilename
char *CLevelList::GetSpooledVehicleFilename() {
  return g_selectedLevel.szSpooledVehiclesName;
}

// 0x180578 CLevelList::GetGlobalVehicleTextureFilename
char *CLevelList::GetGlobalVehicleTextureFilename() {
  return g_selectedLevel.szGlobalVehicleTexturesName;
}

// 0x180588 CLevelList::GetCharacterModelsFilename
char *CLevelList::GetCharacterModelsFilename() {
  return g_selectedLevel.szCharacterModels;
}

// 0x180598 CLevelList::GetAnimationsFilename
char *CLevelList::GetAnimationsFilename() {
  return g_selectedLevel.szAnimationsName;
}

// 0x1805a8 CLevelList::GetMapFilename
char *CLevelList::GetMapFilename() {
  return g_selectedLevel.szMapName;
}

// 0x1805b8 CLevelList::GetSoundFilename
char *CLevelList::GetSoundFilename() {
  return g_selectedLevel.szSoundName;
}

// 0x1805c8 CLevelList::GetHUDFilename
char *CLevelList::GetHUDFilename() {
  return g_selectedLevel.szHUDName;
}

// 0x1805d8 CLevelList::GetDynamicSkyFilename
char *CLevelList::GetDynamicSkyFilename() {
  return g_selectedLevel.szDynamicSkyName;
}

// 0x1805e8 CLevelList::GetPauseMenu
char *CLevelList::GetPauseMenu() {
  return g_selectedLevel.szPauseMenu;
}

// 0x180600 CLevelList::GetVEditMenu
char *CLevelList::GetVEditMenu() {
  return g_selectedLevel.szVEditMenu;
}

// 0x180610 CLevelList::GetVEditTutorialMenu
char *CLevelList::GetVEditTutorialMenu() {
  return g_selectedLevel.szVEditTutorialMenu;
}

// 0x180620 CLevelList::GetFont
char *CLevelList::GetFont() {
  return g_selectedLevel.szFont;
}

// 0x180630 CLevelList::GetForcedLevel
int32 CLevelList::GetForcedLevel() {
  return this->m_forcedLevel;
}

// 0x180638 CLevelList::GetForcedStartPosition
bool CLevelList::GetForcedStartPosition(struct MAv4 &startPos) {
	// locals in the PS2 build (incl. inlined callees):
	// bool forced;
	if ((g_selectedLevel.uFlags & 8) != 0) {
		startPos = g_selectedLevel.v4ForcedStartPosition;
		return true;
	}
	if (this->m_uCurrentStartPoint == -1) {
		return false;
	}
	startPos = this->m_levelStartPoints.m_array[this->m_uCurrentStartPoint].v4Position;
	return true;
}

// 0x180690 CLevelList::GetNumLevels
uint32 CLevelList::GetNumLevels() {
  return this->m_uLevels;
}

// 0x180698 CLevelList::GetEra
EType__10_7258 CLevelList::GetEra() {
  return g_selectedLevel.eEra;
}

// 0x1806a8 CLevelList::NextLevel
void CLevelList::NextLevel() {
	uint32 next = this->m_uCurrentLevel + 1;
	this->m_uCurrentLevel = next;
	if (this->m_uLevels <= next) {
		this->m_uCurrentLevel = 0;
	}
	g_selectedLevel = *level_at(this->m_uCurrentLevel);
}

// 0x180710 CLevelList::PreviousLevel
void CLevelList::PreviousLevel() {
	uint32 prev = this->m_uCurrentLevel - 1;
	this->m_uCurrentLevel = prev;
	if (prev == 0xffffffff) {
		this->m_uCurrentLevel = this->m_uLevels - 1;
	}
	g_selectedLevel = *level_at(this->m_uCurrentLevel);
}

// 0x180780 CLevelList::GetLevelName
char *CLevelList::GetLevelName(int iLevelNum) {
  if (iLevelNum == -1) {
    return g_selectedLevel.szName;
  }
  return g_selectedLevel.szName;
}

// 0x1807a0 CLevelList::GetLevelFilename
char *CLevelList::GetLevelFilename() {
  return g_selectedLevel.szFilename;
}

// 0x1807b0 CLevelList::GetLevelIndex
int CLevelList::GetLevelIndex() {
  return this->m_uCurrentLevel;
}

// 0x1807b8 CLevelList::SetLevel
void CLevelList::SetLevel(int levelIndex) {
	this->m_uCurrentLevel = levelIndex;
	g_selectedLevel = *level_at(levelIndex);
}

// 0x180820 CLevelList::GetCurrentStartPointName
char *CLevelList::GetCurrentStartPointName() {
	if (this->m_uCurrentStartPoint == -1) {
		return (char *)"Default";
	}
	return (this->m_levelStartPoints).m_array[this->m_uCurrentStartPoint].szName;
}

// 0x180850 CLevelList::NextStartPoint
void CLevelList::NextStartPoint() {
  size_t sVar1;
  int iVar2;
  
  sVar1 = (this->m_levelStartPoints).m_size;
  iVar2 = this->m_uCurrentStartPoint + 1;
  this->m_uCurrentStartPoint = iVar2;
  if ((int)sVar1 <= iVar2) {
    this->m_uCurrentStartPoint = -1;
  }
  return;
}

// 0x180878 CLevelList::PreviousStartPoint
void CLevelList::PreviousStartPoint() {
  if (this->m_uCurrentStartPoint == -1) {
    this->m_uCurrentStartPoint = (this->m_levelStartPoints).m_size - 1;
    return;
  }
  this->m_uCurrentStartPoint = this->m_uCurrentStartPoint + -1;
  return;
}

// 0x1808a0 CLevelList::GetCurrentCharacter
uint32 CLevelList::GetCurrentCharacter() {
  return this->m_uCurrentCharacter;
}

// 0x1808a8 CLevelList::SetCurrentCharacter
void CLevelList::SetCurrentCharacter(uint32 uIndex) {
  this->m_uCurrentCharacter = uIndex;
  return;
}

// 0x1808b0 CLevelList::GetNumCompletedMissions
uint32 CLevelList::GetNumCompletedMissions() {
  return g_selectedLevel.uNumCompleteMissions;
}

// 0x1808c0 CLevelList::GetCompletedMission
uint16 CLevelList::GetCompletedMission(uint32 index) {
	// PS2 address maths: (index << 1) wraps at 32 bits
	return g_selectedLevel.pCompleteMissions[(int32_t)(index << 1) >> 1];
}

// 0x1808d8 CLevelList::GetLifeSpoolFile
char *CLevelList::GetLifeSpoolFile() {
  return g_selectedLevel.szSpoolFile;
}

// 0x1808e8 CLevelList::GetMissionTextSpoolPackage
char *CLevelList::GetMissionTextSpoolPackage() {
  return g_selectedLevel.szMissionTextPackage;
}

