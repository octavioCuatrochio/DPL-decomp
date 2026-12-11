// STATUS: PORTED
// note (regression 2026-12-11): OnEnable port crash inside the real CLifeSystem_AIChaseCoordinator::GetPursuer -> GetCageFreeSlotCount on the tester-randomised singleton node global (see LifeSystem_AIChaseCoordinator.cpp note)
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Racetrack/LifeNode_VehicleAIRaceTrack.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Racetrack/LifeNode_VehicleAIRaceTrack.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b8fe0 CLifeNode_VehicleAIRaceTrack::OnEnable
void CLifeNode_VehicleAIRaceTrack::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// MAreal inDesiredChaseSpeed;
	// MAreal inAccelerationMultiplier;
	// MAreal inTractionMultiplier;
	// MAreal inHOGMultiplier;
	if (!this->IsEnabled()) {
		CLifeSystem_AIChaseCoordinator *coordinator = (CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7];
		TPursuerPointer pursuer = coordinator->GetPursuer(this->m_pCharacterActor);
		this->m_pursuer = pursuer;
		if (pursuer.m_pPointer != nullptr) {
			pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rDesiredChaseSpeed = this->m_speed;
			this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rAccelerationMultiplier = this->m_acceleration;
			this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rTractionMultiplier = this->m_traction;
			this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_rHOGMultiplier = this->m_handOfTom;
			this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_eCheatSettings = eNone;
			coordinator->StartRandomWander(this->m_pursuer);
			CAutoPtr_CLifeActor_Vehicle_int_ vehicleActor = static_cast<CLifeActor_Character *>(this->m_pCharacterActor.m_pPointer)->actorVehiclePtr();
			ILifeInstance_Vehicle *instance = vehicleActor.m_pPointer->m_piVehicleInstance.m_pPointer;
			CSpoolableMissionObject *spool = instance->GetSpoolHandler();
			spool->Unregister();
			CAutoPtr_IVehicle_int_ vehicle = instance->IVehiclePtr();
			if (vehicle.m_pPointer != nullptr) {
				vehicle.m_pPointer->SetPhysicsPriority(eVehicleControlRaceAI);
				vehicle.m_pPointer->SetRenderingPriority(eVehicleControlRaceAI);
			}
		}
	}
}

// 0x1b9110 CLifeNode_VehicleAIRaceTrack::OnUpdate
int CLifeNode_VehicleAIRaceTrack::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
  CLife_AIPursuer *this_00;
  ILifeInstance_Vehicle *pIVar1;
  bool bVar2;
  CAutoPtr_CLifeActor_Vehicle_int_ actorVehiclePtr2;
  CAutoPtr_IVehicle_int_ iVehiclePtr;
  
  this_00 = (this->m_pursuer).m_pPointer;
  if ((this_00 == nullptr) || (bVar2 = this_00->IsInPursuit(), !bVar2) ) {
    enabled = false;
    wireToFire = eWire_Fail;
  }
  actorVehiclePtr2 = (((CLifeActor_Character *)(this->m_pCharacterActor).m_pPointer))->CLifeActor_Character::actorVehiclePtr();
  if ((actorVehiclePtr2.m_pPointer != nullptr) && (pIVar1 = ((actorVehiclePtr2.m_pPointer)->m_piVehicleInstance).m_pPointer, pIVar1 != nullptr)) {
    iVehiclePtr = (pIVar1)->IVehiclePtr();
    if (iVehiclePtr.m_pPointer != nullptr) {
      ((iVehiclePtr.m_pPointer))->SetPhysicsPriority(eVehicleControlRaceAI);
      ((iVehiclePtr.m_pPointer))->SetRenderingPriority(eVehicleControlRaceAI);
    }
  }
  return 0x78;
}

// 0x1b9328 CLifeNode_VehicleAIRaceTrack::~CLifeNode_VehicleAIRaceTrack
CLifeNode_VehicleAIRaceTrack::~CLifeNode_VehicleAIRaceTrack() {
                    /* end of inlined section */

  this->OnDisable();

  return;
}

// 0x1b9370 CLifeNode_VehicleAIRaceTrack::OnInitialise
void CLifeNode_VehicleAIRaceTrack::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	CLifePropertyStream *ps = propertiesStream.m_pPointer;
	ps->GetActor((char *)"Character", this->m_pCharacterActor);
	ps->GetEnum((char *)"Direction", this->m_direction);
	ps->GetScalar((char *)"Speed", this->m_speed);
	ps->GetScalar((char *)"Acceleration", this->m_acceleration);
	ps->GetScalar((char *)"Traction", this->m_traction);
	ps->GetScalar((char *)"Hand of Tom", this->m_handOfTom);
	this->m_pursuer.m_pPointer = nullptr;
}

// 0x1b9418 CLifeNode_VehicleAIRaceTrack::OnDisable
void CLifeNode_VehicleAIRaceTrack::OnDisable() {
  if ((this->m_pursuer).m_pPointer != (CLife_AIPursuer *)0x0) {
    ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::StopRandomWander(this->m_pursuer);
    (this->m_pursuer).m_pPointer = (CLife_AIPursuer *)0x0;
  }
  return;
}

