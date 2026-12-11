// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/OneTimeSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/OneTimeSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21fcf8 COneTimeSound::Trigger
void COneTimeSound::Trigger(int bank, int sample, float pitch, float volume) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	if (this->m_piChannel.m_pPointer == nullptr) {
		this->m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get2DChannel(bank, sample).m_pPointer;
		if (this->m_piChannel.m_pPointer != nullptr) {
			AP_SET4(this->m_vel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(this->m_pos.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			this->m_piChannel.m_pPointer->CSoundChannel::SetCallback((::SoundCallback)&COneTimeSound::SoundCallback, (int)(intptr_t)this);
			this->m_piChannel.m_pPointer->CSoundChannel::Play(pitch, volume);
		}
	}
}

// 0x21fd88 COneTimeSound::COneTimeSound
COneTimeSound::COneTimeSound() {
  (this->m_piChannel).m_pPointer = nullptr;
}

// 0x21fd98 COneTimeSound::~COneTimeSound
COneTimeSound::~COneTimeSound() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
  }
  return;
}

// 0x21fde8 COneTimeSound::Trigger
void COneTimeSound::Trigger(int bank, int sample, float pitch, float volume, MAv4ref position) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	if (this->m_piChannel.m_pPointer == nullptr) {
		this->m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
		if (this->m_piChannel.m_pPointer != nullptr) {
			this->m_pos = position;
			AP_SET4(this->m_vel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			this->m_piChannel.m_pPointer->CSoundChannel::SetCallback((::SoundCallback)&COneTimeSound::SoundCallback, (int)(intptr_t)this);
			this->m_piChannel.m_pPointer->CSoundChannel::Play(pitch, volume, &this->m_pos, &this->m_vel);
		}
	}
}

// 0x21fe90 COneTimeSound::Trigger
void COneTimeSound::Trigger(int bank, int sample, float pitch, float volume, MAv4ref position, MAv4ref velocity) {
	if (this->m_piChannel.m_pPointer == nullptr) {
		this->m_piChannel.m_pPointer = ((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->Get3DChannel(bank, sample).m_pPointer;
		if (this->m_piChannel.m_pPointer != nullptr) {
			this->m_pos = position;
			this->m_vel = velocity;
			this->m_piChannel.m_pPointer->CSoundChannel::SetCallback((::SoundCallback)&COneTimeSound::SoundCallback, (int)(intptr_t)this);
			this->m_piChannel.m_pPointer->CSoundChannel::Play(pitch, volume, &this->m_pos, &this->m_vel);
		}
	}
}

// 0x21ff30 COneTimeSound::Stop
void COneTimeSound::Stop() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    (this->m_piChannel).m_pPointer = nullptr;
  }
  return;
}

// 0x21ff68 COneTimeSound::SoundCallback
void COneTimeSound::SoundCallback(ESoundCallbackCause cause, int param) {
  if (cause == CAUSE_ENDOFSAMPLE) {
    *(uint32_t *)param = 0;
  }
  return;
}

