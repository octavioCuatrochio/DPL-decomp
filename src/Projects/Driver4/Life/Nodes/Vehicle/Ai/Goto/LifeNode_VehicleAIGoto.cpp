// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Goto/LifeNode_VehicleAIGoto.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Goto/LifeNode_VehicleAIGoto.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b79d0 CLifeNode_VehicleAIGoto::OnInitialise
void CLifeNode_VehicleAIGoto::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
  uint uVar1;
  int flags;
  
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Chaser", this->m_pChaseActor);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Target", this->m_pTargetActor)
  ;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Speed", this->m_speed);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Trigger Radius", this->m_triggerRadius);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Acceleration", this->m_acceleration);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Traction", this->m_traction);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Hand of Tom", this->m_handOfTom);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  uVar1 = flags >> 0x10 & 1;
  this->m_bUseHandbrakeToStop = (bool)((byte)(flags >> 0x11) & 1);
  this->m_bDriveAsCiv = (bool)((byte)(flags >> 0x13) & 1);
  this->m_bIgnoreMajorRoads = (bool)((byte)(flags >> 0x14) & 1);
  this->m_bIgnoreMinorRoads = (bool)((byte)(flags >> 0x15) & 1);
  this->m_bIgnoreOneWarWrongWay = (bool)((byte)(flags >> 0x16) & 1);
  this->m_bIgnoreFootPaths = (bool)((byte)(flags >> 0x17) & 1);
  this->m_bIgnoreLanelessRoads = (bool)((byte)((uint)flags >> 0x18) & 1);
  this->m_bStopAtTarget = SUB41(uVar1,0);
  if (uVar1 != 0) {
    this->m_triggerRadius = 9.0f;
  }
  (this->m_pursuer).m_pPointer = (CLife_AIPursuer *)0x0;
  this->m_physicsPriority = eVehicleControlCivAIBeached;
  (this->m_target).m_pPointer = (struct CLife_AITarget *)((CLifeActor_AIChaseTarget *)0x0);
  return;
}

// 0x1b7b40 CLifeNode_VehicleAIGoto::OnEnable
void CLifeNode_VehicleAIGoto::OnEnable() {
	if (this->IsEnabled()) {
		return;
	}
	CLifeSystem_AIChaseCoordinator *coordinator = (CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7];
	this->m_pursuer = coordinator->GetPursuer(this->m_pChaseActor);
	TTargetPointer__164_30894 target = ((CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7])->GetTargetCharacter(this->m_pTargetActor);
	this->m_target = target;
	if (this->m_pursuer.m_pPointer == nullptr || target.m_pPointer == nullptr) {
		return;
	}
	if (this->m_pChaseActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Character) {
		CLifeActor_Character *character = static_cast<CLifeActor_Character *>(this->m_pChaseActor.m_pPointer);
		if (character != nullptr) {
			CAutoPtr_CLifeActor_Vehicle_int_ chaseActor_Vehicle = character->actorVehiclePtr();
			if (chaseActor_Vehicle.m_pPointer != nullptr) {
				ILifeInstance_Vehicle *instance = chaseActor_Vehicle.m_pPointer->m_piVehicleInstance.m_pPointer;
				if (instance != nullptr) {
					this->m_physicsPriority = instance->GetPhysicsPriority();
				}
			}
		}
	}
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rDesiredChaseSpeed = this->m_speed;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rAccelerationMultiplier = this->m_acceleration;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rTractionMultiplier = this->m_traction;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rHOGMultiplier = this->m_handOfTom;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_bDriveAsCiv = this->m_bDriveAsCiv;
	AIChasePursuerClass *pursuer = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	if (this->m_bIgnoreMajorRoads == false) {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags & 0xfe;
	} else {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags | 1;
	}
	pursuer = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	if (this->m_bIgnoreMinorRoads == false) {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags & 0xfd;
	} else {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags | 2;
	}
	pursuer = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	if (this->m_bIgnoreOneWarWrongWay == false) {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags & 0xfb;
	} else {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags | 4;
	}
	pursuer = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	if (this->m_bIgnoreFootPaths == false) {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags & 0xf7;
	} else {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags | 8;
	}
	pursuer = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	if (this->m_bIgnoreLanelessRoads == false) {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags & 0xef;
	} else {
		pursuer->m_ui8PermittedRoadTypeFlags = pursuer->m_ui8PermittedRoadTypeFlags | 0x10;
	}
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_eCheatSettings = eD3Default;
	CAutoPtr_AIChaseTargetClass_int_ aiObject = this->m_target.m_pPointer->GetAIObject();
	if (this->m_bStopAtTarget == false) {
		aiObject.m_pPointer->m_ui8BehaviourFlags = aiObject.m_pPointer->m_ui8BehaviourFlags & 0xfe;
	} else {
		aiObject.m_pPointer->m_ui8BehaviourFlags = aiObject.m_pPointer->m_ui8BehaviourFlags | 1;
	}
	aiObject = this->m_target.m_pPointer->GetAIObject();
	if (this->m_bUseHandbrakeToStop == false) {
		aiObject.m_pPointer->m_ui8BehaviourFlags = aiObject.m_pPointer->m_ui8BehaviourFlags & 0xfd;
	} else {
		aiObject.m_pPointer->m_ui8BehaviourFlags = aiObject.m_pPointer->m_ui8BehaviourFlags | 2;
	}
	((CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7])->LinkPursuerToTarget(this->m_pursuer, this->m_target);
}

// 0x1b7dc0 CLifeNode_VehicleAIGoto::OnDisable
void CLifeNode_VehicleAIGoto::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct ILifeActor *p;
	// struct CAutoPtr_CLifeActor_Vehicle_int_ chaseActor_Vehicle;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
  ILifeActor *p;
  CLifeActor_Character *this_00;
  EFactoryType EVar3;
  CAutoPtr_CLifeActor_Vehicle_int_ chaseActor_Vehicle;
  CAutoPtr_IVehicle_int_ CVar4;
  
  ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromTarget(this->m_pursuer, this->m_target);
  p = (this->m_pChaseActor).m_pPointer;
  EVar3 = (p)->hamsterFactoryType();
  if (EVar3 == EFactoryType_LifeActor_Character) {
    this_00 = (CLifeActor_Character *)(this->m_pChaseActor).m_pPointer;
    if (this_00 == (CLifeActor_Character *)0x0) {
      (this->m_target).m_pPointer = (struct CLife_AITarget *)((CLifeActor_AIChaseTarget *)0x0);
    }
    else {
      chaseActor_Vehicle = ((CLifeActor_Character *)(this_00))->CLifeActor_Character::actorVehiclePtr();
      if (chaseActor_Vehicle.m_pPointer == (CLifeActor_Vehicle *)0x0) {
        (this->m_target).m_pPointer = (struct CLife_AITarget *)((CLifeActor_AIChaseTarget *)0x0);
      }
      else {
        CVar4 = ((CLifeActor_Vehicle *)(chaseActor_Vehicle.m_pPointer))->CLifeActor_Vehicle::IVehiclePtr();
        if (CVar4.m_pPointer != (IVehicle *)0x0) {
          ((CVar4.m_pPointer))->SetPhysicsPriority(this->m_physicsPriority);
          ((CVar4.m_pPointer))->SetRenderingPriority(this->m_physicsPriority);
        }
        (this->m_target).m_pPointer = (struct CLife_AITarget *)((CLifeActor_AIChaseTarget *)0x0);
      }
    }
  }
  else {
    (this->m_target).m_pPointer = (struct CLife_AITarget *)((CLifeActor_AIChaseTarget *)0x0);
  }
  (this->m_pursuer).m_pPointer = (CLife_AIPursuer *)0x0;
  return;
}

// 0x1b7e90 CLifeNode_VehicleAIGoto::OnUpdate
int CLifeNode_VehicleAIGoto::OnUpdate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// MAreal result;
  CLife_AIPursuer *this_00;
  bool isInPursuit;
  MAv4 position2;
  MAv4 targetPosition;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  this_00 = (this->m_pursuer).m_pPointer;
  if (this_00 == nullptr) {
    ((WireCollection *)(&this->m_wireCollection))->NotifyFailure();
    (this)->Disable();
  }
  else {
    isInPursuit = this_00->IsInPursuit();
    if (isInPursuit) {
      position2 = ((CLife_AIPursuer *)((this->m_pursuer).m_pPointer))->GetPosition();
      targetPosition = (((CLife_AITarget *)(this->m_target).m_pPointer))->CLife_AITarget::GetTargetPosition();
      fStack_20 = AP_F4(position2.m_Vector)[0];
      fStack_1c = AP_F4(position2.m_Vector)[1];
      fStack_18 = AP_F4(position2.m_Vector)[2];
      fStack_14 = AP_F4(position2.m_Vector)[3];
      fStack_20 = fStack_20 - AP_F4(targetPosition.m_Vector)[0];
      fStack_1c = fStack_1c - AP_F4(targetPosition.m_Vector)[1];
      fStack_18 = fStack_18 - AP_F4(targetPosition.m_Vector)[2];
      fStack_14 = fStack_14 - AP_F4(targetPosition.m_Vector)[3];
      if ((this->m_triggerRadius <= SQRT(fStack_20 * fStack_20 + fStack_1c * fStack_1c + fStack_18 * fStack_18 + fStack_14 * fStack_14)) && (((((this->m_pursuer).m_pPointer)->m_pPursuer).m_pPointer)->m_bAtTarget == false)) {
        return 0x3c;
      }
      ((WireCollection *)(&this->m_wireCollection))->NotifySuccess();
    }
    else {
      ((WireCollection *)(&this->m_wireCollection))->NotifyFailure();
    }
    (this)->Disable();
  }
  return 0x3c;
}

// 0x1b80d8 CLifeNode_VehicleAIGoto::~CLifeNode_VehicleAIGoto
CLifeNode_VehicleAIGoto::~CLifeNode_VehicleAIGoto() {
                    /* end of inlined section */

  (((BaseLifeNode *)this))->BaseLifeNode::Disable();

  return;
}

