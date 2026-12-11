// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/VirtualVehicleSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/VirtualVehicleSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <math.h>

// 0x224120 CVirtualVehicleSound::CVirtualVehicleSound
CVirtualVehicleSound::CVirtualVehicleSound() {
  CSound3DWrapper *pCVar1;
  int iVar2;

  iVar2 = 3;
  pCVar1 = this->m_cLoadedEngine;
  do {
    (pCVar1->m_piChannel).m_pPointer = nullptr;
    iVar2 = iVar2 + -1;
    pCVar1 = pCVar1 + 1;
  } while (iVar2 != -1);
  (this->m_cMasterVolume).decStep = 0.25f;
  (this->m_cMasterVolume).maxVal = 1.0f;
  (this->m_piVehicle).m_pPointer = nullptr;
  this->m_pVSpec = nullptr;
  this->m_bInUse = false;
  (this->m_cMasterVolume).target = 0.0f;
  (this->m_cMasterVolume).value = 0.0f;
  (this->m_cMasterVolume).incStep = 0.25f;
  (this->m_cMasterVolume).minVal = 0.0f;
}

// 0x2241a8 CVirtualVehicleSound::Activate
bool CVirtualVehicleSound::Activate(struct CAutoPtr_const_AIVirtualVehicleClass_int_ piVehicle) {
	CVehicleSpecification *pSpec = (CVehicleSpecification *)piVehicle.m_pPointer->m_piVehicleSpecification.m_pPointer;
	if (pSpec != (CVehicleSpecification *)0x0) {
		IVehicleSoundSpecManager *pManager = (IVehicleSoundSpecManager *)_7hamster_g_aSingletons[ESingletonType_VehicleSoundSpecManager];
		tVehicleModelUID tType = pSpec->GetVehicleType();
		this->m_pVSpec = pManager->GetVehicleSoundSpec(tType);
		if (this->m_pVSpec != nullptr) {
			this->m_piVehicle.m_pPointer = piVehicle.m_pPointer;
			this->m_bInUse = true;
			float fMin = this->m_cMasterVolume.minVal;
			if (1.0f < fMin || this->m_cMasterVolume.maxVal < 1.0f) {
				// min wins when 1.0 < min; otherwise (max < 1.0) the max
				this->m_cMasterVolume.target = (1.0f < fMin) ? fMin : this->m_cMasterVolume.maxVal;
			} else {
				this->m_cMasterVolume.target = 1.0f;
			}
			this->Start();
			return true;
		}
	}
	return false;
}

// 0x224270 CVirtualVehicleSound::Update
void CVirtualVehicleSound::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// float rpm;
	// float sqld;
	// uint i;
	// float volume;
	bool bUpdateEngines = true;
	if (this->m_piVehicle.m_pPointer == nullptr) {
		if (this->m_bInUse == false) {
			bUpdateEngines = false;
		} else {
			float fVolume = this->m_cMasterVolume.value;
			float *pos = AP_F4(this->m_position);
			float *vel = AP_F4(this->m_velocity);
			float newPos[4];
			for (int k = 0; k < 4; ++k) newPos[k] = vu0_add(pos[k], vel[k]);
			memcpy(pos, newPos, 16);
			if (fVolume == 0.0f) {
				this->Stop();
				this->m_bInUse = false;
			}
			bUpdateEngines = this->m_bInUse != false;
		}
	} else {
		MAv4 vPosition = this->m_piVehicle.m_pPointer->GetPosition();
		memcpy(AP_F4(this->m_position), AP_F4(vPosition), 16);
		MAv4 vVelocity = this->m_piVehicle.m_pPointer->GetVelocity();
		this->m_bInUse = true;
		memcpy(AP_F4(this->m_velocity), AP_F4(vVelocity), 16);
		float *v = AP_F4(vVelocity);
		float sq[4];
		for (int k = 0; k < 4; ++k) sq[k] = vu0_mul(v[k], v[k]);
		float sum = vu0_add(sq[0], sq[1]);
		sum = vu0_add(sum, sq[2]);
		sum = vu0_add(sum, sq[3]);
		this->m_cGearbox.Step(sqrtf(sum), 1.0f, false, false, true);
		bUpdateEngines = this->m_bInUse != false;
	}
	if (bUpdateEngines) {
		float rpm = this->m_cGearbox.GetRPM();
		float load = this->m_cGearbox.GetEngineLoad();
		float sqrtLoad = sqrtf(fabsf(load));  // PS2 FPU: sqrt of a negative gives sqrt(|x|)
		for (uint32 i = 0; i < this->m_nLoadedEngines; ++i) {
			float fVolume = this->CalculateVolume(rpm, this->m_pVSpec->esLoaded.sGraphs[i]);
			this->m_cLoadedEngine[i].m_pitch = rpm / this->m_pVSpec->esLoaded.sGraphs[i].iRPM;
			this->m_cLoadedEngine[i].m_volume = fVolume * sqrtLoad * 0.01f * (float)(int)this->m_pVSpec->esLoaded.iVolume * this->m_cMasterVolume.value;
		}
	}
	CNumberSlew *pSlew = &this->m_cMasterVolume;
	float value = pSlew->value;
	float target = pSlew->target;
	if (value < target) {
		value = value + pSlew->incStep;
		pSlew->value = value;
		if (target < value) pSlew->value = target;
	} else if (target < value) {
		value = value - pSlew->decStep;
		pSlew->value = value;
		if (value < target) pSlew->value = target;
	}
	value = pSlew->value;
	if (value < pSlew->minVal) {
		pSlew->value = pSlew->minVal;
	} else if (pSlew->maxVal < value) {
		pSlew->value = pSlew->maxVal;
	}
}

// 0x2244e8 CVirtualVehicleSound::Commit
void CVirtualVehicleSound::Commit() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  CSoundChannel *this_00;
  MAv4 *pPosition;
  MAv4 *pVelocity;
  int sample;
  int sample2;
  bool changeLoopingSample;
  uint uVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  CSound3DWrapper *pCVar9;
  uint uVar10;
  
  if ((this->m_bInUse != false) && (uVar10 = 0, this->m_nLoadedEngines != 0)) {
    pCVar9 = this->m_cLoadedEngine;
    do {
      this_00 = (pCVar9->m_piChannel).m_pPointer;
      if (this_00 == nullptr) {
        uVar5 = this->m_nLoadedEngines;
      }
      else {
        pPosition = pCVar9->m_pPosition;
        pVelocity = pCVar9->m_pVelocity;
        fVar6 = AP_F4(pPosition->m_Vector)[1];
        fVar7 = AP_F4(pPosition->m_Vector)[2];
        fVar8 = AP_F4(pPosition->m_Vector)[3];
        sample = pCVar9->m_desiredSample;
        AP_SET4((pCVar9->m_position).m_Vector, AP_F4(pPosition->m_Vector)[0], fVar6, fVar7, fVar8);
        sample2 = pCVar9->m_sample;
        fVar6 = AP_F4(pVelocity->m_Vector)[1];
        fVar7 = AP_F4(pVelocity->m_Vector)[2];
        fVar8 = AP_F4(pVelocity->m_Vector)[3];
        AP_SET4((pCVar9->m_velocity).m_Vector, AP_F4(pVelocity->m_Vector)[0], fVar6, fVar7, fVar8);
        if (sample == sample2) {
LAB_00224590:
          if (pCVar9->m_sample < 0) {
            uVar5 = this->m_nLoadedEngines;
            goto LAB_002245b8;
          }
          ((CSoundChannel *)((pCVar9->m_piChannel).m_pPointer))->SetPitch(pCVar9->m_pitch);
          ((CSoundChannel *)((pCVar9->m_piChannel).m_pPointer))->SetVolume(pCVar9->m_volume);
        }
        else {
          changeLoopingSample = this_00->ChangeLoopingSample(sample);
          if (changeLoopingSample) {
            pCVar9->m_sample = pCVar9->m_desiredSample;
            goto LAB_00224590;
          }
          ((CSoundChannel *)((pCVar9->m_piChannel).m_pPointer))->SetPitch(0.0f);
          ((CSoundChannel *)((pCVar9->m_piChannel).m_pPointer))->SetVolume(0.0f);
          pCVar9->m_desiredSample = -1;
          pCVar9->m_sample = -1;
        }
        uVar5 = this->m_nLoadedEngines;
      }
LAB_002245b8:
      uVar10 = uVar10 + 1;
      pCVar9 = pCVar9 + 1;
    } while (uVar10 < uVar5);
  }
  return;
}

// 0x2245e8 CVirtualVehicleSound::Start
void CVirtualVehicleSound::Start() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// struct MAv4 *position;
	// struct MAv4 *velocity;
	// MAreal result;
	MAv4 vPosition = this->m_piVehicle.m_pPointer->GetPosition();
	memcpy(AP_F4(this->m_position), AP_F4(vPosition), 16);
	MAv4 vVelocity = this->m_piVehicle.m_pPointer->GetVelocity();
	memcpy(AP_F4(this->m_velocity), AP_F4(vVelocity), 16);
	this->m_nLoadedEngines = 0;
	SEngineSpec &spec = this->m_pVSpec->esLoaded;
	if (spec.iBank >= 0 && spec.iSamples[0] >= 0) {
		uint32 i = 0;
		do {
			CSound3DWrapper &wrapper = this->m_cLoadedEngine[i];
			int bank = spec.iBank;
			int sample = spec.iSamples[i];
			wrapper.Release();
			wrapper.m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
			bool got = false;
			if (wrapper.m_piChannel.m_pPointer != nullptr) {
				wrapper.m_desiredSample = sample;
				wrapper.m_sample = sample;
				got = true;
			}
			if (got && wrapper.m_piChannel.m_pPointer != nullptr) {
				memcpy(AP_F4(wrapper.m_position), AP_F4(this->m_position), 16);
				wrapper.m_pPosition = &this->m_position;
				wrapper.m_pitch = 0.0f;
				wrapper.m_volume = 0.0f;
				memcpy(AP_F4(wrapper.m_velocity), AP_F4(this->m_velocity), 16);
				wrapper.m_pVelocity = &this->m_velocity;
				wrapper.m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CSound3DWrapper::SoundCallback, (int)(intptr_t)&wrapper);
				wrapper.m_piChannel.m_pPointer->Play(wrapper.m_pitch, wrapper.m_volume, &wrapper.m_position, &wrapper.m_velocity);
			}
			this->m_nLoadedEngines = this->m_nLoadedEngines + 1;
			++i;
		} while (i < 4 && spec.iSamples[i] >= 0);
	}
	float *v = AP_F4(this->m_velocity);
	float sq[4];
	for (int k = 0; k < 4; ++k) sq[k] = vu0_mul(v[k], v[k]);
	float sum = vu0_add(sq[0], sq[1]);
	sum = vu0_add(sum, sq[2]);
	sum = vu0_add(sum, sq[3]);
	this->InitialiseGearbox(sqrtf(sum));
}

// 0x2247d0 CVirtualVehicleSound::InitialiseGearbox
void CVirtualVehicleSound::InitialiseGearbox(float velocity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SEngineAndGearBoxConfig gc;
	// float maxForwardSpeed;
	// float maxForwardSpeed2;
	// MAreal x;
	// MAreal y;
  IVehicleSpecification *pIVar1;
  float fVar2;
  float fVar3;
  SEngineAndGearBoxConfig gc;
  
  pIVar1 = (((this->m_piVehicle).m_pPointer)->m_piVehicleSpecification).m_pPointer;
  gc.m_idleRpm = BITCAST(MAreal,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x28].data);
  gc.m_redlineRpm = BITCAST(MAreal,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x2a].data);
  gc.m_impulseScale = BITCAST(MAreal,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x2b].data);
  gc.m_revUpFactor = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x2c].data) * 0.04f;
  gc.m_revUpFactor2 = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x2d].data) * 0.04f;
  gc.m_revDownFactor = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x2e].data) * 0.04f;
  gc.m_revDownFactor2 = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x2f].data) * 0.04f;
  gc.m_numGears = (int)(BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x11a].data));
  gc.m_ratios[0] = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x113].data);
  gc.m_ratios[1] = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x114].data);
  gc.m_ratios[2] = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x115].data);
  gc.m_ratios[3] = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x116].data);
  gc.m_ratios[4] = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x117].data);
  gc.m_ratios[5] = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x118].data);
  gc.m_ratios[6] = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x119].data);
  gc.m_changeDownFactor = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0xb8].data);
  gc.m_changeUpFactor = 0.95f;
  gc.m_kickDownFactor = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0xb9].data);
  gc.m_blipFactor = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0xba].data);
  gc.m_hasReverse = true;
  gc.m_isBike = false;
  fVar3 = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0xa0].data) * 0.44701928f;
  fVar2 = BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0x12].data) * 0.303125f *
          0.44444448f;
  ((CEngineAndGearBox *)(&this->m_cGearbox))->Initialise(&gc, velocity, BITCAST(float,(pIVar1->m_HandlingMagicVals).m_TweakVals[0xbb].data) * 0.44444448f, BITCAST(float,BITCAST(int,fVar3) * (uint)(fVar3 < fVar2) | BITCAST(int,fVar2) * (uint)(fVar3 >= fVar2)));
  ((CEngineAndGearBox *)(&this->m_cGearbox))->Step(velocity, 1.0f, false, false, true);
  return;
}

// 0x224948 CVirtualVehicleSound::~CVirtualVehicleSound
CVirtualVehicleSound::~CVirtualVehicleSound() {
  bool bVar1;
  CSound3DWrapper *this_00;
  
                    /* end of inlined section */
  this->Stop();
  if ((this != (CVirtualVehicleSound *)0xffffff50) && (this->m_cLoadedEngine != (CSound3DWrapper *)&this->m_nLoadedEngines)) {
    this_00 = this->m_cLoadedEngine + 3;
    do {
      this_00->Release();
      bVar1 = this->m_cLoadedEngine != this_00;
      this_00 = this_00 + -1;
    } while (bVar1);
  }

  return;
}

// 0x2249e0 CVirtualVehicleSound::Deactivate
void CVirtualVehicleSound::Deactivate(bool bStopNow) {
  float fVar1;
  
  (this->m_piVehicle).m_pPointer = nullptr;
  if (bStopNow) {
    this->Stop();
  }
  else {
    fVar1 = (this->m_cMasterVolume).minVal;
    if (fVar1 <= 0.0f) {
      fVar1 = (this->m_cMasterVolume).maxVal;
      if (fVar1 < 0.0f) {
        (this->m_cMasterVolume).target = fVar1;
      }
      else {
        (this->m_cMasterVolume).target = 0.0f;
      }
    }
    else {
      (this->m_cMasterVolume).target = fVar1;
    }
  }
  return;
}

// 0x224a40 CVirtualVehicleSound::Reactivate
void CVirtualVehicleSound::Reactivate(struct CAutoPtr_const_AIVirtualVehicleClass_int_ piVehicle) {
  float fVar1;
  
  if ((this->m_piVehicle).m_pPointer == nullptr) {
    fVar1 = (this->m_cMasterVolume).minVal;
    (this->m_piVehicle).m_pPointer = piVehicle.m_pPointer;
    if ((1.0f < fVar1) || (fVar1 = (this->m_cMasterVolume).maxVal, fVar1 < 1.0f)) {
      (this->m_cMasterVolume).target = fVar1;
      return;
    }
    (this->m_cMasterVolume).target = 1.0f;
  }
  return;
}

// 0x224a90 CVirtualVehicleSound::Stop
void CVirtualVehicleSound::Stop() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  CSoundChannel *this_00;
  CSound3DWrapper *pCVar1;
  uint i;
  
  pCVar1 = this->m_cLoadedEngine;
  i = 0;
  do {
    this_00 = (pCVar1->m_piChannel).m_pPointer;
    i = i + 1;
    if (this_00 != nullptr) {
      this_00->Release();
      (pCVar1->m_piChannel).m_pPointer = nullptr;
    }
    pCVar1 = pCVar1 + 1;
  } while (i < 4);
  return;
}

// 0x224ae0 CVirtualVehicleSound::CalculateVolume
float CVirtualVehicleSound::CalculateVolume(float rpm, struct SEngGraph &graph) {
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

