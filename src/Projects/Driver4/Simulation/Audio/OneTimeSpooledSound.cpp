// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/OneTimeSpooledSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/OneTimeSpooledSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21ff78 COneTimeSpooledSound::RequestBank
void COneTimeSpooledSound::RequestBank(int bank) {
  bool bVar1;
  
  if ((this->m_bPlaying == false) && (this->m_bRequest == false)) {
    this->m_iBank = bank;
    this->m_bRequest = true;
    bVar1 = ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->IsBankLoaded(bank);
    if (bVar1) {
      this->m_bPresent = true;
      this->m_bSpooled = false;
      this->m_bRegistered = false;
    }
    else {
      bVar1 = ((SpooledSoundManager *)(_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager]))->IsBankLoaded(this->m_iBank);
      if (bVar1) {
        this->m_bRegistered = true;
        this->m_bPresent = false;
        this->m_bSpooled = true;
      }
      else {
        this->m_bSpooled = true;
        bVar1 = ((SpooledSoundManager *)(_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager]))->RegisterBank(this->m_iBank);
        this->m_bRegistered = bVar1;
        this->m_bPresent = false;
      }
    }
  }
  return;
}

// 0x220030 COneTimeSpooledSound::Trigger2D
void COneTimeSpooledSound::Trigger2D(int sample, float volume) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	if (m_bPresent == false) {
		Release();
	} else {
		m_iSample = sample;
		m_fVolume = volume;
		m_piObject.m_pPointer = nullptr;
		float zeroPos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&m_velocity, zeroPos, 16);
		memcpy(&m_position, zeroPos, 16);
		CSoundChannel *channel = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get2DChannel(m_iBank, sample).m_pPointer;
		m_piChannel.m_pPointer = channel;
		if (channel == nullptr) {
			Release();
		} else {
			channel->SetCallback((::SoundCallback)&COneTimeSpooledSound::SoundCallback, (int)(intptr_t)this);
			m_piChannel.m_pPointer->Play(1.0f, m_fVolume, &m_position, &m_velocity);
			m_bPlaying = true;
		}
	}
}

// 0x220108 COneTimeSpooledSound::TriggerVocal
void COneTimeSpooledSound::TriggerVocal(int sample, float volume) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	if (m_bPresent == false) {
		Release();
	} else {
		m_iSample = sample;
		m_fVolume = volume;
		m_piObject.m_pPointer = nullptr;
		float zeroPos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&m_velocity, zeroPos, 16);
		memcpy(&m_position, zeroPos, 16);
		CSoundChannel *channel = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->GetVocalChannel(m_iBank, sample, true).m_pPointer;
		m_piChannel.m_pPointer = channel;
		if (channel == nullptr) {
			Release();
		} else {
			channel->SetCallback((::SoundCallback)&COneTimeSpooledSound::SoundCallback, (int)(intptr_t)this);
			m_piChannel.m_pPointer->Play(1.0f, m_fVolume, &m_position, &m_velocity);
			m_bPlaying = true;
		}
	}
}

// 0x2201e8 COneTimeSpooledSound::Step
void COneTimeSpooledSound::Step() {
	bool playing;
	if (m_bRequest == false) {
		playing = m_bPlaying;
	} else if (m_bPresent == false) {
		if (m_bSpooled != false) {
			if (m_bRegistered == false) {
				m_bRegistered = ((SpooledSoundManager *)_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager])->RegisterBank(m_iBank);
			}
			if (!((CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem])->IsBankLoaded(m_iBank)) return;
		}
		m_bPresent = true;
		playing = m_bPlaying;
	} else {
		playing = m_bPlaying;
	}
	if (playing && m_piObject.m_pPointer != nullptr) {
		m_position = m_piObject.m_pPointer->GetPosition();
		m_velocity = m_piObject.m_pPointer->GetVelocity();
	}
}

// 0x2202c0 COneTimeSpooledSound::COneTimeSpooledSound
COneTimeSpooledSound::COneTimeSpooledSound() {
  this->m_iSample = -1;
  (this->m_piChannel).m_pPointer = nullptr;
  (this->m_piObject).m_pPointer = nullptr;
  this->m_iBank = -1;
  this->m_bRequest = false;
  this->m_bSpooled = false;
  this->m_bRegistered = false;
  this->m_bPresent = false;
  this->m_bPlaying = false;
}

// 0x2202f0 COneTimeSpooledSound::~COneTimeSpooledSound
COneTimeSpooledSound::~COneTimeSpooledSound() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
  }
  this->Release();
  return;
}

// 0x220348 COneTimeSpooledSound::IsBankPresent
bool COneTimeSpooledSound::IsBankPresent() {
  return this->m_bPresent;
}

// 0x220350 COneTimeSpooledSound::Trigger3D
void COneTimeSpooledSound::Trigger3D(int sample, float volume, MAv4ref position, MAv4ref velocity) {
	if (m_bPresent == false) {
		Release();
	} else {
		m_position = position;
		m_iSample = sample;
		m_fVolume = volume;
		m_velocity = velocity;
		m_piObject.m_pPointer = nullptr;
		CSoundChannel *channel = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(m_iBank, sample).m_pPointer;
		m_piChannel.m_pPointer = channel;
		if (channel == nullptr) {
			Release();
		} else {
			channel->SetCallback((::SoundCallback)&COneTimeSpooledSound::SoundCallback, (int)(intptr_t)this);
			m_piChannel.m_pPointer->Play(1.0f, m_fVolume, &m_position, &m_velocity);
			m_bPlaying = true;
		}
	}
}

// 0x220408 COneTimeSpooledSound::Stop
void COneTimeSpooledSound::Stop() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    (this->m_piChannel).m_pPointer = nullptr;
  }
  this->Release();
  return;
}

// 0x220448 COneTimeSpooledSound::Release
void COneTimeSpooledSound::Release() {
  if ((this->m_bSpooled != false) && (this->m_bRegistered != false)) {
    ((SpooledSoundManager *)(_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager]))->UnregisterBank(this->m_iBank);
  }
  this->m_bPlaying = false;
  this->m_iSample = -1;
  (this->m_piObject).m_pPointer = nullptr;
  (this->m_piChannel).m_pPointer = nullptr;
  this->m_iBank = -1;
  this->m_bRequest = false;
  this->m_bSpooled = false;
  this->m_bRegistered = false;
  this->m_bPresent = false;
  return;
}

// 0x2204b8 COneTimeSpooledSound::SoundCallback
void COneTimeSpooledSound::SoundCallback(ESoundCallbackCause cause, int param) {
	if (cause == CAUSE_ENDOFSAMPLE) {
		COneTimeSpooledSound *self = (COneTimeSpooledSound *)(intptr_t)param;
		if (self->m_bSpooled != false && self->m_bRegistered != false) {
			((SpooledSoundManager *)_7hamster_g_aSingletons[ESingletonType_SpooledSoundManager])->UnregisterBank(self->m_iBank);
		}
		self->m_bPlaying = false;
		self->m_iSample = -1;
		self->m_piObject.m_pPointer = nullptr;
		self->m_piChannel.m_pPointer = nullptr;
		self->m_iBank = -1;
		self->m_bRequest = false;
		self->m_bSpooled = false;
		self->m_bRegistered = false;
		self->m_bPresent = false;
	}
}

