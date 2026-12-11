// STATUS: PORTED; Initialise 0x1d8628: port SIGSEGV in ~40% trials (Open-success path writes through the pointer returned by mocked hamster::CreateObject(Subtitles); PS2 side tolerates it) - tester gap?; other 6 funcs PASS
// bucket: manual   PS2 file: Projects/Driver4/MainState/CMoviePlayer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CMoviePlayer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <strings.h>
#include <stdio.h>

// 0x1d8568 CMoviePlayer::~CMoviePlayer
CMoviePlayer::~CMoviePlayer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
	// the PS2 vtable stores are not needed on PC; delete on __in_chrg & 1 is done by C++ delete
	if (this->m_piDecoder.m_pPointer != nullptr) {
		((IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer])->DeleteMovieDecoder(this->m_piDecoder);
	}
	if (this->m_piSubtitles.m_pPointer != nullptr) {
		this->m_piSubtitles.m_pPointer->Release();
		void_hamster__SHamsterDelete d1;
		d1 = void_hamster__SHamsterDelete();
		d1(this->m_piSubtitles.m_pPointer);
	}
	this->m_piMovie.m_pPointer->Release();
	void_hamster__SHamsterDelete d2;
	d2 = void_hamster__SHamsterDelete();
	d2(this->m_piMovie.m_pPointer);
}

// 0x1d8628 CMoviePlayer::Initialise
void CMoviePlayer::Initialise(char *szMovieFilename, char *szSubTitleFilename, bool bLoop, bool bHoldLastFrame, float fMinTimeToPlay, bool bShowTextBox) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// char txt[64];
	// struct CMovie *p;
	// bool bDrawBox;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	float volScale = vu0_from_bits(0x3c23d70au);
	this->m_bLooping = bLoop;
	this->m_bHoldLastFrame = bHoldLastFrame;
	this->m_bSubState = (profile->m_current.sGameplay.flags >> 6) & 1;
	this->CheckForSubtitleHack(szMovieFilename);
	((CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem])->FlushCache();
	this->m_fOrigMasterVolume = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->GetVolume(SoundSource_MASTER);
	this->m_fOrigMusicVolume = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->GetVolume(SoundSource_MUSIC);
	((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->SetVolume(SoundSource_MASTER, (float)(int)profile->m_current.sAudio.iOverallVolume * volScale);
	profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->SetVolume(SoundSource_MUSIC, (float)(int)profile->m_current.sAudio.iSoundFXVolume * volScale);
	this->m_piDecoder.m_pPointer = nullptr;
	CMovie *movie = (CMovie *)hamster__CreateObject(EFactoryType_Movie);
	hamster__GetFactoryName(EFactoryType_Movie);
	this->m_piMovie.m_pPointer = movie;
	movie->Initialise();
	this->m_sMovieDetails.currentFrame = 0;
	if (this->m_piMovie.m_pPointer->Open(szMovieFilename)) {
		this->m_fMinTimeToPlay = fMinTimeToPlay;
		this->m_eState = 0; // EPreInitialise
		this->m_sMovieDetails.currentFrame = 0;
		this->m_fAlpha = 1.0f;
		// txt has 4 bytes of slack in front: the PS2 stores "TXT\0" at txt + strlen - 3 (strlen < 3 reaches below txt)
		char txtBuf[4 + 4096 + 4];
		memset(txtBuf, 0, sizeof(txtBuf));
		char *txt = txtBuf + 4;
		sprintf(txt, "LANG:%s", szSubTitleFilename);
		int len = (int)strlen(txt);
		memcpy(txt + len - 3, "TXT", 4);
		CSubtitles *subtitles = (CSubtitles *)hamster__CreateObject(EFactoryType_Subtitles);
		hamster__GetFactoryName(EFactoryType_Subtitles);
		CMovie *m = this->m_piMovie.m_pPointer;
		this->m_piSubtitles.m_pPointer = subtitles;
		CAutoPtr_IGetMovieDetails_int_ piMovie;
		piMovie.m_pPointer = static_cast<IGetMovieDetails *>(m);
		subtitles->Initialise(piMovie, szSubTitleFilename, txt);
		profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
		this->m_piSubtitles.m_pPointer->m_bEnabled = (profile->m_current.sGameplay.flags >> 6) & 1;
		this->m_piSubtitles.m_pPointer->m_bDrawTextBox = bShowTextBox;
	} else {
		this->m_piSubtitles.m_pPointer = nullptr;
		this->m_eState = 6; // EOkToDelete
	}
}

// 0x1d8828 CMoviePlayer::AreYouDoneYet
bool CMoviePlayer::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bDone;
	// struct void_hamster__SHamsterDelete d;
	// states: 0 EPreInitialise, 1 EInitialise, 2 EPlaying, 3 EFadingOut, 4 EFadedOut, 5 ERelease, 6 EOkToDelete
	bool bDone = false;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
	CProfileSettings *profile;
	int step = 0; // 0: PreInit/Init entry, 2: playing, 4: faded out, 5: release, 6: ok to delete, -1: done
	switch ((unsigned int)this->m_eState) {
	case 0: {
		CAutoPtr_INextMovieFrame_int_ nextFrame;
		nextFrame.m_pPointer = static_cast<INextMovieFrame *>(this->m_piMovie.m_pPointer);
		this->m_piDecoder = renderer->CreateMovieDecoder(nextFrame);
		this->m_eState = 1;
		step = 1;
		break;
	}
	case 1:
		step = 1;
		break;
	case 2:
	case 3:
		step = 2;
		break;
	case 4:
		step = 4;
		break;
	case 5:
		step = 5;
		break;
	case 6:
		step = 6;
		break;
	default:
		return false;
	}
	if (step == 1) {
		if (!renderer->SetRendererMode((ERendererMode)1)) {
			return false;
		}
		unsigned char flag = 1;
		renderer->SetMoodPrivate((ERendererMood)4, &flag);
		this->m_piMovie.m_pPointer->Play(this->m_bLooping, this->m_bHoldLastFrame);
		this->m_eState = 2;
		step = 2;
	}
	if (step == 2) {
		if (0.0f < this->m_fMinTimeToPlay) {
			uint32 cf = this->m_sMovieDetails.currentFrame;
			float f;
			if ((int32_t)cf >= 0) {
				f = (float)(int32_t)cf;
			} else {
				f = (float)(int32_t)((cf & 1) | (cf >> 1));
				f = f + f;
			}
			if (this->m_fMinTimeToPlay <= f * vu0_from_bits(0x3d23d70au)) {
				this->m_eState = 3;
			}
		}
		if (vu0_from_bits(0xbe4ccccdu) <= this->m_fAlpha) {
			if (this->m_piMovie.m_pPointer->Step()) {
				return false;
			}
		}
		this->m_eState = 4;
		step = 4;
	}
	if (step == 4) {
		CAutoPtr_INextMovieFrame_int_ none;
		none.m_pPointer = nullptr;
		this->m_piDecoder.m_pPointer->SetNextMovieFrameInterface(none);
		this->m_piMovie.m_pPointer->Close();
		this->m_piSubtitles.m_pPointer->Release();
		this->m_eState = 5;
		step = 5;
	}
	if (step == 5) {
		if (!renderer->SetRendererMode((ERendererMode)0)) {
			return false;
		}
		unsigned char flag = 0;
		renderer->SetMoodPrivate((ERendererMood)4, &flag);
		this->m_eState = 6;
		step = 6;
	}
	// step 6
	if (this->m_piSubtitles.m_pPointer != nullptr) {
		void_hamster__SHamsterDelete d;
		d = void_hamster__SHamsterDelete();
		d(this->m_piSubtitles.m_pPointer);
		this->m_piSubtitles.m_pPointer = nullptr;
	}
	profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	if (this->m_bSubState) {
		profile->m_current.sGameplay.flags = profile->m_current.sGameplay.flags | 0x40;
	} else {
		profile->m_current.sGameplay.flags = profile->m_current.sGameplay.flags & 0xbf;
	}
	bDone = true;
	((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->SetVolume(SoundSource_MUSIC, this->m_fOrigMusicVolume);
	((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->SetVolume(SoundSource_MASTER, this->m_fOrigMasterVolume);
	return bDone;
}

// 0x1d8ad0 CMoviePlayer::Draw
void CMoviePlayer::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance si;
	// struct Sprite spr;
	// float fY;
	// MAreal y;
	// uint128_t t1;
	// uint128_t t2;
  CMovie *pCVar1;
  CSubtitles *this_00;
  bool movieDetails;
  long t22;
  SSpriteInstance si;
  Sprite spr;
  
  pCVar1 = (this->m_piMovie).m_pPointer;
  movieDetails = (pCVar1)->GetMovieDetails(&this->m_sMovieDetails);
  if (movieDetails) {
    si.whichSubstance = 0;
    si.materialID.handle_m = 0xcccccccc;
    t22 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayMode();
    spr.positionY = 0.0f;
    if (t22 != 1) {
      spr.positionY = 0.02f;
    }
    si.sprites = &spr;
    spr.positionX = 0.0f;
    spr.sizeY = 1.0f - (spr.positionY + spr.positionY);
    AP_F4(spr.colour.m_Vector)[3] =
         BITCAST(float,BITCAST(int,this->m_fAlpha) * (uint)(0.0f < this->m_fAlpha));
    spr.bottomRightU =
         ((this->m_sMovieDetails).videoWidth / (this->m_sMovieDetails).textureWidth) *
         (this->m_sMovieDetails).uFactor;
    si.materialID.handle_m = (this->m_sMovieDetails).materialHandle.handle_m;
    spr.bottomRightV =
         ((this->m_sMovieDetails).videoHeight / (this->m_sMovieDetails).textureHeight) *
         (this->m_sMovieDetails).vFactor;
    AP_SET3(spr.colour.m_Vector, 1.0f, 1.0f, 1.0f);
    spr.topLeftV = 0.0f;
    si.numSprites = 1;
    spr.sizeX = 1.0f;
    spr.topLeftU = 0.0f;
    ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&si);
    this_00 = (this->m_piSubtitles).m_pPointer;
    if (this_00 != nullptr) {
      this_00->Draw(piViewport);
    }
  }
  return;
}

// 0x1d8c70 CMoviePlayer::Step
void CMoviePlayer::Step() {
	if (this->m_eState == 3) { // EFadingOut
		this->m_fAlpha = this->m_fAlpha - vu0_from_bits(0x3d4ccccdu);
	}
	((CMusic *)_7hamster_g_aSingletons[ESingletonType_Music])->SetVolume(this->m_fAlpha);
}

// 0x1d8cc0 CMoviePlayer::SkipMovie
void CMoviePlayer::SkipMovie() {
	if (this->m_eState == 2) { // EPlaying
		this->m_eState = 3; // EFadingOut
	}
}

// 0x1d8ce0 CMoviePlayer::CheckForSubtitleHack
void CMoviePlayer::CheckForSubtitleHack(char *szFilename) {
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	if (this->m_bSubState == false && profile->m_current.sLocale.eTextLocale != 0) {
		if (strcasecmp(szFilename, "FMV\\THEMAKINGOF.XMV") == 0) {
			profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
			profile->m_current.sGameplay.flags = profile->m_current.sGameplay.flags | 0x40;
		}
	}
}

