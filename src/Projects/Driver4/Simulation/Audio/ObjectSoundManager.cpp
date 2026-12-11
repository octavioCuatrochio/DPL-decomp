// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Audio/ObjectSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/ObjectSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21fae8 CObjectSoundManager::Initialise
void CObjectSoundManager::Initialise(struct SGameSoundHeader *pHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SChopper *pChopper;
	SChopper *pChopper = nullptr;
	if (pHeader != nullptr && pHeader->offsetChopper != 0) {
		pChopper = (SChopper *)((char *)&pHeader->headerID + pHeader->offsetChopper);
	}
	if (pChopper == nullptr) {
		this->m_volume = 0.0f;
		this->m_sample = -1;
		this->m_bank = -1;
	} else {
		// PS2 asm: GetEra() on the singleton in slot 0x4e (vtable slot 0x3c, tester confirms GetEra)
		IInitialisationData *initData = (IInitialisationData *)_7hamster_g_aSingletons[0x4e];
		if ((int)initData->GetEra() == 0) {
			this->m_bank = (int)pChopper->iThenBank;
			this->m_sample = (int)pChopper->iThenSample;
			this->m_volume = (float)pChopper->iThenVolume * 0.01f;
		} else {
			this->m_bank = (int)pChopper->iNowBank;
			this->m_sample = (int)pChopper->iNowSample;
			this->m_volume = (float)pChopper->iNowVolume * 0.01f;
		}
	}
}

// 0x21fbe8 CObjectSoundManager::Release
void CObjectSoundManager::Release() {
  this->Silence();
  return;
}

// 0x21fc08 CObjectSoundManager::Silence
void CObjectSoundManager::Silence() {
  CObjectSoundManager *this_00;
  
  this_00 = this;
  do {
    ((CObjectSound *)(this_00->m_channels))->Stop();
    this_00 = (CObjectSoundManager *)(this_00->m_channels + 1);
  } while ((uintptr_t)(this_00) < (uintptr_t)(&this->m_chopper));
  ((COneTimeSound *)(&this->m_chopper))->Stop();
  return;
}

// 0x21fc68 CObjectSoundManager::StartChopper
void CObjectSoundManager::StartChopper(MAv4ref position) {
  ((COneTimeSound *)(&this->m_chopper))->Trigger(this->m_bank, this->m_sample, 1.0f, this->m_volume, position);
  return;
}

// 0x21fca0 CObjectSoundManager::UpdateChopper
void CObjectSoundManager::UpdateChopper(MAv4ref position) {
  if ((this->m_chopper).m_piChannel.m_pPointer != nullptr) {
    AP_COPY4((this->m_chopper).m_pos.m_Vector, position.m_Vector);
  }
  return;
}

// 0x21fcb8 CObjectSoundManager::StopChopper
void CObjectSoundManager::StopChopper() {
  ((COneTimeSound *)(&this->m_chopper))->Stop();
  return;
}

