// STATUS: PORTED note: 0x1ffb68 ctor copies stack temporaries whose unset bytes are PS2 stack garbage; the port zeroes them. Only those never-initialised bytes differ
// note (regression 2026-12-11): SDefaultSettings::Initialise port crash = fileOpen -> hamster::CreateObject calls an unregistered factory leaf() (null on PC in the test; see ActionMaps.cpp note); SController 1/40 = copy of the large global sActionMaps struct whose PC layout differs from the PS2 bytes the tester fills
// bucket: auto   PS2 file: Projects/Driver4/Settings/SProfileSettings.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Settings/SProfileSettings.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ff9c8 NProfileSettings::SDefaultSettings::Initialise
void NProfileSettings__SDefaultSettings__Initialise() {
  _Q216NProfileSettings16SDefaultSettings_iTerritory = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetTerritory();
  _Q216NProfileSettings16SDefaultSettings_iTextLocale = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetTextLanguage();
  _Q216NProfileSettings16SDefaultSettings_iAudioLocale = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetAudioLanguage();
  _Q216NProfileSettings16SDefaultSettings_iSoundMode = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetSoundMode();
  _Q216NProfileSettings16SDefaultSettings_iDisplayMode = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayMode();
  _Q216NProfileSettings16SDefaultSettings_iDisplayOverscan =
       ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetOverscanMode();
  _Q216NProfileSettings16SDefaultSettings_iDisplayAspect =
       ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
  _Q216NProfileSettings16SDefaultSettings_bVibration = (bool)((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetVibrationSetting();
  ((ActionMaps *)(&g_ActionMaps))->Initialise(EActionMap_Frontend, _Q216NProfileSettings16SDefaultSettings_sActionMaps.frontend, EInputAction_Frontend_Begin, EInputAction_Frontend_End);
  ((ActionMaps *)(&g_ActionMaps))->LoadScript(EActionMap_Frontend, (char *)"Input\134Frontend.txt");
  ((ActionMaps *)(&g_ActionMaps))->Initialise(EActionMap_Simulation, _Q216NProfileSettings16SDefaultSettings_sActionMaps.simulation, EInputAction_Simulation_Begin, EInputAction_Simulation_End);
  ((ActionMaps *)(&g_ActionMaps))->LoadScript(EActionMap_Simulation, (char *)"Input\134Simulation.txt");
  ((ActionMaps *)(&g_ActionMaps))->Initialise(EActionMap_Visuals, _Q216NProfileSettings16SDefaultSettings_sActionMaps.visuals, EInputAction_Visuals_Begin, EInputAction_Visuals_End);
  ((ActionMaps *)(&g_ActionMaps))->LoadScript(EActionMap_Visuals, (char *)"Input\134Visuals.txt");
  return;
}

// The PS2 builds each member's default value in a stack temporary and copies it over the member (the bytes a
// member ctor leaves unset come from that temporary: zero in a fresh stack). The temporary starts zeroed here.
#define PS2_TEMP_ASSIGN(dst, T) do { alignas(T) unsigned char tmp_[sizeof(T)] = {}; T *t_ = new (tmp_) T(); (dst) = *t_; } while (0)

// 0x1ffb68 NProfileSettings::SProfileSettings::SProfileSettings
NProfileSettings__SProfileSettings::NProfileSettings__SProfileSettings() {
	this->crc = 0;
	this->version = 0x10013;
	PS2_TEMP_ASSIGN(this->sCamera, NProfileSettings__SCamera);
	PS2_TEMP_ASSIGN(this->sLocale, NProfileSettings__SLocale);
	PS2_TEMP_ASSIGN(this->sAudio, NProfileSettings__SAudio);
	PS2_TEMP_ASSIGN(this->sMusic, NProfileSettings__SMusic);
	PS2_TEMP_ASSIGN(this->sDisplay, NProfileSettings__SDisplay);
	PS2_TEMP_ASSIGN(this->sController, NProfileSettings__SController);
	PS2_TEMP_ASSIGN(this->sGameplay, NProfileSettings__SGameplay);
	PS2_TEMP_ASSIGN(this->sCheats, NProfileSettings__SCheats);
	PS2_TEMP_ASSIGN(this->sGameSettings, NProfileSettings__SGameSettings);
	PS2_TEMP_ASSIGN(this->sNetwork, NProfileSettings__SNetworkInfo);
	PS2_TEMP_ASSIGN(this->sMiniGameInfo, NProfileSettings__SMiniGameInfo);
}

// 0x1fff88 NProfileSettings::SMusic::SMusic
NProfileSettings__SMusic::NProfileSettings__SMusic() {
	int firstTrack = 0;
	IInitialisationData *initialisationData = (IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData];
	if (initialisationData != nullptr && (int)initialisationData->GetEra() != Then) {
		firstTrack = 0x30;
	}
	for (unsigned int track = 0; track < 0x30; track++) {
		char fileName[16];
		sprintf(fileName, "MUSIC\\%02d.XA", firstTrack + track + 1);
		this->sTracks[track].eType = EEntryType_Game;
		memset(this->sTracks[track].sData.sGameTrack.szFilename, 0, sizeof(this->sTracks[track].sData.sGameTrack.szFilename));
		strcpy(this->sTracks[track].sData.sGameTrack.szFilename, fileName);
		this->uTrackOrder[track] = (unsigned char)track;
	}
	this->nTracks = '0';
	this->bShuffle = true;
	this->iUserSoundTrack = 0xffff;
	this->utfPlayListName[0] = 0;
}

// 0x2000f0 NProfileSettings::SLocale::SLocale
NProfileSettings__SLocale::NProfileSettings__SLocale() {
  this->eTextLocale = _Q216NProfileSettings16SDefaultSettings_iTextLocale;
  this->eAudioLocale = _Q216NProfileSettings16SDefaultSettings_iAudioLocale;
}

// 0x200108 NProfileSettings::SAudio::SAudio
NProfileSettings__SAudio::NProfileSettings__SAudio() {
  int8 iVar1;
  
  iVar1 = _Q216NProfileSettings16SDefaultSettings_iSoundMode;
  this->iSoundFXVolume = 'd';
  this->eSoundMode = iVar1;
  this->iMusicVolume = 'F';
  this->iOverallVolume = 'd';
}

// 0x200130 NProfileSettings::SGameplay::SGameplay
NProfileSettings__SGameplay::NProfileSettings__SGameplay() {
  uint8 uVar1;
  
  if ((_Q216NProfileSettings16SDefaultSettings_iTerritory < '\0') || ((uVar1 = '\x1f', '\x01' < _Q216NProfileSettings16SDefaultSettings_iTerritory && (uVar1 = '_', '\x03' < _Q216NProfileSettings16SDefaultSettings_iTerritory)))) {
    uVar1 = '\x1f';
  }
  this->flags = uVar1;
  this->iTurnSpeed = '2';
}

// 0x200168 NProfileSettings::SController::SController
NProfileSettings__SController::NProfileSettings__SController() {
	this->uControllerConfig = 0;
	this->bInvertY = true;
	this->bVibration = _Q216NProfileSettings16SDefaultSettings_bVibration;
	this->fDeadZone = 0.1f;
	this->sActionMaps = _Q216NProfileSettings16SDefaultSettings_sActionMaps;
}

// 0x200268 NProfileSettings::SDisplay::SDisplay
NProfileSettings__SDisplay::NProfileSettings__SDisplay() {
  int8 iVar1;
  
  this->eDisplayMode = _Q216NProfileSettings16SDefaultSettings_iDisplayMode;
  this->eDisplayOverscan = _Q216NProfileSettings16SDefaultSettings_iDisplayOverscan;
  iVar1 = _Q216NProfileSettings16SDefaultSettings_iDisplayAspect;
  this->iScreenXOffset = 0;
  this->eDisplayAspect = iVar1;
  this->iScreenYOffset = 0;
}

// 0x200290 NProfileSettings::SCamera::SCamera
NProfileSettings__SCamera::NProfileSettings__SCamera() {
  this->eVehicleCamera = EFactoryType_VehicleChaseCamera;
  this->fThrillCamZoom = 1.0f;
  this->fThrillCamMotionBlur = 0.6f;
  this->bSpeedEffects = true;
  this->bThrillCamPressureSensitive = true;
  this->bThrillCamSinglePress = false;
  this->bCrashEffects = true;
}

// 0x2002d0 NProfileSettings::SCheats::SCheats
NProfileSettings__SCheats::NProfileSettings__SCheats() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  unsigned char *puVar1;
  int i;
  
  i = 0xb;
  puVar1 = this->uCheatFlags + 0xb;
  do {
    *puVar1 = '\x01';
    i = i + -1;
    puVar1 = puVar1 + -1;
  } while (-1 < i);
  this->uCheatFlags[0xb] = '\0';
  this->uCheatFlags[10] = '\0';
}

// 0x200310 NProfileSettings::SGameSettings::SGameSettings
NProfileSettings__SGameSettings::NProfileSettings__SGameSettings() {
  uint uVar1;
  
  (this->sProgressionData).numEvents = 0;
  this->uLevel = 1;
  this->uGarage = 0xffffffff;
  memset(this->bfVehiclesUnlocked,0,0x1c);
  memset(this->bfWeaponsUnlocked,0,4);
  memset(this->uWeaponsAmmo,0,0x48);
  uVar1 = this->bfVehiclesUnlocked[1];
  this->iMoney = 0;
  this->bBeenInVEdit = false;
  this->bfVehiclesUnlocked[1] = uVar1 | 0x8000;
  this->fOdometer = 0.0f;
  this->uGameDifficulty = 0;
  this->bGameCompleted = false;
}

// 0x2003a0 NProfileSettings::SNetworkInfo::SNetworkInfo
NProfileSettings__SNetworkInfo::NProfileSettings__SNetworkInfo() {
  this->uDefaultPlayer = 0;
  this->uDefaultVehicle = 0;
}

// 0x2003b0 NProfileSettings::SMiniGameInfo::SMiniGameInfo
NProfileSettings__SMiniGameInfo::NProfileSettings__SMiniGameInfo() {
  this->cheatTokensCollectedThen = '\0';
  this->cheatTokensCollectedNow = '\0';
  memset(this->cheatTokensThen,0,400);
  memset(this->cheatTokensNow,0,400);
  memset(this->lapTimes,0,0x1d0);
  memset(this->perfectTimes,0,0x1e);
  this->racePositions = 0;
}

