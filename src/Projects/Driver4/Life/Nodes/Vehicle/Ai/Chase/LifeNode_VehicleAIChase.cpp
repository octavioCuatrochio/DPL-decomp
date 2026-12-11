// STATUS: PORTED
// note (regression 2026-12-11): OnEnable port crash (4/40) inside the real CLifeSystem_AIChaseCoordinator::GetPursuer/GetTargetCharacter -> GetCageFreeSlotCount on the tester-randomised singleton node global (see LifeSystem_AIChaseCoordinator.cpp note)
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Chase/LifeNode_VehicleAIChase.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Chase/LifeNode_VehicleAIChase.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b8150 CLifeNode_VehicleAIChase::OnInitialise
void CLifeNode_VehicleAIChase::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
  int flags;
  
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Chaser", this->m_pChaser);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Chase Target", this->m_pChaseTarget);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Speed (MPH)", this->m_speed);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Speed", this->m_speedConverted);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Acceleration", this->m_acceleration);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Traction", this->m_traction);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Hand Of Tom", this->m_handOfTom);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Pusuit Mode", this->m_pursuitMode);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Minimap Display", this->m_displayInMinimap);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  (this->m_target).m_pPointer = (struct CLife_AITarget *)((CLifeActor_AIChaseTarget *)0x0);
  this->m_bRamOnFootTarget = (bool)((byte)((uint)flags >> 0x10) & 1);
  this->m_bRamStationaryVehicle = (bool)((byte)(flags >> 0x11) & 1);
  this->m_bDriveAsCiv = (bool)((byte)(flags >> 0x13) & 1);
  this->m_bIgnoreMajorRoads = (bool)((byte)(flags >> 0x14) & 1);
  this->m_bIgnoreMinorRoads = (bool)((byte)(flags >> 0x15) & 1);
  this->m_bIgnoreOneWarWrongWay = (bool)((byte)(flags >> 0x16) & 1);
  this->m_bIgnoreFootPaths = (bool)((byte)(flags >> 0x17) & 1);
  this->m_bIgnoreLanelessRoads = (bool)((byte)((uint)flags >> 0x18) & 1);
  (this->m_pursuer).m_pPointer = (CLife_AIPursuer *)0x0;
  return;
}

// 0x1b82b0 CLifeNode_VehicleAIChase::OnEnable
void CLifeNode_VehicleAIChase::OnEnable() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal inDesiredChaseSpeed;
	// MAreal inAccelerationMultiplier;
	// MAreal inTractionMultiplier;
	// MAreal inHOGMultiplier;
	if (this->IsEnabled()) {
		return;
	}
	CLifeSystem_AIChaseCoordinator *coordinator = (CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7];
	this->m_pursuer = coordinator->GetPursuer(this->m_pChaser);
	TTargetPointer__164_30894 target = coordinator->GetTargetCharacter(this->m_pChaseTarget);
	CLife_AIPursuer *pursuer = this->m_pursuer.m_pPointer;
	this->m_target = target;
	if (pursuer == nullptr) {
		return;
	}
	if (target.m_pPointer == nullptr) {
		return;
	}
	pursuer->m_pPursuer.m_pPointer->m_rDesiredChaseSpeed = this->m_speedConverted;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rAccelerationMultiplier = this->m_acceleration;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rTractionMultiplier = this->m_traction;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rHOGMultiplier = this->m_handOfTom;
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_bDriveAsCiv = this->m_bDriveAsCiv;
	AIChasePursuerClass *pAVar2 = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	pAVar2->m_ui8PermittedRoadTypeFlags = (this->m_bIgnoreMajorRoads == false) ? (pAVar2->m_ui8PermittedRoadTypeFlags & 0xfe) : (pAVar2->m_ui8PermittedRoadTypeFlags | 1);
	pAVar2 = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	pAVar2->m_ui8PermittedRoadTypeFlags = (this->m_bIgnoreMinorRoads == false) ? (pAVar2->m_ui8PermittedRoadTypeFlags & 0xfd) : (pAVar2->m_ui8PermittedRoadTypeFlags | 2);
	pAVar2 = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	pAVar2->m_ui8PermittedRoadTypeFlags = (this->m_bIgnoreOneWarWrongWay == false) ? (pAVar2->m_ui8PermittedRoadTypeFlags & 0xfb) : (pAVar2->m_ui8PermittedRoadTypeFlags | 4);
	pAVar2 = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	pAVar2->m_ui8PermittedRoadTypeFlags = (this->m_bIgnoreFootPaths == false) ? (pAVar2->m_ui8PermittedRoadTypeFlags & 0xf7) : (pAVar2->m_ui8PermittedRoadTypeFlags | 8);
	pAVar2 = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	pAVar2->m_ui8PermittedRoadTypeFlags = (this->m_bIgnoreLanelessRoads == false) ? (pAVar2->m_ui8PermittedRoadTypeFlags & 0xef) : (pAVar2->m_ui8PermittedRoadTypeFlags | 0x10);
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_eCheatSettings = eD3Default;
	if (this->m_pursuitMode == 2) {
		CAutoPtr_AIChaseTargetClass_int_ obj = this->m_target.m_pPointer->GetAIObject();
		obj.m_pPointer->m_ui8BehaviourFlags = obj.m_pPointer->m_ui8BehaviourFlags | 0x10;
	} else if (this->m_pursuitMode == 3) {
		CAutoPtr_AIChaseTargetClass_int_ obj = this->m_target.m_pPointer->GetAIObject();
		obj.m_pPointer->m_ui8BehaviourFlags = obj.m_pPointer->m_ui8BehaviourFlags | 0x20;
	} else if (this->m_pursuitMode == 4) {
		CAutoPtr_AIChaseTargetClass_int_ obj = this->m_target.m_pPointer->GetAIObject();
		obj.m_pPointer->m_ui8BehaviourFlags = obj.m_pPointer->m_ui8BehaviourFlags | 0x40;
	}
	CAutoPtr_AIChaseTargetClass_int_ obj1 = this->m_target.m_pPointer->GetAIObject();
	obj1.m_pPointer->m_ui8BehaviourFlags = (this->m_bRamOnFootTarget == false) ? (obj1.m_pPointer->m_ui8BehaviourFlags & 0xfb) : (obj1.m_pPointer->m_ui8BehaviourFlags | 4);
	CAutoPtr_AIChaseTargetClass_int_ obj2 = this->m_target.m_pPointer->GetAIObject();
	obj2.m_pPointer->m_ui8BehaviourFlags = (this->m_bRamStationaryVehicle == false) ? (obj2.m_pPointer->m_ui8BehaviourFlags & 0xf7) : (obj2.m_pPointer->m_ui8BehaviourFlags | 8);
	if (this->GetOwnerID() == 0x92) {
		CAutoPtr_CLifeActor_Vehicle_int_ vehicleActor = static_cast<CLifeActor_Character *>(this->m_pChaser.m_pPointer)->actorVehiclePtr();
		CSpoolableMissionObject *spool = vehicleActor.m_pPointer->m_piVehicleInstance.m_pPointer->GetSpoolHandler();
		spool->Unregister();
	}
	coordinator->LinkPursuerToTarget(this->m_pursuer, this->m_target);
}

// 0x1b86c0 CLifeNode_VehicleAIChase::~CLifeNode_VehicleAIChase
CLifeNode_VehicleAIChase::~CLifeNode_VehicleAIChase() {
                    /* end of inlined section */

  (((BaseLifeNode *)this))->BaseLifeNode::Disable();

  return;
}

// 0x1b8708 CLifeNode_VehicleAIChase::OnDisable
void CLifeNode_VehicleAIChase::OnDisable() {
	if (this->IsEnabled()) {
		if (this->m_pursuer.m_pPointer != nullptr && this->m_target.m_pPointer != nullptr) {
			((CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7])->UnlinkPursuerFromTarget(this->m_pursuer, this->m_target);
		}
		this->m_target.m_pPointer = nullptr;
		this->m_pursuer.m_pPointer = nullptr;
	}
}

// 0x1b8770 CLifeNode_VehicleAIChase::OnUpdate
int CLifeNode_VehicleAIChase::OnUpdate(bool &returnEabled, eNodeFireWire &returnWireToFire) {
  CLife_AIPursuer *this_00;
  bool bVar1;
  
  this_00 = (this->m_pursuer).m_pPointer;
  if ((this_00 != nullptr) && (bVar1 = this_00->IsInPursuit(), !bVar1) ) {
    returnEabled = false;
    returnWireToFire = eWire_Fail;
  }
  return 0x3c;
}

