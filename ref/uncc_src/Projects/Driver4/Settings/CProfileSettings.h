// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SETTINGS_CPROFILESETTINGS_H
#define PROJECTS_DRIVER4_SETTINGS_CPROFILESETTINGS_H

typedef signed char int8_t;
typedef int8_t int8;

// warning: multiple differing types with the same name (size not equal)
struct SVehicle {
	uint32 version;
	uint32 make_ID;
	float felony;
	sCustomCar mod_state;
	unsigned char damage_state[128];
};

enum EEntryType {
	EEntryType_Game = 0,
	EEntryType_CD = 1
};

struct SGameSoundTrack {
	char szFilename[32];
};

struct SCDSoundTrack {
	uint uAlbum;
	uint uSong;
};

struct SPlayListEntry {
	EEntryType eType;
	union {
		SGameSoundTrack sGameTrack;
		SCDSoundTrack sSoundTrack;
	} sData;
};

enum EMiniGame {
	eMiniGame_Then_CircuitRace_01 = 136,
	eMiniGame_Then_CircuitRace_02 = 137,
	eMiniGame_Then_CircuitRace_03 = 138,
	eMiniGame_Then_DemolitionSurvival_01 = 146,
	eMiniGame_Then_DemolitionSurvival_02 = 151,
	eMiniGame_Then_DemolitionSurvival_03 = 114,
	eMiniGame_Then_Diner_01_StreetRace_01 = 133,
	eMiniGame_Then_Diner_01_StreetRace_02 = 134,
	eMiniGame_Then_Diner_01_StreetRace_03 = 135,
	eMiniGame_Then_Diner_02_StreetRace_01 = 260,
	eMiniGame_Then_Diner_02_StreetRace_02 = 261,
	eMiniGame_Then_Diner_02_StreetRace_03 = 262,
	eMiniGame_Then_Diner_03_StreetRace_01 = 263,
	eMiniGame_Then_Diner_03_StreetRace_02 = 264,
	eMiniGame_Then_Diner_03_StreetRace_03 = 265,
	eMiniGame_Then_DriverGP_01 = 86,
	eMiniGame_Then_DriverGP_02 = 209,
	eMiniGame_Then_DriverGP_03 = 210,
	eMiniGame_Then_GetawaySurvival_01 = 90,
	eMiniGame_Then_GetawaySurvival_02 = 361,
	eMiniGame_Then_GetawaySurvival_03 = 362,
	eMiniGame_Then_GetawaySurvival_04 = 363,
	eMiniGame_Then_GetawaySurvival_05 = 364,
	eMiniGame_Then_GetawaySurvival_06 = 2,
	eMiniGame_Then_GetawaySurvival_07 = 3,
	eMiniGame_Then_GetawaySurvival_08 = 4,
	eMiniGame_Then_GetawaySurvival_09 = 158,
	eMiniGame_Then_GetawaySurvival_10 = 199,
	eMiniGame_Then_LoanShark_01 = 8,
	eMiniGame_Then_LoanShark_02 = 9,
	eMiniGame_Then_LoanShark_03 = 10,
	eMiniGame_Then_Motocross_01 = 99,
	eMiniGame_Then_Motocross_02 = 101,
	eMiniGame_Then_Motocross_03 = 103,
	eMiniGame_Then_Motocross_04 = 266,
	eMiniGame_Then_Motocross_05 = 267,
	eMiniGame_Then_Motocross_06 = 268,
	eMiniGame_Then_Motocross_08 = 448,
	eMiniGame_Then_PerfectDelivery_01 = 143,
	eMiniGame_Then_PerfectDelivery_02 = 353,
	eMiniGame_Then_PerfectDelivery_03 = 354,
	eMiniGame_Then_PerfectDelivery_04 = 355,
	eMiniGame_Then_PerfectDelivery_05 = 356,
	eMiniGame_Then_PrisonerTransport_01 = 144,
	eMiniGame_Then_PrisonerTransport_02 = 561,
	eMiniGame_Then_PrisonerTransport_03 = 142,
	eMiniGame_Then_PrisonerTransport_04 = 145,
	eMiniGame_Then_PrisonerTransport_05 = 147,
	eMiniGame_Then_PrisonerTransport_06 = 401,
	eMiniGame_Then_PrisonerTransport_07 = 114,
	eMiniGame_Then_PrisonerTransport_08 = 591,
	eMiniGame_Then_PrisonerTransport_09 = 154,
	eMiniGame_Then_PrisonerTransport_10 = 571,
	eMiniGame_Then_StealToOrder_01 = 130,
	eMiniGame_Then_StealToOrder_02 = 131,
	eMiniGame_Then_StealToOrder_03 = 132,
	eMiniGame_Then_StickUp_01 = 139,
	eMiniGame_Then_StickUp_02 = 140,
	eMiniGame_Then_StickUp_03 = 141,
	eMiniGame_Then_StickUp_04 = 351,
	eMiniGame_Then_StickUp_05 = 352,
	eMiniGame_Then_StickUp_06 = 117,
	eMiniGame_Then_StickUp_07 = 278,
	eMiniGame_Then_StickUp_08 = 279,
	eMiniGame_Then_TaxiDriver_01 = 88,
	eMiniGame_Then_TaxiDriver_02 = 357,
	eMiniGame_Then_TaxiDriver_03 = 358,
	eMiniGame_Then_TaxiDriver_04 = 359,
	eMiniGame_Then_TaxiDriver_05 = 360,
	eMiniGame_Now_ArmouredCar_01 = 183,
	eMiniGame_Now_ArmouredCar_02 = 204,
	eMiniGame_Now_ArmouredCar_03 = 205,
	eMiniGame_Now_ArmouredCar_04 = 206,
	eMiniGame_Now_ArmouredCar_05 = 207,
	eMiniGame_Now_ArmouredCar_06 = 521,
	eMiniGame_Now_ArmouredCar_07 = 208,
	eMiniGame_Now_ArmouredCar_08 = 211,
	eMiniGame_Now_ArmouredCar_09 = 411,
	eMiniGame_Now_ArmouredCar_10 = 212,
	eMiniGame_Now_CircuitRace_01 = 177,
	eMiniGame_Now_CircuitRace_02 = 178,
	eMiniGame_Now_CircuitRace_03 = 179,
	eMiniGame_Now_Diner_01_StreetRace_01 = 171,
	eMiniGame_Now_Diner_01_StreetRace_02 = 172,
	eMiniGame_Now_Diner_01_StreetRace_03 = 173,
	eMiniGame_Now_Diner_02_StreetRace_01 = 269,
	eMiniGame_Now_Diner_02_StreetRace_02 = 270,
	eMiniGame_Now_Diner_02_StreetRace_03 = 271,
	eMiniGame_Now_Diner_03_StreetRace_01 = 272,
	eMiniGame_Now_Diner_03_StreetRace_02 = 273,
	eMiniGame_Now_Diner_03_StreetRace_03 = 274,
	eMiniGame_Now_DriverGP_01 = 92,
	eMiniGame_Now_DriverGP_02 = 345,
	eMiniGame_Now_DriverGP_03 = 346,
	eMiniGame_Now_GetawaySurvival_01 = 97,
	eMiniGame_Now_GetawaySurvival_02 = 375,
	eMiniGame_Now_GetawaySurvival_03 = 376,
	eMiniGame_Now_GetawaySurvival_04 = 377,
	eMiniGame_Now_GetawaySurvival_05 = 378,
	eMiniGame_Now_GetawaySurvival_06 = 39,
	eMiniGame_Now_GetawaySurvival_07 = 350,
	eMiniGame_Now_GetawaySurvival_08 = 24,
	eMiniGame_Now_GetawaySurvival_09 = 104,
	eMiniGame_Now_GetawaySurvival_10 = 111,
	eMiniGame_Now_Hitman_01 = 174,
	eMiniGame_Now_Hitman_02 = 175,
	eMiniGame_Now_Hitman_03 = 176,
	eMiniGame_Now_Motocross_01 = 106,
	eMiniGame_Now_Motocross_02 = 108,
	eMiniGame_Now_Motocross_03 = 110,
	eMiniGame_Now_Motocross_04 = 275,
	eMiniGame_Now_Motocross_05 = 276,
	eMiniGame_Now_Motocross_06 = 277,
	eMiniGame_Now_Motocross_08 = 452,
	eMiniGame_Now_PerfectDelivery_01 = 184,
	eMiniGame_Now_PerfectDelivery_02 = 367,
	eMiniGame_Now_PerfectDelivery_03 = 368,
	eMiniGame_Now_PerfectDelivery_04 = 369,
	eMiniGame_Now_PerfectDelivery_05 = 370,
	eMiniGame_Now_StealToOrder_01 = 168,
	eMiniGame_Now_StealToOrder_02 = 169,
	eMiniGame_Now_StealToOrder_03 = 170,
	eMiniGame_Now_StickUp_01 = 180,
	eMiniGame_Now_StickUp_02 = 181,
	eMiniGame_Now_StickUp_03 = 182,
	eMiniGame_Now_StickUp_04 = 365,
	eMiniGame_Now_StickUp_05 = 366,
	eMiniGame_Now_StickUp_06 = 123,
	eMiniGame_Now_StickUp_07 = 187,
	eMiniGame_Now_StickUp_08 = 186,
	eMiniGame_Now_TaxiDriver_01 = 95,
	eMiniGame_Now_TaxiDriver_02 = 371,
	eMiniGame_Now_TaxiDriver_03 = 372,
	eMiniGame_Now_TaxiDriver_04 = 373,
	eMiniGame_Now_TaxiDriver_05 = 374
};

enum ECheat {
	eCheat_Invaild = -1,
	eCheat_BodySnatchers = 0,
	eCheat_IndestructableCars = 1,
	eCheat_InfiniteAmmo = 2,
	eCheat_InfiniteNitro = 3,
	eCheat_Invincibility = 4,
	eCheat_WeakCopCars = 5,
	eCheat_ZeroCost = 6,
	eCheat_FarOut = 7,
	eCheat_NightNight = 8,
	eCheat_ShortestDay = 9,
	eCheat_AllWeapons = 10,
	eCheat_AllVehicles = 11,
	eCheat_NUM_CHEATS = 12,
	eCheat_ExtraHealth = 13,
	eCheat_DoubleNitro = 14,
	eCheat_DoubleAmmoCapacity = 15,
	eCheat_ArmouredCars = 16,
	eCheat_FreeMods = 17,
	eCheat_NUMALLCHEATS = 18,
	eCheat_NUM_CHEATCODE_UNLOCKABLE = 8
};

struct STime {
	int16 minute;
	int8 second;
	int8 millisecond;
};

struct SProgressionData {
	uint32 numEvents;
	SLifeEventData missions[256];
};

enum EMiniGameState {
	eMiniGameState_NotFound = 0,
	eMiniGameState_Failed = 1,
	eMiniGameState_Cleared = 2,
	eMiniGameState_Perfect = 3
};

struct CProfileSettings : IUserCommand {
private:
	SProfileSettings m_current;
	SVEditSettings m_vedit;
	SProfileSettings m_backupSettings;
	SVEditSettings m_backupVEdit;
	int m_iProgressiveCount;
	int m_nXOffset;
	int m_nYOffset;
	
public:
	CProfileSettings& operator=();
	CProfileSettings();
	CProfileSettings();
	/* vtable[1] */ virtual CProfileSettings(CProfileSettings*, int, void);
	void Initialise();
	void Release();
	void SetDefaultVehicleCamera();
	void SetVehicleCamera(EFactoryType type);
	EFactoryType GetDefaultVehicleCamera();
	float GetThrillCameraMotionBlur();
	bool IsThrillCameraPressureSensitive();
	float GetThrillCameraZoom();
	bool GetThrillCamSinglePress();
	void SetCrashEffects(bool _crash);
	bool GetCrashEffects();
	void SetSpeedEffects(bool _speed);
	bool GetSpeedEffects();
	ELanguage GetAudioLocale();
	ELanguage GetTextLocale();
	ESoundMode GetSoundMode();
	float GetOverallVolume();
	float GetSoundFXVolume();
	float GetMusicVolume();
	int GetOverallVolumeInteger();
	int GetSoundFXVolumeInteger();
	int GetMusicVolumeInteger();
	uint8 GetPlayListCount();
	SPlayListEntry* GetPlayListEntries();
	uint8* GetPlayListOrder();
	bool GetPlayListShuffle();
	void SetPlayListShuffle(bool bShuffle);
	int GetPlayListIndex();
	void SetPlayListIndex(int index);
	EDisplayMode GetDisplayMode();
	EOverscanMode GetDisplayOverscan();
	EDisplayAspect GetDisplayAspect();
	void SetScreenOffsets(int x, int y);
	int GetScreenXOffset();
	int GetScreenYOffset();
	int GetProgressiveScanCount();
	uint GetControllerConfig();
	bool GetControllerInvertY();
	float GetVibrationStrength();
	int GetDeadZone();
	bool GetSpeedDisplayInMPH();
	bool GetAutoHandbrake();
	bool GetAutoWeaponUpgrade();
	bool GetAutoAim();
	bool GetShowCrosshair();
	bool GetShowOverlay();
	float GetTurnSpeed();
	int GetTurnSpeedInteger();
	bool GetSubtitles();
	void SetSubtitles(bool bOn);
	void UnlockCheat(ECheat cheat);
	bool IsCheatUnlocked(ECheat cheat);
	bool AnyCheatsUnlocked();
	bool IsCheatActive(ECheat eCheat);
	void DisableCheat(ECheat eCheat);
	void EnableCheat(ECheat eCheat);
	void ToggleCheat(ECheat eCheat);
	SVehicle& GetGarageVehicle(int garageID);
	SProgressionData& GetProgressionData();
	void UnlockVehicle(tVehicleModelUID eVID);
	bool IsVehicleUnlocked(tVehicleModelUID eVID);
	void UnlockWeapon(EWeapons eWeapon, bool bUnlocked);
	bool IsWeaponUnlocked(EWeapons eWeapon);
	void SetWeaponAmmo(EWeapons eWeapon, uint ammo);
	uint32 GetWeaponAmmo(EWeapons eWeapon);
	void SetGameLevel(uint32 level);
	uint32 GetGameLevel();
	void SetMoney(int32 money);
	int32 GetMoney();
	void SetBeenInVEditGarage();
	bool HasBeenInVEditGarage();
	void SetNearestVEditGarage(uint32 garage);
	uint32 GetNearestVEditGarage();
	void SetOdometer(float distance);
	float GetOdometer();
	void SetGameDifficulty(uint32 uDifficulty);
	uint32 GetGameDifficulty();
	bool IsGameCompleted();
	void SetGameCompleted(bool bCompleted);
	void SetDefaultNetworkPlayer(uint32 player);
	uint32 GetDefaultNetworkPlayer();
	void SetDefaultNetworkVehicle(uint32 vehicle);
	uint32 GetDefaultNetworkVehicle();
	bool HaveCheatToken(uint64 uid);
	UTF16* AddCheatToken(uint64 uid);
	uint GetNumOfCheatTokensCollectedNow();
	uint GetNumOfCheatTokensCollectedThen();
	bool HasAttemptedMiniGame();
	bool GetLapTime(EMiniGame eGame, STime &time);
	void SetLapTime(EMiniGame eGame, STime &time);
	EMiniGameState GetState(EMiniGame eGame);
	void SetState(EMiniGame eGame, EMiniGameState eState);
	int GetPosition(EMiniGame eGame);
	void SetPosition(EMiniGame eGame, int position);
	void SetCameraDefaults();
	void SetLocaleDefaults();
	void SetAudioDefaults();
	void SetMusicDefaults();
	void SetDisplayDefaults();
	void SetControllerDefaults();
	void SetGameplayDefaults();
	void SetCheatDefaults();
	void SetGameDefaults();
	void SetNetworkDefaults();
	void* GetProfileDataPointer(uint32 &size);
	void* GetBackupProfileDataPointer(uint32 &size);
	void ApplyCurrentSettings();
	void BackupCurrentSettings();
	void RestoreBackupSettings();
	void* GetVEditDataPointer(uint32 &size);
	void* GetBackupVEditDataPointer(uint32 &size);
	void ApplyCurrentVEdit();
	void BackupCurrentVEdit();
	void RestoreBackupVEdit();
	bool ValidVersion();
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
private:
	void AdjustInt8AsPercentage(int8 &value, int8 adjust);
	int8 NextDisplayAspect(int8 aspect);
	int8 PrevDisplayAspect(int8 aspect);
	int8 NextLanguage(int8 lang, bool bAudio);
	int8 PrevLanguage(int8 lang, bool bAudio);
	void ValidatePlayList();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern list_entry<SPlayListEvent> fuz_detail::event::list_entry<SPlayListEvent>::end;
extern __vtbl_ptr_type CProfileSettings virtual table[4];
extern CSingleton<CProfileSettings,ESingletonType_ProfileSettings,ECageType_End> g_cProfileSettings;
extern short unsigned int g_BonusCollectText[100];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void CProfileSettings::~CProfileSettings(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CProfileSettings, CProfileSettings>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Settings_CProfileSettings.cppUqaaaa();

#endif // PROJECTS_DRIVER4_SETTINGS_CPROFILESETTINGS_H
