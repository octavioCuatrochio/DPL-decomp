// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/CharacterWatch/LineofSight/WatchLineOfSightNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/CharacterWatch/LineofSight/WatchLineOfSightNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b5c70 Life::Node::Watch::LineOfSight::Class::OnInitialise
void Life__Node__Watch__LineOfSight__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targetActor;
	// struct CAutoPtr_ILifeActor_int_ targetCharacterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targetVehiclePtr;
	// int flags;
	// PS2 asm: the four out-params are consecutive stack slots (sp+0, +4, +8, +0xc); PC keeps them as an array
	CAutoPtr_ILifeActor_int_ actors[4] = {};
	int flags = 0;
	CLifePropertyStream *stream = lifePropertyStreamPtr.m_pPointer;
	if (!stream->GetWireCollection((char *)"pWireCollection", this->m_wires)) {
		return;
	}
	if (!stream->GetActor((char *)"First Actor", actors[0])) {
		return;
	}
	this->m_lifeActor_CharacterPtr.m_pPointer = (CLifeActor_Character *)actors[0].m_pPointer;
	stream->GetActor((char *)"Target Actor", actors[1]);
	this->m_targetActor.m_pPointer = actors[1].m_pPointer;
	if (actors[1].m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Character) {
		this->targetType = targetIsCharacter;
		stream->GetActor((char *)"Target Actor", actors[2]);
		this->m_lifeActor_targetCharacterPtr.m_pPointer = (CLifeActor_Character *)actors[2].m_pPointer;
	}
	if (actors[1].m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Vehicle) {
		this->targetType = targetIsVehicle;
		stream->GetActor((char *)"Target Actor", actors[3]);
		this->m_lifeActor_targetVehiclePtr.m_pPointer = (CLifeActor_Vehicle *)actors[3].m_pPointer;
	}
	stream->GetFlags((char *)"Flags", flags);
	this->m_includeInitialFail = (bool)((flags >> 3) & 1);
	this->m_singleShot = (bool)(flags & 1);
	this->m_includeInitialSuccess = (bool)((flags >> 2) & 1);
}

// 0x1b5db8 Life::Node::Watch::LineOfSight::Class::GetTargetLocation
struct MAv3 Life__Node__Watch__LineOfSight__Class::GetTargetLocation(int gameStepIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 location;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// struct CAutoPtr_CLifeActor_Vehicle_int_ temp;
	// struct MAv3 returnValue;
	// float rawRightX;
	// float rawRightY;
	// bool strafing;
	// bool centreCamera;
	// bool freeAim;
	// bool validTarget;
	// bool originalFreeAim;
	// struct IPlayer *piPlayer;
	// struct MAm4 position;
  CAutoPtr_ILifeActor_int_ CVar1 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  IPlayer *piPlayer;
  CAutoPtr_IPlayerDriverBehaviour_int_ CVar3;
  GameCamera *this_00;
  CAutoPtr_CLifeActor_Vehicle_int_ temp;
  MAv4 MVar4;
  MAv3 MVar5;
  MAv3 MVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  bool strafing;
  bool centreCamera;
  bool freeAim;
  bool validTarget;
  bool originalFreeAim;
  MAm4 position;
  float rawRightX;
  float rawRightY;
  MAv4 location;
  
  fVar7 = 0.0f;
  fVar8 = 0.0f;
  fVar9 = 0.0f;
  fVar10 = 0.0f;
  if (this->targetType == targetIsVehicle) {
    MVar4 = ((CLifeActor_Vehicle *)((this->m_lifeActor_targetVehiclePtr).m_pPointer))->CLifeActor_Vehicle::position(gameStepIndex);
    AP_F4(MVar5.m_Vector)[3] = 0.0f;
    AP_F4(MVar5.m_Vector)[0] = BITCAST(float,AP_F4(MVar4.m_Vector)[0]);
    AP_F4(MVar5.m_Vector)[1] = BITCAST(float,AP_F4(MVar4.m_Vector)[1]);
    AP_F4(MVar5.m_Vector)[2] = BITCAST(float,AP_F4(MVar4.m_Vector)[2]);
  }
  else if (this->targetType == targetIsCharacter) {
    CVar1 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayerActor();
    if ((CLifeActor_Character *)CVar1.m_pPointer == (this->m_lifeActor_targetCharacterPtr).m_pPointer) {
      strafing = false;
      centreCamera = false;
      freeAim = false;
      validTarget = false;
      originalFreeAim = false;
      piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
      CVar3 = (piPlayer)->GetDriverBehaviour();
      // asm 0x1b5e7c: the five bools are sp+0..4 (strafing, centreCamera, freeAim, validTarget, originalFreeAim)
      ((CVar3.m_pPointer))->GetCameraData(rawRightX, rawRightY, strafing, centreCamera, freeAim, validTarget, originalFreeAim);
      if (originalFreeAim != false) {
        this_00 = GameCamera::GetInstance();
        position = this_00->GetCameraMatrix();   // asm 0x1b5eb8: $4 = &position (sret), $5 = the camera
        AP_F4(MVar6.m_Vector)[0] = fVar7 + AP_F4(position.m_Matrix.col[3])[0];
        AP_F4(MVar6.m_Vector)[1] = fVar8 + AP_F4(position.m_Matrix.col[3])[1];
        AP_F4(MVar6.m_Vector)[2] = fVar9 + AP_F4(position.m_Matrix.col[3])[2];
        AP_F4(MVar6.m_Vector)[3] = fVar10 - fVar10;
        return AP_VEC<MAv3>(MVar6.m_Vector);
      }
    }
    temp = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::actorVehiclePtr();
    MVar4 = ((CLifeActor_Character *)((this->m_lifeActor_targetCharacterPtr).m_pPointer))->CLifeActor_Character::position(gameStepIndex);
    AP_F4(MVar5.m_Vector)[0] = AP_F4(MVar4.m_Vector)[0];
    AP_F4(location.m_Vector)[1] = AP_F4(MVar4.m_Vector)[1];
    AP_F4(MVar5.m_Vector)[2] = AP_F4(MVar4.m_Vector)[2];
    AP_F4(location.m_Vector)[3] = AP_F4(MVar4.m_Vector)[3];
    AP_F4(MVar5.m_Vector)[1] = AP_F4(location.m_Vector)[1] + 1.6f;
    AP_F4(MVar5.m_Vector)[3] = 0.0f;
    if (temp.m_pPointer != (CLifeActor_Vehicle *)0x0) {
      AP_F4(location.m_Vector)[0] = AP_F4(MVar5.m_Vector)[0];
      AP_F4(location.m_Vector)[2] = AP_F4(MVar5.m_Vector)[2];
      MVar4 = ((CLifeActor_Vehicle *)(temp.m_pPointer))->CLifeActor_Vehicle::GetPosition();
      AP_F4(MVar5.m_Vector)[3] = 0.0f;
      AP_F4(MVar5.m_Vector)[0] = BITCAST(float,AP_F4(MVar4.m_Vector)[0]);
      AP_F4(MVar5.m_Vector)[1] = BITCAST(float,AP_F4(MVar4.m_Vector)[1]);
      AP_F4(MVar5.m_Vector)[2] = BITCAST(float,AP_F4(MVar4.m_Vector)[2]);
    }
  }
  else {
    { unsigned __int128 ap_v = (ZEXT816(0)); memcpy((void *)&(MVar5.m_Vector), &ap_v, 16); }
  }
  return AP_VEC<MAv3>(MVar5.m_Vector);
}

// 0x1b5f98 Life::Node::Watch::LineOfSight::Class::StatusCheck
bool Life__Node__Watch__LineOfSight__Class::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// float length;
	// PHobject *physobjToIgnore;
	// struct PHLineCollisionResult collision_result;
	// struct PHLineCollisionParameters params;
	// struct MAv4 location;
	// MAreal z;
	// MAreal x;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal result;
	// struct MAv3 dummy;
	// struct MAv3 returnValue;
	// struct CAutoPtr_IVehicle_int_ vehicle;
	// struct CAutoPtr_CLifeActor_Vehicle_int_ vehicleForCharacter;
  unsigned int gameStepIndex;
  void *this_00;
  CAutoPtr_ILifeActor_int_ playerActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  ICharacter *playerCharacter;
  CAutoPtr_IVehicle_int_ vehicle2;
  CAutoPtr_IHandling_int_ handling;
  PHobject *physobjToIgnore;
  CAutoPtr_CLifeActor_Vehicle_int_ vehicleForCharacter;
  MAv3 targetLocation;
  MAv4 MVar7;
  TargetType__282_14654 TVar8;
  unsigned __int128 auVar9;
  float sQRT;
  float fVar11;
  PHLineCollisionResult collision_result;
  PHLineCollisionParameters params;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  
  fVar11 = 1.0f;
  physobjToIgnore = nullptr;
  gameStepIndex = (*(unsigned int *)&((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame);
  targetLocation = this->GetTargetLocation(gameStepIndex);
  MVar7 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->position(gameStepIndex);
  fStack_60 = AP_F4(targetLocation.m_Vector)[0];
  fStack_5c = AP_F4(targetLocation.m_Vector)[1];
  fStack_58 = AP_F4(targetLocation.m_Vector)[2];
  fStack_54 = AP_F4(targetLocation.m_Vector)[3];
  fStack_60 = fStack_60 - AP_F4(MVar7.m_Vector)[0];
  fStack_5c = fStack_5c - (AP_F4(MVar7.m_Vector)[1] + 1.6f);
  fStack_58 = fStack_58 - AP_F4(MVar7.m_Vector)[2];
  fVar11 = fVar11 / SQRT(fStack_60 * fStack_60 + fStack_5c * fStack_5c + fStack_58 * fStack_58);
  sQRT = SQRT(fStack_60 * fStack_60 + fStack_5c * fStack_5c + fStack_58 * fStack_58);
  MVar7 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->position(gameStepIndex);
  AP_LNSET<4,4>(auVar9, AP_F4(MVar7.m_Vector)[1] + 1.6f);
  AP_LNSET<0,4>(auVar9, AP_F4(MVar7.m_Vector)[0]);
  AP_LNSET<8,4>(auVar9, AP_F4(MVar7.m_Vector)[2]);
  AP_LNSET<12,4>(auVar9, 0);
  if (this->targetType == targetIsVehicle) {
    physobjToIgnore = ((CLifeActor_Vehicle *)((this->m_lifeActor_targetVehiclePtr).m_pPointer))->PHobjectPtr();
    TVar8 = this->targetType;
  }
  else {
    TVar8 = this->targetType;
  }
  this_00 = _7hamster_g_aSingletons[ESingletonType_LifeSystem];
  if (TVar8 == targetIsCharacter) {
    playerActor = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerActor();
    if ((CLifeActor_Character *)playerActor.m_pPointer == (this->m_lifeActor_targetCharacterPtr).m_pPointer) {
      playerCharacter = ((CLifeSystem *)(this_00))->GetPlayerCharacter();
      vehicle2 = (playerCharacter)->GetVehicle();
      if (vehicle2.m_pPointer != nullptr) {
        handling = ((vehicle2.m_pPointer))->GetHandling();
        physobjToIgnore = (PHobject *)((IHandlingInternal *)(handling.m_pPointer))->GetPhysicsObject();
      }
    }
    else {
      vehicleForCharacter = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->actorVehiclePtr();
      if (vehicleForCharacter.m_pPointer != nullptr) {
        physobjToIgnore = ((CLifeActor_Vehicle *)(vehicleForCharacter.m_pPointer))->PHobjectPtr();
      }
    }
  }
  AP_F4(params.point.m_Vector)[0] = AP_LN<0,4>(auVar9);
  AP_F4(params.point.m_Vector)[1] = AP_LN<4,4>(auVar9);
  AP_F4(params.point.m_Vector)[2] = AP_LN<8,4>(auVar9);
  AP_F4(params.point.m_Vector)[3] = AP_LN<12,4>(auVar9);
  params.lineCheck = 0x80;
  params.exclude = physobjToIgnore;
  AP_SET4(params.direction.m_Vector, fStack_60 * fVar11, fStack_5c * fVar11, fStack_58 * fVar11, (fStack_54 - 0.0f) * fVar11);
  params.length = sQRT;
  phLineCollision(g_physics_engine,&params,&collision_result,1,0.0f,(BPStaticOverlaps *)0x0, (BPStaticOverlaps *)0x0,4);
  return collision_result.result == 1;
}

// 0x1b6228 Life::Node::Watch::LineOfSight::Class::~Class
Life__Node__Watch__LineOfSight__Class::~Life__Node__Watch__LineOfSight__Class() {


  return;
}

// 0x1b6278 Life::Node::Watch::LineOfSight::Class::OnEnable
void Life__Node__Watch__LineOfSight__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialStatus;
	// bool on;
  bool includeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  includeInitialSuccess = this->m_includeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (includeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_includeInitialFail;
      goto LAB_001b62d0;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001b62d0:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1b6310 Life::Node::Watch::LineOfSight::Class::OnDisable
void Life__Node__Watch__LineOfSight__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1b6340 Life::Node::Watch::LineOfSight::Class::OnUpdate
int Life__Node__Watch__LineOfSight__Class::OnUpdate() {
  bool bVar1;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      ((WireCollection *)(&this->m_wires))->NotifySuccess();
      cVar2 = this->m_singleShot;
    }
    else {
      ((WireCollection *)(&this->m_wires))->NotifyFailure();
      cVar2 = this->m_singleShot;
    }
    if (cVar2 != '\0') {
      (this)->Disable();
    }
  }
  return 0x1e;
}

