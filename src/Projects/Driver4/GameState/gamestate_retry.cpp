// STATUS: PORTED untested: 0x170428(PS2 crashes on every random input; compared line by line with the asm 2026-12-12)
// bucket: vecmath   PS2 file: Projects/Driver4/GameState/gamestate_retry.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/gamestate_retry.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x170428 CGameState_Retry::OnEnterState
void CGameState_Retry::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// MAreal m_fHealth;
	// int helicoptersInUse;
	// creator_function_return_type p;
	// struct CAutoPtr_InstanceDataModule_int_ *r;
	// size_t index;
	// struct MAv2 pos;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// Hand-written from the asm (0x170428)
	g_bGamePaused = false;
	((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->StopAllSounds();
	((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Deactivate();
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->ResetWipes();
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->Reset();
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Activate(false);
	((CCollectableManager *)_7hamster_g_aSingletons[0xb7])->RemoveDroppedCollectables();
	GameCamera::GetInstance()->Reset(true);
	life_node_tutorialText__ResetTutorialTextChain();
	MAv4 position;
	AP_SET4(position.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);   // PS2: uninitialised stack when no soft save is active
	if (g_softSaveData.bActive) position.m_Vector = g_softSaveData.m_restartPoint.m_Matrix.col[3];
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	ICharacter *pCharacter = lifeSystem->GetPlayerCharacter();
	IPlayer *pPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	MAreal m_fHealth = pCharacter->GetHealth();
	if (pCharacter->IsDead()) {
		m_fHealth = static_cast<ILifePlayer *>(pPlayer)->GetMaxHealth();   // vtable[25]
		CAutoPtr_ILifeActor_int_ actor = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerActor();
		static_cast<CLifeActor_Character *>(actor.m_pPointer)->m_piCharacterInstance.m_pPointer->setHealth(m_fHealth);   // vtable[67]
		g_softSaveData.characterStateData.m_fHealth = m_fHealth;
	}
	ECharacterType characterType = pCharacter->GetCharacterType();
	pCharacter->Reset(position, 0.0f, characterType, eACond_Default, eCharacterRole_Player, nullptr, false, CAutoPtr_IWeapon_int_{nullptr}, nullptr, CAutoPtr_ICharacter_int_{nullptr}, false, m_fHealth, false);
	CAutoPtr_IPlayerDriverBehaviour_int_ driver = pPlayer->GetDriverBehaviour();
	driver.m_pPointer->Reset();
	static_cast<ILifePlayer *>(pPlayer)->Enable();   // vtable[23]
	((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->MovePlayer(position);
	this->m_eCurrentState = EIS_InitialMovement;
	AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(true, true);
	getLifeInstanceManager().DeleteSoftSaveVehicle();
	getLifeInstanceManager().ClearLastPlayerVehicle();
	int helicoptersInUse = ((IFelonyManager *)_7hamster_g_aSingletons[0x2b])->GetMissionHelicopterInUseCount();
	void_hamster__DeleteSingletonObjectVar_IFelonyManager_(ESingletonType_FelonyManager);
	void_hamster__DeleteSingletonObjectVar_ICopCarAIManager_(ESingletonType_CopCarAIManager);
	_7hamster_g_aSingletons[0x2a] = hamster__CreateObject(ESingletonType_CopCarAIManager);
	((ICopCarAIManager *)_7hamster_g_aSingletons[0x2a])->Initialise();
	_7hamster_g_aSingletons[0x2b] = hamster__CreateObject(ESingletonType_FelonyManager);
	((IFelonyManager *)_7hamster_g_aSingletons[0x2b])->SetMissionHelicopterInUseCount(helicoptersInUse);
	IFelonyManager *felonyManager = (IFelonyManager *)_7hamster_g_aSingletons[0x2b];
	ICharacter *pPlayerCharacter = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerCharacter();
	felonyManager->AddFelonySuspect(CAutoPtr_const_CCharacter_int_{static_cast<CCharacter *>(pPlayerCharacter)}, 0.0f, 0.0f, 0, 0, false);
	CAutoPtr_SpoolCentre_int_ spoolCentre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
	MAv2 pos = spoolCentre.m_pPointer->GetSpoolCentre();
	((LitterManager *)_7hamster_g_aSingletons[0x6d])->Initialise(pos);
	((void_FragmentManager *)_7hamster_g_aSingletons[0x59])->RemoveAllFragments();
	((CISFXServer *)_7hamster_g_aSingletons[0x6c])->ResetEffectsOnMissionRestart();
	InstanceDataManager *instanceData = (InstanceDataManager *)_7hamster_g_aSingletons[0x35];
	CAutoPtr_InstanceDataModule_int_ *r = &instanceData->m_module.m_array[0];
	CAutoPtr_InstanceDataModule_int_ *end = r + instanceData->m_module.m_size;
	for (; r != end; r++) {
		InstanceDataHeader *header = r->m_pPointer->m_instance_data;
		if (header != nullptr) {
			RegionId region_id = header->m_region_id;
			((PropManager *)_7hamster_g_aSingletons[0x58])->DeleteRuntimeProps(region_id);
			((StaticInstanceManager *)_7hamster_g_aSingletons[0x57])->ReenableInstances(region_id);
		}
	}
	this->m_bRequestedResource = false;
	if (g_softSaveData.bHaveVehicle && !g_softSaveData.bHaveLifeEventVehicle) {
		SpoolableResourceManager *spool = (SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c];
		if (!spool->IsEntityLoaded(SpooledPackageType_Vehicles, g_softSaveData.vehicleType)) {
			MAv2 requestPos;
			requestPos.m_Vector.v[0] = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[0];
			requestPos.m_Vector.v[1] = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[2];
			pos = requestPos;
			spool->RequestEntity(SpooledPackageType_Vehicles, g_softSaveData.vehicleType, &pos, ESpoolPriority_Required);
			this->m_bRequestedResource = true;
		}
	}
}

// 0x170828 CGameState_Retry::Step
void CGameState_Retry::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ pc;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// struct MAv4 pos;
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv2 pos;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
  float fVar1;
  float fVar2;
  float fVar3;
  MAv4ref vin;
  MAv4ref playerPosition;
  unsigned __int128 auVar4;
  bool bVar5;
  SpoolStatus SVar6;
  IPlayer *pIVar7;
  CLifeProgression *this_00;
  CAutoPtr_ILifeInstance_Character_int_ CVar8;
  GameCamera *this_01;
  CAutoPtr_CCharacter_int_ CVar9;
  CAutoPtr_IVehicle_int_ pVehicle;
  CAutoPtr_const_IVehicleSpecification_int_ this_02;
  IStateHandler *pIVar10;
  CLifeInstances *pCVar11;
  MAq MVar12;
  MAv4ref vin_00;
  MAv4ref vin_01;
  SSoftSave *softSave;
  unsigned __int128 auVar14;
  MAreal MVar15;
  IOverridePhysics__cMaskedSnapshot snap;
  float fStack_4c;
  
  auVar4 = (unsigned __int128)0x0;
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::Step(false);
  SVar6 = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::GetStatus();
  if (SVar6 == SpoolStatus_Idle) {
    pIVar7 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
    switch(this->m_eCurrentState) {
    case EIS_InitialMovement:
      ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::ResidentAreaStep();
      this->m_eCurrentState = EIS_RestartLifeEvent;
      break;
    case EIS_RestartLifeEvent:
      ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::Reset();
      ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverlays(true);
      ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverheadMap(true);
      if (g_softSaveData.bActive != false) {
        g_bGameReloading = true;
        ((CLifeEventDataManager *)(_7hamster_g_aSingletons[0xa9]))->CLifeEventDataManager::ReLoadLifeEvent(g_softSaveData.missionID, true, true);
        g_bGameReloading = false;
      }
      this->m_eCurrentState = EIS_Applying;
      break;
    case EIS_Applying:
      if ((this->m_bRequestedResource == false) || (bVar5 = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::IsEntityLoaded(SpooledPackageType_Vehicles, (uint16_t)g_softSaveData.vehicleType), bVar5)) {
        softSave = &g_softSaveData;
        if (g_softSaveData.bActive == false) {
        }
        else {
          CLifeProgression &__rv28428f = GetLifeProgression();
          this_00 = &__rv28428f;
          ((CLifeProgression *)(this_00))->CLifeProgression::ApplySoftSaveData();
          CVar8 = (pIVar7)->GetPlayerInstance();
          bVar5 = ((CVar8.m_pPointer))->ApplySoftSave(*(softSave));
          if (!bVar5) {
            CLifeInstances &__rva1aa39 = getLifeInstanceManager();
            pCVar11 = &__rva1aa39;
            ((CLifeInstances *)(pCVar11))->CLifeInstances::Step();
            return;
          }
        }
        CVar9 = (pIVar7)->GetCharacter();
        ((CVar9.m_pPointer))->StepPositionAndOrientation(0.0f, true);
        this_01 = GameCamera::GetInstance();
        ((GameCamera *)(this_01))->GameCamera::Reset(true);
        this->m_eCurrentState = EIS_PlaceOnGround;
        fVar3 = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[3];
        fVar2 = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[2];
        fVar1 = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[1];
        AP_F4((this->m_testLocation).m_Vector)[0] = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[0];
        AP_F4((this->m_testLocation).m_Vector)[1] = fVar1;
        AP_F4((this->m_testLocation).m_Vector)[2] = fVar2;
        AP_F4((this->m_testLocation).m_Vector)[3] = fVar3;
      }
      break;
    case EIS_PlaceOnGround:
      CVar9 = (pIVar7)->GetCharacter();
      pVehicle = ((CVar9.m_pPointer))->GetVehicle();
      bVar5 = this->PlaceOnGround(pVehicle);
      if (bVar5) {
        fVar1 = AP_F4((this->m_testLocation).m_Vector)[0];
        fStack_4c = AP_F4((this->m_testLocation).m_Vector)[1];
        fVar2 = AP_F4((this->m_testLocation).m_Vector)[2];
        fVar3 = AP_F4((this->m_testLocation).m_Vector)[3];
        if (pVehicle.m_pPointer != (IVehicle *)0x0) {
          snap.flags = 0;
          auVar14 = ZEXT416(0);
          ((pVehicle.m_pPointer))->MakeStatic();
          this_02 = ((pVehicle.m_pPointer))->GetSpecification();
          MVar15 = ((CVehicleSpecification *)((CVehicleSpecification *)this_02.m_pPointer))->CVehicleSpecification::GetRestHeight(true);
          fStack_4c = fStack_4c + MVar15;
          AP_F4(vin_00.m_Vector)[2] = 0.0f;
          AP_F4(vin_00.m_Vector)[3] = 1.0f;
          AP_F4(vin_00.m_Vector)[0] = ((float)AP_LN<0,4>(auVar14));
          AP_F4(vin_00.m_Vector)[1] = ((float)AP_LN<4,4>(auVar14));
          ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetVelocity(vin_00);
          AP_F4(vin_01.m_Vector)[2] = 0.0f;
          AP_F4(vin_01.m_Vector)[3] = 0.0f;
          AP_F4(vin_01.m_Vector)[0] = ((float)AP_LN<0,4>(auVar14));
          AP_F4(vin_01.m_Vector)[1] = ((float)AP_LN<4,4>(auVar14));
          ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetAngularVelocity(vin_01);
          MVar12 = MAq::construct(g_softSaveData.m_restartPoint);
          ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetOrientation(AP_VEC<MAqref>((auVar4 | (unsigned __int128)MVar12.m_Quaternion)));
          AP_F4(vin.m_Vector)[1] = fStack_4c;
          AP_F4(vin.m_Vector)[0] = fVar1;
          AP_F4(vin.m_Vector)[2] = fVar2;
          AP_F4(vin.m_Vector)[3] = fVar3;
          ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetPosition(vin);
          ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetShortHop(false);
          ((pVehicle.m_pPointer))->ApplyPhysicsState(&snap);
          ((pVehicle.m_pPointer))->MakeDynamic();
        }
        AP_F4(playerPosition.m_Vector)[1] = fStack_4c;
        AP_F4(playerPosition.m_Vector)[0] = fVar1;
        AP_F4(playerPosition.m_Vector)[2] = fVar2;
        AP_F4(playerPosition.m_Vector)[3] = fVar3;
        ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::MovePlayer(playerPosition);
        this->m_eCurrentState = EIS_LastWait;
      }
      break;
    case EIS_LastWait:
      if (this->m_bRequestedResource != false) {
        AP_F4(snap.velocity.m_Vector)[0] = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[0];
        AP_F4(snap.velocity.m_Vector)[1] = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[2];
        AP_F4(snap.position.m_Vector)[1] = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[2];
        AP_F4(snap.position.m_Vector)[0] = AP_F4(g_softSaveData.m_restartPoint.m_Matrix.col[3])[0];
        AP_LNSET<0,8>(snap.orientation.m_Quaternion, AP_LN<0,8>(snap.position.m_Vector));
        ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::ReleaseEntity(SpooledPackageType_Vehicles, (uint16_t)g_softSaveData.vehicleType, (MAv2 *)&snap, ESpoolPriority_Required);
      }
      pIVar10 = (this)->GetParentStateHandler();
      (pIVar10)->GoToPreviouslySetState();
      ((CLoadingScreen *)(_7hamster_g_aSingletons[0x9f]))->CLoadingScreen::Deactivate();
      g_bMissionFailed = false;
      CLifeInstances &__rva2d874 = getLifeInstanceManager();
      pCVar11 = &__rva2d874;
      ((CLifeInstances *)(pCVar11))->CLifeInstances::Step();
    }
  }
  return;
}

// 0x170c28 CGameState_Retry::PlaceOnGround
bool CGameState_Retry::PlaceOnGround(struct CAutoPtr_IVehicle_int_ pVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// bool finishedMove;
	// PHobject *pPhysObj;
	// MAreal dist;
	// uint128_t t1;
	// uint128_t t2;
  ulong uVar1;
  float fVar2;
  CAutoPtr_IHandling_int_ CVar3;
  PHobject *ignore;
  MAv4ref direction;
  bool finishedMove;
  float fVar5;
  MAreal MVar6;
  
  ignore = (PHobject *)0x0;
  finishedMove = false;
  if (pVehicle.m_pPointer != (IVehicle *)0x0) {
    CVar3 = ((pVehicle.m_pPointer))->GetHandling();
    ignore = (PHobject *)((IHandlingInternal *)(CVar3.m_pPointer))->GetPhysicsObject();
  }
  uVar1 = SUB168(ZEXT416(0xbf800000),0) << 0x20;
  fVar2 = 400.0f;
  AP_F4(direction.m_Vector)[2] = 0.0f;
  AP_F4(direction.m_Vector)[3] = 0.0f;
  AP_F4(direction.m_Vector)[0] = BITCAST(float,(int)uVar1);
  AP_F4(direction.m_Vector)[1] = BITCAST(float,(int)(uVar1 >> 0x20));
  fVar5 = physics__line_test__GetClosestCollisionDistance(AP_VEC<MAv4ref>(*&(this->m_testLocation).m_Vector),direction,400.0f,ignore,0x1ff,1,0.0f, dont_collide_with_water);
  if (fVar5 <= 0.0f) {
    fVar5 = AP_F4((this->m_testLocation).m_Vector)[1] + 0.3f;
  }
  else {
    if (fVar5 == fVar2) {
      MVar6 = ((CTerrainSearch *)(_7hamster_g_aSingletons[0x5b]))->CTerrainSearch::GetTerrainHeight(AP_VEC<MAv4ref>(*&(this->m_testLocation).m_Vector));
      if (MVar6 == 500.0f) {
        AP_F4((this->m_testLocation).m_Vector)[1] = 0.0f;
        return false;
      }
      return true;
    }
    finishedMove = true;
    fVar5 = AP_F4((this->m_testLocation).m_Vector)[1] - fVar5;
  }
  AP_F4((this->m_testLocation).m_Vector)[1] = fVar5;
  return finishedMove;
}

// 0x170e88 CGameState_Retry::OnLeaveState
void CGameState_Retry::OnLeaveState() {
  ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->TeleportUpdate();
  return;
}

// 0x39d480 CGameState_Retry::~CGameState_Retry
CGameState_Retry::~CGameState_Retry() {

  return;
}

