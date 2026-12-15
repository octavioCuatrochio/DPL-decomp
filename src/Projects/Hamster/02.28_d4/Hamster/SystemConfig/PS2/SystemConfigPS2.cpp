// STATUS: PORTED untested: 0x2c7898(tester: reference result) 0x2c8308(tester: reference result) | asm-reviewed line by line 2026-12-12: 0x2c8308 0x2c7898
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/SystemConfig/PS2/SystemConfigPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/SystemConfig/PS2/SystemConfigPS2.cpp
#include "dpl.h"
#include "ps2_softfp.h"   // atof / sscanf %f: the PS2 rounds them to nearest
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <string.h>

// language codes in ELanguage order, with the compare length the PS2 uses
static const char *const s_languageCodes[14] = {"ENG", "FRE", "GER", "SPA", "ITA", "JAP", "CHI", "TAI", "KOR", "POR", "OTHER1", "OTHER2", "OTHER3", "OTHER4"};

// first language code (from index `first`) that pt starts with, or -1
static int matchLanguage(const char *pt, int first) {
	for (int i = first; i < 14; i++) {
		if (strncasecmp(pt, s_languageCodes[i], i < 10 ? 3 : 6) == 0) {
			return i;
		}
	}
	return -1;
}

// 0x2c76c8 CSystemConfig::CSystemConfig
CSystemConfig::CSystemConfig() {
	// CSystemConfigBase::CSystemConfigBase runs first (base-class construction)
	memcpy(this->m_szApplicationPath, "\\DRIVER4.IMG", sizeof("\\DRIVER4.IMG"));
	this->m_eOverscanMode = eOverscan_Thin;
	int aspect = sceScfGetAspect();
	if (aspect == 1) {
		this->m_eDisplayAspect = eAspect_Letterbox;
	} else if (aspect < 2) {
		this->m_eDisplayAspect = eAspect_Normal;
	} else if (aspect == 2) {
		this->m_eDisplayAspect = eAspect_Widescreen;
	} else {
		this->m_eDisplayAspect = eAspect_Normal;
	}
	// SCE_JAPANESE_LANGUAGE 0, ENGLISH 1, FRENCH 2, SPANISH 3, GERMAN 4, ITALIAN 5, DUTCH 6, PORTUGUESE 7
	switch ((unsigned int)sceScfGetLanguage()) {
	case 0: this->m_eTextLanguage = eLanguage_Japanese; break;
	case 2: this->m_eTextLanguage = eLanguage_French; break;
	case 3: this->m_eTextLanguage = eLanguage_Spanish; break;
	case 4: this->m_eTextLanguage = eLanguage_German; break;
	case 5: this->m_eTextLanguage = eLanguage_Italian; break;
	case 7: this->m_eTextLanguage = eLanguage_Portuguese; break;
	default: this->m_eTextLanguage = eLanguage_English; break;
	}
	this->m_eAudioLanguage = this->m_eTextLanguage;
}

// 0x2c77d8 CSystemConfig::QueryDisplayModeSupport
bool CSystemConfig::QueryDisplayModeSupport(EDisplayMode mode) {
  EDisplayMode EVar1;
  
  EVar1 = this->m_eDisplayMode;
  if (mode == EVar1) {
    return true;
  }
  if ((int)EVar1 < 3) {
    if ((int)EVar1 < 1) {
      if (EVar1 != eMode_NTSC) {
        return false;
      }
      EVar1 = (EDisplayMode)(mode ^ eMode_HDTV);
    }
    else {
      EVar1 = eMode_NTSC;
      if ((mode != eMode_PAL) && (mode != eMode_PAL60)) {
        EVar1 = (EDisplayMode)(mode != eMode_HDTV);
      }
    }
  }
  else {
    if (EVar1 != eMode_HDTV) {
      return false;
    }
    if (((this->m_bSupportedDisplayModes[1] != false) && (mode != eMode_PAL)) || ((EVar1 = eMode_NTSC, this->m_bSupportedDisplayModes[0] != false && (mode != eMode_NTSC)))) {
      EVar1 = eMode_PAL;
    }
  }
  if (EVar1 == eMode_NTSC) {
    return this->m_bSupportedDisplayModes[mode];
  }
  return false;
}

// 0x2c7898 CSystemConfig::ReadGameSettings
void CSystemConfig::ReadGameSettings() {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HFILE fd;
	// char *buffer;
	// char *pt;
	// int size;
	RI_HFILE fd = fileOpen((char *)"GAMECONFIG.TXT", 0);
	if (fd == -1) {
		return;
	}
	int size = fileSize(fd);
	char *buffer = (char *)memalign_dbg(0x40, size, (char *)"z:/Projects/Hamster/02.28_d4/Hamster/SystemConfig/PS2/SystemConfigPS2.cpp", 0x1c2);
	fileRead(fd, buffer, size);
	while (fileIsBusy(fd)) {
	}
	fileClose(fd);

	// no NULL check on PRODUCTCODE= in the original
	char *pt = strstr(buffer, "PRODUCTCODE=");
	strncpy(this->m_szProductCode, pt + 0xc, 0xc);
	this->m_szProductCode[0xc] = '\0';

	pt = strstr(buffer, "TERRITORY=");
	if (pt != nullptr) {
		pt = pt + 10;
		if (strncasecmp(pt, "Europe", 6) == 0) {
			this->m_eTerritory = eTerritory_Europe;
		}
		else if (strncasecmp(pt, "America", 7) == 0) {
			this->m_eTerritory = eTerritory_America;
		}
		else if (strncasecmp(pt, "Asia", 4) == 0) {
			this->m_eTerritory = eTerritory_Asia;
		}
		else if (strncasecmp(pt, "Japan", 5) == 0) {
			this->m_eTerritory = eTerritory_Japan;
		}
	}

	// every LANGUAGE= entry (strstr also finds the one inside DEFAULTLANGUAGE=)
	for (pt = strstr(buffer, "LANGUAGE="); pt != nullptr; pt = strstr(pt, "LANGUAGE=")) {
		pt = pt + 9;
		int lang = matchLanguage(pt, 0);
		if (lang >= 0) {
			this->m_bSupportedLanguages[lang] = true;
		}
	}
	// AUDIO= entries: English is not checked
	for (pt = strstr(buffer, "AUDIO="); pt != nullptr; pt = strstr(pt, "AUDIO=")) {
		pt = pt + 6;
		int lang = matchLanguage(pt, 1);
		if (lang >= 0) {
			this->m_bSupportedAudio[lang] = true;
		}
	}
	for (pt = strstr(buffer, "DISPLAYMODE="); pt != nullptr; pt = strstr(pt, "DISPLAYMODE=")) {
		pt = pt + 0xc;
		if (strncasecmp(pt, "PAL50", 5) == 0) {
			this->m_bSupportedDisplayModes[1] = true;
		}
		else if (strncasecmp(pt, "PAL60", 5) == 0) {
			this->m_bSupportedDisplayModes[2] = true;
		}
		else if (strncasecmp(pt, "NTSC", 4) == 0) {
			this->m_bSupportedDisplayModes[0] = true;
		}
		else if (strncasecmp(pt, "HDTV", 4) == 0) {
			this->m_bSupportedDisplayModes[3] = true;
		}
	}
	for (pt = strstr(buffer, "DISPLAYASPECT="); pt != nullptr; pt = strstr(pt, "DISPLAYASPECT=")) {
		pt = pt + 0xe;
		if (strncasecmp(pt, "4:3", 3) == 0) {
			this->m_bSupportedDisplayAspects[0] = true;
		}
		// not an else-if in the original
		if (strncasecmp(pt, "Letterbox", 9) == 0) {
			this->m_bSupportedDisplayAspects[1] = true;
		}
		else if (strncasecmp(pt, "16:9", 4) == 0) {
			this->m_bSupportedDisplayAspects[2] = true;
		}
	}
	pt = strstr(buffer, "FONTSCALE=");
	if (pt != nullptr) {
		float scale;
		{
			ps2_round_nearest rn;   // PS2 newlib atof + __truncdfsf2 (soft-fp): round to nearest
			scale = ps2_double_to_float(atof(pt + 10));
		}
		this->m_fMasterFontScale = scale;
		if (scale < 1.0f) {
			this->m_fMasterFontScale = 1.0f;
		}
	}
	pt = strstr(buffer, "DEFAULTLANGUAGE=");
	if (pt != nullptr) {
		// English is not checked; no match keeps the text language
		int lang = matchLanguage(pt + 0x10, 1);
		if (lang >= 0) {
			this->m_eTextLanguage = (ELanguage)lang;
		}
		this->m_eAudioLanguage = this->m_eTextLanguage;
	}
	free_dbg(buffer);
}

// 0x2c82c0 CSystemConfig::~CSystemConfig
CSystemConfig::~CSystemConfig() {

  return;
}

// 0x2c82f0 CSystemConfig::Initialise
void CSystemConfig::Initialise(int argc, char **argv) {
                    /* end of inlined section */
  this->m_bInitialised = true;
  return;
}

// 0x2c8300 CSystemConfig::Release
void CSystemConfig::Release() {
  this->m_bInitialised = false;
  return;
}

// 0x2c8308 CSystemConfig::ReadGameConfig
void CSystemConfig::ReadGameConfig() {
  this->ReadGameSettings();
  if (this->m_bSupportedDisplayModes[1] == false) {
    this->m_eDisplayMode = eMode_NTSC;
  }
  else {
    this->m_eDisplayMode = eMode_PAL;
  }
  if (this->m_bSupportedDisplayAspects[this->m_eDisplayAspect] == false) {
    this->m_eDisplayAspect = eAspect_Normal;
  }
  if (this->m_bSupportedLanguages[this->m_eTextLanguage] == false) {
    this->m_eTextLanguage = eLanguage_English;
  }
  if (this->m_bSupportedAudio[this->m_eAudioLanguage] == false) {
    this->m_eAudioLanguage = eLanguage_English;
  }
  return;
}

// 0x2c8380 CSystemConfig::SetDisplayMode
bool CSystemConfig::SetDisplayMode(EDisplayMode mode) {
  bool queryDisplayModeSupport;
  
  queryDisplayModeSupport = (this)->QueryDisplayModeSupport(mode);
  if (queryDisplayModeSupport) {
    this->m_eDisplayMode = mode;
  }
  return queryDisplayModeSupport;
}

// 0x2c83d8 CSystemConfig::SetOverscanMode
bool CSystemConfig::SetOverscanMode(EOverscanMode mode) {
  return mode == eOverscan_Thin;
}

// 0x2c83e8 CSystemConfig::GetDisplayWidthInPixels
int CSystemConfig::GetDisplayWidthInPixels() {
  return 0x280;
}

// 0x2c83f0 CSystemConfig::GetDisplayHeightInPixels
int CSystemConfig::GetDisplayHeightInPixels() {
  EDisplayMode eDisplayMode;
  
  eDisplayMode = this->m_eDisplayMode;
  if (eDisplayMode == eMode_PAL) {
    return 0x200;
  }
  if ((int)eDisplayMode < 2) {
    if (eDisplayMode == eMode_NTSC) {
      return 0x1c0;
    }
  }
  else {
    if (eDisplayMode == eMode_PAL60) {
      return 0x1c0;
    }
    if (eDisplayMode == eMode_HDTV) {
      return 0x1e0;
    }
  }
  return 0;
}

// 0x2c8450 CSystemConfig::SetDisplayAspect
bool CSystemConfig::SetDisplayAspect(EDisplayAspect aspect) {
  if (this->m_bSupportedDisplayAspects[aspect] == false) {
    return false;
  }
  this->m_eDisplayAspect = aspect;
  return true;
}

// 0x2c8470 CSystemConfig::QueryDisplayAspect
bool CSystemConfig::QueryDisplayAspect(EDisplayAspect aspect) {
  return this->m_bSupportedDisplayAspects[aspect];
}

// 0x2c8480 CSystemConfig::GetSystemTime
bool CSystemConfig::GetSystemTime(struct SSystemTime &time) {
	struct sceCdCLOCK clock;
	memset(&clock, 0, sizeof(clock));
	if (sceCdReadClock(&clock) == 0) return false;
	if (clock.stat != 0) return false;
	sceScfGetLocalTimefromRTC(&clock);
	time.uYear = (uint16)(this->GETBCD(clock.year) + 2000);
	time.uMonth = this->GETBCD(clock.month);
	time.uDay = this->GETBCD(clock.day);
	time.uHour = this->GETBCD(clock.hour);
	time.uMinute = this->GETBCD(clock.minute);
	time.uSecond = this->GETBCD(clock.second);
	return true;
}

// 0x2c8540 CSystemConfig::SetSoundMode
bool CSystemConfig::SetSoundMode(ESoundMode mode) {
  this->m_eSoundMode = mode;
  return true;
}

// 0x2c8550 CSystemConfig::GETBCD
uint8 CSystemConfig::GETBCD(uint8 bcd) {
  return (bcd & 0xf) + (bcd >> 4) * '\n';
}

