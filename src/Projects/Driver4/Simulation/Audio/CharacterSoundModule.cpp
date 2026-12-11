// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Audio/CharacterSoundModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/CharacterSoundModule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21cb50 CharacterSoundModule::~CharacterSoundModule
CharacterSoundModule::~CharacterSoundModule() {
  bool bVar1;
  
  switch(this->m_eState) {
  case EState__520_10378__EState_Loading:
    do {
      bVar1 = ((CharacterSoundLoader *)(this->m_pLoader))->AreYouDoneYet();
    } while (!bVar1);
    break;
  case EState_Transferring:
    do {
      bVar1 = ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->IsBankLoadedFromMemoryYet(this->m_bankID);
    } while (!bVar1);
    break;
  case EState_Playing:
    ((COneTimeSound *)(&this->m_sound))->Stop();
    ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->UnloadBankFromMemory(this->m_bankID);
  default:
    goto LAB_0021cc1c;
  }
  ((CharacterSoundLoader *)(this->m_pLoader))->Finished();
LAB_0021cc1c:
  ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->ReleaseSoundMemory(this->m_addr);

  return;
}

// 0x21cc68 CharacterSoundModule::Step
void CharacterSoundModule::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SNDBankHeader *pSBK;
	this->m_iCounter = this->m_iCounter + 1;
	switch (this->m_eState) {
	case EState__520_10378__EState_Load:
		if (this->m_piMovingObject.m_pPointer != nullptr) {
			if (!this->m_pLoader->IsBusy()) {
				this->m_pLoader->Load(this->m_characterType, this->m_iSample);
				this->m_eState = EState__520_10378__EState_Loading;
				return;
			}
			if (this->m_iCounter < 0x33) {
				return;
			}
		}
		this->Terminate();
		return;
	case EState__520_10378__EState_Loading:
		if (!this->m_pLoader->AreYouDoneYet()) {
			return;
		}
		if (this->m_piMovingObject.m_pPointer == nullptr) {
			this->m_pLoader->Finished();
		} else if (this->m_iCounter < 0x33) {
			void *pData = this->m_pLoader->GetDataPointer();
			SNDBankHeader *pSBK = (SNDBankHeader *)pData;
			uint32 dataOffset = pSBK->dataOffset;
			uint32 dataSize = pSBK->dataSize;
			if (((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->LoadBankFromMemory(this->m_addr, this->m_bankID, pData, dataOffset + dataSize)) {
				this->m_eState = EState_Transferring;
				return;
			}
			this->m_pLoader->Finished();
		} else {
			this->m_pLoader->Finished();
		}
		this->Terminate();
		return;
	case EState_Transferring:
		if (!((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->IsBankLoadedFromMemoryYet(this->m_bankID)) {
			return;
		}
		this->m_pLoader->Finished();
		if (this->m_piMovingObject.m_pPointer == nullptr) {
			((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->UnloadBankFromMemory(this->m_bankID);
			this->Terminate();
			return;
		}
		{
			MAv4 position = this->m_piMovingObject.m_pPointer->GetPosition();
			MAv4 velocity = this->m_piMovingObject.m_pPointer->GetVelocity();
			MAv4ref positionRef;
			positionRef.m_Vector = position.m_Vector;
			MAv4ref velocityRef;
			velocityRef.m_Vector = velocity.m_Vector;
			this->m_sound.Trigger(this->m_bankID, 0, 1.0f, this->m_fVolume, positionRef, velocityRef);
		}
		this->m_eState = EState_Playing;
		return;
	case EState_Playing:
		if (this->m_sound.m_piChannel.m_pPointer == nullptr) {
			((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->UnloadBankFromMemory(this->m_bankID);
			this->Terminate();
		} else if (this->m_piMovingObject.m_pPointer == nullptr) {
			this->m_sound.Stop();
		} else {
			this->m_sound.m_pos = this->m_piMovingObject.m_pPointer->GetPosition();
			this->m_sound.m_vel = this->m_piMovingObject.m_pPointer->GetVelocity();
		}
		return;
	default:
		return;
	}
}

// 0x21cfd0 CharacterSoundModule::CharacterSoundModule
CharacterSoundModule::CharacterSoundModule(struct CharacterSoundLoader *pLoader, int bankID) {
  uint uVar1;
  
                    /* end of inlined section */

  this->m_pLoader = pLoader;
  uVar1 = ((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->CSoundSystem::AllocateSoundMemory(0x4000);
  this->m_addr = uVar1;
  this->m_bankID = bankID;
  this->m_iSample = -1;
  (this->m_piMovingObject).m_pPointer = (IMovingObject *)0x0;
  this->m_characterType = (ECharacterType)(0);
  this->m_eState = EState__520_10378__EState_Idle;
}

// 0x21d040 CharacterSoundModule::Play
void CharacterSoundModule::Play(struct CAutoPtr_const_IMovingObject_int_ piMovingObject, ECharacterType characterType, int iSample, float volume) {
  (this->m_piMovingObject).m_pPointer = piMovingObject.m_pPointer;
  this->m_characterType = characterType;
  this->m_iSample = iSample;
  this->m_fVolume = volume;
  this->m_eState = EState__520_10378__EState_Load;
  this->m_iCounter = 0;
  return;
}

// 0x21d060 CharacterSoundModule::Stop
void CharacterSoundModule::Stop() {
  (this->m_piMovingObject).m_pPointer = nullptr;
  return;
}

// 0x21d068 CharacterSoundModule::Terminate
void CharacterSoundModule::Terminate() {
  this->m_eState = EState__520_10378__EState_Idle;
  this->m_iSample = -1;
  (this->m_piMovingObject).m_pPointer = (IMovingObject *)0x0;
  return;
}

