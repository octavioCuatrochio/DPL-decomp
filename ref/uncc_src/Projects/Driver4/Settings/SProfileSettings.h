// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SETTINGS_SPROFILESETTINGS_H
#define PROJECTS_DRIVER4_SETTINGS_SPROFILESETTINGS_H

struct SActions {
	DataUnion frontend[85];
	DataUnion simulation[157];
	DataUnion visuals[28];
};

struct SCamera {
	EFactoryType eVehicleCamera;
	float fThrillCamMotionBlur;
	float fThrillCamZoom;
	bool bThrillCamPressureSensitive;
	bool bThrillCamSinglePress;
	bool bCrashEffects;
	bool bSpeedEffects;
};

struct SLocale {
	int8 eAudioLocale;
	int8 eTextLocale;
};

struct SDisplay {
	int8 eDisplayMode;
	int8 eDisplayOverscan;
	int8 eDisplayAspect;
	int8 unused;
	int16 iScreenXOffset;
	int16 iScreenYOffset;
};

struct SAudio {
	int8 eSoundMode;
	int8 iOverallVolume;
	int8 iSoundFXVolume;
	int8 iMusicVolume;
};

struct SGameplay {
	uint8 flags;
	int8 iTurnSpeed;
};

struct SCheats {
	unsigned char uCheatFlags[12];
};

struct SMusic {
	SPlayListEntry sTracks[48];
	unsigned char uTrackOrder[49];
	uint8 nTracks;
	bool bShuffle;
	int16 iUserSoundTrack;
	short unsigned int utfPlayListName[32];
};

struct SController {
	uint8 uControllerConfig;
	bool bVibration;
	bool bInvertY;
	float fDeadZone;
	SActions sActionMaps;
};

struct SMiniGameInfo {
	uint8 cheatTokensCollectedThen;
	long unsigned int cheatTokensThen[50];
	uint8 cheatTokensCollectedNow;
	long unsigned int cheatTokensNow[50];
	STime lapTimes[116];
	unsigned char perfectTimes[30];
	uint16 racePositions;
};

struct SGameSettings {
	SProgressionData sProgressionData;
	uint32 uLevel;
	uint32 uGarage;
	unsigned int bfVehiclesUnlocked[7];
	unsigned int bfWeaponsUnlocked[1];
	unsigned int uWeaponsAmmo[18];
	int32 iMoney;
	bool bBeenInVEdit;
	float fOdometer;
	uint32 uGameDifficulty;
	bool bGameCompleted;
	
	SGameSettings& operator=();
	SGameSettings();
	SGameSettings();
	void UnlockVehicle(uint nVID);
};

struct SNetworkInfo {
	uint32 uDefaultPlayer;
	uint32 uDefaultVehicle;
};

struct SProfileSettings {
	uint32 crc;
	uint32 version;
	SCamera sCamera;
	SLocale sLocale;
	SAudio sAudio;
	SMusic sMusic;
	SDisplay sDisplay;
	SController sController;
	SGameplay sGameplay;
	SCheats sCheats;
	SGameSettings sGameSettings;
	SNetworkInfo sNetwork;
	SMiniGameInfo sMiniGameInfo;
};

extern int8 NProfileSettings::SDefaultSettings::iTerritory;
extern int8 NProfileSettings::SDefaultSettings::iTextLocale;
extern int8 NProfileSettings::SDefaultSettings::iAudioLocale;
extern int8 NProfileSettings::SDefaultSettings::iSoundMode;
extern int8 NProfileSettings::SDefaultSettings::iDisplayMode;
extern int8 NProfileSettings::SDefaultSettings::iDisplayOverscan;
extern int8 NProfileSettings::SDefaultSettings::iDisplayAspect;
extern bool NProfileSettings::SDefaultSettings::bVibration;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern SActions NProfileSettings::SDefaultSettings::sActionMaps;

void NProfileSettings::SDefaultSettings::Initialise();
SProfileSettings* NProfileSettings::SProfileSettings::SProfileSettings();
SMusic* NProfileSettings::SMusic::SMusic();
SLocale* NProfileSettings::SLocale::SLocale();
SAudio* NProfileSettings::SAudio::SAudio();
SGameplay* NProfileSettings::SGameplay::SGameplay();
SController* NProfileSettings::SController::SController();
SDisplay* NProfileSettings::SDisplay::SDisplay();
SCamera* NProfileSettings::SCamera::SCamera();
SCheats* NProfileSettings::SCheats::SCheats();
SNetworkInfo* NProfileSettings::SNetworkInfo::SNetworkInfo();
SMiniGameInfo* NProfileSettings::SMiniGameInfo::SMiniGameInfo();

#endif // PROJECTS_DRIVER4_SETTINGS_SPROFILESETTINGS_H
