// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/GameState/gamestate_teleport.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/gamestate_teleport.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>

// 0x170ed0 CGameState_Teleport::OnEnterState
void CGameState_Teleport::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// struct sReturnJoinedVehicleWithoutCrashingCamera msg;
	// struct sSimpleInstruction_eMsgResetDisconnectTimer_ disMsg;
	// struct MAv2 result;
	// Hand-written from the asm (0x170ed0)
	int moodData = 0;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetMoodPrivate((ERendererMood)0x10, &moodData);   // vtable[28]
	this->m_numThingsToDo = 0;
	this->m_bFinishedMove = false;
	this->m_steps = 0;
	if (_11veditGarage_g_veditInfo.m_bTestTrackActive) ((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Activate(false);
	IPlayer *pPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	CAutoPtr_CCharacter_int_ pc = pPlayer->GetCharacter();
	GameCamera::GetInstance()->Reset(true);
	CAutoPtr_IVehicle_int_ pVehicle = pc.m_pPointer->GetVehicle();
	this->m_pVehicle.m_pPointer = pVehicle.m_pPointer;
	if (this->m_pVehicleToEnter.m_pPointer != nullptr) {
		ICharacter *pCharacter = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerCharacter();
		MAv4 offset;
		AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		ECharacterType characterType = pCharacter->GetCharacterType();
		ECharacterRoles eRole = pCharacter->GetRole();
		MAreal health = pCharacter->GetHealth();
		pCharacter->Reset(this->m_pVehicleToEnter, offset, characterType, eRole, this->m_door, (eAnimCondition)1, (eAnimState)1, CAutoPtr_IWeapon_int_{nullptr}, (eWeaponAnimType)-1, health);   // vtable[17]
		this->m_pVehicle.m_pPointer = nullptr;
	} else if (pVehicle.m_pPointer != nullptr && this->m_bTakeVehicle) {
		if (pVehicle.m_pPointer->Hooked()) {
			sReturnJoinedVehicleWithoutCrashingCamera msg;
			msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
			msg.ret.m_pPointer = nullptr;
			this->m_pVehicle.m_pPointer->SendVehicleMessage(msg);
			this->m_pVehicle.m_pPointer->TrailerUnHook();
			if (msg.ret.m_pPointer != nullptr) {
				msg.ret.m_pPointer->TruckUnHook();
				sSimpleInstruction_eMsgResetDisconnectTimer_ disMsg;
				disMsg.msgid = eMsgResetDisconnectTimer;
				msg.ret.m_pPointer->SendVehicleMessage(disMsg);
			}
		}
		IOverridePhysics__cMaskedSnapshot snap;
		snap.flags = 0;
		CAutoPtr_const_IVehicleSpecification_int_ spec = this->m_pVehicle.m_pPointer->GetSpecification();
		MAreal restHeight = ((CVehicleSpecification *)spec.m_pPointer)->GetRestHeight(true);
		AP_F4(this->m_matrix.m_Matrix.col[3])[1] = AP_F4(this->m_matrix.m_Matrix.col[3])[1] + restHeight;
		MAv4 velocity;
		AP_SET4(velocity.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		snap.SetVelocity(velocity);
		MAq orientation = MAq::construct(this->m_matrix);
		snap.SetOrientation(orientation);
		MAv4 position;
		position.m_Vector = this->m_matrix.m_Matrix.col[3];
		snap.SetPosition(position);
		snap.SetShortHop(false);
		static_cast<IControlPhysicsObject *>(this->m_pVehicle.m_pPointer)->ApplyPhysicsState(&snap);
	} else {
		ICharacter *pCharacter = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerCharacter();
		ECharacterType characterType = pCharacter->GetCharacterType();
		MAreal health = pCharacter->GetHealth();
		MAv4 &position = *(MAv4 *)&this->m_matrix.m_Matrix.col[3];
		pCharacter->Reset(position, this->m_heading, characterType, eACond_Default, eCharacterRole_Player, nullptr, false, CAutoPtr_IWeapon_int_{nullptr}, nullptr, CAutoPtr_ICharacter_int_{nullptr}, false, health, false);
		if (pVehicle.m_pPointer != nullptr) this->m_pVehicle.m_pPointer = nullptr;
	}
	MAv4 playerPosition;
	playerPosition.m_Vector = this->m_matrix.m_Matrix.col[3];
	((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->MovePlayer(playerPosition);
	AP_F4(this->m_matrix.m_Matrix.col[3])[3] = 1.0f;
	this->m_testLocation.m_Vector = this->m_matrix.m_Matrix.col[3];
	MAv2 result;
	result.m_Vector.v[0] = AP_F4(this->m_matrix.m_Matrix.col[3])[0];
	result.m_Vector.v[1] = AP_F4(this->m_matrix.m_Matrix.col[3])[2];
	((LitterManager *)_7hamster_g_aSingletons[0x6d])->Initialise(result);
	this->m_iStalledStepCount = 0;
}

// 0x171380 CGameState_Teleport::OnLeaveState
void CGameState_Teleport::OnLeaveState() {
  GameCamera *pGVar1;
  uint32_t auStack_30 [4];
  
  if ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer) == (CGameOverlay *)0x0) {
    (this->m_pVehicle).m_pPointer = (IVehicle *)0x0;
  }
  else {
    ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::DeactivateDiscIcon();
    (this->m_pVehicle).m_pPointer = (IVehicle *)0x0;
  }
  this->m_bSetup = false;
  (this->m_pVehicleToEnter).m_pPointer = (IVehicle *)0x0;
  pGVar1 = GameCamera::GetInstance();
  ((GameCamera *)(pGVar1))->GameCamera::Step();
  pGVar1 = GameCamera::GetInstance();
  ((GameCamera *)(pGVar1))->GameCamera::UpdateMatrix();
  ((CSkyManager *)(_7hamster_g_aSingletons[0x77]))->CSkyManager::TeleportReset();
  auStack_30[0] = 0;
  ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetMoodPrivate((ERendererMood)(0x10), auStack_30);
  return;
}

// 0x171420 CGameState_Teleport::Step
void CGameState_Teleport::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pPhysObj;
	// MAreal dist;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 pos;
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// struct sSimpleInstruction_eMsgResetDisconnectTimer_ disMsg2;
	// Hand-written from the asm (0x171420)
	int moodData = 0;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetMoodPrivate((ERendererMood)0x10, &moodData);   // vtable[28]
	this->m_iStalledStepCount = this->m_iStalledStepCount + 1;
	if (this->m_iStalledStepCount == 0xf0) {
		CGameOverlay *overlay = ((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->m_piGameOverlay.m_pPointer;
		if (overlay != nullptr) overlay->ActivateDiscIcon();
	}
	((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->Step(false);
	if (((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->GetStatus() != 2) return;
	visuals_step__StepOverlays(EPlayer1);
	PHobject *ignore = nullptr;
	if (this->m_pVehicle.m_pPointer != nullptr) {
		CAutoPtr_IHandling_int_ handling = this->m_pVehicle.m_pPointer->GetHandling();
		ignore = (PHobject *)static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
	}
	if (!this->m_bFinishedMove) {
		if (this->m_pVehicleToEnter.m_pPointer != nullptr) {
			this->m_bFinishedMove = true;
		} else {
			MAv4 direction;
			AP_SET4(direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
			float distance = physics__line_test__GetClosestCollisionDistance(this->m_testLocation, direction, 400.0f, ignore, 0x1ff, 1, 0.0f, (water_test_enum)0);
			if (distance <= 0.0f) {
				AP_F4(this->m_testLocation.m_Vector)[1] = AP_F4(this->m_testLocation.m_Vector)[1] + 0.3f;
			} else if (distance == 400.0f) {
				MAv4 position;
				position.m_Vector = this->m_matrix.m_Matrix.col[3];
				MAreal height = ((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainHeight(position);
				if (height == 500.0f) AP_F4(this->m_testLocation.m_Vector)[1] = 0.0f;
				else this->m_bFinishedMove = true;
			} else {
				this->m_bFinishedMove = true;
				AP_F4(this->m_matrix.m_Matrix.col[3])[1] = AP_F4(this->m_testLocation.m_Vector)[1] - distance;
			}
		}
	}
	if (this->m_bFinishedMove) {
		MAv4 pos;
		pos.m_Vector = this->m_matrix.m_Matrix.col[3];
		if (this->m_pVehicle.m_pPointer != nullptr && this->m_bTakeVehicle) {
			IOverridePhysics__cMaskedSnapshot snap;
			snap.flags = 0;
			this->m_pVehicle.m_pPointer->MakeStatic();
			CAutoPtr_const_IVehicleSpecification_int_ spec = this->m_pVehicle.m_pPointer->GetSpecification();
			MAreal restHeight = ((CVehicleSpecification *)spec.m_pPointer)->GetRestHeight(true);
			AP_F4(pos.m_Vector)[1] = AP_F4(pos.m_Vector)[1] + restHeight;
			MAv4 velocity;
			AP_SET4(velocity.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			snap.SetVelocity(velocity);
			MAv4 angularVelocity;
			AP_SET4(angularVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			snap.SetAngularVelocity(angularVelocity);
			MAq orientation = MAq::construct(this->m_matrix);
			snap.SetOrientation(orientation);
			snap.SetPosition(pos);
			snap.SetShortHop(false);
			static_cast<IControlPhysicsObject *>(this->m_pVehicle.m_pPointer)->ApplyPhysicsState(&snap);
		}
		((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->MovePlayer(pos);
		this->m_numThingsToDo = this->m_numThingsToDo + 1;
		this->m_steps = this->m_steps + 1;
	}
	if (this->m_steps != 4) return;
	IPlayer *pPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	CAutoPtr_CCharacter_int_ pc = pPlayer->GetCharacter();
	pc.m_pPointer->StepPositionAndOrientation(0.0f, true);
	GameCamera::GetInstance()->Reset(true);
	GameCamera::GetInstance()->Step();
	if (this->m_pVehicle.m_pPointer != nullptr && this->m_bTakeVehicle) {
		this->m_pVehicle.m_pPointer->MakeDynamic();
		sSimpleInstruction_eMsgResetDisconnectTimer_ disMsg;
		disMsg.msgid = eMsgResetDisconnectTimer;
		this->m_pVehicle.m_pPointer->SendVehicleMessage(disMsg);
	}
	((SpoolManager *)_7hamster_g_aSingletons[0x4b])->ResidentAreaStep();
	((AIManagerClass *)_7hamster_g_aSingletons[0x29])->TeleportUpdate();
	this->GetParentStateHandler()->GoToPreviouslySetState();
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Deactivate();
	if (_11veditGarage_g_veditInfo.m_bTestTrackActive) {
		// temporary wipe::fade_from_colour: its destructor is inlined away on the PS2 (vtable store only)
		alignas(wipe__fade_from_colour) unsigned char wipeBuffer[sizeof(wipe__fade_from_colour)];
		wipe__fade_from_colour *fade = new (wipeBuffer) wipe__fade_from_colour();
		AP_SET4(fade->m_colour.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		fade->m_duration = 3.0f;
		fade->m_bAdditive = false;
		((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(*fade, EAddWipe_Replace, true);
	}
}

// 0x1719e8 CGameState_Teleport::RequestTeleport
void CGameState_Teleport::RequestTeleport(MAv4ref location, MAreal heading, bool takeVehicle) {
                    /* end of inlined section */
  this->m_heading = heading;
  AP_SET4((this->m_matrix).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_COPY4((this->m_matrix).m_Matrix.col[3], location.m_Vector);
  this->m_bSetup = true;
  this->m_bTakeVehicle = takeVehicle;
  AP_SET4((this->m_matrix).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_matrix).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  (this->m_pVehicle).m_pPointer = nullptr;
  (this->m_pVehicleToEnter).m_pPointer = nullptr;
  return;
}

// 0x171a40 CGameState_Teleport::RequestTeleport
void CGameState_Teleport::RequestTeleport(MAm4ref matrix, bool takeVehicle) {
  float fVar1;
  float fVar2;
  float fVar3;
  MAreal MVar4;
  MAreal y;
  
  this->m_bTakeVehicle = takeVehicle;
  this->m_bSetup = true;
  (this->m_pVehicle).m_pPointer = (IVehicle *)0x0;
  (this->m_pVehicleToEnter).m_pPointer = (IVehicle *)0x0;
  fVar1 = AP_F4((matrix.m_Matrix).col[0])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[0])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[0])[3];
  AP_F4((this->m_matrix).m_Matrix.col[0])[0] = AP_F4((matrix.m_Matrix).col[0])[0];
  AP_F4((this->m_matrix).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_matrix).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((matrix.m_Matrix).col[1])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[1])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[1])[3];
  AP_F4((this->m_matrix).m_Matrix.col[1])[0] = AP_F4((matrix.m_Matrix).col[1])[0];
  AP_F4((this->m_matrix).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->m_matrix).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((matrix.m_Matrix).col[2])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[2])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[2])[3];
  AP_F4((this->m_matrix).m_Matrix.col[2])[0] = AP_F4((matrix.m_Matrix).col[2])[0];
  AP_F4((this->m_matrix).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->m_matrix).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((matrix.m_Matrix).col[3])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[3])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[3])[3];
  y = AP_F4((this->m_matrix).m_Matrix.col[2])[0];
  MVar4 = AP_F4((this->m_matrix).m_Matrix.col[2])[2];
  AP_F4((this->m_matrix).m_Matrix.col[3])[0] = AP_F4((matrix.m_Matrix).col[3])[0];
  AP_F4((this->m_matrix).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->m_matrix).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[3])[3] = fVar3;
  MVar4 = maATan2(y,MVar4);
  this->m_heading = MVar4;
  return;
}

// 0x171aa8 CGameState_Teleport::TeleportIntoVehicle
void CGameState_Teleport::TeleportIntoVehicle(struct CAutoPtr_IVehicle_int_ pVehicleToEnter, EVehicleDoor door) {
	// Hand-written from the asm (0x171aa8)
	this->m_door = door;
	AP_SET4(this->m_matrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(this->m_matrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	this->m_pVehicleToEnter.m_pPointer = pVehicleToEnter.m_pPointer;
	AP_SET4(this->m_matrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(this->m_matrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	this->m_bSetup = true;
	this->m_pVehicle.m_pPointer = nullptr;
	this->m_bTakeVehicle = false;
	this->m_matrix.m_Matrix.col[3] = static_cast<IMovingObject *>(pVehicleToEnter.m_pPointer)->GetPosition().m_Vector;
}

// 0x39d838 CGameState_Teleport::~CGameState_Teleport
CGameState_Teleport::~CGameState_Teleport() {

  return;
}

