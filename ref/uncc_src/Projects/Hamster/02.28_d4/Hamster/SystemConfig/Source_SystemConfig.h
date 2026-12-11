// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_SYSTEMCONFIG_SOURCE_SYSTEMCONFIG_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_SYSTEMCONFIG_SOURCE_SYSTEMCONFIG_H

enum ELanguage {
	eLanguage_English = 0,
	eLanguage_French = 1,
	eLanguage_German = 2,
	eLanguage_Spanish = 3,
	eLanguage_Italian = 4,
	eLanguage_Japanese = 5,
	eLanguage_Chinese = 6,
	eLanguage_Taiwanese = 7,
	eLanguage_Korean = 8,
	eLanguage_Portuguese = 9,
	eLanguage_Other1 = 10,
	eLanguage_Other2 = 11,
	eLanguage_Other3 = 12,
	eLanguage_Other4 = 13
};

enum EDisplayMode {
	eMode_NTSC = 0,
	eMode_PAL = 1,
	eMode_PAL60 = 2,
	eMode_HDTV = 3
};

enum EDisplayAspect {
	eAspect_Normal = 0,
	eAspect_Letterbox = 1,
	eAspect_Widescreen = 2
};

enum EOverscanMode {
	eOverscan_Normal = 0,
	eOverscan_Thin = 1
};

enum ETerritory {
	eTerritory_America = 0,
	eTerritory_Europe = 1,
	eTerritory_Asia = 2,
	eTerritory_Japan = 3
};

enum EPlayMode {
	ePlayMode_Normal = 0,
	ePlayMode_Launched = 1,
	ePlayMode_Launched_Alt = 2,
	ePlayMode_Demo_Playable = 3,
	ePlayMode_Demo_Attract = 4,
	ePlayMode_Demo_StandAlone = 5
};

enum EExitReason {
	eExitReason_None = 0,
	eExitReason_Playable_Quit = 1,
	eExitReason_Playable_Complete = 2,
	eExitReason_Playable_Inactivity_Timeout = 3,
	eExitReason_Playable_Gameplay_Timeout = 4,
	eExitReason_Attract_Quit = 5,
	eExitReason_Attract_Complete = 6
};

struct ISystemConfig : IInterface {
	ISystemConfig& operator=();
	ISystemConfig();
	ISystemConfig();
	/* vtable[1] */ virtual ISystemConfig(ISystemConfig*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void Release();
	/* vtable[4] */ virtual void ReadGameConfig();
	/* vtable[5] */ virtual EDisplayMode GetDisplayMode();
	/* vtable[6] */ virtual bool SetDisplayMode();
	/* vtable[7] */ virtual bool QueryDisplayModeSupport();
	/* vtable[8] */ virtual EDisplayAspect GetDisplayAspect();
	/* vtable[9] */ virtual bool SetDisplayAspect();
	/* vtable[10] */ virtual bool QueryDisplayAspect();
	/* vtable[11] */ virtual EOverscanMode GetOverscanMode();
	/* vtable[12] */ virtual bool SetOverscanMode();
	/* vtable[13] */ virtual int GetDisplayWidthInPixels();
	/* vtable[14] */ virtual int GetDisplayHeightInPixels();
	/* vtable[15] */ virtual bool GetSystemTime();
	/* vtable[16] */ virtual char* GetProductCode();
	/* vtable[17] */ virtual char* GetApplicationPath();
	/* vtable[18] */ virtual char* GetApplicationName();
	/* vtable[19] */ virtual ETerritory GetTerritory();
	/* vtable[20] */ virtual char* GetTerritoryString();
	/* vtable[21] */ virtual ELanguage GetTextLanguage();
	/* vtable[22] */ virtual bool SetTextLanguage();
	/* vtable[23] */ virtual char* GetTextLanguageString();
	/* vtable[24] */ virtual bool IsTextLanguageSupported();
	/* vtable[25] */ virtual ELanguage GetAudioLanguage();
	/* vtable[26] */ virtual bool SetAudioLanguage();
	/* vtable[27] */ virtual char* GetAudioLanguageString();
	/* vtable[28] */ virtual bool IsAudioLanguageSupported();
	/* vtable[29] */ virtual ESoundMode GetSoundMode();
	/* vtable[30] */ virtual bool SetSoundMode();
	/* vtable[31] */ virtual bool GetVibrationSetting();
	/* vtable[32] */ virtual void SetVibrationSetting();
	/* vtable[33] */ virtual EPlayMode GetPlayMode();
	/* vtable[34] */ virtual void SetPlayMode();
	/* vtable[35] */ virtual EExitReason GetExitReason();
	/* vtable[36] */ virtual float GetMasterFontScale();
};

extern __vtbl_ptr_type CSystemConfig virtual table[38];
extern __vtbl_ptr_type CSystemConfigBase virtual table[38];
extern CSingleton<CSystemConfig,ESingletonType_SystemConfig,ECageType_End> singleton_SystemConfig;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CSystemConfigBase::~CSystemConfigBase(int __in_chrg);
void CSystemConfig::~CSystemConfig(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CSystemConfig, ISystemConfig>::Create();
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_SystemConfig_Source_SystemConfig.cpp1Jaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_SYSTEMCONFIG_SOURCE_SYSTEMCONFIG_H
