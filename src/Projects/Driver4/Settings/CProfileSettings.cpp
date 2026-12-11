// STATUS: PORTED fails: 0x1fecd0(Initialise) 0x1ff658(SetGameDefaults) tester gap: the NProfileSettings::S* ctors (SProfileSettings.cpp, unported) are mocked and do not write their stack temporary, so PS2 copies leftover emulator stack bytes (e.g. 0x3ff0000000000000) into m_current while the port copies a zeroed temp. untested: 0x1fc2b0(AddCheatToken: PS2 crashes on random token counts/null singletons; reviewed twice vs asm)
// note (retest 2026-12-11, ticked per policy): SetGameDefaults copies a default SGameSettings built in a stack temp; its ctor (0x200310) never writes sProgressionData.missions[], so the PS2 copies uninitialised stack bytes there (port: zeroed temp). AddCheatToken: 3/40 garbage-input trials
// bucket: broken   PS2 file: Projects/Driver4/Settings/CProfileSettings.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Settings/CProfileSettings.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <new>

// A defaulted struct built in a zeroed stack temporary (the PS2 stack temp the constructor fills), then copied.
template <class T> static inline void AssignDefault(T &dst) {
	alignas(T) unsigned char buf[sizeof(T)];
	memset(buf, 0, sizeof(buf));
	T *tmp = new (buf) T;
	dst = *tmp;
}

// Singletons used here (g_aSingletons index -> interface).
static inline ISystemConfig *SysConfig() { return (ISystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig]; }
static inline IUserCommandProxy *CmdProxy() { return (IUserCommandProxy *)_7hamster_g_aSingletons[0x10]; }
static inline IRenderer *Renderer() { return (IRenderer *)_7hamster_g_aSingletons[4]; }
static inline CSound *Sound() { return (CSound *)_7hamster_g_aSingletons[ESingletonType_Sound]; }
static inline IMenuManager *MenuMgr() { return (IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager]; }
static inline CGenericStringManager *StringMgr() {
	return (CGenericStringManager *)_7hamster_g_aSingletons[ESingletonType_GenericStringManager];
}
static inline CInitialisationData *InitData() {
	return (CInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData];
}

// IUserCommandProxy::IssueCommand(cmd, CAutoPtr<IUserCommand>(0))
static inline void IssueCmd(const char *szCommand) {
	CAutoPtr_IUserCommand_int_ noSender;
	noSender.m_pPointer = (IUserCommand *)0;
	CmdProxy()->IssueCommand((char *)szCommand, noSender);
}

// IMenuSound::PlaySample(EMenuSample_Move, bUseMusicVol)
static inline void PlayMoveSample(bool bUseMusicVol) {
	((IMenuSound *)_7hamster_g_aSingletons[ESingletonType_MenuSound])->PlaySample(EMenuSample_Move, bUseMusicVol);
}

// UTF16 strcat as inlined by the PS2 compiler
static inline void Utf16Cat(UTF16 *dest, const UTF16 *src) {
	while (*dest != 0) dest++;
	while (*src != 0) *dest++ = *src++;
	*dest = 0;
}

// char -> UTF16 copy (chars sign-extended, lb) as inlined by the PS2 compiler
static inline void CharToUtf16(UTF16 *dest, const char *src) {
	while (*src != '\0') *dest++ = (UTF16)(int16)(signed char)*src++;
	*dest = 0;
}

// Inlined body of CProfileSettings::SetScreenOffsets
static inline void InlineSetScreenOffsets(CProfileSettings *self, int x, int y) {
	int nX = x;
	int nY = y;
	self->m_current.sDisplay.iScreenYOffset = (int16)nY;
	self->m_current.sDisplay.iScreenXOffset = (int16)nX;
	Renderer()->SetMoodPrivate((ERendererMood)2, &nX);
	Renderer()->SetMoodPrivate((ERendererMood)3, &nY);
}

// Inlined part of RestoreBackupSettings: a cheat unlocked now stays unlocked in the backup
static inline void KeepUnlockedCheats(CProfileSettings *self) {
	for (int i = 0; i < 12; i++) {
		if ((self->m_current.sCheats.uCheatFlags[i] & 1) != 0 &&
			((self->m_backupSettings.sCheats.uCheatFlags[i] ^ 1) & 1) != 0) {
			self->m_backupSettings.sCheats.uCheatFlags[i] |= 1;
		}
	}
}

// Cheat "enabled" bit (bit 1) toggle as inlined in ProcessCommand
static inline void ToggleCheat(CProfileSettings *self, ECheat cheat) {
	if (self->IsCheatActive(cheat)) {
		self->m_current.sCheats.uCheatFlags[cheat] &= 0xfd;
	} else {
		self->m_current.sCheats.uCheatFlags[cheat] |= 2;
	}
}

static inline void SetCheatValue(CProfileSettings *self, CGameMenuLink *link, ECheat cheat) {
	bool active = self->IsCheatActive(cheat);
	link->SetValue((int32)(active != false));
}

// 0x1fbf78 CProfileSettings::ApplyCurrentSettings
void CProfileSettings::ApplyCurrentSettings() {
	this->m_current.sLocale.eTextLocale = (int8)SysConfig()->GetTextLanguage();
	this->m_current.sLocale.eAudioLocale = (int8)SysConfig()->GetAudioLanguage();
	this->BackupCurrentSettings();
	SysConfig()->SetAudioLanguage((ELanguage)this->m_current.sLocale.eAudioLocale);
	SysConfig()->SetTextLanguage((ELanguage)this->m_current.sLocale.eTextLocale);
	MenuMgr()->ChangeMenuLanguage();
	StringMgr()->ChangeLanguage();
	SysConfig()->SetDisplayMode((EDisplayMode)this->m_current.sDisplay.eDisplayMode);
	SysConfig()->SetOverscanMode((EOverscanMode)this->m_current.sDisplay.eDisplayOverscan);
	SysConfig()->SetDisplayAspect((EDisplayAspect)this->m_current.sDisplay.eDisplayAspect);
	this->SetScreenOffsets((int)this->m_current.sDisplay.iScreenXOffset, (int)this->m_current.sDisplay.iScreenYOffset);
	IssueCmd("update_viewports");
	float fMagnitude = 0.0f;
	if (*(const unsigned char *)&this->m_current.sController.bVibration != 0) {
		fMagnitude = 1.0f;
	}
	((CGamepad *)_7hamster_g_aSingletons[ESingletonType_Gamepad])->SetForceMagnitude(GAMEPAD1, fMagnitude);
	SysConfig()->SetVibrationSetting(this->m_current.sController.bVibration);
	SysConfig()->SetSoundMode((ESoundMode)this->m_current.sAudio.eSoundMode);
	Sound()->SetMode((ESoundMode)this->m_current.sAudio.eSoundMode);
	Sound()->SetVolume(SoundSource_SOUNDFX, (float)(int)this->m_current.sAudio.iSoundFXVolume * 0.01f);
	Sound()->SetVolume(SoundSource_VOCALS, (float)(int)this->m_current.sAudio.iSoundFXVolume * 0.01f);
	Sound()->SetVolume(SoundSource_MUSIC, (float)(int)this->m_current.sAudio.iMusicVolume * 0.01f);
	Sound()->SetVolume(SoundSource_MASTER, (float)(int)this->m_current.sAudio.iOverallVolume * 0.01f);
	this->ValidatePlayList();
}

// 0x1fc1c8 CProfileSettings::IsCheatActive
bool CProfileSettings::IsCheatActive(ECheat eCheat) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 numtokens;
	uint8 numtokens;
	if ((uint)eCheat >= 0x12) {
		return false;
	}
	if ((uint)eCheat < 0xc) {
		return ((this->m_current.sCheats.uCheatFlags[eCheat] >> 1) & 1) != 0;
	}
	if (InitData()->GetEra() == 0) {
		numtokens = this->m_current.sMiniGameInfo.cheatTokensCollectedThen;
	} else {
		numtokens = this->m_current.sMiniGameInfo.cheatTokensCollectedNow;
	}
	switch (eCheat) {
	case eCheat_ExtraHealth:
		return 9 < numtokens;
	case eCheat_DoubleNitro:
		return 0x13 < numtokens;
	case eCheat_DoubleAmmoCapacity:
		return 0x1d < numtokens;
	case eCheat_ArmouredCars:
		return 0x27 < numtokens;
	case eCheat_FreeMods:
		return 0x31 < numtokens;
	default:
		return false;
	}
}

// 0x1fc2b0 CProfileSettings::AddCheatToken
UTF16 *CProfileSettings::AddCheatToken(uint64 uid) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 *tokens;
	// uint8 numtokens;
	// char numtokenstext[10];
	// unsigned short ccat[5];
	// UTF16 *dest;
	// UTF16 *src;
	unsigned long long *tokens;
	uint8 numtokens;
	char numtokenstext[10];
	unsigned short ccat[5];
	if (InitData()->GetEra() == 0) {
		numtokens = this->m_current.sMiniGameInfo.cheatTokensCollectedThen;
		tokens = this->m_current.sMiniGameInfo.cheatTokensThen;
		this->m_current.sMiniGameInfo.cheatTokensCollectedThen = (uint8)(numtokens + 1);
	} else {
		numtokens = this->m_current.sMiniGameInfo.cheatTokensCollectedNow;
		tokens = this->m_current.sMiniGameInfo.cheatTokensNow;
		this->m_current.sMiniGameInfo.cheatTokensCollectedNow = (uint8)(numtokens + 1);
	}
	uint32 count = (uint32)(numtokens + 1) & 0xff;
	tokens[numtokens] = uid;
	sprintf(numtokenstext, "%d/50 ", (int)count);
	CharToUtf16(g_BonusCollectText, numtokenstext);
	Utf16Cat(g_BonusCollectText, StringMgr()->GetString(EGenericTextID_MU, 1));
	// data 0x452678 holds the string "\n"
	CharToUtf16(ccat, "\n");
	if (count == 10) {
		IPlayer *pPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
		CAutoPtr_CCharacter_int_ character = pPlayer->GetCharacter();
		character.m_pPointer->SetHealth(1.5f);
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, StringMgr()->GetString(EGenericTextID_MU, 10));
	}
	if (count == 0x14) {
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, StringMgr()->GetString(EGenericTextID_MU, 0xb));
	}
	if (count == 0x1e) {
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, StringMgr()->GetString(EGenericTextID_MU, 0xc));
	}
	if (count == 0x28) {
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, StringMgr()->GetString(EGenericTextID_MU, 0xd));
	}
	if (count == 0x32) {
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, ccat);
		Utf16Cat(g_BonusCollectText, StringMgr()->GetString(EGenericTextID_MU, 0xe));
	}
	return g_BonusCollectText;
}

// 0x1fcaf8 CProfileSettings::ProcessCommand
void CProfileSettings::ProcessCommand(char *unused0, char *szCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bTempInvert;
	// bool bTempVib;
	// int x;
	// int y;
	// int cheat;
	// ECheat cheat;
	// The command string is the first parameter ($5); the second one is not read.
	(void)szCommand;
	char *cmd = unused0;
	CGameMenuLink *link = (CGameMenuLink *)_7hamster_g_aSingletons[ESingletonType_GameMenuLink];

	// ---- first chain (if / else if) ----
	if (strcmp(cmd, "settings_accept") == 0) {
		this->ApplyCurrentSettings();
	} else if (strcmp(cmd, "settings_restore") == 0) {
		// inlined RestoreBackupSettings
		KeepUnlockedCheats(this);
		this->m_current = this->m_backupSettings;
		this->ApplyCurrentSettings();
	} else if (strcmp(cmd, "settings_default_cheat") == 0) {
		AssignDefault(this->m_current.sCheats);
	} else if (strcmp(cmd, "settings_default_game") == 0) {
		{
			AssignDefault(this->m_current.sGameSettings);
		}
		{
			AssignDefault(this->m_current.sMiniGameInfo);
		}
		for (int i = 0; i < 128; i++) {
			SVehicle &veh = this->m_vedit.sGarage.vehicles[i];
			veh.version = 2;
			veh.make_ID = 0xc9;
			veh.felony = 0.0f;
			veh.mod_state.Reset();
		}
		{
			AssignDefault(this->m_current.sGameplay);
		}
		{
			AssignDefault(this->m_current.sCamera);
		}
		bool bTempInvert = this->m_current.sController.bInvertY;
		{
			AssignDefault(this->m_current.sController);
		}
		this->m_current.sController.bInvertY = bTempInvert;
	} else if (strcmp(cmd, "settings_default_display") == 0) {
		{
			AssignDefault(this->m_current.sDisplay);
		}
		this->ApplyCurrentSettings();
	} else if (strcmp(cmd, "settings_default_audio") == 0) {
		AssignDefault(this->m_current.sAudio);
	} else if (strcmp(cmd, "settings_default_music") == 0) {
		AssignDefault(this->m_current.sMusic);
	} else if (strcmp(cmd, "settings_default_lang") == 0) {
		AssignDefault(this->m_current.sLocale);
	} else if (strcmp(cmd, "settings_default_control") == 0) {
		bool bTempVib = this->m_current.sController.bVibration;
		{
			AssignDefault(this->m_current.sController);
		}
		this->m_current.sController.bVibration = bTempVib;
	} else if (strcmp(cmd, "increase_deadzone") == 0) {
		float f = this->m_current.sController.fDeadZone + 0.01f;
		this->m_current.sController.fDeadZone = f;
		if (0.5f < f) {
			this->m_current.sController.fDeadZone = 0.5f;
		}
		PlayMoveSample(false);
	} else if (strcmp(cmd, "decrease_deadzone") == 0) {
		float f = this->m_current.sController.fDeadZone - 0.01f;
		this->m_current.sController.fDeadZone = f;
		if (f < 0.0f) {
			this->m_current.sController.fDeadZone = 0.0f;
		}
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_deadzone") == 0) {
		link->SetValue((int32)(this->m_current.sController.fDeadZone * 100.0f));
	} else if (strcmp(cmd, "next_locale") == 0) {
		this->m_current.sLocale.eAudioLocale = this->NextLanguage(this->m_current.sLocale.eAudioLocale, true);
		SysConfig()->SetAudioLanguage((ELanguage)this->m_current.sLocale.eAudioLocale);
		this->m_current.sLocale.eTextLocale = this->NextLanguage(this->m_current.sLocale.eTextLocale, false);
		SysConfig()->SetTextLanguage((ELanguage)this->m_current.sLocale.eTextLocale);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "prev_locale") == 0) {
		this->m_current.sLocale.eAudioLocale = this->PrevLanguage(this->m_current.sLocale.eAudioLocale, true);
		SysConfig()->SetAudioLanguage((ELanguage)this->m_current.sLocale.eAudioLocale);
		this->m_current.sLocale.eTextLocale = this->PrevLanguage(this->m_current.sLocale.eTextLocale, false);
		SysConfig()->SetTextLanguage((ELanguage)this->m_current.sLocale.eTextLocale);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_locale") == 0) {
		link->SetValue((int32)this->m_current.sLocale.eTextLocale);
	} else if (strcmp(cmd, "volup") == 0) {
		this->AdjustInt8AsPercentage(this->m_current.sAudio.iSoundFXVolume, 5);
		Sound()->SetVolume(SoundSource_SOUNDFX, (float)(int)this->m_current.sAudio.iSoundFXVolume * 0.01f);
		Sound()->SetVolume(SoundSource_VOCALS, (float)(int)this->m_current.sAudio.iSoundFXVolume * 0.01f);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "voldown") == 0) {
		this->AdjustInt8AsPercentage(this->m_current.sAudio.iSoundFXVolume, -5);
		Sound()->SetVolume(SoundSource_SOUNDFX, (float)(int)this->m_current.sAudio.iSoundFXVolume * 0.01f);
		Sound()->SetVolume(SoundSource_VOCALS, (float)(int)this->m_current.sAudio.iSoundFXVolume * 0.01f);
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_volume") == 0) {
		link->SetFloatValue((MAreal)(int)this->m_current.sAudio.iSoundFXVolume);
	} else if (strcmp(cmd, "musicup") == 0) {
		this->AdjustInt8AsPercentage(this->m_current.sAudio.iMusicVolume, 5);
		Sound()->SetVolume(SoundSource_MUSIC, (float)(int)this->m_current.sAudio.iMusicVolume * 0.01f);
		PlayMoveSample(true);
	} else if (strcmp(cmd, "musicdown") == 0) {
		this->AdjustInt8AsPercentage(this->m_current.sAudio.iMusicVolume, -5);
		Sound()->SetVolume(SoundSource_MUSIC, (float)(int)this->m_current.sAudio.iMusicVolume * 0.01f);
		PlayMoveSample(true);
	} else if (strcasecmp(cmd, "val_music") == 0) {
		link->SetFloatValue((MAreal)(int)this->m_current.sAudio.iMusicVolume);
	} else if (strcmp(cmd, "nextsd") == 0) {
		int8 mode = this->m_current.sAudio.eSoundMode;
		if (mode == 1) {
			SysConfig()->SetSoundMode((ESoundMode)2);
		} else if (mode < 2) {
			if (mode == 0) {
				SysConfig()->SetSoundMode((ESoundMode)1);
			}
		} else if (mode < 4) {
			SysConfig()->SetSoundMode((ESoundMode)0);
		}
		this->m_current.sAudio.eSoundMode = (int8)SysConfig()->GetSoundMode();
		PlayMoveSample(false);
	} else if (strcmp(cmd, "prevsd") == 0) {
		int8 mode = this->m_current.sAudio.eSoundMode;
		if (mode == 1) {
			SysConfig()->SetSoundMode((ESoundMode)0);
		} else if (mode < 2) {
			if (mode == 0) {
				SysConfig()->SetSoundMode((ESoundMode)2);
			}
		} else if (mode < 4) {
			SysConfig()->SetSoundMode((ESoundMode)1);
		}
		this->m_current.sAudio.eSoundMode = (int8)SysConfig()->GetSoundMode();
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "stat_sd") == 0) {
		link->SetValue((int32)this->m_current.sAudio.eSoundMode);
	} else if (strcmp(cmd, "next_aspect") == 0) {
		this->m_current.sDisplay.eDisplayAspect = this->NextDisplayAspect(this->m_current.sDisplay.eDisplayAspect);
		SysConfig()->SetDisplayAspect((EDisplayAspect)this->m_current.sDisplay.eDisplayAspect);
		PlayMoveSample(false);
		IssueCmd("update_viewports");
	} else if (strcmp(cmd, "prev_aspect") == 0) {
		this->m_current.sDisplay.eDisplayAspect = this->PrevDisplayAspect(this->m_current.sDisplay.eDisplayAspect);
		SysConfig()->SetDisplayAspect((EDisplayAspect)this->m_current.sDisplay.eDisplayAspect);
		PlayMoveSample(false);
		IssueCmd("update_viewports");
	} else if (strcasecmp(cmd, "stat_fe_aspect") == 0) {
		link->SetValue((int32)this->m_current.sDisplay.eDisplayAspect);
	} else if (strcmp(cmd, "pm_pscan_enter") == 0) {
		EDisplayMode mode = SysConfig()->GetDisplayMode();
		MenuMgr()->AddScreen((EMenu)2, (char *)(mode == (EDisplayMode)3 ? "PSOff" : "PScan"), false);
	} else if (strcmp(cmd, "progressive_enable") == 0) {
		ISystemConfig *config = SysConfig();
		IRenderer *renderer = Renderer();
		if (config->QueryDisplayModeSupport((EDisplayMode)3)) {
			this->m_current.sDisplay.eDisplayMode = 3;
			int x = (int)this->m_current.sDisplay.iScreenXOffset;
			int y = (int)this->m_current.sDisplay.iScreenYOffset;
			config->SetDisplayMode((EDisplayMode)3);
			int mode = 2;
			renderer->SetMoodPrivate((ERendererMood)1, &mode);
			renderer->SetMoodPrivate((ERendererMood)2, &x);
			renderer->SetMoodPrivate((ERendererMood)3, &y);
			this->m_iProgressiveCount = 0x1c2;
		}
	} else if (strcmp(cmd, "progressive_confirmed") == 0) {
		IssueCmd("settings_changed");
		IMenuManager *menu = MenuMgr();
		EMenu active = menu->GetActiveMenuID();
		menu->SetScreen(active, (char *)"Settings", 0);
	} else if (strcmp(cmd, "progressive_disable") == 0) {
		ISystemConfig *config = SysConfig();
		IRenderer *renderer = Renderer();
		int x = (int)this->m_current.sDisplay.iScreenXOffset;
		int y = (int)this->m_current.sDisplay.iScreenYOffset;
		if (config->QueryDisplayModeSupport((EDisplayMode)0)) {
			this->m_current.sDisplay.eDisplayMode = 0;
			config->SetDisplayMode((EDisplayMode)0);
			int mode = 0;
			renderer->SetMoodPrivate((ERendererMood)1, &mode);
		} else {
			this->m_current.sDisplay.eDisplayMode = 1;
			config->SetDisplayMode((EDisplayMode)1);
			int mode = 1;
			renderer->SetMoodPrivate((ERendererMood)1, &mode);
		}
		renderer->SetMoodPrivate((ERendererMood)2, &x);
		renderer->SetMoodPrivate((ERendererMood)3, &y);
		IssueCmd("settings_changed");
		IMenuManager *menu = MenuMgr();
		EMenu active = menu->GetActiveMenuID();
		menu->SetScreen(active, (char *)"Settings", 1);
	} else if (strcmp(cmd, "progressive_waiting") == 0) {
		this->m_iProgressiveCount = this->m_iProgressiveCount - 1;
		if (this->m_iProgressiveCount == 0) {
			IssueCmd("progressive_disable");
		}
	} else if (strcmp(cmd, "val_progressive_onoff") == 0) {
		link->SetValue((int32)(this->m_current.sDisplay.eDisplayMode == 3));
	} else if (strcmp(cmd, "val_progressive_countdown") == 0) {
		link->SetValue((int32)(this->m_iProgressiveCount / 30 + 1));
	} else if (strcasecmp(cmd, "start_screenadjust") == 0) {
		this->m_nXOffset = (int)this->m_current.sDisplay.iScreenXOffset;
		this->m_nYOffset = (int)this->m_current.sDisplay.iScreenYOffset;
	} else if (strcasecmp(cmd, "scrn_left") == 0) {
		if (!(this->m_nXOffset < -0x77)) {
			this->m_nXOffset = this->m_nXOffset - 5;
		}
		PlayMoveSample(false);
		InlineSetScreenOffsets(this, this->m_nXOffset, this->m_nYOffset);
	} else if (strcasecmp(cmd, "scrn_right") == 0) {
		if (this->m_nXOffset < 0x78) {
			this->m_nXOffset = this->m_nXOffset + 5;
		}
		PlayMoveSample(false);
		InlineSetScreenOffsets(this, this->m_nXOffset, this->m_nYOffset);
	} else if (strcasecmp(cmd, "scrn_up") == 0) {
		if (!(this->m_nYOffset < -0x1d)) {
			this->m_nYOffset = this->m_nYOffset - 2;
		}
		PlayMoveSample(false);
		InlineSetScreenOffsets(this, this->m_nXOffset, this->m_nYOffset);
	} else if (strcasecmp(cmd, "scrn_down") == 0) {
		if (this->m_nYOffset < 0x1e) {
			this->m_nYOffset = this->m_nYOffset + 2;
		}
		PlayMoveSample(false);
		InlineSetScreenOffsets(this, this->m_nXOffset, this->m_nYOffset);
	} else if (strcmp(cmd, "crash_effects_toggle") == 0) {
		unsigned char *b = (unsigned char *)&this->m_current.sCamera.bCrashEffects;
		*b = *b ^ 1;
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_crash_effects") == 0) {
		link->SetValue((int32)(*(const unsigned char *)&this->m_current.sCamera.bCrashEffects != 0));
	} else if (strcmp(cmd, "speed_effects_toggle") == 0) {
		unsigned char *b = (unsigned char *)&this->m_current.sCamera.bSpeedEffects;
		*b = *b ^ 1;
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_speed_effects") == 0) {
		link->SetValue((int32)(*(const unsigned char *)&this->m_current.sCamera.bSpeedEffects != 0));
	} else if (strcmp(cmd, "vib_toggle") == 0) {
		unsigned char *b = (unsigned char *)&this->m_current.sController.bVibration;
		*b = *b ^ 1;
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_vib_onoff") == 0) {
		link->SetValue((int32)(*(const unsigned char *)&this->m_current.sController.bVibration != 0));
	} else if (strcmp(cmd, "invert_toggle") == 0) {
		unsigned char *b = (unsigned char *)&this->m_current.sController.bInvertY;
		*b = *b ^ 1;
	} else if (strcmp(cmd, "stat_invert") == 0) {
		link->SetState((EMenuState)(*(const unsigned char *)&this->m_current.sController.bInvertY == 0));
	} else if (strcasecmp(cmd, "tc_motionblur_up") == 0) {
		float f = this->m_current.sCamera.fThrillCamMotionBlur + 0.1f;
		this->m_current.sCamera.fThrillCamMotionBlur = (f < 0.8f) ? f : 0.8f; // min.s
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "tc_motionblur_down") == 0) {
		float f = this->m_current.sCamera.fThrillCamMotionBlur - 0.1f;
		this->m_current.sCamera.fThrillCamMotionBlur = (f > 0.0f) ? f : 0.0f; // max.s
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_tc_motionblur") == 0) {
		link->SetFloatValue(this->m_current.sCamera.fThrillCamMotionBlur * 125.0f);
	} else if (strcmp(cmd, "subtitles_toggle") == 0) {
		this->m_current.sGameplay.flags = this->m_current.sGameplay.flags ^ 0x40;
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_subtitles") == 0) {
		link->SetValue((int32)(this->m_current.sGameplay.flags >> 6));
	} else if (strcmp(cmd, "weapon_toggle") == 0) {
		this->m_current.sGameplay.flags = this->m_current.sGameplay.flags ^ 0x10;
		PlayMoveSample(false);
	} else if (strcasecmp(cmd, "val_weaponupgrade") == 0) {
		link->SetValue((int32)(this->m_current.sGameplay.flags >> 4));
	} else if (strcasecmp(cmd, "tc_single_press_toggle") == 0) {
		unsigned char *b = (unsigned char *)&this->m_current.sCamera.bThrillCamSinglePress;
		*b = *b ^ 1;
		PlayMoveSample(false);
	}

	// ---- second chain: always reached after the first one ----
	if (strcasecmp(cmd, "defaultcamera_toggle") == 0) {
		EFactoryType cam = this->m_current.sCamera.eVehicleCamera;
		if (cam == (EFactoryType)0x4a) {
			this->m_current.sCamera.eVehicleCamera = (EFactoryType)0x4c;
		} else if (cam != (EFactoryType)0x4c) {
			this->m_current.sCamera.eVehicleCamera = (EFactoryType)0x4a;
		} else {
			this->m_current.sCamera.eVehicleCamera = (EFactoryType)0x50;
		}
		PlayMoveSample(false);
	} else if (strncmp(cmd, "stat_cheat", 10) == 0) {
		// inlined IsCheatUnlocked(atoi(cmd + 10))
		int cheat = atoi(cmd + 10);
		bool unlocked;
		if ((uint)cheat < 0xc) {
			unlocked = (this->m_current.sCheats.uCheatFlags[cheat] & 1) != 0;
		} else {
			unlocked = false;
		}
		if (!unlocked) {
			link->SetState(eMenuState_Disabled);
		}
	} else if (strcmp(cmd, "bodysnatchers_toggle") == 0) {
		ToggleCheat(this, eCheat_BodySnatchers);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_bodysnatchers") == 0) {
		SetCheatValue(this, link, eCheat_BodySnatchers);
	} else if (strcmp(cmd, "indestructablecars_toggle") == 0) {
		ToggleCheat(this, eCheat_IndestructableCars);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_indestructablecars") == 0) {
		SetCheatValue(this, link, eCheat_IndestructableCars);
	} else if (strcmp(cmd, "infiniteammo_toggle") == 0) {
		ToggleCheat(this, eCheat_InfiniteAmmo);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_infiniteammo") == 0) {
		SetCheatValue(this, link, eCheat_InfiniteAmmo);
	} else if (strcmp(cmd, "infinitenitro_toggle") == 0) {
		ToggleCheat(this, eCheat_InfiniteNitro);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_infinitenitro") == 0) {
		SetCheatValue(this, link, eCheat_InfiniteNitro);
	} else if (strcmp(cmd, "invincibility_toggle") == 0) {
		ToggleCheat(this, eCheat_Invincibility);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_invincibility") == 0) {
		SetCheatValue(this, link, eCheat_Invincibility);
	} else if (strcmp(cmd, "weakcopcars_toggle") == 0) {
		ToggleCheat(this, eCheat_WeakCopCars);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_weakcopcars") == 0) {
		SetCheatValue(this, link, eCheat_WeakCopCars);
	} else if (strcmp(cmd, "zerocost_toggle") == 0) {
		g_bOverRideAutoZeroCost = true;
		ToggleCheat(this, eCheat_ZeroCost);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_zerocost") == 0) {
		SetCheatValue(this, link, eCheat_ZeroCost);
	} else if (strcmp(cmd, "gangwarfare_toggle") == 0) {
		ToggleCheat(this, eCheat_FarOut);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_gangwarfare") == 0) {
		SetCheatValue(this, link, eCheat_FarOut);
	} else if (strcmp(cmd, "nightnight_toggle") == 0) {
		ToggleCheat(this, eCheat_NightNight);
		PlayMoveSample(false);
	} else if (strcmp(cmd, "val_nightnight") == 0) {
		SetCheatValue(this, link, eCheat_NightNight);
	} else if (strcmp(cmd, "shortestday_toggle") == 0) {
		ToggleCheat(this, eCheat_ShortestDay);
		PlayMoveSample(false);
		((CLifeEnvironment *)_7hamster_g_aSingletons[ESingletonType_LifeEnvironment])->SetShortestDayRate();
	} else if (strcmp(cmd, "val_shortestday") == 0) {
		SetCheatValue(this, link, eCheat_ShortestDay);
	}
}

// 0x1fe948 CProfileSettings::NextLanguage
int8 CProfileSettings::NextLanguage(int8 lang, bool bAudio) {
	// locals in the PS2 build (incl. inlined callees):
	// bool res;
	// jump table at 0x43e7e0
	static const int8 kNext[14] = {1, 2, 3, 4, 5, 6, 8, 9, 7, 10, 11, 12, 13, 0};
	bool res;
	do {
		if ((uint)(int)lang < 0xe) {
			lang = kNext[(int)lang];
		} else {
			lang = 0;
		}
		if (bAudio) {
			res = SysConfig()->IsAudioLanguageSupported((ELanguage)lang);
		} else {
			res = SysConfig()->IsTextLanguageSupported((ELanguage)lang);
		}
	} while (!res);
	return lang;
}

// 0x1fea68 CProfileSettings::PrevLanguage
int8 CProfileSettings::PrevLanguage(int8 lang, bool bAudio) {
	// locals in the PS2 build (incl. inlined callees):
	// bool res;
	// jump table at 0x43e820
	static const int8 kPrev[14] = {13, 0, 1, 2, 3, 4, 5, 8, 6, 7, 9, 10, 11, 12};
	bool res;
	do {
		if ((uint)(int)lang < 0xe) {
			lang = kPrev[(int)lang];
		} else {
			lang = 0;
		}
		if (bAudio) {
			res = SysConfig()->IsAudioLanguageSupported((ELanguage)lang);
		} else {
			res = SysConfig()->IsTextLanguageSupported((ELanguage)lang);
		}
	} while (!res);
	return lang;
}

// 0x1feb88 CProfileSettings::ValidatePlayList
void CProfileSettings::ValidatePlayList() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned short name[32];
	if (-1 < (short)(this->m_current).sMusic.iUserSoundTrack) {
		(this->m_current).sMusic.iUserSoundTrack = 0xffff;
	}
}

// 0x1fecd0 CProfileSettings::Initialise
void CProfileSettings::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CProfileSettings *pToCopy;
	// struct CProfileSettings *from;
	// struct CProfileSettings *p;
	// struct IUserCommand *from;
	NProfileSettings__SDefaultSettings__Initialise();
	{
		AssignDefault(this->m_current);
	}
	this->m_vedit.Initialise();
	this->BackupCurrentSettings();
	this->BackupCurrentVEdit();
	this->m_iProgressiveCount = 0;
	CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = (IUserCommand *)this;
	CmdProxy()->RegisterCommand(command);
}

// 0x1fed88 CProfileSettings::Release
void CProfileSettings::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CProfileSettings *pToCopy;
	// struct CProfileSettings *from;
	// struct CProfileSettings *p;
	// struct IUserCommand *from;
	CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = (IUserCommand *)this;
	CmdProxy()->UnregisterCommand(command);
}

// 0x1fedc0 CProfileSettings::GetProfileDataPointer
void *CProfileSettings::GetProfileDataPointer(uint32 &size) {
	size = 0x1960;
	return &this->m_current;
}

// 0x1fedd0 CProfileSettings::GetBackupProfileDataPointer
void *CProfileSettings::GetBackupProfileDataPointer(uint32 &size) {
	size = 0x1960;
	return &this->m_backupSettings;
}

// 0x1fede8 CProfileSettings::GetVEditDataPointer
void *CProfileSettings::GetVEditDataPointer(uint32 &size) {
	size = 0x8404;
	return &this->m_vedit;
}

// 0x1fedf8 CProfileSettings::GetBackupVEditDataPointer
void *CProfileSettings::GetBackupVEditDataPointer(uint32 &size) {
	size = 0x8404;
	return &this->m_backupVEdit;
}

// 0x1fee10 CProfileSettings::BackupCurrentSettings
void CProfileSettings::BackupCurrentSettings() {
	this->m_backupSettings = this->m_current;
}

// 0x1fee58 CProfileSettings::RestoreBackupSettings
void CProfileSettings::RestoreBackupSettings() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	KeepUnlockedCheats(this);
	this->m_current = this->m_backupSettings;
	this->ApplyCurrentSettings();
}

// 0x1fef00 CProfileSettings::ApplyCurrentVEdit
void CProfileSettings::ApplyCurrentVEdit() {
	this->BackupCurrentVEdit();
}

// 0x1fef20 CProfileSettings::BackupCurrentVEdit
void CProfileSettings::BackupCurrentVEdit() {
	this->m_backupVEdit = this->m_vedit;
}

// 0x1fefd0 CProfileSettings::RestoreBackupVEdit
void CProfileSettings::RestoreBackupVEdit() {
	this->m_vedit = this->m_backupVEdit;
	this->BackupCurrentVEdit();
}

// 0x1ff098 CProfileSettings::SetScreenOffsets
void CProfileSettings::SetScreenOffsets(int x, int y) {
	int nX = x;
	int nY = y;
	this->m_current.sDisplay.iScreenXOffset = (int16)nX;
	this->m_current.sDisplay.iScreenYOffset = (int16)nY;
	Renderer()->SetMoodPrivate((ERendererMood)2, &nX);
	Renderer()->SetMoodPrivate((ERendererMood)3, &nY);
}

// 0x1ff120 CProfileSettings::UnlockCheat
void CProfileSettings::UnlockCheat(ECheat cheat) {
	if ((uint)cheat < 0xc) {
		this->m_current.sCheats.uCheatFlags[cheat] |= 1;
	}
}

// 0x1ff148 CProfileSettings::IsCheatUnlocked
bool CProfileSettings::IsCheatUnlocked(ECheat cheat) {
	if ((uint)cheat < 0xc) {
		return (this->m_current.sCheats.uCheatFlags[cheat] & 1) != 0;
	}
	return false;
}

// 0x1ff170 CProfileSettings::EnableCheat
void CProfileSettings::EnableCheat(ECheat eCheat) {
	if ((uint)eCheat < 0xc) {
		this->m_current.sCheats.uCheatFlags[eCheat] |= 2;
	}
}

// 0x1ff198 CProfileSettings::UnlockWeapon
void CProfileSettings::UnlockWeapon(EWeapons eWeapon, bool bUnlocked) {
	// locals in the PS2 build (incl. inlined callees):
	// int index;
	// int value;
	(void)bUnlocked;
	if ((uint)eWeapon < 0x12) {
		this->m_current.sGameSettings.bfWeaponsUnlocked[(uint)eWeapon >> 5] |= 1u << ((uint)eWeapon & 0x1f);
	}
}

// 0x1ff1d0 CProfileSettings::IsWeaponUnlocked
bool CProfileSettings::IsWeaponUnlocked(EWeapons eWeapon) {
	// locals in the PS2 build (incl. inlined callees):
	// int index;
	// int value;
	if ((uint)eWeapon < 0x12) {
		if (this->IsCheatActive(eCheat_AllWeapons)) {
			return true;
		}
		return (this->m_current.sGameSettings.bfWeaponsUnlocked[(uint)eWeapon >> 5] & (1u << ((uint)eWeapon & 0x1f))) != 0;
	}
	return false;
}

// 0x1ff260 CProfileSettings::SetWeaponAmmo
void CProfileSettings::SetWeaponAmmo(EWeapons eWeapon, uint ammo) {
	if ((uint)eWeapon < 0x12) {
		this->m_current.sGameSettings.uWeaponsAmmo[eWeapon] = ammo;
	}
}

// 0x1ff280 CProfileSettings::GetWeaponAmmo
unsigned int CProfileSettings::GetWeaponAmmo(EWeapons eWeapon) {
	if ((uint)eWeapon < 0x12) {
		if (this->IsCheatActive(eCheat_InfiniteAmmo)) {
			return 999;
		}
		return this->m_current.sGameSettings.uWeaponsAmmo[eWeapon];
	}
	return 0;
}

// 0x1ff2e0 CProfileSettings::HaveCheatToken
bool CProfileSettings::HaveCheatToken(uint64 uid) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 *tokens;
	// uint8 numtokens;
	// uint8 i;
	const unsigned long long *tokens;
	uint8 numtokens;
	if (InitData()->GetEra() == 0) {
		numtokens = this->m_current.sMiniGameInfo.cheatTokensCollectedThen;
		tokens = this->m_current.sMiniGameInfo.cheatTokensThen;
	} else {
		numtokens = this->m_current.sMiniGameInfo.cheatTokensCollectedNow;
		tokens = this->m_current.sMiniGameInfo.cheatTokensNow;
	}
	for (uint8 i = 0; i < numtokens; i = (uint8)(i + 1)) {
		if (tokens[i] == uid) {
			return true;
		}
	}
	return false;
}

// 0x1ff378 CProfileSettings::GetNumOfCheatTokensCollectedNow
uint CProfileSettings::GetNumOfCheatTokensCollectedNow() {
	return (uint)this->m_current.sMiniGameInfo.cheatTokensCollectedNow;
}

// 0x1ff380 CProfileSettings::GetNumOfCheatTokensCollectedThen
uint CProfileSettings::GetNumOfCheatTokensCollectedThen() {
	return (uint)this->m_current.sMiniGameInfo.cheatTokensCollectedThen;
}

// 0x1ff388 CProfileSettings::GetLapTime
bool CProfileSettings::GetLapTime(EMiniGame eGame, struct STime &time) {
	for (uint i = 0; i < 0x74; i++) {
		if ((uint)eGame == (uint)sMiniGameLookup[i]) {
			time = this->m_current.sMiniGameInfo.lapTimes[i];
			return true;
		}
	}
	time.millisecond = 0;
	time.minute = 0;
	time.second = 0;
	return false;
}

// 0x1ff3e8 CProfileSettings::SetLapTime
void CProfileSettings::SetLapTime(EMiniGame eGame, struct STime &time) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	for (uint i = 0; i < 0x74; i++) {
		if ((uint)eGame == (uint)sMiniGameLookup[i]) {
			this->m_current.sMiniGameInfo.lapTimes[i] = time;
			return;
		}
	}
}

// 0x1ff460 CProfileSettings::GetPosition
int CProfileSettings::GetPosition(EMiniGame eGame) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 i;
	// int val;
	for (uint16 i = 0; i < 6; i = (uint16)(i + 1)) {
		if ((uint)eGame == (uint)sRaceLookup[i]) {
			uint shift = (uint)i * 2;
			int val = (int)((uint)this->m_current.sMiniGameInfo.racePositions & ((3u << shift) & 0xffff));
			return val >> shift;
		}
	}
	return 0;
}

// 0x1ff4b8 CProfileSettings::SetPosition
void CProfileSettings::SetPosition(EMiniGame eGame, int position) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 i;
	for (uint16 i = 0; i < 6; i = (uint16)(i + 1)) {
		if ((uint)eGame == (uint)sRaceLookup[i]) {
			uint shift = (uint)i * 2;
			uint mask = (3u << shift) & 0xffff;
			this->m_current.sMiniGameInfo.racePositions =
				(uint16)(((uint)this->m_current.sMiniGameInfo.racePositions & ~mask) | ((uint)position << shift));
			return;
		}
	}
}

// 0x1ff520 CProfileSettings::GetState
EMiniGameState CProfileSettings::GetState(EMiniGame eGame) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// int idx;
	// int bitshift;
	// int val;
	for (uint i = 0; i < 0x74; i++) {
		if ((uint)eGame == (uint)sMiniGameLookup[i]) {
			uint bitshift = (i & 3) * 2;
			int val = (int)((uint)this->m_current.sMiniGameInfo.perfectTimes[i >> 2] & ((3u << bitshift) & 0xff));
			return (EMiniGameState)(val >> bitshift);
		}
	}
	return eMiniGameState_NotFound;
}

// 0x1ff588 CProfileSettings::SetState
void CProfileSettings::SetState(EMiniGame eGame, EMiniGameState eState) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// int idx;
	// int bitshift;
	for (uint i = 0; i < 0x74; i++) {
		if ((uint)eGame == (uint)sMiniGameLookup[i]) {
			unsigned char *p = &this->m_current.sMiniGameInfo.perfectTimes[i >> 2];
			uint bitshift = (i & 3) * 2;
			*p = (unsigned char)((((uint)eState & 0xff) << bitshift) | ((uint)*p & ~(3u << bitshift)));
			return;
		}
	}
}

// 0x1ff610 CProfileSettings::SetCheatDefaults
void CProfileSettings::SetCheatDefaults() {
	AssignDefault(this->m_current.sCheats);
}

// 0x1ff658 CProfileSettings::SetGameDefaults
void CProfileSettings::SetGameDefaults() {
	{
		AssignDefault(this->m_current.sGameSettings);
	}
	{
		AssignDefault(this->m_current.sMiniGameInfo);
	}
	for (int i = 0; i < 128; i++) {
		SVehicle &veh = this->m_vedit.sGarage.vehicles[i];
		veh.version = 2;
		veh.make_ID = 0xc9;
		veh.felony = 0.0f;
		veh.mod_state.Reset();
	}
}

// 0x1ff7f0 CProfileSettings::AdjustInt8AsPercentage
void CProfileSettings::AdjustInt8AsPercentage(int8 &value, int8 adjust) {
	int sum = (int)(int8)((int)adjust + (int)(unsigned char)value);
	value = (int8)sum;
	if (sum < 0) {
		value = 0;
		return;
	}
	if (100 < sum) {
		value = 100;
	}
}

// 0x1ff830 CProfileSettings::NextDisplayAspect
int8 CProfileSettings::NextDisplayAspect(int8 aspect) {
	do {
		if (aspect == 1) {
			aspect = 2;
		} else if (aspect < 2) {
			if (aspect == 0) {
				aspect = 1;
			}
		} else if (aspect == 2) {
			aspect = 0;
		}
	} while (!SysConfig()->QueryDisplayAspect((EDisplayAspect)aspect));
	return aspect;
}

// 0x1ff8d8 CProfileSettings::PrevDisplayAspect
int8 CProfileSettings::PrevDisplayAspect(int8 aspect) {
	do {
		if (aspect == 1) {
			aspect = 0;
		} else if (aspect < 2) {
			if (aspect == 0) {
				aspect = 2;
			}
		} else if (aspect == 2) {
			aspect = 1;
		}
	} while (!SysConfig()->QueryDisplayAspect((EDisplayAspect)aspect));
	return aspect;
}

// 0x1ff980 CProfileSettings::SetMoney
void CProfileSettings::SetMoney(int32 money) {
	this->m_current.sGameSettings.iMoney = money;
	if (0xf423e < money) {
		this->m_current.sGameSettings.iMoney = 999999;
	}
}
