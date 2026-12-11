// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Hamster/02.28_d4/Hamster/SystemConfig/CSystemConfigBase.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/SystemConfig/CSystemConfigBase.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x2c74a8 CSystemConfigBase::CSystemConfigBase
CSystemConfigBase::CSystemConfigBase() {
	// vtable store has no PC equivalent
	this->m_fMasterFontScale = 1.0f;
	this->m_iPlayTimeout = -1;
	this->m_iIdleTimeout = -1;
	this->m_eSoundMode = (ESoundMode)1;
	this->m_bVibration = true;
	this->m_bInitialised = false;
	this->m_eTerritory = (ETerritory)0;
	this->m_eDisplayMode = (EDisplayMode)0;
	this->m_eDisplayAspect = (EDisplayAspect)0;
	this->m_eOverscanMode = (EOverscanMode)0;
	this->m_eTextLanguage = (ELanguage)0;
	this->m_eAudioLanguage = (ELanguage)0;
	this->m_iIdleCounter = 0;
	this->m_iPlayCounter = 0;
	this->m_eExitReason = (EExitReason)0;
	this->m_ePlayMode = (EPlayMode)0;
	memcpy(this->m_szTerritoryPaths[0], "AMERICAS", 9);
	memcpy(this->m_szTerritoryPaths[1], "EUROPE", 7);
	memcpy(this->m_szTerritoryPaths[2], "ASIA", 5);
	memcpy(this->m_szTerritoryPaths[3], "JAPAN", 6);
	memset(this->m_bSupportedDisplayModes, 0, 4);
	memset(this->m_bSupportedDisplayAspects, 0, 3);
	memset(this->m_bSupportedLanguages, 0, 0xe);
	memset(this->m_bSupportedAudio, 0, 0xe);
	this->m_bSupportedDisplayAspects[0] = true;
	this->m_bSupportedLanguages[0] = true;
	this->m_bSupportedAudio[0] = true;
	this->m_szApplicationName[0] = 0;
	this->m_szProductCode[0] = 0;
}

// 0x2c75f8 CSystemConfigBase::GetLanguageString
char *CSystemConfigBase::GetLanguageString(ELanguage lang) {
  if (lang < 14) {
                    /* WARNING: Switch is manually overridden */
    switch(lang) {
    case eLanguage_French:
      return (char *)"FRENCH";
    case eLanguage_German:
      return (char *)"GERMAN";
    case eLanguage_Spanish:
      return (char *)"SPANISH";
    case eLanguage_Italian:
      return (char *)"ITALIAN";
    case eLanguage_Japanese:
      return (char *)"JAPANESE";
    case eLanguage_Chinese:
      return (char *)"CHINESE";
    case eLanguage_Taiwanese:
      return (char *)"TAIWANESE";
    case eLanguage_Korean:
      return (char *)"KOREAN";
    case eLanguage_Portuguese:
      return (char *)"PORTUGUESE";
    case eLanguage_Other1:
      return (char *)"OTHER1";
    case eLanguage_Other2:
      return (char *)"OTHER2";
    case eLanguage_Other3:
      return (char *)"OTHER3";
    case eLanguage_Other4:
      return (char *)"OTHER4";
    }
  }
  return (char *)"ENGLISH";
}

// 0x2c8188 CSystemConfigBase::GetTerritory
ETerritory CSystemConfigBase::GetTerritory() {
                    /* end of inlined section */
  return this->m_eTerritory;
}

// 0x2c8190 CSystemConfigBase::GetTerritoryString
char *CSystemConfigBase::GetTerritoryString() {
  return this->m_szTerritoryPaths[this->m_eTerritory];
}

// 0x2c81a8 CSystemConfigBase::GetProductCode
char *CSystemConfigBase::GetProductCode() {
  return this->m_szProductCode;
}

// 0x2c81b0 CSystemConfigBase::GetApplicationPath
char *CSystemConfigBase::GetApplicationPath() {
  return this->m_szApplicationPath;
}

// 0x2c81b8 CSystemConfigBase::GetApplicationName
char *CSystemConfigBase::GetApplicationName() {
  return this->m_szApplicationName;
}

// 0x2c81c0 CSystemConfigBase::GetAudioLanguageString
char *CSystemConfigBase::GetAudioLanguageString() {
  char *languageString;
  
  languageString = this->GetLanguageString(this->m_eAudioLanguage);
  return languageString;
}

// 0x2c81e0 CSystemConfigBase::GetTextLanguageString
char *CSystemConfigBase::GetTextLanguageString() {
  char *languageString;
  
  languageString = this->GetLanguageString(this->m_eTextLanguage);
  return languageString;
}

// 0x2c8200 CSystemConfigBase::GetAudioLanguage
ELanguage CSystemConfigBase::GetAudioLanguage() {
  return this->m_eAudioLanguage;
}

// 0x2c8208 CSystemConfigBase::GetTextLanguage
ELanguage CSystemConfigBase::GetTextLanguage() {
  return this->m_eTextLanguage;
}

// 0x2c8210 CSystemConfigBase::SetVibrationSetting
void CSystemConfigBase::SetVibrationSetting(bool bOn) {
  this->m_bVibration = bOn;
  return;
}

// 0x2c8218 CSystemConfigBase::GetVibrationSetting
bool CSystemConfigBase::GetVibrationSetting() {
  return this->m_bVibration;
}

// 0x2c8220 CSystemConfigBase::SetTextLanguage
bool CSystemConfigBase::SetTextLanguage(ELanguage lang) {
  if (this->m_bSupportedLanguages[lang] == false) {
    return false;
  }
  this->m_eTextLanguage = lang;
  return true;
}

// 0x2c8240 CSystemConfigBase::IsTextLanguageSupported
bool CSystemConfigBase::IsTextLanguageSupported(ELanguage lang) {
  return this->m_bSupportedLanguages[lang];
}

// 0x2c8250 CSystemConfigBase::SetAudioLanguage
bool CSystemConfigBase::SetAudioLanguage(ELanguage lang) {
  if (this->m_bSupportedAudio[lang] == false) {
    return false;
  }
  this->m_eAudioLanguage = lang;
  return true;
}

// 0x2c8270 CSystemConfigBase::IsAudioLanguageSupported
bool CSystemConfigBase::IsAudioLanguageSupported(ELanguage lang) {
  return this->m_bSupportedAudio[lang];
}

// 0x2c8280 CSystemConfigBase::GetDisplayMode
EDisplayMode CSystemConfigBase::GetDisplayMode() {
  return this->m_eDisplayMode;
}

// 0x2c8288 CSystemConfigBase::GetOverscanMode
EOverscanMode CSystemConfigBase::GetOverscanMode() {
  return this->m_eOverscanMode;
}

// 0x2c8290 CSystemConfigBase::GetDisplayAspect
EDisplayAspect CSystemConfigBase::GetDisplayAspect() {
  return this->m_eDisplayAspect;
}

// 0x2c8298 CSystemConfigBase::GetSoundMode
ESoundMode CSystemConfigBase::GetSoundMode() {
  return this->m_eSoundMode;
}

// 0x2c82a0 CSystemConfigBase::GetMasterFontScale
float CSystemConfigBase::GetMasterFontScale() {
  return this->m_fMasterFontScale;
}

// 0x2c82a8 CSystemConfigBase::GetPlayMode
EPlayMode CSystemConfigBase::GetPlayMode() {
  return this->m_ePlayMode;
}

// 0x2c82b0 CSystemConfigBase::SetPlayMode
void CSystemConfigBase::SetPlayMode(EPlayMode mode) {
  this->m_ePlayMode = mode;
  return;
}

// 0x2c82b8 CSystemConfigBase::GetExitReason
EExitReason CSystemConfigBase::GetExitReason() {
  return this->m_eExitReason;
}

