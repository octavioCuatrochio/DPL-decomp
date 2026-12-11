// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/VehicleSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/VehicleSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"


// CSound3DWrapper::Start, inlined by the PS2 compiler at each use
static void vs_start3d(CSound3DWrapper &w, int bank, int sample, struct MAv4 *position, struct MAv4 *velocity, float pitch, float volume) {
	w.Release();
	w.m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
	if (w.m_piChannel.m_pPointer != nullptr) {
		w.m_desiredSample = sample;
		w.m_sample = sample;
		w.m_pitch = pitch;
		w.m_volume = volume;
		w.m_position = *position;
		w.m_velocity = *velocity;
		w.m_pPosition = position;
		w.m_pVelocity = velocity;
		w.m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CSound3DWrapper::SoundCallback, (int)(intptr_t)&w);
		w.m_piChannel.m_pPointer->Play(w.m_pitch, w.m_volume, &w.m_position, &w.m_velocity);
	}
}
// 0x221450 CVehicleSound::CVehicleSound
CVehicleSound::CVehicleSound() {
  CSound3DWrapper *pCVar1;
  int iVar2;
  COneTimeSound *this_00;
  
  iVar2 = 3;
  pCVar1 = this->m_cLoadedEngine;
  do {
    (pCVar1->m_piChannel).m_pPointer = nullptr;
    iVar2 = iVar2 + -1;
    pCVar1 = pCVar1 + 1;
  } while (iVar2 != -1);
  iVar2 = 3;
  this_00 = (this->m_cSuspension).m_cSuspension;
  pCVar1 = this->m_cUnloadedEngine;
  do {
    (pCVar1->m_piChannel).m_pPointer = nullptr;
    iVar2 = iVar2 + -1;
    pCVar1 = pCVar1 + 1;
  } while (iVar2 != -1);
  (this->m_cReverse).m_piChannel.m_pPointer = nullptr;
  iVar2 = 1;
  (this->m_cHorn).m_piChannel.m_pPointer = nullptr;
  (this->m_cFire).m_piChannel.m_pPointer = nullptr;
  (this->m_cWake).m_piChannel.m_pPointer = nullptr;
  (this->m_cNitro).m_piChannel.m_pPointer = nullptr;

  do {
    iVar2 = iVar2 + -1;
    new ((void *)(this_00)) COneTimeSound();
    this_00 = this_00 + 1;
  } while (iVar2 != -1);
  (this->m_cSuspension).m_psSuspensionSpec = nullptr;

  this->m_pVSpec = nullptr;
  (this->m_piVehicle).m_pPointer = nullptr;
  this->m_bChannelsStarted = false;
}

// 0x2215d8 CVehicleSound::~CVehicleSound
CVehicleSound::~CVehicleSound() {
	// Hand-written from the asm (0x2215d8).
	// PS2 order: Deactivate, m_cSuspension.Stop, member destructors (suspension samples, wheel noise, skids,
	// one-time sounds), then the inlined ~CSound3DWrapper (= Release) of Nitro..Reverse, unloaded[3..0], loaded[3..0].
	// C++ runs the member destructors after this body, so the Releases can only come before them here.
	this->Deactivate();
	this->m_cSuspension.Stop();
	this->m_cNitro.Release();
	this->m_cWake.Release();
	this->m_cFire.Release();
	this->m_cHorn.Release();
	this->m_cReverse.Release();
	for (int i = 3; i >= 0; i--) this->m_cUnloadedEngine[i].Release();
	for (int i = 3; i >= 0; i--) this->m_cLoadedEngine[i].Release();
}

// 0x221760 CVehicleSound::Update
void CVehicleSound::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// VEHICLE_SOUND_DATA data;
	// uint32 i;
	// float rpm;
	// float load;
	// float sqld;
	// float squld;
	// float volume;
	// MAreal x;
	// float pitch;
	// struct MAv4 *position;
	// struct MAv4 *velocity;
	// Hand-written from the asm (0x221760).
	if (this->m_piVehicle.m_pPointer == nullptr) return;
	VEHICLE_SOUND_DATA data;
	{
		IVehicleSoundSpecManager *specManager = (IVehicleSoundSpecManager *)_7hamster_g_aSingletons[ESingletonType_VehicleSoundSpecManager];
		tVehicleModelUID type = ((CVehicleSpecification *)this->m_piVehicle.m_pPointer->GetSpecification().m_pPointer)->GetVehicleType(); // vtable[25]
		this->m_pVSpec = specManager->GetVehicleSoundSpec(type);
	}
	if (this->m_bJustActivated) {
		this->m_bJustActivated = false;
		data = this->m_prevData;
	} else {
		this->m_piVehicle.m_pPointer->GetSoundData(data); // vtable[27]
	}
	if (this->m_pVSpec == nullptr || data.bRequiresNoSound) {
		this->Stop();
		this->m_prevData = data;
		return;
	}
	this->m_position = data.v4Position;
	this->m_velocity = data.v4Velocity;
	if (data.bSirenOn) data.fHornVolume = 1.0f;
	if (!this->m_bChannelsStarted) {
		bool started = this->Start(data);
		this->m_bChannelsStarted = started;
		if (!started) {
			this->m_prevData = data;
			return;
		}
	}
	float rpm, sqld, squld;
	if (data.bEngineRunning) {
		if (!this->m_prevData.bEngineRunning) this->StartEngine();
		sqld = sqrtf(fabsf(data.fLoad));
		squld = sqrtf(fabsf(1.0f - data.fLoad));
		rpm = data.fRPM;
	} else {
		rpm = 0.0f;
		squld = 1.0f;
		sqld = 0.0f;
	}
	for (uint32 i = 0; i < this->m_nLoadedEngines; i++) {
		float volume = this->CalculateVolume(rpm, this->m_pVSpec->esLoaded.sGraphs[i]);
		this->m_cLoadedEngine[i].m_pitch = rpm / this->m_pVSpec->esLoaded.sGraphs[i].iRPM;
		this->m_cLoadedEngine[i].m_volume = volume * sqld * 0.01f * (float)(int)this->m_pVSpec->esLoaded.iVolume;
	}
	for (uint32 i = 0; i < this->m_nUnloadedEngines; i++) {
		float volume = this->CalculateVolume(rpm, this->m_pVSpec->esUnloaded.sGraphs[i]);
		this->m_cUnloadedEngine[i].m_pitch = rpm / this->m_pVSpec->esUnloaded.sGraphs[i].iRPM;
		this->m_cUnloadedEngine[i].m_volume = volume * squld * 0.01f * (float)(int)this->m_pVSpec->esUnloaded.iVolume;
	}
	if (this->m_cReverse.m_piChannel.m_pPointer != nullptr) {
		if (data.bReversing) {
			float volume = this->CalculateVolume(rpm, this->m_pVSpec->rsReverse.sGraph);
			SVehicleSoundSpec *spec = this->m_pVSpec;
			volume = volume * 0.01f * (float)(int)spec->rsReverse.sample.iVolume;
			float pitch;
			if (spec->rsReverse.uReverseType == 0) pitch = rpm / spec->rsReverse.sGraph.iRPM * spec->rsReverse.fReverseRatio;
			else pitch = 1.0f;
			this->m_cReverse.m_pitch = pitch;
			this->m_cReverse.m_volume = volume;
		} else {
			this->m_cReverse.m_volume = 0.0f;
		}
	}
	this->m_cSkids.Update(data);
	this->m_cWheelNoises.Update(data);
	this->m_cSuspension.Update(data, this->m_prevData);
	if (this->m_brakeDelay != 0) {
		this->m_brakeDelay = this->m_brakeDelay - 1;
	} else if (data.fBraking < 0.1f && 0.1f <= this->m_prevData.fBraking) {
		SVehicleSoundSpec *spec = this->m_pVSpec;
		this->m_cAirBrake.Trigger((int)spec->ssAirBrake.iBank, (int)spec->ssAirBrake.iSample, 1.0f, (float)(int)spec->ssAirBrake.iVolume * 0.01f, AP_VEC<MAv4ref>(this->m_position.m_Vector), AP_VEC<MAv4ref>(this->m_velocity.m_Vector));
		this->m_brakeDelay = 0x32;
	}
	if (data.bCarDead) {
		if (!this->m_prevData.bCarDead) this->m_fHornPitch = data.fHornPitch;
		float hornPitch = this->m_fHornPitch;
		if (0.0001f < hornPitch) {
			data.fHornPitch = hornPitch - 0.01f;
			this->m_fHornPitch = data.fHornPitch;
		} else {
			data.fHornVolume = 0.0f;
			if (this->m_cHorn.m_piChannel.m_pPointer != nullptr) {
				this->m_cHorn.m_piChannel.m_pPointer->Release();
				this->m_cHorn.m_piChannel.m_pPointer = nullptr;
			}
		}
	}
	if (0.0001f < data.fHornVolume) {
		CSound3DWrapper &w = this->m_cHorn;
		if (w.m_piChannel.m_pPointer == nullptr) {
			int sample = this->m_pVSpec->hsHorn.sample.iSample;
			int bank = this->m_pVSpec->hsHorn.sample.iBank;
			w.Release();
			w.m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
			if (w.m_piChannel.m_pPointer != nullptr) {
				w.m_desiredSample = sample;
				w.m_sample = sample;
				float volume = data.fHornVolume * 0.01f * (float)(int)this->m_pVSpec->hsHorn.sample.iVolume;
				w.m_position = this->m_position;
				w.m_velocity = this->m_velocity;
				w.m_pPosition = &this->m_position;
				w.m_pVelocity = &this->m_velocity;
				w.m_pitch = data.fHornPitch;
				w.m_volume = volume;
				w.m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CSound3DWrapper::SoundCallback, (int)(intptr_t)&w);
				w.m_piChannel.m_pPointer->Play(w.m_pitch, w.m_volume, &w.m_position, &w.m_velocity);
			}
		} else if (this->m_pVSpec->hsHorn.uType == 1) {
			w.m_pitch = data.fHornPitch;
			w.m_volume = data.fHornVolume * 0.01f * (float)(int)this->m_pVSpec->hsHorn.sample.iVolume;
		}
	} else if (this->m_cHorn.m_piChannel.m_pPointer != nullptr) {
		this->m_cHorn.m_piChannel.m_pPointer->Release();
		this->m_cHorn.m_piChannel.m_pPointer = nullptr;
	}
	for (int i = 0; i < 8; i++) {
		if (this->m_prevData.wheeldamage[i].blowntyre != data.wheeldamage[i].blowntyre) {
			SVehicleSoundSpec *spec = this->m_pVSpec;
			this->m_cBlowout.Trigger((int)spec->ssBlowout.iBank, (int)spec->ssBlowout.iSample, 1.0f, (float)(int)spec->ssBlowout.iVolume * 0.01f, AP_VEC<MAv4ref>(this->m_position.m_Vector), AP_VEC<MAv4ref>(this->m_velocity.m_Vector));
		}
	}
	if (!this->m_prevData.bWindowShatter && data.bWindowShatter) {
		this->m_cWindow.Stop();
		SVehicleSoundSpec *spec = this->m_pVSpec;
		this->m_cWindow.Trigger((int)spec->ssWindowShatter.iBank, (int)spec->ssWindowShatter.iSample, 1.0f, (float)(int)spec->ssWindowShatter.iVolume * 0.01f, AP_VEC<MAv4ref>(this->m_position.m_Vector), AP_VEC<MAv4ref>(this->m_velocity.m_Vector));
	} else if (!this->m_prevData.bWindowFrost && data.bWindowFrost) {
		this->m_cWindow.Stop();
		SVehicleSoundSpec *spec = this->m_pVSpec;
		this->m_cWindow.Trigger((int)spec->ssWindowCrack.iBank, (int)spec->ssWindowCrack.iSample, 1.0f, (float)(int)spec->ssWindowCrack.iVolume * 0.01f, AP_VEC<MAv4ref>(this->m_position.m_Vector), AP_VEC<MAv4ref>(this->m_velocity.m_Vector));
	}
	if (0.5f < data.fEngineFire && this->m_cFire.m_piChannel.m_pPointer != nullptr) {
		this->m_cFire.m_volume = (data.fEngineFire - 0.5f) * 0.01f * (float)((int)this->m_pVSpec->ssDying.iVolume << 1);
	} else {
		this->m_cFire.m_volume = 0.0f;
	}
	if (this->m_cWake.m_piChannel.m_pPointer != nullptr) {
		this->m_cWake.m_volume = data.fWake * 0.01f * (float)(int)this->m_pVSpec->ssWake.iVolume;
	}
	if (0.01f < data.fWaterImpact && this->m_cWaterImpact.m_piChannel.m_pPointer == nullptr) {
		SVehicleSoundSpec *spec = this->m_pVSpec;
		this->m_cWaterImpact.Trigger((int)spec->ssWaterImpact.iBank, (int)spec->ssWaterImpact.iSample, 1.0f, data.fWaterImpact * 0.01f * (float)(int)spec->ssWaterImpact.iVolume, AP_VEC<MAv4ref>(this->m_position.m_Vector), AP_VEC<MAv4ref>(this->m_velocity.m_Vector));
	}
	if (data.bNitro) {
		if (!this->m_prevData.bNitro) {
			CSound3DWrapper &w = this->m_cNitro;
			int sample = this->m_pVSpec->ssNitro.iSample;
			int bank = this->m_pVSpec->ssNitro.iBank;
			w.Release();
			w.m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
			if (w.m_piChannel.m_pPointer != nullptr) {
				w.m_desiredSample = sample;
				w.m_sample = sample;
				float volume = (float)(int)this->m_pVSpec->ssNitro.iVolume * 0.01f;
				w.m_position = this->m_position;
				w.m_velocity = this->m_velocity;
				w.m_pPosition = &this->m_position;
				w.m_pVelocity = &this->m_velocity;
				w.m_pitch = 1.0f;
				w.m_volume = volume;
				w.m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CSound3DWrapper::SoundCallback, (int)(intptr_t)&w);
				w.m_piChannel.m_pPointer->Play(w.m_pitch, w.m_volume, &w.m_position, &w.m_velocity);
			}
		}
	} else if (this->m_prevData.bNitro && this->m_cNitro.m_piChannel.m_pPointer != nullptr) {
		this->m_cNitro.m_piChannel.m_pPointer->Release();
		this->m_cNitro.m_piChannel.m_pPointer = nullptr;
	}
	int panel = (int)data.panelclose;
	if (0x1e < panel && (panel < 0x21 || (panel < 0x3a && 0x33 < panel))) this->DoorOpen(false);
	this->m_prevData = data;
}

// 0x2221c0 CVehicleSound::Commit
void CVehicleSound::Commit() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  MAv4 *pMVar1;
  MAv4 *pMVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  uint uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  CSoundChannel *pCVar10;
  CSound3DWrapper *pCVar11;
  uint uVar12;
  
  if (this->m_bChannelsStarted == false) {
    return;
  }
  uVar12 = 0;
  if (this->m_nLoadedEngines != 0) {
    pCVar11 = this->m_cLoadedEngine;
    do {
      pCVar10 = (pCVar11->m_piChannel).m_pPointer;
      if (pCVar10 == nullptr) {
        uVar6 = this->m_nLoadedEngines;
      }
      else {
        pMVar2 = pCVar11->m_pPosition;
        pMVar1 = pCVar11->m_pVelocity;
        fVar7 = AP_F4(pMVar2->m_Vector)[1];
        fVar8 = AP_F4(pMVar2->m_Vector)[2];
        fVar9 = AP_F4(pMVar2->m_Vector)[3];
        iVar3 = pCVar11->m_desiredSample;
        AP_SET4((pCVar11->m_position).m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
        iVar4 = pCVar11->m_sample;
        fVar7 = AP_F4(pMVar1->m_Vector)[1];
        fVar8 = AP_F4(pMVar1->m_Vector)[2];
        fVar9 = AP_F4(pMVar1->m_Vector)[3];
        AP_SET4((pCVar11->m_velocity).m_Vector, AP_F4(pMVar1->m_Vector)[0], fVar7, fVar8, fVar9);
        if (iVar3 == iVar4) {
LAB_00222298:
          if (pCVar11->m_sample < 0) {
            uVar6 = this->m_nLoadedEngines;
            goto LAB_002222c0;
          }
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetPitch(pCVar11->m_pitch);
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetVolume(pCVar11->m_volume);
        }
        else {
          bVar5 = pCVar10->ChangeLoopingSample(iVar3);
          if (bVar5) {
            pCVar11->m_sample = pCVar11->m_desiredSample;
            goto LAB_00222298;
          }
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetPitch(0.0f);
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetVolume(0.0f);
          pCVar11->m_desiredSample = -1;
          pCVar11->m_sample = -1;
        }
        uVar6 = this->m_nLoadedEngines;
      }
LAB_002222c0:
      uVar12 = uVar12 + 1;
      pCVar11 = pCVar11 + 1;
    } while (uVar12 < uVar6);
  }
  uVar12 = 0;
  if (this->m_nUnloadedEngines != 0) {
    pCVar11 = this->m_cUnloadedEngine;
    do {
      pCVar10 = (pCVar11->m_piChannel).m_pPointer;
      if (pCVar10 == nullptr) {
        uVar6 = this->m_nUnloadedEngines;
      }
      else {
        pMVar2 = pCVar11->m_pPosition;
        pMVar1 = pCVar11->m_pVelocity;
        fVar7 = AP_F4(pMVar2->m_Vector)[1];
        fVar8 = AP_F4(pMVar2->m_Vector)[2];
        fVar9 = AP_F4(pMVar2->m_Vector)[3];
        iVar3 = pCVar11->m_desiredSample;
        AP_SET4((pCVar11->m_position).m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
        iVar4 = pCVar11->m_sample;
        fVar7 = AP_F4(pMVar1->m_Vector)[1];
        fVar8 = AP_F4(pMVar1->m_Vector)[2];
        fVar9 = AP_F4(pMVar1->m_Vector)[3];
        AP_SET4((pCVar11->m_velocity).m_Vector, AP_F4(pMVar1->m_Vector)[0], fVar7, fVar8, fVar9);
        if (iVar3 == iVar4) {
LAB_00222350:
          if (pCVar11->m_sample < 0) {
            uVar6 = this->m_nUnloadedEngines;
            goto LAB_00222378;
          }
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetPitch(pCVar11->m_pitch);
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetVolume(pCVar11->m_volume);
        }
        else {
          bVar5 = pCVar10->ChangeLoopingSample(iVar3);
          if (bVar5) {
            pCVar11->m_sample = pCVar11->m_desiredSample;
            goto LAB_00222350;
          }
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetPitch(0.0f);
          ((CSoundChannel *)((pCVar11->m_piChannel).m_pPointer))->SetVolume(0.0f);
          pCVar11->m_desiredSample = -1;
          pCVar11->m_sample = -1;
        }
        uVar6 = this->m_nUnloadedEngines;
      }
LAB_00222378:
      uVar12 = uVar12 + 1;
      pCVar11 = pCVar11 + 1;
    } while (uVar12 < uVar6);
  }
  pCVar10 = (this->m_cReverse).m_piChannel.m_pPointer;
  if (pCVar10 != nullptr) {
    pMVar2 = (this->m_cReverse).m_pPosition;
    iVar3 = (this->m_cReverse).m_desiredSample;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    iVar4 = (this->m_cReverse).m_sample;
    AP_SET4((this->m_cReverse).m_position.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    pMVar2 = (this->m_cReverse).m_pVelocity;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    AP_SET4((this->m_cReverse).m_velocity.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    if (iVar3 != iVar4) {
      bVar5 = pCVar10->ChangeLoopingSample(iVar3);
      if (!bVar5) {
        ((CSoundChannel *)((this->m_cReverse).m_piChannel.m_pPointer))->SetPitch(0.0f);
        ((CSoundChannel *)((this->m_cReverse).m_piChannel.m_pPointer))->SetVolume(0.0f);
        (this->m_cReverse).m_sample = -1;
        (this->m_cReverse).m_desiredSample = -1;
        goto LAB_00222418;
      }
      (this->m_cReverse).m_sample = (this->m_cReverse).m_desiredSample;
    }
    if (-1 < (this->m_cReverse).m_sample) {
      ((CSoundChannel *)((this->m_cReverse).m_piChannel.m_pPointer))->SetPitch((this->m_cReverse).m_pitch);
      ((CSoundChannel *)((this->m_cReverse).m_piChannel.m_pPointer))->SetVolume((this->m_cReverse).m_volume);
    }
  }
LAB_00222418:
  ((CSkidSound *)(&this->m_cSkids))->Commit();
  ((CWheelNoiseSound *)(&this->m_cWheelNoises))->Commit();
  pCVar10 = (this->m_cHorn).m_piChannel.m_pPointer;
  if (pCVar10 == nullptr) {
    pCVar10 = (this->m_cFire).m_piChannel.m_pPointer;
  }
  else {
    pMVar2 = (this->m_cHorn).m_pPosition;
    iVar3 = (this->m_cHorn).m_desiredSample;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    iVar4 = (this->m_cHorn).m_sample;
    AP_SET4((this->m_cHorn).m_position.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    pMVar2 = (this->m_cHorn).m_pVelocity;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    AP_SET4((this->m_cHorn).m_velocity.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    if (iVar3 == iVar4) {
LAB_00222494:
      if ((this->m_cHorn).m_sample < 0) {
        pCVar10 = (this->m_cFire).m_piChannel.m_pPointer;
        goto LAB_002224bc;
      }
      ((CSoundChannel *)((this->m_cHorn).m_piChannel.m_pPointer))->SetPitch((this->m_cHorn).m_pitch);
      ((CSoundChannel *)((this->m_cHorn).m_piChannel.m_pPointer))->SetVolume((this->m_cHorn).m_volume);
    }
    else {
      bVar5 = pCVar10->ChangeLoopingSample(iVar3);
      if (bVar5) {
        (this->m_cHorn).m_sample = (this->m_cHorn).m_desiredSample;
        goto LAB_00222494;
      }
      ((CSoundChannel *)((this->m_cHorn).m_piChannel.m_pPointer))->SetPitch(0.0f);
      ((CSoundChannel *)((this->m_cHorn).m_piChannel.m_pPointer))->SetVolume(0.0f);
      (this->m_cHorn).m_sample = -1;
      (this->m_cHorn).m_desiredSample = -1;
    }
    pCVar10 = (this->m_cFire).m_piChannel.m_pPointer;
  }
LAB_002224bc:
  if (pCVar10 == nullptr) {
    pCVar10 = (this->m_cWake).m_piChannel.m_pPointer;
  }
  else {
    pMVar2 = (this->m_cFire).m_pPosition;
    iVar3 = (this->m_cFire).m_desiredSample;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    iVar4 = (this->m_cFire).m_sample;
    AP_SET4((this->m_cFire).m_position.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    pMVar2 = (this->m_cFire).m_pVelocity;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    AP_SET4((this->m_cFire).m_velocity.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    if (iVar3 == iVar4) {
LAB_00222524:
      if ((this->m_cFire).m_sample < 0) {
        pCVar10 = (this->m_cWake).m_piChannel.m_pPointer;
        goto LAB_0022254c;
      }
      ((CSoundChannel *)((this->m_cFire).m_piChannel.m_pPointer))->SetPitch((this->m_cFire).m_pitch);
      ((CSoundChannel *)((this->m_cFire).m_piChannel.m_pPointer))->SetVolume((this->m_cFire).m_volume);
    }
    else {
      bVar5 = pCVar10->ChangeLoopingSample(iVar3);
      if (bVar5) {
        (this->m_cFire).m_sample = (this->m_cFire).m_desiredSample;
        goto LAB_00222524;
      }
      ((CSoundChannel *)((this->m_cFire).m_piChannel.m_pPointer))->SetPitch(0.0f);
      ((CSoundChannel *)((this->m_cFire).m_piChannel.m_pPointer))->SetVolume(0.0f);
      (this->m_cFire).m_sample = -1;
      (this->m_cFire).m_desiredSample = -1;
    }
    pCVar10 = (this->m_cWake).m_piChannel.m_pPointer;
  }
LAB_0022254c:
  if (pCVar10 == nullptr) {
    pCVar10 = (this->m_cNitro).m_piChannel.m_pPointer;
    goto LAB_002225dc;
  }
  pMVar2 = (this->m_cWake).m_pPosition;
  iVar3 = (this->m_cWake).m_desiredSample;
  fVar7 = AP_F4(pMVar2->m_Vector)[1];
  fVar8 = AP_F4(pMVar2->m_Vector)[2];
  fVar9 = AP_F4(pMVar2->m_Vector)[3];
  iVar4 = (this->m_cWake).m_sample;
  AP_SET4((this->m_cWake).m_position.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
  pMVar2 = (this->m_cWake).m_pVelocity;
  fVar7 = AP_F4(pMVar2->m_Vector)[1];
  fVar8 = AP_F4(pMVar2->m_Vector)[2];
  fVar9 = AP_F4(pMVar2->m_Vector)[3];
  AP_SET4((this->m_cWake).m_velocity.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
  if (iVar3 == iVar4) {
LAB_002225b4:
    if ((this->m_cWake).m_sample < 0) {
      pCVar10 = (this->m_cNitro).m_piChannel.m_pPointer;
      goto LAB_002225dc;
    }
    ((CSoundChannel *)((this->m_cWake).m_piChannel.m_pPointer))->SetPitch((this->m_cWake).m_pitch);
    ((CSoundChannel *)((this->m_cWake).m_piChannel.m_pPointer))->SetVolume((this->m_cWake).m_volume);
  }
  else {
    bVar5 = pCVar10->ChangeLoopingSample(iVar3);
    if (bVar5) {
      (this->m_cWake).m_sample = (this->m_cWake).m_desiredSample;
      goto LAB_002225b4;
    }
    ((CSoundChannel *)((this->m_cWake).m_piChannel.m_pPointer))->SetPitch(0.0f);
    ((CSoundChannel *)((this->m_cWake).m_piChannel.m_pPointer))->SetVolume(0.0f);
    (this->m_cWake).m_sample = -1;
    (this->m_cWake).m_desiredSample = -1;
  }
  pCVar10 = (this->m_cNitro).m_piChannel.m_pPointer;
LAB_002225dc:
  if (pCVar10 != nullptr) {
    pMVar2 = (this->m_cNitro).m_pPosition;
    iVar3 = (this->m_cNitro).m_desiredSample;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    iVar4 = (this->m_cNitro).m_sample;
    AP_SET4((this->m_cNitro).m_position.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    pMVar2 = (this->m_cNitro).m_pVelocity;
    fVar7 = AP_F4(pMVar2->m_Vector)[1];
    fVar8 = AP_F4(pMVar2->m_Vector)[2];
    fVar9 = AP_F4(pMVar2->m_Vector)[3];
    AP_SET4((this->m_cNitro).m_velocity.m_Vector, AP_F4(pMVar2->m_Vector)[0], fVar7, fVar8, fVar9);
    if (iVar3 != iVar4) {
      bVar5 = pCVar10->ChangeLoopingSample(iVar3);
      if (!bVar5) {
        ((CSoundChannel *)((this->m_cNitro).m_piChannel.m_pPointer))->SetPitch(0.0f);
        ((CSoundChannel *)((this->m_cNitro).m_piChannel.m_pPointer))->SetVolume(0.0f);
        (this->m_cNitro).m_sample = -1;
        (this->m_cNitro).m_desiredSample = -1;
        return;
      }
      (this->m_cNitro).m_sample = (this->m_cNitro).m_desiredSample;
    }
    if (-1 < (this->m_cNitro).m_sample) {
      ((CSoundChannel *)((this->m_cNitro).m_piChannel.m_pPointer))->SetPitch((this->m_cNitro).m_pitch);
      ((CSoundChannel *)((this->m_cNitro).m_piChannel.m_pPointer))->SetVolume((this->m_cNitro).m_volume);
    }
  }
  return;
}

// 0x222698 CVehicleSound::Start
bool CVehicleSound::Start(VEHICLE_SOUND_DATA &data) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// struct MAv4 *position;
	// struct MAv4 *velocity;
	// Hand-written from the asm (0x222698).
	if (this->m_pVSpec == nullptr) return false;
	if (data.bRequiresNoSound) return false;
	this->m_position = data.v4Position;
	this->m_velocity = data.v4Velocity;
	this->m_brakeDelay = 0;
	this->m_nLoadedEngines = 0;
	this->m_nUnloadedEngines = 0;
	this->m_fHornPitch = 0.0f;
	this->m_prevData = data;
	if (data.bCarDead) {
		this->m_nLoadedEngines = 0;
		this->m_nUnloadedEngines = 0;
		this->m_fHornPitch = 0.0f;
	} else {
		for (uint32 i = 0; i < 4; i++) {
			if (this->m_pVSpec->esLoaded.iBank >= 0) {
				int sample = this->m_pVSpec->esLoaded.iSamples[i];
				if (sample < 0) break;
				vs_start3d(this->m_cLoadedEngine[i], this->m_pVSpec->esLoaded.iBank, sample, &this->m_position, &this->m_velocity, 0.0f, 0.0f);
				this->m_nLoadedEngines = i + 1;
			}
			if (this->m_pVSpec->esUnloaded.iBank >= 0) {
				int sample = this->m_pVSpec->esUnloaded.iSamples[i];
				if (sample < 0) break;
				vs_start3d(this->m_cUnloadedEngine[i], this->m_pVSpec->esUnloaded.iBank, sample, &this->m_position, &this->m_velocity, 0.0f, 0.0f);
				this->m_nUnloadedEngines = i + 1;
			}
		}
		if (this->m_pVSpec->rsReverse.sample.iBank >= 0) {
			vs_start3d(this->m_cReverse, this->m_pVSpec->rsReverse.sample.iBank, this->m_pVSpec->rsReverse.sample.iSample, &this->m_position, &this->m_velocity, 0.0f, 0.0f);
		}
		this->m_cSkids.Start(data, this->m_pVSpec->vehicleType);
		this->m_cWheelNoises.Start(data);
		this->m_cSuspension.Start(this->m_pVSpec, data);
	}
	vs_start3d(this->m_cFire, this->m_pVSpec->ssDying.iBank, this->m_pVSpec->ssDying.iSample, &this->m_position, &this->m_velocity, 1.0f, 0.0f);
	{
		int bank = this->m_pVSpec->ssWake.iBank;
		int sample = this->m_pVSpec->ssWake.iSample;
		CSound3DWrapper &w = this->m_cWake;
		w.Release();
		w.m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
		if (w.m_piChannel.m_pPointer != nullptr) {
			w.m_desiredSample = sample;
			w.m_sample = sample;
			float volume = data.fWake * 0.01f * (float)(int)this->m_pVSpec->ssWake.iVolume;
			w.m_pitch = 1.0f;
			w.m_volume = volume;
			w.m_position = this->m_position;
			w.m_velocity = this->m_velocity;
			w.m_pPosition = &this->m_position;
			w.m_pVelocity = &this->m_velocity;
			w.m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CSound3DWrapper::SoundCallback, (int)(intptr_t)&w);
			w.m_piChannel.m_pPointer->Play(w.m_pitch, w.m_volume, &w.m_position, &w.m_velocity);
		}
	}
	return true;
}

// 0x222c48 CVehicleSound::Stop
void CVehicleSound::Stop() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  CSoundChannel *pCVar1;
  CSound3DWrapper *pCVar2;
  uint i;
  
  pCVar2 = this->m_cUnloadedEngine;
  i = 0;
  do {
    pCVar1 = pCVar2[-4].m_piChannel.m_pPointer;
    if (pCVar1 == nullptr) {
      pCVar1 = (pCVar2->m_piChannel).m_pPointer;
    }
    else {
      pCVar1->Release();
      pCVar2[-4].m_piChannel.m_pPointer = nullptr;
      pCVar1 = (pCVar2->m_piChannel).m_pPointer;
    }
    i = i + 1;
    if (pCVar1 != nullptr) {
      pCVar1->Release();
      (pCVar2->m_piChannel).m_pPointer = nullptr;
    }
    pCVar2 = pCVar2 + 1;
  } while (i < 4);
  ((CSuspensionSound *)(&this->m_cSuspension))->Stop();
  pCVar1 = (this->m_cReverse).m_piChannel.m_pPointer;
  if (pCVar1 == nullptr) {
    pCVar1 = (this->m_cHorn).m_piChannel.m_pPointer;
  }
  else {
    pCVar1->Release();
    (this->m_cReverse).m_piChannel.m_pPointer = nullptr;
    pCVar1 = (this->m_cHorn).m_piChannel.m_pPointer;
  }
  if (pCVar1 != nullptr) {
    pCVar1->Release();
    (this->m_cHorn).m_piChannel.m_pPointer = nullptr;
  }
  ((CSkidSound *)(&this->m_cSkids))->Stop();
  ((CWheelNoiseSound *)(&this->m_cWheelNoises))->Stop();
  ((COneTimeSound *)(&this->m_cDoor))->Stop();
  ((COneTimeSound *)(&this->m_cBlowout))->Stop();
  ((COneTimeSound *)(&this->m_cWindow))->Stop();
  pCVar1 = (this->m_cFire).m_piChannel.m_pPointer;
  if (pCVar1 == nullptr) {
    pCVar1 = (this->m_cWake).m_piChannel.m_pPointer;
  }
  else {
    pCVar1->Release();
    (this->m_cFire).m_piChannel.m_pPointer = nullptr;
    pCVar1 = (this->m_cWake).m_piChannel.m_pPointer;
  }
  if (pCVar1 != nullptr) {
    pCVar1->Release();
    (this->m_cWake).m_piChannel.m_pPointer = nullptr;
  }
  ((COneTimeSound *)(&this->m_cWaterImpact))->Stop();
  pCVar1 = (this->m_cNitro).m_piChannel.m_pPointer;
  if (pCVar1 == nullptr) {
    this->m_pVSpec = nullptr;
  }
  else {
    pCVar1->Release();
    (this->m_cNitro).m_piChannel.m_pPointer = nullptr;
    this->m_pVSpec = nullptr;
  }
  this->m_bChannelsStarted = false;
  return;
}

// 0x222e88 CVehicleSound::Activate
bool CVehicleSound::Activate(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// VEHICLE_SOUND_DATA data;
	// Hand-written from the asm (0x222e88).
	VEHICLE_SOUND_DATA data;
	piVehicle.m_pPointer->GetSoundData(data); // vtable[27]
	if (data.bRequiresNoSound) return false;
	this->m_piVehicle = piVehicle;
	this->m_prevData = data;
	this->m_bJustActivated = true;
	return true;
}

// 0x222f18 CVehicleSound::Deactivate
void CVehicleSound::Deactivate() {
  if ((this->m_piVehicle).m_pPointer != nullptr) {
    this->Stop();
    (this->m_piVehicle).m_pPointer = nullptr;
  }
  return;
}

// 0x222f50 CVehicleSound::CalculateVolume
float CVehicleSound::CalculateVolume(float rpm, struct SEngGraph &graph) {
	// locals in the PS2 build (incl. inlined callees):
	// float range;
  float range;
  
  range = graph.iMin1;
  if ((rpm < range) || (graph.iMin2 < rpm)) {
    return 0.0f;
  }
  if (rpm < graph.iMax1) {
    return (rpm - range) / (graph.iMax1 - range);
  }
  range = graph.iMax2;
  if (range <= rpm) {
    return 1.0f - (rpm - range) / (graph.iMin2 - range);
  }
  return 1.0f;
}

// 0x222ff8 CVehicleSound::HookUp
void CVehicleSound::HookUp(bool bHooked) {
	// locals in the PS2 build (incl. inlined callees):
	// int sample;
  char cVar1;
  SVehicleSoundSpec *pSVar2;
  
  pSVar2 = this->m_pVSpec;
  if (pSVar2 != (SVehicleSoundSpec *)0x0) {
    if (bHooked) {
      cVar1 = (pSVar2->ssHookUp).iHookUp;
    }
    else {
      cVar1 = (pSVar2->ssHookUp).iUnHook;
    }
    ((COneTimeSound *)(&this->m_cHookUp))->COneTimeSound::Trigger((int)(short)(this->m_pVSpec->ssHookUp).iBank, (int)cVar1, 1.0f, (float)(int)(this->m_pVSpec->ssHookUp).iVolume * 0.01f, AP_VEC<MAv4ref>(*&(this->m_position).m_Vector), AP_VEC<MAv4ref>(*&(this->m_velocity).m_Vector));
  }
  return;
}

// 0x223068 CVehicleSound::DoorOpen
void CVehicleSound::DoorOpen(bool bOpened) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSampleSpec *pSpec;
	// Hand-written from the asm (0x223068).
	SVehicleSoundSpec *spec = this->m_pVSpec;
	if (spec != nullptr) {
		struct SSampleSpec *pSpec = bOpened ? &spec->ssDoorOpen : &spec->ssDoorClose;
		this->m_cDoor.Trigger((int)pSpec->iBank, (int)pSpec->iSample, 1.0f, (float)(int)pSpec->iVolume * 0.01f, AP_VEC<MAv4ref>(this->m_position.m_Vector), AP_VEC<MAv4ref>(this->m_velocity.m_Vector));
	}
}

// 0x2230d8 CVehicleSound::StartEngine
void CVehicleSound::StartEngine() {
  SVehicleSoundSpec *pSVar1;
  
  pSVar1 = this->m_pVSpec;
  if (pSVar1 != (SVehicleSoundSpec *)0x0) {
    ((COneTimeSound *)(&this->m_cIgnition))->COneTimeSound::Trigger((int)(short)(pSVar1->ssIgnition).iBank, (int)(pSVar1->ssIgnition).iSample, 1.0f, (float)(int)(pSVar1->ssIgnition).iVolume * 0.01f, AP_VEC<MAv4ref>(*&(this->m_position).m_Vector), AP_VEC<MAv4ref>(*&(this->m_velocity).m_Vector));
  }
  return;
}

