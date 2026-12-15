// STATUS: PORTED untested: 0x21e380(Initialise: PS2 crashes on every input) | asm-reviewed line by line 2026-12-12 (fixed: SFXSoundManager via operator new(file,0x42) as in the asm)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/GameSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/GameSoundManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21e368 CGameSoundManager::CGameSoundManager
CGameSoundManager::CGameSoundManager() {
  this->m_bInitialised = false;
}

// 0x21e380 CGameSoundManager::Initialise
void CGameSoundManager::Initialise(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// struct CGameSoundManager *pToCopy;
	// struct CGameSoundManager *from;
	// struct CGameSoundManager *p;
	// struct ITask *from;
	// creator_function_return_type p;
	// uint128_t t1;
	// uint128_t t2;
	this->m_hFile = fileOpen(szFilename, 0);
	if (this->m_hFile == -1) {
		this->m_pHeader = (SGameSoundHeader *)0x0;
	} else {
		int size = fileSize(this->m_hFile);
		this->m_pHeader = (SGameSoundHeader *)memalign_dbg(0x40, size, (char *)"z:/Projects/Driver4/Simulation/Audio/GameSoundManager.cpp", 0x2a);
		fileRead(this->m_hFile, this->m_pHeader, size);
	}
	CAutoPtr_ITask_int_ piTask;
	piTask.m_pPointer = static_cast<ITask *>(this);
	((ITaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AddTask(piTask);
	this->m_piSound.m_pPointer = (CSound *)_7hamster_g_aSingletons[ESingletonType_Sound];
	_7hamster_g_aSingletons[ESingletonType_GameMusicManager] = hamster__CreateObject(ESingletonType_GameMusicManager);
	this->m_piGameMusicMan.m_pPointer = (CGameMusicManager *)_7hamster_g_aSingletons[ESingletonType_GameMusicManager];
	_7hamster_g_aSingletons[ESingletonType_VehicleSoundSpecManager] = hamster__CreateObject(ESingletonType_VehicleSoundSpecManager);
	this->m_piVSoundSpecMan.m_pPointer = (IVehicleSoundSpecManager *)_7hamster_g_aSingletons[ESingletonType_VehicleSoundSpecManager];
	_7hamster_g_aSingletons[ESingletonType_WheelSoundManager] = hamster__CreateObject(ESingletonType_WheelSoundManager);
	this->m_piWheelSoundMan.m_pPointer = (CWheelSoundManager *)_7hamster_g_aSingletons[ESingletonType_WheelSoundManager];
	_7hamster_g_aSingletons[ESingletonType_CollisionSoundManager] = hamster__CreateObject(ESingletonType_CollisionSoundManager);
	this->m_piCollisionMan.m_pPointer = (CCollisionSoundManager *)_7hamster_g_aSingletons[ESingletonType_CollisionSoundManager];
	_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager] = hamster__CreateObject(ESingletonType_CharacterSoundManager);
	this->m_piCharacterMan.m_pPointer = (CCharacterSoundManager *)_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager];
	_7hamster_g_aSingletons[ESingletonType_ObjectSoundManager] = hamster__CreateObject(ESingletonType_ObjectSoundManager);
	this->m_piObjectMan.m_pPointer = (CObjectSoundManager *)_7hamster_g_aSingletons[ESingletonType_ObjectSoundManager];
	_7hamster_g_aSingletons[ESingletonType_GunSoundManager] = hamster__CreateObject(ESingletonType_GunSoundManager);
	this->m_piGunshotMan.m_pPointer = (CGunSoundManager *)_7hamster_g_aSingletons[ESingletonType_GunSoundManager];
	_7hamster_g_aSingletons[ESingletonType_VehicleSoundManager] = hamster__CreateObject(ESingletonType_VehicleSoundManager);
	this->m_piVehicleMan.m_pPointer = (CVehicleSoundManager *)_7hamster_g_aSingletons[ESingletonType_VehicleSoundManager];
	_7hamster_g_aSingletons[ESingletonType_AmbientSoundManager] = hamster__CreateObject(ESingletonType_AmbientSoundManager);
	this->m_piAmbientMan.m_pPointer = (CAmbientSoundManager *)_7hamster_g_aSingletons[ESingletonType_AmbientSoundManager];
	_7hamster_g_aSingletons[ESingletonType_ReverbSoundManager] = hamster__CreateObject(ESingletonType_ReverbSoundManager);
	this->m_piReverbMan.m_pPointer = (CReverbSoundManager *)_7hamster_g_aSingletons[ESingletonType_ReverbSoundManager];
	_7hamster_g_aSingletons[ESingletonType_CopSoundManager] = hamster__CreateObject(ESingletonType_CopSoundManager);
	this->m_piCopSoundMan.m_pPointer = (CCopSoundManager *)_7hamster_g_aSingletons[ESingletonType_CopSoundManager];
	this->m_pcSFXSoundMan = new (operator_new(sizeof(SFXSoundManager) /* PS2 0x150 */, (char *)"z:/Projects/Driver4/Simulation/Audio/GameSoundManager.cpp", 0x42)) SFXSoundManager();
	IVehicleSoundSpecManager *pSpecMan = this->m_piVSoundSpecMan.m_pPointer;
	char *szSoundFilename = gs_LevelList.GetSoundFilename();
	pSpecMan->Initialise(szSoundFilename);
	// identity matrix (VU0), velocity (0,0,0,1)
	AP_SET4(this->m_matrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_matrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(this->m_matrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(this->m_matrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_velocity.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_fSpeedMultiplier = 1.0f;
	this->m_bPaused = false;
	this->m_loadBalanceFrame = 0;
	this->m_bMusicStarted = false;
}

// 0x21e5a0 CGameSoundManager::Release
void CGameSoundManager::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// int16 *pBanks;
	// uint32 i;
	this->m_piCharacterMan.m_pPointer->Release();
	this->m_piCopSoundMan.m_pPointer->Release();
	this->m_piReverbMan.m_pPointer->Release();
	this->m_piAmbientMan.m_pPointer->Release();
	this->m_piObjectMan.m_pPointer->Release();
	this->m_piGunshotMan.m_pPointer->Release();
	this->m_piCollisionMan.m_pPointer->Release();
	this->m_piWheelSoundMan.m_pPointer->Release();
	this->m_pcSFXSoundMan->Release();
	SGameSoundHeader *pHeader = this->m_pHeader;
	if (pHeader != (SGameSoundHeader *)0x0) {
		CSoundSystem *pSoundSystem = (CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem];
		int16 *pBanks = (int16 *)((char *)pHeader + pHeader->offsetBankList);
		for (uint32 i = 0; i < pHeader->nBanks;) {
			int16 bank = *pBanks;
			++i;
			++pBanks;
			pSoundSystem->UnloadBank((int)bank);
			pHeader = this->m_pHeader;
		}
		pSoundSystem = (CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem];
		pHeader = this->m_pHeader;
		if ((int)((IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->GetEra() == 0) {
			pHeader = this->m_pHeader;
			pBanks = (int16 *)((char *)pHeader + pHeader->offsetThenBankList);
			for (uint32 i = 0; i < pHeader->nThenBanks;) {
				int16 bank = *pBanks;
				++i;
				++pBanks;
				pSoundSystem->UnloadBank((int)bank);
				pHeader = this->m_pHeader;
			}
		} else {
			pHeader = this->m_pHeader;
			pBanks = (int16 *)((char *)pHeader + pHeader->offsetNowBankList);
			for (uint32 i = 0; i < pHeader->nNowBanks;) {
				int16 bank = *pBanks;
				++i;
				++pBanks;
				pSoundSystem->UnloadBank((int)bank);
				pHeader = this->m_pHeader;
			}
		}
		free_dbg(this->m_pHeader);
		this->m_pHeader = (SGameSoundHeader *)0x0;
	}
	if (this->m_pcSFXSoundMan != (SFXSoundManager *)0x0) {
		delete this->m_pcSFXSoundMan;
	}
	this->m_pcSFXSoundMan = (SFXSoundManager *)0x0;
	this->m_piCopSoundMan.m_pPointer = nullptr;
	this->m_piReverbMan.m_pPointer = nullptr;
	this->m_piAmbientMan.m_pPointer = nullptr;
	this->m_piVehicleMan.m_pPointer = nullptr;
	this->m_piGunshotMan.m_pPointer = nullptr;
	this->m_piObjectMan.m_pPointer = nullptr;
	this->m_piCharacterMan.m_pPointer = nullptr;
	this->m_piCollisionMan.m_pPointer = nullptr;
	this->m_piWheelSoundMan.m_pPointer = nullptr;
	this->m_piVSoundSpecMan.m_pPointer = nullptr;
	this->m_piGameMusicMan.m_pPointer = nullptr;
	void_hamster__DeleteSingletonObjectVar_CCopSoundManager_(ESingletonType_CopSoundManager);
	void_hamster__DeleteSingletonObjectVar_CReverbSoundManager_(ESingletonType_ReverbSoundManager);
	void_hamster__DeleteSingletonObjectVar_CAmbientSoundManager_(ESingletonType_AmbientSoundManager);
	void_hamster__DeleteSingletonObjectVar_CVehicleSoundManager_(ESingletonType_VehicleSoundManager);
	void_hamster__DeleteSingletonObjectVar_CGunSoundManager_(ESingletonType_GunSoundManager);
	void_hamster__DeleteSingletonObjectVar_CObjectSoundManager_(ESingletonType_ObjectSoundManager);
	void_hamster__DeleteSingletonObjectVar_CCharacterSoundManager_(ESingletonType_CharacterSoundManager);
	void_hamster__DeleteSingletonObjectVar_CCollisionSoundManager_(ESingletonType_CollisionSoundManager);
	void_hamster__DeleteSingletonObjectVar_CWheelSoundManager_(ESingletonType_WheelSoundManager);
	void_hamster__DeleteSingletonObjectVar_IVehicleSoundSpecManager_(ESingletonType_VehicleSoundSpecManager);
	void_hamster__DeleteSingletonObjectVar_CGameMusicManager_(ESingletonType_GameMusicManager);
	this->m_piSound.m_pPointer->SetTimeFactor(this->m_fSpeedMultiplier);
	this->m_bInitialised = false;
	this->m_piSound.m_pPointer = nullptr;
}

// 0x21e7f0 CGameSoundManager::AreYouDoneYet
bool CGameSoundManager::AreYouDoneYet() {
	// locals in the PS2 build (incl. inlined callees):
	// int16 *pBanks;
	// uint32 i;
	if (this->m_hFile != -1) {
		if (fileIsBusy(this->m_hFile)) {
			return false;
		}
		fileClose(this->m_hFile);
		this->m_hFile = -1;
	}
	SGameSoundHeader *pHeader = this->m_pHeader;
	if (pHeader != (SGameSoundHeader *)0x0) {
		if (pHeader->headerID == 0x33335347) {
			CSoundSystem *pSoundSystem = (CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem];
			int16 *pBanks = (int16 *)((char *)pHeader + pHeader->offsetBankList);
			for (uint32 i = 0; i < pHeader->nBanks;) {
				int16 bank = *pBanks;
				++i;
				++pBanks;
				pSoundSystem->LoadBank((int)bank);
				pHeader = this->m_pHeader;
			}
			pHeader = this->m_pHeader;
			if ((int)((IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->GetEra() == 0) {
				pHeader = this->m_pHeader;
				pBanks = (int16 *)((char *)pHeader + pHeader->offsetThenBankList);
				for (uint32 i = 0; i < pHeader->nThenBanks;) {
					int16 bank = *pBanks;
					++i;
					++pBanks;
					pSoundSystem->LoadBank((int)bank);
					pHeader = this->m_pHeader;
				}
			} else {
				pHeader = this->m_pHeader;
				pBanks = (int16 *)((char *)pHeader + pHeader->offsetNowBankList);
				for (uint32 i = 0; i < pHeader->nNowBanks;) {
					int16 bank = *pBanks;
					++i;
					++pBanks;
					pSoundSystem->LoadBank((int)bank);
					pHeader = this->m_pHeader;
				}
			}
		} else {
			free_dbg(pHeader);
			this->m_pHeader = (SGameSoundHeader *)0x0;
		}
	}
	this->m_piCollisionMan.m_pPointer->Initialise(this->m_pHeader);
	this->m_piWheelSoundMan.m_pPointer->Initialise(this->m_pHeader);
	this->m_piGunshotMan.m_pPointer->Initialise(this->m_pHeader);
	this->m_piObjectMan.m_pPointer->Initialise(this->m_pHeader);
	this->m_piAmbientMan.m_pPointer->Initialise();
	this->m_piReverbMan.m_pPointer->Initialise(this->m_pHeader);
	this->m_piCopSoundMan.m_pPointer->Initialise(this->m_pHeader);
	this->m_piCharacterMan.m_pPointer->Initialise(this->m_pHeader);
	this->m_pcSFXSoundMan->Initialise(this->m_pHeader);
	this->m_bInitialised = true;
	return true;
}

// 0x21ea00 CGameSoundManager::Step
void CGameSoundManager::Step(bool bStepAll) {
	// locals in the PS2 build (incl. inlined callees):
	// float factor;
  CGameMusicManager *pCVar1;
  uint uVar3;
  CSound *this_00;
  CAmbientSoundManager *this_01;
  float factor;
  
  if (this->m_bInitialised == false) {
    return;
  }
  uVar3 = this->m_loadBalanceFrame + 1;
  this->m_loadBalanceFrame = uVar3;
  if (4 < uVar3) {
    this->m_loadBalanceFrame = 0;
  }
  if (this->m_loadBalanceFrame != 0) goto LAB_0021eaec;
  factor = this->m_fSpeedMultiplier;
  if (factor <= 0.9f) {
    factor = 1.0f - (1.0f - factor) * 0.5f;
LAB_0021eacc:
    this_00 = (this->m_piSound).m_pPointer;
  }
  else {
    if (1.1f <= factor) {
      factor = (factor - 1.0f) * 0.5f + 1.0f;
      goto LAB_0021eacc;
    }
    this_00 = (this->m_piSound).m_pPointer;
  }
  ((CSound *)(this_00))->CSound::SetTimeFactor(factor);
  ((CSound *)((this->m_piSound).m_pPointer))->CSound::SetCameraMatrix(&this->m_matrix, &this->m_velocity);
LAB_0021eaec:
  if (bStepAll) {
    if (this->m_bPaused == false) {
      ((CCollisionSoundManager *)((this->m_piCollisionMan).m_pPointer))->CCollisionSoundManager::Step(AP_VEC<MAv4>((this->m_matrix).m_Matrix.col[3]), this->m_loadBalanceFrame);
      ((CCharacterSoundManager *)((this->m_piCharacterMan).m_pPointer))->CCharacterSoundManager::Step(AP_VEC<MAv4>((this->m_matrix).m_Matrix.col[3]), this->m_loadBalanceFrame);
      ((CGunSoundManager *)((this->m_piGunshotMan).m_pPointer))->CGunSoundManager::Step(AP_VEC<MAv4>((this->m_matrix).m_Matrix.col[3]), this->m_loadBalanceFrame);
      ((CVehicleSoundManager *)((this->m_piVehicleMan).m_pPointer))->CVehicleSoundManager::Step(*((MAv4 *)((this->m_matrix).m_Matrix.col + 3)), this->m_loadBalanceFrame);
      ((SFXSoundManager *)(this->m_pcSFXSoundMan))->SFXSoundManager::Step(AP_VEC<MAv4>((this->m_matrix).m_Matrix.col[3]), this->m_loadBalanceFrame);
      ((CCopSoundManager *)((this->m_piCopSoundMan).m_pPointer))->CCopSoundManager::Step(this->m_loadBalanceFrame);
      this_01 = (this->m_piAmbientMan).m_pPointer;
    }
    else {
      this_01 = (this->m_piAmbientMan).m_pPointer;
    }
  }
  else {
    ((CCollisionSoundManager *)((this->m_piCollisionMan).m_pPointer))->CCollisionSoundManager::Silence();
    ((CCharacterSoundManager *)((this->m_piCharacterMan).m_pPointer))->CCharacterSoundManager::Silence();
    ((CObjectSoundManager *)((this->m_piObjectMan).m_pPointer))->CObjectSoundManager::Silence();
    ((CGunSoundManager *)((this->m_piGunshotMan).m_pPointer))->CGunSoundManager::Silence();
    ((CVehicleSoundManager *)((this->m_piVehicleMan).m_pPointer))->CVehicleSoundManager::Silence();
    ((SFXSoundManager *)(this->m_pcSFXSoundMan))->SFXSoundManager::Silence();
    ((CCopSoundManager *)((this->m_piCopSoundMan).m_pPointer))->CCopSoundManager::Silence();
    this_01 = (this->m_piAmbientMan).m_pPointer;
  }
  ((CAmbientSoundManager *)(this_01))->CAmbientSoundManager::Step(AP_VEC<MAv4ref>((this->m_matrix).m_Matrix.col[3]), this->m_loadBalanceFrame);
  ((CReverbSoundManager *)((this->m_piReverbMan).m_pPointer))->CReverbSoundManager::Step(AP_VEC<MAv4ref>((this->m_matrix).m_Matrix.col[3]), this->m_loadBalanceFrame);
  pCVar1 = (this->m_piGameMusicMan).m_pPointer;
  (pCVar1)->Step();
  return;
}

// 0x21ebf8 CGameSoundManager::StopAllSounds
void CGameSoundManager::StopAllSounds() {
  if (this->m_bInitialised != false) {
    ((CCollisionSoundManager *)((this->m_piCollisionMan).m_pPointer))->Silence();
    ((CCharacterSoundManager *)((this->m_piCharacterMan).m_pPointer))->Silence();
    ((CObjectSoundManager *)((this->m_piObjectMan).m_pPointer))->Silence();
    ((CGunSoundManager *)((this->m_piGunshotMan).m_pPointer))->Silence();
    ((CVehicleSoundManager *)((this->m_piVehicleMan).m_pPointer))->Silence();
    ((CAmbientSoundManager *)((this->m_piAmbientMan).m_pPointer))->Silence();
    ((SFXSoundManager *)(this->m_pcSFXSoundMan))->Silence();
    ((CCopSoundManager *)((this->m_piCopSoundMan).m_pPointer))->Silence();
    ((CSound *)((this->m_piSound).m_pPointer))->StopAllSounds();
  }
  return;
}

// 0x21eca0 CGameSoundManager::~CGameSoundManager
CGameSoundManager::~CGameSoundManager() {

  return;
}

// 0x21ecd0 CGameSoundManager::Reset
void CGameSoundManager::Reset() {
                    /* end of inlined section */
  ((CSoundSystem *)(_7hamster_g_aSingletons[ESingletonType_SoundSystem]))->FlushCache();
  this->m_loadBalanceFrame = 0;
  return;
}

// 0x21ed00 CGameSoundManager::SetCameraData
void CGameSoundManager::SetCameraData(struct MAm4 &matrix, struct MAv4 &velocity) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  if (this->m_bInitialised != false) {
    fVar1 = AP_F4((matrix.m_Matrix).col[0])[1];
    fVar2 = AP_F4((matrix.m_Matrix).col[0])[2];
    fVar3 = AP_F4((matrix.m_Matrix).col[0])[3];
    AP_SET4((this->m_matrix).m_Matrix.col[0], AP_F4((matrix.m_Matrix).col[0])[0], fVar1, fVar2, fVar3);
    fVar1 = AP_F4((matrix.m_Matrix).col[1])[1];
    fVar2 = AP_F4((matrix.m_Matrix).col[1])[2];
    fVar3 = AP_F4((matrix.m_Matrix).col[1])[3];
    AP_SET4((this->m_matrix).m_Matrix.col[1], AP_F4((matrix.m_Matrix).col[1])[0], fVar1, fVar2, fVar3);
    fVar1 = AP_F4((matrix.m_Matrix).col[2])[1];
    fVar2 = AP_F4((matrix.m_Matrix).col[2])[2];
    fVar3 = AP_F4((matrix.m_Matrix).col[2])[3];
    AP_SET4((this->m_matrix).m_Matrix.col[2], AP_F4((matrix.m_Matrix).col[2])[0], fVar1, fVar2, fVar3);
    fVar1 = AP_F4((matrix.m_Matrix).col[3])[1];
    fVar2 = AP_F4((matrix.m_Matrix).col[3])[2];
    fVar3 = AP_F4((matrix.m_Matrix).col[3])[3];
    AP_SET4((this->m_matrix).m_Matrix.col[3], AP_F4((matrix.m_Matrix).col[3])[0], fVar1, fVar2, fVar3);
    fVar1 = AP_F4(velocity.m_Vector)[1];
    fVar2 = AP_F4(velocity.m_Vector)[2];
    fVar3 = AP_F4(velocity.m_Vector)[3];
    AP_SET4((this->m_velocity).m_Vector, AP_F4(velocity.m_Vector)[0], fVar1, fVar2, fVar3);
  }
  return;
}

// 0x21ed48 CGameSoundManager::Pause
void CGameSoundManager::Pause() {
  if (this->m_bPaused == false) {
    ((CSound *)((this->m_piSound).m_pPointer))->Pause();
    this->m_bPaused = true;
  }
  return;
}

// 0x21ed88 CGameSoundManager::UnPause
void CGameSoundManager::UnPause() {
  if (this->m_bPaused != false) {
    ((CSound *)((this->m_piSound).m_pPointer))->UnPause();
    this->m_bPaused = false;
  }
  return;
}

