// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/GameState/CState_LoadMission.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CState_LoadMission.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x16fd18 CState_LoadMission::OnEnterState
void CState_LoadMission::OnEnterState() {
	SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	CInitialisationData *initData = (CInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData];
	GetLifeProgression().OverrideCompletedEvents();
	if (this->m_eMission == EMS_MID_None) {
		((CSoundSystem *)_7hamster_g_aSingletons[ESingletonType_SoundSystem])->FlushCache();
		this->m_bMissionLoaded = true;
		this->m_eMission = EMS_MID_Proto_Base_89;
		MAv4 pos;
		uint32 bits = 0x47c35000;
		float centre;
		memcpy(&centre, &bits, 4);
		AP_SET4(pos.m_Vector, centre, centre, centre, centre);
		((CLifeSystemSpoolCentre *)_7hamster_g_aSingletons[ESingletonType_LifeSystemSpoolCentre])->SetInitialSpoolCentre(pos);
	}
	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time];
	gameTime->m_nGameFrame = 0;
	gameTime->m_fStepFraction = 0.0f;
	_7hamster_g_aSingletons[ESingletonType_VehicleManager] = hamster__CreateObject(ESingletonType_VehicleManager);
	CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[ESingletonType_VehicleManager];
	vehicleManager->Initialise();
	CAutoPtr_IChunkDataCoordinator_int_ coordinator;
	coordinator.m_pPointer = static_cast<IChunkDataCoordinator *>((CIVehicleManager *)_7hamster_g_aSingletons[ESingletonType_VehicleManager]);
	spool->SetChunkDataCoordinator(SpooledPackageType_Vehicles, coordinator);
	((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->CharacterPackageReady();
	char *filename = initData->GetLifeSpoolFile();
	spool->InitialiseSpooledPackage(SpooledPackageType_Missions, filename);
	int era = (int)((CInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->GetEra();
	if (era == 1) {
		((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->SetEra(ECCMEra_Now);
	} else {
		((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->SetEra(ECCMEra_Then);
	}
	uint32 character = gs_LevelList.GetCurrentCharacter();
	if ((character & 0xffff) == 0) {
		playerAvatar = (era == 0) ? 0x1d : 4;
	} else {
		playerAvatar = character & 0xffff;
	}
	((CCharacterCategoryManager *)_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager])->SetPlayerAvatar((ECharacterType)(playerAvatar & 0xffff));
	spool->RequestEntity(SpooledPackageType_CharacterSkins, (SpooledEntryID)(playerAvatar & 0xffff), nullptr, ESpoolPriority_Required);
	copSkinAsset = (era == 0) ? Cop02_Then : Cop01_Now;
	spool->RequestEntity(SpooledPackageType_CharacterSkins, (SpooledEntryID)((uint32)copSkinAsset & 0xffff), nullptr, ESpoolPriority_Required);
	copAsset = (era == 0) ? Citation : Enforcer;
	spool->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)((uint32)copAsset & 0xffff), nullptr, ESpoolPriority_Required);
}

// 0x16ff20 CState_LoadMission::Step
void CState_LoadMission::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// SpoolStatus status;
  void *this_00;
  bool bVar1;
  SpoolStatus status2;
  IStateHandler *parentStateHandler;
  long areYouDoneYet;
  
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->Step(false);
  status2 = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->GetStatus();
  areYouDoneYet = ((CDataManager *)(_7hamster_g_aSingletons[ESingletonType_DataManager]))->AreYouDoneYet();
  this_00 = _7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
  bVar1 = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->IsEntityLoaded(SpooledPackageType_CharacterSkins, (SpooledEntryID)playerAvatar);
  if ((((bVar1) && (bVar1 = ((SpoolableResourceManager *)(this_00))->IsEntityLoaded(SpooledPackageType_CharacterSkins, (uint16_t)copSkinAsset), bVar1)) && (bVar1 = ((SpoolableResourceManager *)(this_00))->IsEntityLoaded(SpooledPackageType_Vehicles, (uint16_t)copAsset), bVar1)) && ((areYouDoneYet != 0 && (status2 == SpoolStatus_Idle)))) {
    parentStateHandler = (this)->GetParentStateHandler();
    (parentStateHandler)->AdvanceToNextState();
  }
  return;
}

// 0x170050 CState_LoadMission::OnLeaveState
void CState_LoadMission::OnLeaveState() {
  ((CGameSoundManager *)(_7hamster_g_aSingletons[ESingletonType_GameSoundManager]))->Reset();
  return;
}

// 0x39cff8 CState_LoadMission::~CState_LoadMission
CState_LoadMission::~CState_LoadMission() {

  return;
}

