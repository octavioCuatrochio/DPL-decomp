// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Overlays/CGameOverlay.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/CGameOverlay.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>
#include <new>

// float from its exact PS2 bit pattern
static inline float bits_f(uint32_t u) {
	float f;
	memcpy(&f, &u, sizeof(f));
	return f;
}

// 0x1ef1c8 CGameOverlay::Initialise
void CGameOverlay::Initialise(struct COverlays *pcOverlays) {
	// locals in the PS2 build (incl. inlined callees):
	// int saveicons[2];
	// int health[6];
	// int ammo[5];
	// int clip[5];
	// int guns[8];
	// int nitro[6];
	// int lamps[5];
	// int odom[5];
	// int timer1[5];
	// int timer2[5];
	// int timer3[5];
	// int pager[1];
	// int bar1[2];
	// int bar2[2];
	// int bar3[2];
	// int felony[4];
	// int nitro1[6];
	// int nitro2[10];
	// int speed1[5];
	// int speed2[14];
	// fixed float constants used by the PS2 code (exact bit patterns)
	static const char kFile[] = "z:/Projects/Driver4/Overlays/CGameOverlay.cpp";
	const float k200 = bits_f(0x43480001u);   // 200.00002
	const float k99 = bits_f(0x42c60001u);    // 99.00001
	const float k59 = bits_f(0x426c0003u);    // 59.00001
	const float k149 = bits_f(0x43150001u);   // 149.00002
	const float kInc = bits_f(0x42306666u);   // 44.1
	const float kDec = bits_f(0x3f051eb8u);   // 0.52
	const float kOdoFactor = bits_f(0x3bcb9c65u); // 0.006213712 (m -> miles)
	const float kOdoMax = bits_f(0x4cbebc20u);    // 1e8

	this->m_eWeaponType = eWeapon_Invalid;
	this->m_bInitialised = true;
	this->m_pcOverlays = pcOverlays;
	this->m_iWeaponDelay = 0;
	this->m_bNightLightsOn = false;
	this->m_bOverrideAutoSaveStatus = false;
	this->m_bOverrideSpeedoStatus = false;
	this->m_bOverrideMinimapStatus = false;
	this->m_bDrawDisc = false;
	this->m_fWeaponAlpha = 0.0f;
	this->m_fSpeedoAlpha = 0.0f;
	this->m_fMapAlpha = 0.0f;
	this->m_fFlashValue = 0.0f;
	this->m_iLoadBalance = 0;

	int saveicons[2] = { 0x54, 0x64 };
	EOverlayGroup weaponGroup, timerGroup, speedoGroup, minimapGroup, laptimeGroup, raceposGroup;

	if (((IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->GetEra() == 0) {
		int health[6] = { -1, -1, 0x81, 0x82, 0x83, 0x0e };
		int ammo[5] = { -1, 0x7d, 0x7e, 0x7f, 0x80 };
		int clip[5] = { -1, -1, -1, 0x7b, 0x7c };
		int guns[8] = { 0, 1, 2, 3, 4, 5, 0x55, -1 };
		int nitro[6] = { -1, -1, 0x75, 0x76, 0x77, 0x79 };
		int lamps[5] = { 0x68, 0x69, 0x6a, -1, -1 };
		int odom[5] = { 0x70, 0x71, 0x72, 0x73, 0x74 };
		int timer1[5] = { -1, -1, -1, 6, 7 };
		int timer2[5] = { -1, -1, -1, 8, 9 };
		int timer3[5] = { -1, -1, -1, 0x0a, 0x0b };
		int pager[1] = { 0x62 };
		int bar1[2] = { 0x5f, 0x5b };
		int bar2[2] = { 0x60, 0x5c };
		int bar3[2] = { 0x61, 0x5d };
		int felony[4] = { -1, -1, 0x90, -1 };
		void *p;

		p = operator_new(sizeof(HealthOverlay), (char *)kFile, 0x84);
		this->m_pcHealth = new (p) HealthOverlay(pcOverlays, health, 1.0f, k200, true, kInc, kDec);
		p = operator_new(sizeof(FloatArray), (char *)kFile, 0x85);
		this->m_pcAmmo = new (p) FloatArray(pcOverlays, ammo, 1.0f, 9999.0f, kInc, kDec, false);
		p = operator_new(sizeof(FloatArray), (char *)kFile, 0x86);
		this->m_pcClip = new (p) FloatArray(pcOverlays, clip, 1.0f, k99, kInc, kDec, false);
		p = operator_new(sizeof(GunOverlay), (char *)kFile, 0x87);
		this->m_pcGuns = new (p) GunOverlay(pcOverlays, guns);
		p = operator_new(sizeof(NitroOverlay), (char *)kFile, 0x88);
		this->m_pcNitro = new (p) NitroOverlay(pcOverlays, nitro, 1.0f, nullptr, 0, 0.0f, k200, true);
		p = operator_new(sizeof(SlideTexture), (char *)kFile, 0x89);
		this->m_pcSpeed = new (p) SlideTexture(pcOverlays, 0xd, k149);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0x8a);
		this->m_pcTimerMin = new (p) IntegerArray(pcOverlays, timer1, 1.0f, k99);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0x8b);
		this->m_pcTimerSec = new (p) IntegerArray(pcOverlays, timer2, 1.0f, k59);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0x8c);
		this->m_pcTimerMil = new (p) IntegerArray(pcOverlays, timer3, 1.0f, k99);
		p = operator_new(sizeof(RaceLamps), (char *)kFile, 0x8d);
		this->m_pcRaceLamps = new (p) RaceLamps(pcOverlays, lamps, 0x11);
		p = operator_new(sizeof(FelonyOverlays), (char *)kFile, 0x8e);
		this->m_pcFelony = new (p) FelonyOverlays(pcOverlays, felony, ESlide_BottomToTop, ESlide_BottomToTop);
		p = operator_new(sizeof(FloatArray), (char *)kFile, 0x8f);
		this->m_pcOdometer = new (p) FloatArray(pcOverlays, odom, kOdoFactor, kOdoMax, 100.0f, 100.0f, false);
		this->m_cMissionBars[0].Initialise(pcOverlays, bar1, 0xc);
		this->m_cMissionBars[1].Initialise(pcOverlays, bar2, 0xd);
		this->m_cMissionBars[2].Initialise(pcOverlays, bar3, 0xe);
		this->m_cPagerIcon.Initialise(pcOverlays, pager);
		weaponGroup = GROUPID_GUNSANDAMMO;
		timerGroup = GROUPID_TIMER;
		speedoGroup = GROUPID_78SPEEDO;
		minimapGroup = GROUPID_MINIMAP;
		laptimeGroup = GROUPID_LAPTIMES;
		raceposGroup = GROUPID_RACEPOSITION;
	}
	else {
		int health[6] = { -1, -1, 0x14, 0x15, 0x16, 0x88 };
		int ammo[5] = { -1, 0x19, 0x1a, 0x1b, 0x1c };
		int clip[5] = { -1, -1, -1, 0x17, 0x18 };
		int guns[8] = { 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x66, 0x67 };
		int nitro[6] = { -1, -1, 0x48, 0x4c, 0x4d, -1 };
		int nitro2[10] = { 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26 };
		int speed1[5] = { -1, -1, 0x41, 0x43, 0x44 };
		int speed2[14] = { 0x27, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a };
		int lamps[5] = { 0x6b, 0x6c, 0x6d, 0x6e, 0x6f };
		int odom[5] = { 0x4e, 0x4f, 0x50, 0x51, 0x52 };
		int timer1[5] = { -1, -1, -1, 0x58, 0x59 };
		int timer2[5] = { -1, -1, -1, 0x5a, 0x84 };
		int timer3[5] = { -1, -1, -1, 0x85, 0x86 };
		int pager[1] = { 0x63 };
		int bar1[2] = { 0x8c, 0x5b };
		int bar2[2] = { 0x8d, 0x5c };
		int bar3[2] = { 0x8e, 0x5d };
		int felony[4] = { -1, -1, 0x91, -1 };
		void *p;

		p = operator_new(sizeof(HealthOverlay), (char *)kFile, 0xb2);
		this->m_pcHealth = new (p) HealthOverlay(pcOverlays, health, 1.0f, k200, false, 0.0f, 0.0f);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0xb3);
		this->m_pcAmmo = new (p) IntegerArray(pcOverlays, ammo, 1.0f, 9999.0f);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0xb4);
		this->m_pcClip = new (p) IntegerArray(pcOverlays, clip, 1.0f, k99);
		p = operator_new(sizeof(GunOverlay), (char *)kFile, 0xb5);
		this->m_pcGuns = new (p) GunOverlay(pcOverlays, guns);
		p = operator_new(sizeof(NitroOverlay), (char *)kFile, 0xb6);
		this->m_pcNitro = new (p) NitroOverlay(pcOverlays, nitro, 1.0f, nitro2, 10, 10.0f, k200, false);
		p = operator_new(sizeof(SpeedOverlay), (char *)kFile, 0xb7);
		this->m_pcSpeed = new (p) SpeedOverlay(pcOverlays, speed1, 1.0f, speed2, 0xe, 10.0f, k149);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0xb8);
		this->m_pcTimerMin = new (p) IntegerArray(pcOverlays, timer1, 1.0f, k99);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0xb9);
		this->m_pcTimerSec = new (p) IntegerArray(pcOverlays, timer2, 1.0f, k59);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0xba);
		this->m_pcTimerMil = new (p) IntegerArray(pcOverlays, timer3, 1.0f, k99);
		p = operator_new(sizeof(RaceLamps), (char *)kFile, 0xbb);
		this->m_pcRaceLamps = new (p) RaceLamps(pcOverlays, lamps, 0x12);
		p = operator_new(sizeof(FelonyOverlays), (char *)kFile, 0xbc);
		this->m_pcFelony = new (p) FelonyOverlays(pcOverlays, felony, ESlide_RightToLeft, ESlide_BottomToTop);
		p = operator_new(sizeof(IntegerArray), (char *)kFile, 0xbd);
		this->m_pcOdometer = new (p) IntegerArray(pcOverlays, odom, kOdoFactor, kOdoMax);
		this->m_cMissionBars[0].Initialise(pcOverlays, bar1, 5);
		this->m_cMissionBars[1].Initialise(pcOverlays, bar2, 0x14);
		this->m_cMissionBars[2].Initialise(pcOverlays, bar3, 0x15);
		this->m_cPagerIcon.Initialise(pcOverlays, pager);
		weaponGroup = GROUPID_GUNSAMMO2006;
		timerGroup = GROUPID_06TIMER;
		speedoGroup = GROUPID_2006SPEEDO;
		minimapGroup = GROUPID_MINIMAP2006;
		laptimeGroup = GROUPID_06LAPTIMES;
		raceposGroup = GROUPID_06RACEPOSITION;
	}
	this->m_weaponGroupID = weaponGroup;
	this->m_timerGroupID = timerGroup;
	this->m_speedoGroupID = speedoGroup;
	this->m_minimapGroupID = minimapGroup;
	this->m_laptimeGroupID = laptimeGroup;
	this->m_raceposGroupID = raceposGroup;
	this->m_cAutoSaveIcon.Initialise(pcOverlays, saveicons);
	this->m_cDistance.Initialise(pcOverlays, OVERLAYID_DISTANCE);
	this->m_fMapZoom.decStep = bits_f(0x3d23d70au);  // 0.04
	this->m_fMapZoom.minVal = 1.0f;
	this->m_fMapZoom.maxVal = 2.25f;
	this->m_fMapZoom.target = 1.0f;
	this->m_fMapZoom.value = 1.0f;
	this->m_fMapZoom.incStep = bits_f(0x3d23d70au);
	this->DisableOverlayElement(OVERLAYID_CROSSHAIR);
	this->DisableOverlayElement(OVERLAYID_COMPACT_DISC);
	this->DisableOverlayGroup(this->m_weaponGroupID);
	this->DisableOverlayGroup(this->m_timerGroupID);
	this->DisableOverlayGroup(this->m_speedoGroupID);
	this->DisableOverlayGroup(this->m_laptimeGroupID);
	this->DisableOverlayGroup(this->m_raceposGroupID);
	if (this->m_pcOdometer != nullptr) {
		this->m_pcOdometer->Initialise(((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->m_current.sGameSettings.fOdometer);
	}
	this->m_pDiscIcon = this->m_pcOverlays->GetOverlay(OVERLAYID_COMPACT_DISC, -1);
}

// 0x1f0098 CGameOverlay::Release
void CGameOverlay::Release() {
  IntegerArray *pIVar1;
  NumberArray *pNVar2;
  
  if (this->m_bInitialised != false) {
    this->m_bInitialised = false;
    ((CBarFiller *)(this->m_cMissionBars))->Release();
    ((CBarFiller *)(this->m_cMissionBars + 1))->Release();
    ((CBarFiller *)(this->m_cMissionBars + 2))->Release();
    ((CDistanceOverlay *)(&this->m_cDistance))->Release();
    pIVar1 = this->m_pcTimerMin;
    if (pIVar1 != nullptr) {
      delete (pIVar1);
    }
    pIVar1 = this->m_pcTimerSec;
    this->m_pcTimerMin = nullptr;
    if (pIVar1 != nullptr) {
      delete (pIVar1);
    }
    pIVar1 = this->m_pcTimerMil;
    this->m_pcTimerSec = nullptr;
    if (pIVar1 != nullptr) {
      delete (pIVar1);
    }
    this->m_pcTimerMil = nullptr;
    if (this->m_pcFelony != nullptr) {
      delete ((FelonyOverlays *)(this->m_pcFelony));
    }
    this->m_pcFelony = nullptr;
    __builtin_delete(this->m_pcGuns);
    pNVar2 = this->m_pcClip;
    this->m_pcGuns = nullptr;
    if (pNVar2 != nullptr) {
      delete (pNVar2);
    }
    pNVar2 = this->m_pcAmmo;
    this->m_pcClip = nullptr;
    if (pNVar2 != nullptr) {
      delete (pNVar2);
    }
    pNVar2 = this->m_pcSpeed;
    this->m_pcAmmo = nullptr;
    if (pNVar2 != nullptr) {
      delete (pNVar2);
    }
    this->m_pcSpeed = nullptr;
    if (this->m_pcNitro != nullptr) {
      delete ((NitroOverlay *)(this->m_pcNitro));
    }
    this->m_pcNitro = nullptr;
    if (this->m_pcHealth != nullptr) {
      delete ((HealthOverlay *)(this->m_pcHealth));
    }
    this->m_pcHealth = nullptr;
    __builtin_delete(this->m_pcRaceLamps);
    pNVar2 = this->m_pcOdometer;
    this->m_pcRaceLamps = nullptr;
    if (pNVar2 != nullptr) {
      delete (pNVar2);
    }
    this->m_pcOdometer = nullptr;
  }
  return;
}

// 0x1f0238 CGameOverlay::Reset
void CGameOverlay::Reset() {
  float fVar1;
  
  this->DisableOverlayElement(OVERLAYID_CROSSHAIR);
  this->DisableOverlayElement(OVERLAYID_COMPACT_DISC);
  this->DisableOverlayGroup(this->m_weaponGroupID);
  this->DisableOverlayGroup(this->m_timerGroupID);
  this->DisableOverlayGroup(this->m_speedoGroupID);
  this->DisableOverlayGroup(this->m_laptimeGroupID);
  this->DisableOverlayGroup(this->m_raceposGroupID);
  fVar1 = (this->m_fMapZoom).minVal;
  this->m_eWeaponType = eWeapon_Invalid;
  this->m_iWeaponDelay = 0;
  this->m_bNightLightsOn = false;
  this->m_bOverrideAutoSaveStatus = false;
  this->m_bOverrideSpeedoStatus = false;
  this->m_bOverrideMinimapStatus = false;
  this->m_fWeaponAlpha = 0.0f;
  this->m_fSpeedoAlpha = 0.0f;
  this->m_fMapAlpha = 0.0f;
  this->m_fFlashValue = 0.0f;
  if ((1.0f < fVar1) || (fVar1 = (this->m_fMapZoom).maxVal, fVar1 < 1.0f)) {
    (this->m_fMapZoom).target = fVar1;
  }
  else {
    (this->m_fMapZoom).target = 1.0f;
  }
  (this->m_fMapZoom).value = (this->m_fMapZoom).target;
  ((PagerIcon *)(&this->m_cPagerIcon))->Deactivate();
  ((AutoSaveIcon *)(&this->m_cAutoSaveIcon))->Override(false, false);
  return;
}

// 0x1f0320 CGameOverlay::Step
void CGameOverlay::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// int iMins;
	// int iSecs;
	// int iMils;
	this->m_iLoadBalance = (int)((uint32)this->m_iLoadBalance + 1u);
	uint32 phase = (uint32)this->m_iLoadBalance & 3u;
	if (phase == 1) {
		CAutoPtr_IPlayer_int_ piPlayer;
		piPlayer.m_pPointer = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
		this->SetPlayerData(piPlayer);
	}
	else if (phase == 0) {
		CCountdownClock *pClock = (CCountdownClock *)_7hamster_g_aSingletons[ESingletonType_CountdownClock];
		if (!pClock->IsEnabled()) {
			return;
		}
		CGameTime *pTime = (CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time];
		const float kFrame = bits_f(0x3c088889u); // 1/120
		float gameTime = (float)pTime->m_nGameFrame * kFrame + pTime->m_fStepFraction * kFrame;
		float t = fabsf(((CCountdownClock *)_7hamster_g_aSingletons[ESingletonType_CountdownClock])->GetTime(gameTime));
		const float kMaxTime = bits_f(0x45bb7fecu); // 5999.99
		t = (t < kMaxTime) ? t : kMaxTime;         // min.s
		int iMins = (int)(t * bits_f(0x3c888889u)); // 1/60
		int iSecs = (int)(t - (float)(int)((uint32)iMins * 60u));
		float fl = floorf(t);
		int iMils = (int)((t - fl) * 100.0f);
		if (this->m_pcTimerMin != nullptr) {
			this->m_pcTimerMin->SetValue((float)iMins);
			this->m_pcTimerMin->Update();
		}
		if (this->m_pcTimerSec != nullptr) {
			this->m_pcTimerSec->SetValue((float)iSecs);
			this->m_pcTimerSec->Update();
		}
		if (this->m_pcTimerMil != nullptr) {
			this->m_pcTimerMil->SetValue((float)iMils);
			this->m_pcTimerMil->Update();
		}
	}
	else if (phase == 2) {
		if (this->m_pcHealth != nullptr) {
			this->m_pcHealth->Update();
		}
		if (this->m_pcNitro != nullptr) {
			this->m_pcNitro->Update();
		}
		if (this->m_pcSpeed != nullptr) {
			this->m_pcSpeed->Update();
		}
		if (this->m_pcAmmo != nullptr) {
			this->m_pcAmmo->Update();
		}
		if (this->m_pcClip != nullptr) {
			this->m_pcClip->Update();
		}
		if (this->m_pcGuns != nullptr) {
			this->m_pcGuns->Update();
		}
		if (this->m_pcFelony != nullptr) {
			this->m_pcFelony->Update();
		}
		if (this->m_pcOdometer != nullptr) {
			this->m_pcOdometer->Update();
			CProfileSettings *pProfile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
			pProfile->m_current.sGameSettings.fOdometer = this->m_pcOdometer->GetValue();
		}
	}
	else {
		this->m_cMissionBars[0].Update();
		this->m_cMissionBars[1].Update();
		this->m_cMissionBars[2].Update();
		this->m_cDistance.Update();
		this->m_cPagerIcon.Update();
	}
}

// 0x1f0678 CGameOverlay::UpdateDraw
void CGameOverlay::UpdateDraw(struct CAutoPtr_IViewport_Draw_int_ piViewport, bool bPaused) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
  char cVar1;
  float x;
  
  x = this->m_fFlashValue + 0.1f;
  this->m_fFlashValue = x;
  if (1.0f < x) {
    this->m_fFlashValue = x - 2.0f;
  }
  ((COverlays *)(this->m_pcOverlays))->SetGroupAlpha(this->m_weaponGroupID, this->m_fWeaponAlpha);
  ((COverlays *)(this->m_pcOverlays))->EnableGroup(this->m_weaponGroupID, 0.0f < this->m_fWeaponAlpha);
  if (this->m_bOverrideSpeedoStatus == false) {
    ((COverlays *)(this->m_pcOverlays))->SetGroupAlpha(this->m_speedoGroupID, this->m_fSpeedoAlpha);
    ((COverlays *)(this->m_pcOverlays))->EnableGroup(this->m_speedoGroupID, 0.0f < this->m_fSpeedoAlpha);
    cVar1 = this->m_bOverrideMinimapStatus;
  }
  else {
    ((COverlays *)(this->m_pcOverlays))->SetGroupAlpha(this->m_speedoGroupID, ABS(this->m_fFlashValue));
    ((COverlays *)(this->m_pcOverlays))->EnableGroup(this->m_speedoGroupID, true);
    cVar1 = this->m_bOverrideMinimapStatus;
  }
  if (cVar1 == '\0') {
    ((COverlays *)(this->m_pcOverlays))->SetGroupAlpha(this->m_minimapGroupID, 1.0f);
    ((COverlays *)(this->m_pcOverlays))->EnableGroup(this->m_minimapGroupID, true);
  }
  else {
    ((COverlays *)(this->m_pcOverlays))->SetGroupAlpha(this->m_minimapGroupID, ABS(this->m_fFlashValue));
    ((COverlays *)(this->m_pcOverlays))->EnableGroup(this->m_minimapGroupID, true);
  }
  if (((!bPaused) && (this->m_pDiscIcon != nullptr)) && (this->m_bDrawDisc != false) ) {
    // sprite colour alpha (buffer word 3)
    float alpha = fabsf(this->m_fFlashValue);
    memcpy(&this->m_pDiscIcon->buffer[3 * sizeof(float)], &alpha, sizeof(float));
    ((COverlays *)(this->m_pcOverlays))->DrawOverlay(piViewport, this->m_pDiscIcon);
  }
  ((PagerIcon *)(&this->m_cPagerIcon))->UpdateDraw();
  ((AutoSaveIcon *)(&this->m_cAutoSaveIcon))->UpdateDraw(piViewport, bPaused);
  return;
}

// 0x1f0838 CGameOverlay::SetPlayerData
void CGameOverlay::SetPlayerData(struct CAutoPtr_IPlayer_int_ piPlayer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ piChar;
	// struct SMapItem camera;
	// struct SMapItem player;
	// struct CAutoPtr_IVehicle_int_ piVehi;
	// EWeapons eType;
	// float fAmmo;
	// float health;
	// bool bNitro;
	// float fNitro;
	// float fSpeed;
	// float fZoom;
	// struct sQueryNitroState msg;
	// struct sCustomCar *pData;
	// MAreal result;
	// float t;
	// struct GameCamera *pCam;
	// struct MAm4 cammat;
	CGameOverlayManager *pManager = (CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager];
	// the manager's overhead-map pointer is used directly as a COverheadMap on the PS2
	COverheadMap *pMap = reinterpret_cast<COverheadMap *>(pManager->m_piOHMap.m_pPointer);
	IPlayer *pPlayer = piPlayer.m_pPointer;

	if (pPlayer != nullptr) {
		CCharacter *pChar = pPlayer->GetCharacter().m_pPointer;
		SMapItem camera;
		SMapItem player;
		memset(&camera, 0, sizeof(camera));
		memset(&player, 0, sizeof(player));
		camera.type = EMapItem_Uninitialised;
		camera.utfDescription = nullptr;
		player.utfDescription = nullptr;
		player.type = EMapItem_Player;
		player.orientation = pPlayer->GetHeading();
		MAv4 pos = pPlayer->GetPosition();
		memcpy(&camera.position, &pos, sizeof(MAv4));
		camera.type = EMapItem_Camera;
		camera.orientation = player.orientation;
		memcpy(&player.position, &pos, sizeof(MAv4));

		if (pChar != nullptr) {
			IWeapon *pSelected = pPlayer->GetDriverBehaviour().m_pPointer->GetSelectedWeapon().m_pPointer;
			if (pSelected == nullptr) {
				this->m_fWeaponAlpha = 0.0f;
			}
			else {
				bool bHasWeapon = pChar->GetWeapon__c().m_pPointer != nullptr; // vtable[40] (0x3b3dd0)
				EWeapons eType = pSelected->GetWeaponType();
				if (this->m_eWeaponType == eWeapon_Invalid) {
					this->m_eWeaponType = eType;
				}
				if (eType != this->m_eWeaponType) {
					this->m_eWeaponType = eType;
					this->m_iWeaponDelay = 0x5a;
				}
				if (bHasWeapon) {
					this->m_iWeaponDelay = 0x1e;
				}
				int iDelay = this->m_iWeaponDelay;
				if (!bHasWeapon && iDelay < 0x1e) {
					if (iDelay <= 0) {
						this->m_fWeaponAlpha = 0.0f;
					}
					else {
						this->m_iWeaponDelay = iDelay - 1;
						float a = (float)(iDelay - 1) * bits_f(0x3c888889u); // 1/60
						this->m_fWeaponAlpha = (a < 1.0f) ? a : 1.0f;      // min.s
					}
				}
				else {
					this->m_iWeaponDelay = iDelay - 1;
					if (this->m_pcAmmo != nullptr) {
						float fAmmo;
						if (((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->IsCheatActive(eCheat_InfiniteAmmo) ||
						    pSelected->HasInfinteAmmo() ||
						    this->m_eWeaponType == eWeapon70_Revolver ||
						    this->m_eWeaponType == eWeapon00_Beretta) {
							fAmmo = 9999.0f;
						}
						else {
							fAmmo = (float)(uint32)pSelected->totalAmmo();
						}
						this->m_pcAmmo->SetValue(fAmmo);
					}
					if (this->m_pcClip != nullptr) {
						NumberArray *pClip = this->m_pcClip;
						float fClip = (float)(uint32)pSelected->GetAmmo();
						pClip->SetValue(fClip);
					}
					if (this->m_pcGuns != nullptr) {
						EWeapons eGun = pSelected->GetWeaponType();
						this->m_pcGuns->SetType(eGun);
					}
					float a = this->m_fWeaponAlpha;
					if (a < 1.0f) {
						this->m_fWeaponAlpha = a + bits_f(0x3e4ccccdu); // 0.2
					}
				}
			}

			if (this->m_pcFelony != nullptr) {
				IFelonyManager *pFelony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
				CAutoPtr_const_ICharacter_int_ ch;
				ch.m_pPointer = pChar;
				float fVehicle = pFelony->GetFelonsVehicleFelonyLevel(ch, (AIFelonySystemPatrolCarTypeEnum)0);
				float fCharacter = pFelony->GetFelonyLevel(ch, (AIFelonySystemPatrolCarTypeEnum)0);
				float fSuspicion = pFelony->GetSuspicionLevel(ch, (AIFelonySystemPatrolCarTypeEnum)0);
				bool bRelevant = pFelony->GetRelevantFelonyLevelIsVehicles(ch, (AIFelonySystemPatrolCarTypeEnum)0);
				this->SetFelonyInfo(fVehicle, fCharacter, fSuspicion, bRelevant);
			}

			if (this->m_pcHealth != nullptr) {
				float health = pChar->GetHealth();
				const float k100 = bits_f(0x42c80001u); // 100.00001
				float v;
				if (0.0f < health && health * k100 < 1.0f) {
					v = 1.0f;
				}
				else {
					v = health * k100;
				}
				this->m_pcHealth->SetValue(v);
			}

			IVehicle *pVehicle = pChar->GetVehicle().m_pPointer;
			IRenderer *pRenderer;
			if (pVehicle != nullptr) {
				if (this->m_fSpeedoAlpha < 1.0f) {
					this->m_fSpeedoAlpha = this->m_fSpeedoAlpha + bits_f(0x3e4ccccdu); // 0.2
				}
				float fZoom = 1.0f;
				MAv4 vel = pVehicle->GetHandling().m_pPointer->GetVelocity();
				float v[4];
				memcpy(v, &vel.m_Vector, sizeof(v));
				// vmul + vaddy/z/w: ((x*x + y*y) + z*z) + w*w
				float sq = v[0] * v[0];
				sq = sq + v[1] * v[1];
				sq = sq + v[2] * v[2];
				sq = sq + v[3] * v[3];
				float fSpeed = sqrtf(sq) * bits_f(0x400f2b02u); // 2.237 (m/s -> mph)
				if (this->m_pcOdometer != nullptr) {
					this->m_pcOdometer->AddValue(fSpeed * bits_f(0x3d088889u)); // 1/30
				}
				if (this->m_pcSpeed != nullptr) {
					this->m_pcSpeed->SetValue(fSpeed);
				}
				if (20.0f < fSpeed) {
					fZoom = (fSpeed - 20.0f) * 0.03125f + fZoom;
				}
				if (fZoom < this->m_fMapZoom.minVal) {
					this->m_fMapZoom.target = this->m_fMapZoom.minVal;
				}
				else if (this->m_fMapZoom.maxVal < fZoom) {
					this->m_fMapZoom.target = this->m_fMapZoom.maxVal;
				}
				else {
					this->m_fMapZoom.target = fZoom;
				}

				sQueryNitroState msg;
				msg.msgid = eMsgQueryNitroState;
				msg.data.ftemp = 0.0f;
				msg.data.bnitro = false;
				pVehicle->SendVehicleMessage(msg);
				bool bNitro = msg.data.bnitro;
				sCustomCar *pData = pVehicle->GetCustomCarData();
				float fNitro;
				if (pData == nullptr) {
					fNitro = 0.0f;
				}
				else {
					float cap = ((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->IsCheatActive(eCheat_DoubleNitro) ? 2.0f : 1.0f;
					float n = pData->nitro * bits_f(0x3ccccccdu); // 0.025
					n = (n < cap) ? n : cap;      // min.s
					fNitro = (0.0f < n) ? n : 0.0f; // max.s
				}
				if (this->m_pcNitro != nullptr) {
					this->m_pcNitro->SetValues(bNitro, fNitro * 100.0f);
				}
				uint32 mood = (this->m_bNightLightsOn != false) ? 1u : 0u;
				pRenderer = (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
				pRenderer->SetMoodPrivate((ERendererMood)0x10, &mood);
			}
			else {
				uint32 mood = 0;
				pRenderer = (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
				pRenderer->SetMoodPrivate((ERendererMood)0x10, &mood);
				GameCamera *pCam = GameCamera::GetInstance();
				if (pCam != nullptr) {
					MAm4 cammat = pCam->GetCameraMatrix();
					float col2[4];
					memcpy(col2, &cammat.m_Matrix.col[2], sizeof(col2));
					camera.orientation = maATan2(-col2[0], -col2[2]);
				}
				if (0.0f < this->m_fSpeedoAlpha) {
					this->m_fSpeedoAlpha = this->m_fSpeedoAlpha - bits_f(0x3dcccccdu); // 0.1
				}
				if (this->m_pcSpeed != nullptr) {
					this->m_pcSpeed->SetValue(0.0f);
				}
				if (this->m_pcNitro != nullptr) {
					this->m_pcNitro->SetValues(false, 0.0f);
				}
				if (1.0f < this->m_fMapZoom.minVal) {
					this->m_fMapZoom.target = this->m_fMapZoom.minVal;
				}
				else if (this->m_fMapZoom.maxVal < 1.0f) {
					this->m_fMapZoom.target = this->m_fMapZoom.maxVal;
				}
				else {
					this->m_fMapZoom.target = 1.0f;
				}
			}
		}

		if (pMap != nullptr) {
			pMap->SetZoomLevel(this->m_fMapZoom.value);
			pMap->AddItem(camera);
			pMap->AddItem(player);
		}
	}

	// CNumberSlew step, inlined
	CNumberSlew &zoom = this->m_fMapZoom;
	float value = zoom.value;
	float target = zoom.target;
	if (value < target) {
		float nv = value + zoom.incStep;
		zoom.value = nv;
		if (target < nv) {
			zoom.value = target;
		}
	}
	else if (target < value) {
		float nv = value - zoom.decStep;
		zoom.value = nv;
		if (nv < target) {
			zoom.value = target;
		}
	}
	value = zoom.value;
	if (value < zoom.minVal) {
		zoom.value = zoom.minVal;
	}
	else if (zoom.maxVal < value) {
		zoom.value = zoom.maxVal;
	}
}

// 0x1f1220 CGameOverlay::~CGameOverlay
CGameOverlay::~CGameOverlay() {
  // members (m_cPagerIcon's COneTimeSound) are destroyed implicitly
  return;
}

// 0x1f1270 CGameOverlay::ResetSpeedo
void CGameOverlay::ResetSpeedo() {
  NumberArray *pcSpeed;
  
  pcSpeed = this->m_pcSpeed;
  if (pcSpeed != nullptr) {
    (pcSpeed)->Initialise(0.0f);
  }
  return;
}

// 0x1f12a8 CGameOverlay::SetFelonyInfo
void CGameOverlay::SetFelonyInfo(float fVehicleFelony, float fCharacterFelony, float fSuspicion, bool bReleventFelonyIsVehicles) {
  if (this->m_pcFelony != nullptr) {
    ((FelonyOverlays *)(this->m_pcFelony))->SetValues(fVehicleFelony, fCharacterFelony, fSuspicion, bReleventFelonyIsVehicles);
  }
  return;
}

// 0x1f12d8 CGameOverlay::EnableOverlayGroup
void CGameOverlay::EnableOverlayGroup(EOverlayGroup eWhichGroup) {
  ((COverlays *)(this->m_pcOverlays))->EnableGroup(eWhichGroup, true);
  return;
}

// 0x1f12f8 CGameOverlay::DisableOverlayGroup
void CGameOverlay::DisableOverlayGroup(EOverlayGroup eWhichGroup) {
  ((COverlays *)(this->m_pcOverlays))->EnableGroup(eWhichGroup, false);
  return;
}

// 0x1f1318 CGameOverlay::EnableOverlayElement
void CGameOverlay::EnableOverlayElement(EOverlayID eWhichOverlay) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pOvl;
  SGameOverlaySpec *pOvl;
  
  pOvl = ((COverlays *)(this->m_pcOverlays))->GetOverlay(eWhichOverlay, -1);
  if (pOvl != nullptr) {
    pOvl->enabled = '\x01';
  }
  return;
}

// 0x1f1348 CGameOverlay::DisableOverlayElement
void CGameOverlay::DisableOverlayElement(EOverlayID eWhichOverlay) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pOvl;
  SGameOverlaySpec *pOvl;
  
  pOvl = ((COverlays *)(this->m_pcOverlays))->GetOverlay(eWhichOverlay, -1);
  if (pOvl != nullptr) {
    pOvl->enabled = '\0';
  }
  return;
}

// 0x1f1370 CGameOverlay::AssignValuesToOverlayElement
void CGameOverlay::AssignValuesToOverlayElement(EOverlayID eWhichOverlay, int32 iVal1, int32 iVal2, int32 iVal3, int32 iVal4) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlayText *pOvl;
  SGameOverlayText *pOvl;
  CBarFiller *this_00;
  
  if (eWhichOverlay == OVERLAYID_BAR1FILLER) {
    this_00 = this->m_cMissionBars;
  }
  else {
    if ((int)eWhichOverlay < 0x60) {
      if (eWhichOverlay == OVERLAYID_DISTANCE) {
        ((CDistanceOverlay *)(&this->m_cDistance))->SetValue(iVal1);
        return;
      }
LAB_001f1404:
      pOvl = ((COverlays *)(this->m_pcOverlays))->GetOverlayText(eWhichOverlay);
      if (pOvl == nullptr) {
        return;
      }
      pOvl->args[3] = iVal4;
      pOvl->args[0] = iVal1;
      pOvl->args[1] = iVal2;
      pOvl->args[2] = iVal3;
      return;
    }
    if (eWhichOverlay == OVERLAYID_BAR2FILLER) {
      this_00 = this->m_cMissionBars + 1;
    }
    else {
      if (eWhichOverlay != OVERLAYID_BAR3FILLER) goto LAB_001f1404;
      this_00 = this->m_cMissionBars + 2;
    }
  }
  this_00->SetValue(iVal1);
  return;
}

// 0x1f1440 CGameOverlay::GetValueFromOverlayElement
int32 CGameOverlay::GetValueFromOverlayElement(EOverlayID eWhichOverlay) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlayText *pOvl;
  SGameOverlayText *pOvl;
  float fVar2;
  
  if (eWhichOverlay == OVERLAYID_BAR1FILLER) {
    fVar2 = ((CBarFiller *)(this->m_cMissionBars))->GetValue();
  }
  else if ((int)eWhichOverlay < 0x60) {
    if (eWhichOverlay != OVERLAYID_DISTANCE) {
LAB_001f14e4:
      pOvl = ((COverlays *)(this->m_pcOverlays))->GetOverlayText(eWhichOverlay);
      if (pOvl == nullptr) {
        return 0;
      }
      return pOvl->args[0];
    }
    fVar2 = ((CDistanceOverlay *)(&this->m_cDistance))->GetValue();
  }
  else if (eWhichOverlay == OVERLAYID_BAR2FILLER) {
    fVar2 = ((CBarFiller *)(this->m_cMissionBars + 1))->GetValue();
  }
  else {
    if (eWhichOverlay != OVERLAYID_BAR3FILLER) goto LAB_001f14e4;
    fVar2 = ((CBarFiller *)(this->m_cMissionBars + 2))->GetValue();
  }
  return (int)(fVar2 * 100.00001f);
}

// 0x1f1508 CGameOverlay::GetValuesFromOverlayElement
void CGameOverlay::GetValuesFromOverlayElement(EOverlayID eWhichOverlay, int32 &iVal1, int32 &iVal2, int32 &iVal3, int32 &iVal4) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlayText *pOvl;
  SGameOverlayText *pOvl;
  
  pOvl = ((COverlays *)(this->m_pcOverlays))->GetOverlayText(eWhichOverlay);
  if (pOvl == nullptr) {
    iVal1 = 0;
    iVal2 = 0;
    iVal3 = 0;
    iVal4 = 0;
  }
  else {
    iVal1 = pOvl->args[0];
    iVal2 = pOvl->args[1];
    iVal3 = pOvl->args[2];
    iVal4 = pOvl->args[3];
  }
  return;
}

// 0x1f1590 CGameOverlay::AssignStringToOverlayElement
void CGameOverlay::AssignStringToOverlayElement(EOverlayID eWhichOverlay, UTF16 *pString) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlayText *pOvl;
	SGameOverlayText *pOvl = this->m_pcOverlays->GetOverlayText(eWhichOverlay);
	if (pOvl != nullptr) {
		// PS2 stores the 32-bit string pointer in the int arg slot
		pOvl->args[0] = (int)(uint32)(uintptr_t)pString;
	}
}

// 0x1f15c0 CGameOverlay::ActivateAutoUpdateOverlay
void CGameOverlay::ActivateAutoUpdateOverlay(EOverlayID eWhichOverlay, struct CAutoPtr_ILifeActor_int_ piActor, struct CAutoPtr_ILifeActor_int_ piActor2) {
  CBarFiller *this_00;
  
  if (eWhichOverlay == OVERLAYID_BAR1FILLER) {
    this_00 = this->m_cMissionBars;
  }
  else {
    if ((int)eWhichOverlay < 0x60) {
      if (eWhichOverlay == OVERLAYID_DISTANCE) {
        ((CDistanceOverlay *)(&this->m_cDistance))->Activate(piActor, piActor2);
        return;
      }
      return;
    }
    if (eWhichOverlay == OVERLAYID_BAR2FILLER) {
      this_00 = this->m_cMissionBars + 1;
    }
    else {
      if (eWhichOverlay != OVERLAYID_BAR3FILLER) {
        return;
      }
      this_00 = this->m_cMissionBars + 2;
    }
  }
  this_00->Activate(piActor);
  return;
}

// 0x1f1648 CGameOverlay::DeActivateAutoUpdateOverlay
void CGameOverlay::DeActivateAutoUpdateOverlay(EOverlayID eWhichOverlay) {
  if (eWhichOverlay == OVERLAYID_BAR1FILLER) {
    ((CBarFiller *)(this->m_cMissionBars))->Deactivate();
  }
  else if ((int)eWhichOverlay < 0x60) {
    if (eWhichOverlay == OVERLAYID_DISTANCE) {
      ((CDistanceOverlay *)(&this->m_cDistance))->Deactivate();
    }
  }
  else if (eWhichOverlay == OVERLAYID_BAR2FILLER) {
    ((CBarFiller *)(this->m_cMissionBars + 1))->Deactivate();
  }
  else if (eWhichOverlay == OVERLAYID_BAR3FILLER) {
    ((CBarFiller *)(this->m_cMissionBars + 2))->Deactivate();
  }
  return;
}

// 0x1f16d8 CGameOverlay::IsAutoUpdateOverlay
bool CGameOverlay::IsAutoUpdateOverlay(EOverlayID eWhichOverlay) {
  bool bVar1;
  
  if (eWhichOverlay == OVERLAYID_BAR1FILLER) {
    bVar1 = ((CBarFiller *)(this->m_cMissionBars))->IsActive();
  }
  else if ((int)eWhichOverlay < 0x60) {
    bVar1 = false;
    if ((eWhichOverlay == OVERLAYID_DISTANCE) && (bVar1 = false, (this->m_cDistance).m_pText != nullptr)) {
      if ((this->m_cDistance).m_piActor[0].m_pPointer == nullptr) {
        return false;
      }
      bVar1 = (this->m_cDistance).m_piActor[1].m_pPointer != nullptr;
    }
  }
  else if (eWhichOverlay == OVERLAYID_BAR2FILLER) {
    bVar1 = ((CBarFiller *)(this->m_cMissionBars + 1))->IsActive();
  }
  else {
    bVar1 = false;
    if (eWhichOverlay == OVERLAYID_BAR3FILLER) {
      bVar1 = ((CBarFiller *)(this->m_cMissionBars + 2))->IsActive();
    }
  }
  return bVar1;
}

// 0x1f1788 CGameOverlay::SetRaceLampState
void CGameOverlay::SetRaceLampState(int state) {
  if (this->m_pcRaceLamps != nullptr) {
    ((RaceLamps *)(this->m_pcRaceLamps))->SetState(state);
  }
  return;
}

// 0x1f17b0 CGameOverlay::DrawRaceLamps
void CGameOverlay::DrawRaceLamps(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
  if (this->m_pcRaceLamps != nullptr) {
    ((RaceLamps *)(this->m_pcRaceLamps))->Draw(piViewport);
  }
  return;
}

// 0x1f17e0 CGameOverlay::SetOverlayColour
void CGameOverlay::SetOverlayColour(EOverlayID eWhichOverlay, MAv4ref colour) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pSpec;
  byte type2;
  SGameOverlaySpec *pSpec;
  
  pSpec = ((COverlays *)(this->m_pcOverlays))->GetOverlay(eWhichOverlay, -1);
  if (pSpec == nullptr) {
    return;
  }
  type2 = pSpec->type;
  if (type2 != 2) {
    if (type2 < 3) {
      if (type2 == 1) {
        *(float *)pSpec->buffer = AP_F4(colour.m_Vector)[0];
        *(float *)(pSpec->buffer + 4) = AP_F4(colour.m_Vector)[1];
        *(float *)(pSpec->buffer + 8) = AP_F4(colour.m_Vector)[2];
        *(float *)(pSpec->buffer + 0xc) = AP_F4(colour.m_Vector)[3];
        return;
      }
      return;
    }
    if (type2 != 3) {
      return;
    }
  }
  *(float *)pSpec->buffer = AP_F4(colour.m_Vector)[0];
  *(float *)(pSpec->buffer + 4) = AP_F4(colour.m_Vector)[1];
  *(float *)(pSpec->buffer + 8) = AP_F4(colour.m_Vector)[2];
  *(float *)(pSpec->buffer + 0xc) = AP_F4(colour.m_Vector)[3];
  return;
}

// 0x1f1858 CGameOverlay::ActivateSpeedoFlash
void CGameOverlay::ActivateSpeedoFlash() {
  this->m_bOverrideSpeedoStatus = true;
  return;
}

// 0x1f1868 CGameOverlay::DeactivateSpeedoFlash
void CGameOverlay::DeactivateSpeedoFlash() {
  this->m_bOverrideSpeedoStatus = false;
  return;
}

// 0x1f1870 CGameOverlay::ActivateMinimapFlash
void CGameOverlay::ActivateMinimapFlash() {
  this->m_bOverrideMinimapStatus = true;
  return;
}

// 0x1f1880 CGameOverlay::DeactivateMinimapFlash
void CGameOverlay::DeactivateMinimapFlash() {
  this->m_bOverrideMinimapStatus = false;
  return;
}

// 0x1f1888 CGameOverlay::ActivatePager
void CGameOverlay::ActivatePager() {
  ((PagerIcon *)(&this->m_cPagerIcon))->Activate();
  return;
}

// 0x1f18b0 CGameOverlay::ActivateDiscIcon
void CGameOverlay::ActivateDiscIcon() {
  this->m_bDrawDisc = true;
  return;
}

// 0x1f18c0 CGameOverlay::DeactivateDiscIcon
void CGameOverlay::DeactivateDiscIcon() {
  this->m_bDrawDisc = false;
  return;
}

