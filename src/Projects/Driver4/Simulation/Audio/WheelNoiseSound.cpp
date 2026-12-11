// STATUS: PORTED fails: 0x224b88 Start (SetCallback args: function pointer and this-as-int userParam are unmappable in the tester; code matches asm; tester?)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/WheelNoiseSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/WheelNoiseSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x224b88 CWheelNoiseSound::Start
bool CWheelNoiseSound::Start(VEHICLE_SOUND_DATA &data) {
	// locals in the PS2 build (incl. inlined callees):
	// int sample;
	// struct MAv4 *position;
	// struct MAv4 *velocity;
	CWheelSoundManager *manager = (CWheelSoundManager *)_7hamster_g_aSingletons[ESingletonType_WheelSoundManager];
	m_piManager.m_pPointer = manager;
	m_position = data.v4Position;
	m_velocity = data.v4Velocity;
	m_sample = 0;
	int bank = manager->GetSurfaceNoiseBank();
	int sample = m_sample;
	m_cWheelNoise.Release();
	m_cWheelNoise.m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
	bool got = false;
	if (m_cWheelNoise.m_piChannel.m_pPointer != nullptr) {
		m_cWheelNoise.m_desiredSample = sample;
		m_cWheelNoise.m_sample = sample;
		got = true;
	}
	if (got && m_cWheelNoise.m_piChannel.m_pPointer != nullptr) {
		m_cWheelNoise.m_pitch = 0.0f;
		m_cWheelNoise.m_volume = 0.0f;
		m_cWheelNoise.m_position = m_position;
		m_cWheelNoise.m_velocity = m_velocity;
		m_cWheelNoise.m_pPosition = &m_position;
		m_cWheelNoise.m_pVelocity = &m_velocity;
		m_cWheelNoise.m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CSound3DWrapper::SoundCallback, (int)(intptr_t)&m_cWheelNoise);
		m_cWheelNoise.m_piChannel.m_pPointer->Play(m_cWheelNoise.m_pitch, m_cWheelNoise.m_volume, &m_cWheelNoise.m_position, &m_cWheelNoise.m_velocity);
	}
	return true;
}

// 0x224c90 CWheelNoiseSound::Update
void CWheelNoiseSound::Update(VEHICLE_SOUND_DATA &data) {
	// locals in the PS2 build (incl. inlined callees):
	// float volume;
	// float pitch;
	// float speed;
	// MAreal x;
	// struct SSurfaceInfo si[4];
	// bool blown[4];
	// bool bHaveWheel;
	// int wheel;
	// int i;
	CWheelSoundManager *manager = m_piManager.m_pPointer;
	if (manager == nullptr) return;
	float absSpeed = fabsf(data.fSpeed);
	m_position = data.v4Position;
	m_velocity = data.v4Velocity;
	float volume = 0.0f;
	float pitch = 0.0f;
	if (2.5f < absSpeed) {
		bool blown[4];
		SSurfaceInfo si[4];
		memset(si, 0, sizeof(si));  // PS2 stack is zero in the test when the (mocked) query does not write
		blown[0] = data.wheeldamage[2].blowntyre;
		blown[1] = data.wheeldamage[0].blowntyre;
		blown[2] = data.wheeldamage[3].blowntyre;
		blown[3] = data.wheeldamage[1].blowntyre;
		bool anyQueried = false;
		const int wheelOf[4] = {2, 0, 3, 1};  // wheel index (damage / surface slot) for si[0..3]
		for (int i = 0; i < 4; i++) {
			int w = wheelOf[i];
			if (!data.wheeldamage[w].wheeloff) {
				manager->QuerySurfaceNoise(data.iSurfaceTypes[w], blown[i], si[i]);
				anyQueried = true;
			} else {
				si[i].prio = 0;
				si[i].sample = -1;
			}
		}
		if (anyQueried) {
			int best = 0;
			for (int i = 1; i < 4; i++) {
				if (si[best].prio < si[i].prio) best = i;
			}
			int sample = si[best].sample;
			if (sample >= 0) {
				if (m_sample != sample) {
					m_cWheelNoise.m_desiredSample = sample;
					m_sample = sample;
				}
				pitch = si[best].pitch;
				float rate = blown[best] ? 0.1f : 0.016666668f;
				float x = absSpeed - 2.5f;
				x = x > 0.0f ? x : 0.0f;  // max.s
				x = x * rate;
				x = x < 1.0f ? x : 1.0f;  // min.s
				volume = x * si[best].volume;
			}
		}
	}
	m_cWheelNoise.m_volume = volume;
	m_cWheelNoise.m_pitch = pitch;
}

// 0x224ee0 CWheelNoiseSound::Commit
void CWheelNoiseSound::Commit() {
  CSoundChannel *this_00;
  MAv4 *pMVar1;
  int sample;
  int iVar2;
  bool changeLoopingSample;
  float fVar4;
  float fVar5;
  float fVar6;
  
  if ((this->m_piManager).m_pPointer != nullptr) {
    this_00 = (this->m_cWheelNoise).m_piChannel.m_pPointer;
    if (this_00 != nullptr) {
      pMVar1 = (this->m_cWheelNoise).m_pPosition;
      sample = (this->m_cWheelNoise).m_desiredSample;
      fVar4 = AP_F4(pMVar1->m_Vector)[1];
      fVar5 = AP_F4(pMVar1->m_Vector)[2];
      fVar6 = AP_F4(pMVar1->m_Vector)[3];
      iVar2 = (this->m_cWheelNoise).m_sample;
      AP_SET4((this->m_cWheelNoise).m_position.m_Vector, AP_F4(pMVar1->m_Vector)[0], fVar4, fVar5, fVar6);
      pMVar1 = (this->m_cWheelNoise).m_pVelocity;
      fVar4 = AP_F4(pMVar1->m_Vector)[1];
      fVar5 = AP_F4(pMVar1->m_Vector)[2];
      fVar6 = AP_F4(pMVar1->m_Vector)[3];
      AP_SET4((this->m_cWheelNoise).m_velocity.m_Vector, AP_F4(pMVar1->m_Vector)[0], fVar4, fVar5, fVar6);
      if (sample != iVar2) {
        changeLoopingSample = this_00->ChangeLoopingSample(sample);
        if (!changeLoopingSample) {
          ((CSoundChannel *)((this->m_cWheelNoise).m_piChannel.m_pPointer))->SetPitch(0.0f);
          ((CSoundChannel *)((this->m_cWheelNoise).m_piChannel.m_pPointer))->SetVolume(0.0f);
          (this->m_cWheelNoise).m_sample = -1;
          (this->m_cWheelNoise).m_desiredSample = -1;
          return;
        }
        (this->m_cWheelNoise).m_sample = (this->m_cWheelNoise).m_desiredSample;
      }
      if (-1 < (this->m_cWheelNoise).m_sample) {
        ((CSoundChannel *)((this->m_cWheelNoise).m_piChannel.m_pPointer))->SetPitch((this->m_cWheelNoise).m_pitch);
        ((CSoundChannel *)((this->m_cWheelNoise).m_piChannel.m_pPointer))->SetVolume((this->m_cWheelNoise).m_volume);
      }
    }
  }
  return;
}

// 0x224fa8 CWheelNoiseSound::CWheelNoiseSound
CWheelNoiseSound::CWheelNoiseSound() {
                    /* end of inlined section */
  (this->m_cWheelNoise).m_piChannel.m_pPointer = nullptr;
  (this->m_piManager).m_pPointer = nullptr;
}

// 0x224fb8 CWheelNoiseSound::~CWheelNoiseSound
CWheelNoiseSound::~CWheelNoiseSound() {
  this->Stop();
  ((CSound3DWrapper *)(&this->m_cWheelNoise))->Release();
  return;
}

// 0x225008 CWheelNoiseSound::Stop
void CWheelNoiseSound::Stop() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_cWheelNoise).m_piChannel.m_pPointer;
  if (this_00 == nullptr) {
    (this->m_piManager).m_pPointer = nullptr;
  }
  else {
    this_00->Release();
    (this->m_cWheelNoise).m_piChannel.m_pPointer = nullptr;
    (this->m_piManager).m_pPointer = nullptr;
  }
  return;
}

