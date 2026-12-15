// STATUS: PORTED untested: 0x1b43e0(PS2 crashes on every input). Tester gap?: OnEnable 0x1b4b78 / OnUpdate 0x1b4c38 port crash in 1-3 of 100-600 trials (always arg0 0x1020670 world with CLifePlayer/CPlayerDriverBehaviour objects behind IPlayer*); StatusCheck 0x1b45a8 PASS alone (278 trials) | untested asm-reviewed line by line 2026-12-12
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/CharacterWatch/TargetedByPlayer/WatchTargetedByPlayerNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/CharacterWatch/TargetedByPlayer/WatchTargetedByPlayerNode.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// VU0 vrsqrt: Q = 1 / sqrt(x); sqrt of a negative takes |x|, division by zero gives the largest float.
static inline float targeted_vu_rsqrt(float x) {
	float ax = __builtin_fabsf(x);
	if (ax == 0.0f) return vu0_from_bits(0x7f7fffffu);
	return vu0_rsqrt(1.0f, ax);
}

// 0x1b43e0 Life::Node::Watch::TargetedByPlayer::Class::OnInitialise
void Life__Node__Watch__TargetedByPlayer__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ targeterLifeActorPtr;
	// struct CAutoPtr_ILifeActor_int_ targetedLifeActorPtr;
	// int flags;
	// struct ILifeActor *p;
	CAutoPtr_ILifeActor_int_ targeterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	CAutoPtr_ILifeActor_int_ targetedLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
	int flags = 0;
	targeterLifeActorPtr.m_pPointer = nullptr;
	targetedLifeActorPtr.m_pPointer = nullptr;
	lifePropertyStreamPtr.m_pPointer->GetWireCollection((char *)"pWireCollection", this->m_wires);
	lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Targeter", targeterLifeActorPtr);
	this->m_lifeActor_Targeter.m_pPointer = static_cast<CLifeActor_Character *>(targeterLifeActorPtr.m_pPointer);
	lifePropertyStreamPtr.m_pPointer->GetActor((char *)"Targeted", targetedLifeActorPtr);
	this->m_targetedActor.m_pPointer = targetedLifeActorPtr.m_pPointer;
	if (this->m_targetedActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Character) {
		this->targetType = eTargetIsCharacter;
		this->m_lifeActor_targetCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(this->m_targetedActor.m_pPointer);
	}
	if (this->m_targetedActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Vehicle) {
		this->targetType = eTargetIsVehicle;
		this->m_lifeActor_targetVehiclePtr.m_pPointer = static_cast<CLifeActor_Vehicle *>(this->m_targetedActor.m_pPointer);
	}
	EFactoryType propType = this->m_targetedActor.m_pPointer->hamsterFactoryType();
	if (propType == EFactoryType_LifeActor_Prop
	    || this->m_targetedActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_WorldProp) {
		this->targetType = eTargetIsProp;
		this->m_lifeActor_targetPropPtr.m_pPointer = static_cast<ILifeActor_Prop *>(this->m_targetedActor.m_pPointer);
	}
	if (this->m_targetedActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Marker) {
		// the PS2 sets eTargetIsProp (not eTargetIsMarker) for a marker target
		this->targetType = eTargetIsProp;
		this->m_lifeActor_targetMarkerPtr.m_pPointer = static_cast<CLifeActor_Marker *>(this->m_targetedActor.m_pPointer);
	}
	lifePropertyStreamPtr.m_pPointer->GetEnum((char *)"Aim Type", this->m_aimingType);
	lifePropertyStreamPtr.m_pPointer->GetFlags((char *)"Flags", flags);
	this->m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul = 0x79;
	this->m_includeInitialSuccess = (bool)((flags >> 2) & 1);
	this->m_singleShot = (bool)(flags & 1);
	this->m_includeInitialFail = (bool)((flags >> 3) & 1);
	this->m_usingGunManHack = (bool)((flags >> 0x10) & 1);
	this->m_gunManHackShouldReturnSuccess = false;
}

// 0x1b45a8 Life::Node::Watch::TargetedByPlayer::Class::StatusCheck
bool Life__Node__Watch__TargetedByPlayer__Class::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 targeterPositionMaV4;
	// struct MAv4 targeterTargetPositionMaV4;
	// struct MAv4 m_actorCharacterTargetPosition;
	// bool playerIsTargeter;
	// float rawRightX;
	// float rawRightY;
	// bool strafing;
	// bool centreCamera;
	// bool freeAim;
	// bool validTarget;
	// bool originalFreeAim;
	// struct IPlayer *piPlayer;
	// struct MAv4 targeterLineOfSightMaV4;
	// float radius;
	// struct CAutoPtr_CTarget_int_ playersTarget;
	// struct MAv4 playersPos;
	// float heading;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// struct MAv2 linePositionMinusCirclePositionMaV2;
	// struct MAv2 targeterLineOfSightMaV2;
	// float returnIntersectionParameter0;
	// float returnIntersectionParameter1;
	// bool Targeting;
	// bool targetIsDead;
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ piVehicleInstance;
	// struct ILifeInstance_Vehicle *result;
	// MAreal result;
	// struct MAv2 result;
	// MAreal y;
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	float targeterPos[4], targetPos[4], actorPos[4] = {0, 0, 0, 0};
	MAv4 mv = this->m_lifeActor_Targeter.m_pPointer->position(gameStepIndex);
	memcpy(targeterPos, &mv, 16);
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	CLifeActor_Character *playerActor = static_cast<CLifeActor_Character *>(lifeSystem->GetPlayerActor().m_pPointer);
	float rawRightX = 0.0f, rawRightY = 0.0f;
	bool strafing = false, centreCamera = false, freeAim = false, validTarget = false, originalFreeAim = false;
	IPlayer *piPlayer = lifeSystem->GetPlayer(EPlayer1);
	IPlayerDriverBehaviour *behaviour = piPlayer->GetDriverBehaviour().m_pPointer;
	behaviour->GetCameraData(rawRightX, rawRightY, strafing, centreCamera, freeAim, validTarget, originalFreeAim);
	bool playerIsTargeter = false;
	memset(targetPos, 0, sizeof(targetPos));
	if (this->m_lifeActor_Targeter.m_pPointer == playerActor) {
		CTarget *target = playerActor->GetActualTarget().m_pPointer;
		int aim = this->m_aimingType;
		if (aim == 2) {
			if (originalFreeAim) return false;
			if (this->m_usingGunManHack != false) {
				if (this->m_gunManHackShouldReturnSuccess != false) return true;
			}
			if (target->m_eType == ETarget_Invalid) return false;
		} else if (aim >= 3) {
			if (aim == 3 && !originalFreeAim) return false;
		}
		playerIsTargeter = true;
		if (target == nullptr || target->m_eType == ETarget_Invalid) {
			MAv4 pp = playerActor->position(gameStepIndex);
			float ppos[4];
			memcpy(ppos, &pp, 16);
			float heading = playerActor->heading(gameStepIndex);
			float sinH = vu0_sin(heading);
			float cosH = vu0_cos(heading);
			targetPos[0] = vu0_add(sinH, ppos[0]);
			targetPos[1] = vu0_add(0.0f, ppos[1]);
			targetPos[2] = vu0_add(cosH, ppos[2]);
			targetPos[3] = vu0_add(0.0f, ppos[3]);
		} else {
			MAv4 tp = target->GetPosition();
			memcpy(targetPos, &tp, 16);
		}
	}
	if (!playerIsTargeter) {
		MAv4 tp = this->m_lifeActor_Targeter.m_pPointer->targetPosition();
		memcpy(targetPos, &tp, 16);
	}
	float diff[3];
	for (int i = 0; i < 3; ++i) diff[i] = vu0_sub(targetPos[i], targeterPos[i]);
	float sumSq = vu0_add(vu0_add(vu0_mul(diff[0], diff[0]), vu0_mul(diff[1], diff[1])), vu0_mul(diff[2], diff[2]));
	float q = targeted_vu_rsqrt(sumSq);
	float losX = vu0_mul(vu0_mul(diff[0], q), vu0_from_bits(0x42c80000u));
	float losZ = vu0_mul(vu0_mul(diff[2], q), vu0_from_bits(0x42c80000u));
	float radius = vu0_from_bits(0x3ea66666u);
	if (!this->m_lifeActor_Targeter.m_pPointer->weaponDrawn()) return false;
	bool targetIsDead = false;
	switch ((int)this->targetType) {
	case 1: {
		MAv4 ap = this->m_lifeActor_targetCharacterPtr.m_pPointer->GetTargettablePosition();
		memcpy(actorPos, &ap, 16);
		targetIsDead = this->m_lifeActor_targetCharacterPtr.m_pPointer->health() <= 0.0f;
		break;
	}
	case 0: {
		radius = 2.0f;
		MAv4 ap = this->m_lifeActor_targetVehiclePtr.m_pPointer->position(gameStepIndex);
		memcpy(actorPos, &ap, 16);
		CAutoPtr_IQueryActorInterface_int_ q2 = this->m_lifeActor_targetVehiclePtr.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Vehicle *piVehicleInstance = nullptr;
		if (q2.m_pPointer != nullptr) {
			piVehicleInstance = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q2.m_pPointer)));
		}
		if (piVehicleInstance != nullptr) {
			IVehicle *piVehicle = piVehicleInstance->IVehiclePtr().m_pPointer;
			if (piVehicle != nullptr) {
				targetIsDead = piVehicle->QueryVehicleDeathState() != eVDSAlive;
			}
		}
		break;
	}
	case 2: {
		MAv4 ap = this->m_lifeActor_targetPropPtr.m_pPointer->GetPosition();
		memcpy(actorPos, &ap, 16);
		targetIsDead = this->m_lifeActor_targetPropPtr.m_pPointer->IsSmashed();
		break;
	}
	case 3: {
		MAv4 ap = this->m_lifeActor_targetMarkerPtr.m_pPointer->GetPosition();
		memcpy(actorPos, &ap, 16);
		break;
	}
	default:
		break;
	}
	if (targetIsDead) return false;
	MAv2 linePositionMinusCirclePositionMaV2;
	MAv2 targeterLineOfSightMaV2;
	linePositionMinusCirclePositionMaV2.m_Vector.v[0] = vu0_sub(targeterPos[0], actorPos[0]);
	linePositionMinusCirclePositionMaV2.m_Vector.v[1] = vu0_sub(targeterPos[2], actorPos[2]);
	targeterLineOfSightMaV2.m_Vector.v[0] = losX;
	targeterLineOfSightMaV2.m_Vector.v[1] = losZ;
	float returnIntersectionParameter0 = 0.0f;
	float returnIntersectionParameter1 = 0.0f;
	unsigned int hit = AI__finiteLineIntersectHorizontalCircleSizeOrderResults(
		linePositionMinusCirclePositionMaV2, targeterLineOfSightMaV2, radius * radius,
		returnIntersectionParameter0, returnIntersectionParameter1);
	bool result = hit != 0;
	if (this->m_usingGunManHack == false) return result;
	if (this->m_gunManHackShouldReturnSuccess == false) {
		this->m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul = 0;
		this->m_gunManHackShouldReturnSuccess = result;
	}
	return result;
}

// 0x1b4b28 Life::Node::Watch::TargetedByPlayer::Class::~Class
Life__Node__Watch__TargetedByPlayer__Class::~Life__Node__Watch__TargetedByPlayer__Class() {


  return;
}

// 0x1b4b78 Life::Node::Watch::TargetedByPlayer::Class::OnEnable
void Life__Node__Watch__TargetedByPlayer__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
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
      goto LAB_001b4bd0;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001b4bd0:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1b4c10 Life::Node::Watch::TargetedByPlayer::Class::OnDisable
void Life__Node__Watch__TargetedByPlayer__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1b4c38 Life::Node::Watch::TargetedByPlayer::Class::OnUpdate
int Life__Node__Watch__TargetedByPlayer__Class::OnUpdate() {
  bool bVar1;
  char cVar2;
  bool statusCheck;
  int iVar4;
  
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
    if (cVar2 == '\0') {
      iVar4 = this->m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul;
      goto LAB_001b4ca4;
    }
    (this)->Disable();
  }
  iVar4 = this->m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul;
LAB_001b4ca4:
  if (iVar4 < 0x79) {
    this->m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul = iVar4 + 1;
  }
  else {
    this->m_gunManHackShouldReturnSuccess = false;
  }
  return 1;
}

