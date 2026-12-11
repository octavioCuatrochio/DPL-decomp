// STATUS: PORTED fails: 0x220dd0 Start (SetCallback args: function pointer and &m_cSkid-as-int userParam are unmappable in the tester; code matches asm; tester?)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/SkidSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/SkidSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x220dd0 CSkidSound::Start
bool CSkidSound::Start(VEHICLE_SOUND_DATA &data, uint32 vehicleType) {
	CWheelSoundManager *manager = (CWheelSoundManager *)_7hamster_g_aSingletons[ESingletonType_WheelSoundManager];
	m_piManager.m_pPointer = manager;
	m_position = data.v4Position;
	m_sample = 0;
	m_vehicleType = vehicleType;
	m_velocity = data.v4Velocity;
	int bank = manager->GetWheelSkidBank();
	int sample = m_sample;
	m_cSkid.Release();
	m_cSkid.m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
	if (m_cSkid.m_piChannel.m_pPointer != nullptr) {
		m_cSkid.m_desiredSample = sample;
		m_cSkid.m_sample = sample;
		m_cSkid.m_pitch = 0.0f;
		m_cSkid.m_volume = 0.0f;
		m_cSkid.m_position = m_position;
		m_cSkid.m_velocity = m_velocity;
		m_cSkid.m_pPosition = &m_position;
		m_cSkid.m_pVelocity = &m_velocity;
		m_cSkid.m_piChannel.m_pPointer->SetCallback((::SoundCallback)&CSound3DWrapper::SoundCallback, (int)(intptr_t)&m_cSkid);
		m_cSkid.m_piChannel.m_pPointer->Play(m_cSkid.m_pitch, m_cSkid.m_volume, &m_cSkid.m_position, &m_cSkid.m_velocity);
	}
	return true;
}

// 0x220ee0 CSkidSound::Update
void CSkidSound::Update(VEHICLE_SOUND_DATA &data) {
	SSurfaceInfo sSkid[2];
	memset(sSkid, 0, sizeof(sSkid));
	if (m_piManager.m_pPointer == nullptr) {
		return;
	}
	float skid = data.fSkidding[1];
	m_position = data.v4Position;
	float volume = 0.0f;
	float pitch = 0.0f;
	m_velocity = data.v4Velocity;
	if (0.2f < skid) {
		if (data.wheeldamage[3].wheeloff == false) {
			m_piManager.m_pPointer->QueryWheelSkid(m_vehicleType, data.iSurfaceTypes[3], data.wheeldamage[3].blowntyre, sSkid[0]);
		} else {
			sSkid[0].prio = 0;
			sSkid[0].sample = -1;
		}
		if (data.wheeldamage[1].wheeloff == false) {
			m_piManager.m_pPointer->QueryWheelSkid(m_vehicleType, data.iSurfaceTypes[1], data.wheeldamage[1].blowntyre, sSkid[1]);
		} else {
			sSkid[1].prio = 0;
			sSkid[1].sample = -1;
		}
		int idx = 1;
		if (sSkid[1].prio < sSkid[0].prio) {
			idx = 0;
		}
		int sample = sSkid[idx].sample;
		if (sample < 0) {
			m_cSkid.m_volume = 0.0f;
			m_cSkid.m_pitch = 0.0f;
			return;
		}
		if (m_sample != sample) {
			m_cSkid.m_desiredSample = sample;
			m_sample = sample;
		}
		float v = skid - 0.2f;
		if (!(v > 0.0f)) {
			v = 0.0f;
		}
		volume = v * (sSkid[idx].volume * 1.25f);
		pitch = sSkid[idx].pitch;
	}
	m_cSkid.m_volume = volume;
	m_cSkid.m_pitch = pitch;
}

// 0x221040 CSkidSound::Commit
void CSkidSound::Commit() {
  CSoundChannel *this_00;
  MAv4 *pMVar1;
  int sample;
  int iVar2;
  bool changeLoopingSample;
  float fVar4;
  float fVar5;
  float fVar6;
  
  if ((this->m_piManager).m_pPointer != nullptr) {
    this_00 = (this->m_cSkid).m_piChannel.m_pPointer;
    if (this_00 != nullptr) {
      pMVar1 = (this->m_cSkid).m_pPosition;
      sample = (this->m_cSkid).m_desiredSample;
      fVar4 = AP_F4(pMVar1->m_Vector)[1];
      fVar5 = AP_F4(pMVar1->m_Vector)[2];
      fVar6 = AP_F4(pMVar1->m_Vector)[3];
      iVar2 = (this->m_cSkid).m_sample;
      AP_SET4((this->m_cSkid).m_position.m_Vector, AP_F4(pMVar1->m_Vector)[0], fVar4, fVar5, fVar6);
      pMVar1 = (this->m_cSkid).m_pVelocity;
      fVar4 = AP_F4(pMVar1->m_Vector)[1];
      fVar5 = AP_F4(pMVar1->m_Vector)[2];
      fVar6 = AP_F4(pMVar1->m_Vector)[3];
      AP_SET4((this->m_cSkid).m_velocity.m_Vector, AP_F4(pMVar1->m_Vector)[0], fVar4, fVar5, fVar6);
      if (sample != iVar2) {
        changeLoopingSample = this_00->ChangeLoopingSample(sample);
        if (!changeLoopingSample) {
          ((CSoundChannel *)((this->m_cSkid).m_piChannel.m_pPointer))->SetPitch(0.0f);
          ((CSoundChannel *)((this->m_cSkid).m_piChannel.m_pPointer))->SetVolume(0.0f);
          (this->m_cSkid).m_sample = -1;
          (this->m_cSkid).m_desiredSample = -1;
          return;
        }
        (this->m_cSkid).m_sample = (this->m_cSkid).m_desiredSample;
      }
      if (-1 < (this->m_cSkid).m_sample) {
        ((CSoundChannel *)((this->m_cSkid).m_piChannel.m_pPointer))->SetPitch((this->m_cSkid).m_pitch);
        ((CSoundChannel *)((this->m_cSkid).m_piChannel.m_pPointer))->SetVolume((this->m_cSkid).m_volume);
      }
    }
  }
  return;
}

// 0x221108 CSkidSound::CSkidSound
CSkidSound::CSkidSound() {
                    /* end of inlined section */
  (this->m_cSkid).m_piChannel.m_pPointer = nullptr;
  (this->m_piManager).m_pPointer = nullptr;
}

// 0x221118 CSkidSound::~CSkidSound
CSkidSound::~CSkidSound() {
  this->Stop();
  ((CSound3DWrapper *)(&this->m_cSkid))->Release();
  return;
}

// 0x221168 CSkidSound::Stop
void CSkidSound::Stop() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_cSkid).m_piChannel.m_pPointer;
  if (this_00 == nullptr) {
    (this->m_piManager).m_pPointer = nullptr;
  }
  else {
    this_00->Release();
    (this->m_cSkid).m_piChannel.m_pPointer = nullptr;
    (this->m_piManager).m_pPointer = nullptr;
  }
  return;
}

