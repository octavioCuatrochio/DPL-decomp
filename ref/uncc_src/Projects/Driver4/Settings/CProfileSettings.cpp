// STATUS: NOT STARTED

#include "CProfileSettings.h"

struct SHamsterObject_OnHeap<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings> {
	SHamsterObject_OnHeap<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings>,hamster::SHamsterObject_InCage<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings,ECageType_End> > : SHamsterObject_OnHeap<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings> {
};

struct CHamsterObject<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings>,hamster::SHamsterObject_InCage<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings,ECageType_End> > {
};

struct CSingleton<CProfileSettings,ESingletonType_ProfileSettings,ECageType_End> : CHamsterObject<CProfileSettings,hamster::ESingletonType,ESingletonType_ProfileSettings,CProfileSettings,ECageType_End> {
};

static short unsigned int sRaceLookup[6] = {
	/* [0] = */ 136,
	/* [1] = */ 137,
	/* [2] = */ 138,
	/* [3] = */ 177,
	/* [4] = */ 178,
	/* [5] = */ 179
};

static short unsigned int sMiniGameLookup[116] = {
	/* [0] = */ 136,
	/* [1] = */ 137,
	/* [2] = */ 138,
	/* [3] = */ 146,
	/* [4] = */ 151,
	/* [5] = */ 114,
	/* [6] = */ 133,
	/* [7] = */ 134,
	/* [8] = */ 135,
	/* [9] = */ 260,
	/* [10] = */ 261,
	/* [11] = */ 262,
	/* [12] = */ 263,
	/* [13] = */ 264,
	/* [14] = */ 265,
	/* [15] = */ 8,
	/* [16] = */ 9,
	/* [17] = */ 10,
	/* [18] = */ 86,
	/* [19] = */ 209,
	/* [20] = */ 210,
	/* [21] = */ 90,
	/* [22] = */ 361,
	/* [23] = */ 362,
	/* [24] = */ 363,
	/* [25] = */ 364,
	/* [26] = */ 2,
	/* [27] = */ 3,
	/* [28] = */ 4,
	/* [29] = */ 158,
	/* [30] = */ 199,
	/* [31] = */ 99,
	/* [32] = */ 101,
	/* [33] = */ 103,
	/* [34] = */ 266,
	/* [35] = */ 267,
	/* [36] = */ 268,
	/* [37] = */ 448,
	/* [38] = */ 143,
	/* [39] = */ 353,
	/* [40] = */ 354,
	/* [41] = */ 355,
	/* [42] = */ 356,
	/* [43] = */ 130,
	/* [44] = */ 131,
	/* [45] = */ 132,
	/* [46] = */ 139,
	/* [47] = */ 140,
	/* [48] = */ 141,
	/* [49] = */ 351,
	/* [50] = */ 352,
	/* [51] = */ 117,
	/* [52] = */ 278,
	/* [53] = */ 279,
	/* [54] = */ 359,
	/* [55] = */ 88,
	/* [56] = */ 357,
	/* [57] = */ 358,
	/* [58] = */ 359,
	/* [59] = */ 360,
	/* [60] = */ 177,
	/* [61] = */ 178,
	/* [62] = */ 179,
	/* [63] = */ 171,
	/* [64] = */ 172,
	/* [65] = */ 173,
	/* [66] = */ 269,
	/* [67] = */ 270,
	/* [68] = */ 271,
	/* [69] = */ 272,
	/* [70] = */ 273,
	/* [71] = */ 274,
	/* [72] = */ 174,
	/* [73] = */ 175,
	/* [74] = */ 176,
	/* [75] = */ 92,
	/* [76] = */ 345,
	/* [77] = */ 346,
	/* [78] = */ 97,
	/* [79] = */ 375,
	/* [80] = */ 376,
	/* [81] = */ 377,
	/* [82] = */ 378,
	/* [83] = */ 39,
	/* [84] = */ 350,
	/* [85] = */ 24,
	/* [86] = */ 104,
	/* [87] = */ 111,
	/* [88] = */ 106,
	/* [89] = */ 108,
	/* [90] = */ 110,
	/* [91] = */ 275,
	/* [92] = */ 276,
	/* [93] = */ 277,
	/* [94] = */ 452,
	/* [95] = */ 184,
	/* [96] = */ 367,
	/* [97] = */ 368,
	/* [98] = */ 369,
	/* [99] = */ 370,
	/* [100] = */ 168,
	/* [101] = */ 169,
	/* [102] = */ 170,
	/* [103] = */ 180,
	/* [104] = */ 181,
	/* [105] = */ 182,
	/* [106] = */ 365,
	/* [107] = */ 366,
	/* [108] = */ 123,
	/* [109] = */ 187,
	/* [110] = */ 186,
	/* [111] = */ 95,
	/* [112] = */ 371,
	/* [113] = */ 372,
	/* [114] = */ 373,
	/* [115] = */ 374
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

list_entry<SPlayListEvent> fuz_detail::event::list_entry<SPlayListEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<SPlayListEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<SPlayListEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<SPlayListEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ -12456
		}
	}
};

__vtbl_ptr_type CProfileSettings virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CProfileSettings::~CProfileSettings,
		/* .__delta2 = */ -12608
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CProfileSettings::ProcessCommand,
		/* .__delta2 = */ -13576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CProfileSettings,ESingletonType_ProfileSettings,ECageType_End> g_cProfileSettings;
short unsigned int g_BonusCollectText[100];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

void CProfileSettings::ApplyCurrentSettings() {}

bool CProfileSettings::IsCheatActive(ECheat eCheat) {
	uint8 numtokens;
}

void CProfileSettings::SetPlayListIndex(int index) {
	SPlayListEvent event;
	int offset;
	uint i;
	char fn[16];
}

UTF16* CProfileSettings::AddCheatToken(uint64 uid) {
	uint64 *tokens;
	uint8 numtokens;
	char numtokenstext[10];
	short unsigned int ccat[5];
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *dest;
	UTF16 *src;
	UTF16 *dest;
}

void CProfileSettings::ProcessCommand(char *szCommand) {
	CProfileSettings *this;
	CProfileSettings *this;
	bool bTempInvert;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	bool bTempVib;
	CProfileSettings *this;
	int x;
	int y;
	int x;
	int y;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	int x;
	int y;
	CProfileSettings *this;
	int x;
	int y;
	CProfileSettings *this;
	int x;
	int y;
	CProfileSettings *this;
	int x;
	int y;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	int cheat;
	CProfileSettings *this;
	ECheat cheat;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
	CProfileSettings *this;
}

int8 CProfileSettings::NextLanguage(int8 lang, bool bAudio) {
	bool res;
}

int8 CProfileSettings::PrevLanguage(int8 lang, bool bAudio) {
	bool res;
}

void CProfileSettings::ValidatePlayList() {
	short unsigned int name[32];
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

CProfileSettings* CProfileSettings::CProfileSettings() {
	IUserCommand *this;
	IInterface *this;
	SVEditSettings *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void CProfileSettings::~CProfileSettings(int __in_chrg) {
	IUserCommand *this;
	IInterface *this;
}

void CProfileSettings::SetDefaultVehicleCamera() {}

void CProfileSettings::SetVehicleCamera(EFactoryType type) {}

EFactoryType CProfileSettings::GetDefaultVehicleCamera() {}

float CProfileSettings::GetThrillCameraMotionBlur() {}

bool CProfileSettings::IsThrillCameraPressureSensitive() {}

float CProfileSettings::GetThrillCameraZoom() {}

bool CProfileSettings::GetThrillCamSinglePress() {}

void CProfileSettings::SetCrashEffects(bool _crash) {}

bool CProfileSettings::GetCrashEffects() {}

void CProfileSettings::SetSpeedEffects(bool _speed) {}

bool CProfileSettings::GetSpeedEffects() {}

ELanguage CProfileSettings::GetAudioLocale() {}

ELanguage CProfileSettings::GetTextLocale() {}

ESoundMode CProfileSettings::GetSoundMode() {}

float CProfileSettings::GetOverallVolume() {}

float CProfileSettings::GetSoundFXVolume() {}

float CProfileSettings::GetMusicVolume() {}

int CProfileSettings::GetOverallVolumeInteger() {}

int CProfileSettings::GetSoundFXVolumeInteger() {}

int CProfileSettings::GetMusicVolumeInteger() {}

uint8 CProfileSettings::GetPlayListCount() {}

SPlayListEntry* CProfileSettings::GetPlayListEntries() {}

uint8* CProfileSettings::GetPlayListOrder() {}

bool CProfileSettings::GetPlayListShuffle() {}

void CProfileSettings::SetPlayListShuffle(bool bShuffle) {}

int CProfileSettings::GetPlayListIndex() {}

EDisplayMode CProfileSettings::GetDisplayMode() {}

EOverscanMode CProfileSettings::GetDisplayOverscan() {}

EDisplayAspect CProfileSettings::GetDisplayAspect() {}

int CProfileSettings::GetScreenXOffset() {}

int CProfileSettings::GetScreenYOffset() {}

int CProfileSettings::GetProgressiveScanCount() {}

uint CProfileSettings::GetControllerConfig() {}

bool CProfileSettings::GetControllerInvertY() {}

float CProfileSettings::GetVibrationStrength() {}

int CProfileSettings::GetDeadZone() {}

bool CProfileSettings::GetSpeedDisplayInMPH() {}

bool CProfileSettings::GetAutoHandbrake() {}

bool CProfileSettings::GetAutoWeaponUpgrade() {}

bool CProfileSettings::GetAutoAim() {}

bool CProfileSettings::GetShowCrosshair() {}

bool CProfileSettings::GetShowOverlay() {}

float CProfileSettings::GetTurnSpeed() {}

int CProfileSettings::GetTurnSpeedInteger() {}

bool CProfileSettings::GetSubtitles() {}

void CProfileSettings::SetSubtitles(bool bOn) {}

SVehicle& CProfileSettings::GetGarageVehicle(int garageID) {}

SProgressionData& CProfileSettings::GetProgressionData() {}

void CProfileSettings::SetGameLevel(uint32 level) {}

uint32 CProfileSettings::GetGameLevel() {}

int32 CProfileSettings::GetMoney() {}

void CProfileSettings::SetBeenInVEditGarage() {}

bool CProfileSettings::HasBeenInVEditGarage() {}

void CProfileSettings::SetNearestVEditGarage(uint32 garage) {}

uint32 CProfileSettings::GetNearestVEditGarage() {}

void CProfileSettings::SetOdometer(float distance) {}

float CProfileSettings::GetOdometer() {}

void CProfileSettings::SetGameDifficulty(uint32 uDifficulty) {}

uint32 CProfileSettings::GetGameDifficulty() {}

bool CProfileSettings::IsGameCompleted() {}

void CProfileSettings::SetGameCompleted(bool bCompleted) {}

void CProfileSettings::SetDefaultNetworkPlayer(uint32 player) {}

uint32 CProfileSettings::GetDefaultNetworkPlayer() {}

void CProfileSettings::SetDefaultNetworkVehicle(uint32 vehicle) {}

uint32 CProfileSettings::GetDefaultNetworkVehicle() {}

bool CProfileSettings::ValidVersion() {}

void CProfileSettings::Initialise() {
	CProfileSettings *pToCopy;
	CProfileSettings *from;
	CProfileSettings *p;
	IUserCommand *from;
}

void CProfileSettings::Release() {
	CProfileSettings *pToCopy;
	CProfileSettings *from;
	CProfileSettings *p;
	IUserCommand *from;
}

void* CProfileSettings::GetProfileDataPointer(uint32 &size) {}

void* CProfileSettings::GetBackupProfileDataPointer(uint32 &size) {}

void* CProfileSettings::GetVEditDataPointer(uint32 &size) {}

void* CProfileSettings::GetBackupVEditDataPointer(uint32 &size) {}

void CProfileSettings::BackupCurrentSettings() {}

void CProfileSettings::RestoreBackupSettings() {
	int i;
}

void CProfileSettings::ApplyCurrentVEdit() {}

void CProfileSettings::BackupCurrentVEdit() {}

void CProfileSettings::RestoreBackupVEdit() {
	CProfileSettings *this;
}

void CProfileSettings::SetScreenOffsets(int x, int y) {}

void CProfileSettings::UnlockCheat(ECheat cheat) {}

bool CProfileSettings::IsCheatUnlocked(ECheat cheat) {}

bool CProfileSettings::AnyCheatsUnlocked() {
	int i;
	ECheat cheat;
}

void CProfileSettings::DisableCheat(ECheat eCheat) {}

void CProfileSettings::EnableCheat(ECheat eCheat) {}

void CProfileSettings::ToggleCheat(ECheat eCheat) {
	CProfileSettings *this;
	ECheat eCheat;
	CProfileSettings *this;
	ECheat eCheat;
}

void CProfileSettings::UnlockVehicle(tVehicleModelUID eVID) {
	int index;
	int value;
}

bool CProfileSettings::IsVehicleUnlocked(tVehicleModelUID eVID) {
	int index;
	int value;
}

void CProfileSettings::UnlockWeapon(EWeapons eWeapon, bool bUnlocked) {
	int index;
	int value;
}

bool CProfileSettings::IsWeaponUnlocked(EWeapons eWeapon) {
	int index;
	int value;
}

void CProfileSettings::SetWeaponAmmo(EWeapons eWeapon, uint ammo) {}

unsigned int CProfileSettings::GetWeaponAmmo(EWeapons eWeapon) {}

bool CProfileSettings::HaveCheatToken(uint64 uid) {
	uint64 *tokens;
	uint8 numtokens;
	uint8 i;
}

uint CProfileSettings::GetNumOfCheatTokensCollectedNow() {}

uint CProfileSettings::GetNumOfCheatTokensCollectedThen() {}

bool CProfileSettings::GetLapTime(EMiniGame eGame, STime &time) {}

void CProfileSettings::SetLapTime(EMiniGame eGame, STime &time) {
	uint i;
}

int CProfileSettings::GetPosition(EMiniGame eGame) {
	uint16 i;
	int val;
}

void CProfileSettings::SetPosition(EMiniGame eGame, int position) {
	uint16 i;
}

EMiniGameState CProfileSettings::GetState(EMiniGame eGame) {
	uint i;
	int idx;
	int bitshift;
	int val;
}

void CProfileSettings::SetState(EMiniGame eGame, EMiniGameState eState) {
	uint i;
	int idx;
	int bitshift;
}

void CProfileSettings::SetDisplayDefaults() {}

void CProfileSettings::SetLocaleDefaults() {}

void CProfileSettings::SetAudioDefaults() {}

void CProfileSettings::SetMusicDefaults() {}

void CProfileSettings::SetControllerDefaults() {}

void CProfileSettings::SetCameraDefaults() {}

void CProfileSettings::SetGameplayDefaults() {}

void CProfileSettings::SetCheatDefaults() {}

void CProfileSettings::SetGameDefaults() {}

void CProfileSettings::SetNetworkDefaults() {}

void CProfileSettings::AdjustInt8AsPercentage(int8 &value, int8 adjust) {}

int8 CProfileSettings::NextDisplayAspect(int8 aspect) {}

int8 CProfileSettings::PrevDisplayAspect(int8 aspect) {}

void CProfileSettings::SetMoney(int32 money) {}

void fuz_detail::event::list_entry<SPlayListEvent>::fuz_event_receiver_call() {}

creator_function_return_type hamster::CHamsterObjectCreator<CProfileSettings, CProfileSettings>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Settings_CProfileSettings.cppUqaaaa() {}
