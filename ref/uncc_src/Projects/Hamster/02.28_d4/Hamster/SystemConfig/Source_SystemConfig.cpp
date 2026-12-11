// STATUS: NOT STARTED

#include "Source_SystemConfig.h"

struct SSystemTime {
	uint16 uYear;
	uint8 uMonth;
	uint8 uDay;
	uint8 uHour;
	uint8 uMinute;
	uint8 uSecond;
};

struct CSystemConfigBase : ISystemConfig {
protected:
	ETerritory m_eTerritory;
	EDisplayMode m_eDisplayMode;
	EOverscanMode m_eOverscanMode;
	EDisplayAspect m_eDisplayAspect;
	ESoundMode m_eSoundMode;
	ELanguage m_eAudioLanguage;
	ELanguage m_eTextLanguage;
	EPlayMode m_ePlayMode;
	EExitReason m_eExitReason;
	float m_fMasterFontScale;
	int m_iIdleTimeout;
	int m_iIdleCounter;
	int m_iPlayTimeout;
	int m_iPlayCounter;
	char m_szTerritoryPaths[4][16];
	char m_szApplicationPath[260];
	char m_szApplicationName[260];
	char m_szProductCode[16];
	bool m_bExiting;
	bool m_bVibration;
	bool m_bSupportedDisplayModes[4];
	bool m_bSupportedDisplayAspects[3];
	bool m_bSupportedLanguages[14];
	bool m_bSupportedAudio[14];
	bool m_bInitialised;
	
public:
	CSystemConfigBase& operator=();
	CSystemConfigBase();
	/* vtable[1] */ virtual CSystemConfigBase(CSystemConfigBase*, int, void);
protected:
	char* GetLanguageString(ELanguage lang);
	void SupportLanguage(ELanguage lang);
	void SupportAudio(ELanguage lang);
public:
	CSystemConfigBase();
	/* vtable[16] */ virtual char* GetProductCode();
	/* vtable[18] */ virtual char* GetApplicationName();
	/* vtable[17] */ virtual char* GetApplicationPath();
	/* vtable[5] */ virtual EDisplayMode GetDisplayMode();
	/* vtable[11] */ virtual EOverscanMode GetOverscanMode();
	/* vtable[8] */ virtual EDisplayAspect GetDisplayAspect();
	/* vtable[29] */ virtual ESoundMode GetSoundMode();
	/* vtable[19] */ virtual ETerritory GetTerritory();
	/* vtable[20] */ virtual char* GetTerritoryString();
	/* vtable[21] */ virtual ELanguage GetTextLanguage();
	/* vtable[23] */ virtual char* GetTextLanguageString();
	/* vtable[22] */ virtual bool SetTextLanguage(ELanguage lang);
	/* vtable[24] */ virtual bool IsTextLanguageSupported(ELanguage lang);
	/* vtable[25] */ virtual ELanguage GetAudioLanguage();
	/* vtable[27] */ virtual char* GetAudioLanguageString();
	/* vtable[26] */ virtual bool SetAudioLanguage(ELanguage lang);
	/* vtable[28] */ virtual bool IsAudioLanguageSupported(ELanguage lang);
	/* vtable[32] */ virtual void SetVibrationSetting(bool bOn);
	/* vtable[31] */ virtual bool GetVibrationSetting();
	/* vtable[33] */ virtual EPlayMode GetPlayMode();
	/* vtable[34] */ virtual void SetPlayMode(EPlayMode mode);
	/* vtable[35] */ virtual EExitReason GetExitReason();
	/* vtable[36] */ virtual float GetMasterFontScale();
};

struct CSystemConfig : CSystemConfigBase {
	CSystemConfig& operator=();
	CSystemConfig();
private:
	void ReadGameSettings();
	uint8 GETBCD(uint8 bcd);
public:
	CSystemConfig();
	/* vtable[1] */ virtual CSystemConfig(CSystemConfig*, int, void);
	/* vtable[2] */ virtual void Initialise(int argc, char **argv);
	/* vtable[3] */ virtual void Release();
	/* vtable[4] */ virtual void ReadGameConfig();
	/* vtable[6] */ virtual bool SetDisplayMode(EDisplayMode mode);
	/* vtable[7] */ virtual bool QueryDisplayModeSupport(EDisplayMode mode);
	/* vtable[12] */ virtual bool SetOverscanMode(EOverscanMode mode);
	/* vtable[13] */ virtual int GetDisplayWidthInPixels();
	/* vtable[14] */ virtual int GetDisplayHeightInPixels();
	/* vtable[9] */ virtual bool SetDisplayAspect(EDisplayAspect aspect);
	/* vtable[10] */ virtual bool QueryDisplayAspect(EDisplayAspect aspect);
	/* vtable[15] */ virtual bool GetSystemTime(SSystemTime &time);
	/* vtable[30] */ virtual bool SetSoundMode(ESoundMode mode);
};

struct SHamsterObject_OnHeap<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig> {
	SHamsterObject_OnHeap<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig>,hamster::SHamsterObject_InCage<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig,ECageType_End> > : SHamsterObject_OnHeap<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig> {
};

struct CHamsterObject<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig>,hamster::SHamsterObject_InCage<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig,ECageType_End> > {
};

struct CSingleton<CSystemConfig,ESingletonType_SystemConfig,ECageType_End> : CHamsterObject<CSystemConfig,hamster::ESingletonType,ESingletonType_SystemConfig,ISystemConfig,ECageType_End> {
};

__vtbl_ptr_type CSystemConfig virtual table[38] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::~CSystemConfig,
		/* .__delta2 = */ -32064
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::Initialise,
		/* .__delta2 = */ -32016
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::Release,
		/* .__delta2 = */ -32000
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::ReadGameConfig,
		/* .__delta2 = */ -31992
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetDisplayMode,
		/* .__delta2 = */ -32128
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::SetDisplayMode,
		/* .__delta2 = */ -31872
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::QueryDisplayModeSupport,
		/* .__delta2 = */ 30680
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetDisplayAspect,
		/* .__delta2 = */ -32112
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::SetDisplayAspect,
		/* .__delta2 = */ -31664
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::QueryDisplayAspect,
		/* .__delta2 = */ -31632
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetOverscanMode,
		/* .__delta2 = */ -32120
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::SetOverscanMode,
		/* .__delta2 = */ -31784
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::GetDisplayWidthInPixels,
		/* .__delta2 = */ -31768
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::GetDisplayHeightInPixels,
		/* .__delta2 = */ -31760
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::GetSystemTime,
		/* .__delta2 = */ -31616
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetProductCode,
		/* .__delta2 = */ -32344
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetApplicationPath,
		/* .__delta2 = */ -32336
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetApplicationName,
		/* .__delta2 = */ -32328
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTerritory,
		/* .__delta2 = */ -32376
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTerritoryString,
		/* .__delta2 = */ -32368
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTextLanguage,
		/* .__delta2 = */ -32248
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetTextLanguage,
		/* .__delta2 = */ -32224
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTextLanguageString,
		/* .__delta2 = */ -32288
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::IsTextLanguageSupported,
		/* .__delta2 = */ -32192
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetAudioLanguage,
		/* .__delta2 = */ -32256
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetAudioLanguage,
		/* .__delta2 = */ -32176
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetAudioLanguageString,
		/* .__delta2 = */ -32320
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::IsAudioLanguageSupported,
		/* .__delta2 = */ -32144
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetSoundMode,
		/* .__delta2 = */ -32104
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfig::SetSoundMode,
		/* .__delta2 = */ -31424
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetVibrationSetting,
		/* .__delta2 = */ -32232
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetVibrationSetting,
		/* .__delta2 = */ -32240
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetPlayMode,
		/* .__delta2 = */ -32088
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetPlayMode,
		/* .__delta2 = */ -32080
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetExitReason,
		/* .__delta2 = */ -32072
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetMasterFontScale,
		/* .__delta2 = */ -32096
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSystemConfigBase virtual table[38] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::~CSystemConfigBase,
		/* .__delta2 = */ -18112
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetDisplayMode,
		/* .__delta2 = */ -32128
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetDisplayAspect,
		/* .__delta2 = */ -32112
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetOverscanMode,
		/* .__delta2 = */ -32120
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetProductCode,
		/* .__delta2 = */ -32344
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetApplicationPath,
		/* .__delta2 = */ -32336
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetApplicationName,
		/* .__delta2 = */ -32328
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTerritory,
		/* .__delta2 = */ -32376
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTerritoryString,
		/* .__delta2 = */ -32368
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTextLanguage,
		/* .__delta2 = */ -32248
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetTextLanguage,
		/* .__delta2 = */ -32224
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetTextLanguageString,
		/* .__delta2 = */ -32288
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::IsTextLanguageSupported,
		/* .__delta2 = */ -32192
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetAudioLanguage,
		/* .__delta2 = */ -32256
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetAudioLanguage,
		/* .__delta2 = */ -32176
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetAudioLanguageString,
		/* .__delta2 = */ -32320
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::IsAudioLanguageSupported,
		/* .__delta2 = */ -32144
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetSoundMode,
		/* .__delta2 = */ -32104
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetVibrationSetting,
		/* .__delta2 = */ -32232
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetVibrationSetting,
		/* .__delta2 = */ -32240
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetPlayMode,
		/* .__delta2 = */ -32088
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::SetPlayMode,
		/* .__delta2 = */ -32080
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetExitReason,
		/* .__delta2 = */ -32072
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSystemConfigBase::GetMasterFontScale,
		/* .__delta2 = */ -32096
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CSystemConfig,ESingletonType_SystemConfig,ECageType_End> singleton_SystemConfig;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSystemConfigBase* CSystemConfigBase::CSystemConfigBase() {
	ISystemConfig *this;
	IInterface *this;
}

char* CSystemConfigBase::GetLanguageString(ELanguage lang) {}

CSystemConfig* CSystemConfig::CSystemConfig() {}

bool CSystemConfig::QueryDisplayModeSupport(EDisplayMode mode) {}

void CSystemConfig::ReadGameSettings() {
	RI_HFILE fd;
	char *buffer;
	char *pt;
	int size;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
	CSystemConfigBase *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CSystemConfigBase::~CSystemConfigBase(int __in_chrg) {
	ISystemConfig *this;
	IInterface *this;
}

ETerritory CSystemConfigBase::GetTerritory() {}

char* CSystemConfigBase::GetTerritoryString() {}

char* CSystemConfigBase::GetProductCode() {}

char* CSystemConfigBase::GetApplicationPath() {}

char* CSystemConfigBase::GetApplicationName() {}

char* CSystemConfigBase::GetAudioLanguageString() {}

char* CSystemConfigBase::GetTextLanguageString() {}

ELanguage CSystemConfigBase::GetAudioLanguage() {}

ELanguage CSystemConfigBase::GetTextLanguage() {}

void CSystemConfigBase::SetVibrationSetting(bool bOn) {}

bool CSystemConfigBase::GetVibrationSetting() {}

bool CSystemConfigBase::SetTextLanguage(ELanguage lang) {}

bool CSystemConfigBase::IsTextLanguageSupported(ELanguage lang) {}

bool CSystemConfigBase::SetAudioLanguage(ELanguage lang) {}

bool CSystemConfigBase::IsAudioLanguageSupported(ELanguage lang) {}

EDisplayMode CSystemConfigBase::GetDisplayMode() {}

EOverscanMode CSystemConfigBase::GetOverscanMode() {}

EDisplayAspect CSystemConfigBase::GetDisplayAspect() {}

ESoundMode CSystemConfigBase::GetSoundMode() {}

float CSystemConfigBase::GetMasterFontScale() {}

void CSystemConfigBase::SupportLanguage(ELanguage lang) {}

void CSystemConfigBase::SupportAudio(ELanguage lang) {}

EPlayMode CSystemConfigBase::GetPlayMode() {}

void CSystemConfigBase::SetPlayMode(EPlayMode mode) {}

EExitReason CSystemConfigBase::GetExitReason() {}

void CSystemConfig::~CSystemConfig(int __in_chrg) {
	CSystemConfigBase *this;
	ISystemConfig *this;
	IInterface *this;
}

void CSystemConfig::Initialise(int argc, char **argv) {}

void CSystemConfig::Release() {}

void CSystemConfig::ReadGameConfig() {}

bool CSystemConfig::SetDisplayMode(EDisplayMode mode) {}

bool CSystemConfig::SetOverscanMode(EOverscanMode mode) {}

int CSystemConfig::GetDisplayWidthInPixels() {}

int CSystemConfig::GetDisplayHeightInPixels() {}

bool CSystemConfig::SetDisplayAspect(EDisplayAspect aspect) {}

bool CSystemConfig::QueryDisplayAspect(EDisplayAspect aspect) {}

bool CSystemConfig::GetSystemTime(SSystemTime &time) {
	sceCdCLOCK clock;
}

bool CSystemConfig::SetSoundMode(ESoundMode mode) {}

uint8 CSystemConfig::GETBCD(uint8 bcd) {}

creator_function_return_type hamster::CHamsterObjectCreator<CSystemConfig, ISystemConfig>::Create() {}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_SystemConfig_Source_SystemConfig.cpp1Jaaaa() {}
