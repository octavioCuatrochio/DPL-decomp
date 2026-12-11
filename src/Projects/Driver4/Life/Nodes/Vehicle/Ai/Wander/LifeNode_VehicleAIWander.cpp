// STATUS: PORTED
// note (regression 2026-12-11): OnEnable port crash inside the real CLifeSystem_AIChaseCoordinator::GetPursuer -> GetCageFreeSlotCount on the tester-randomised singleton node global (see LifeSystem_AIChaseCoordinator.cpp note)
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Wander/LifeNode_VehicleAIWander.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Wander/LifeNode_VehicleAIWander.cpp
#include "dpl.h"

// 0x1b87e8 CLifeNode_VehicleAIWander::OnInitialise
void CLifeNode_VehicleAIWander::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	int flags;
	this->m_pursuer.m_pPointer = (struct CLife_AIPursuer *)0;
	this->m_pActor.m_pPointer = (struct ILifeActor *)0;
	propertiesStream.m_pPointer->GetActor((char *)"Wanderer", this->m_pActor);
	propertiesStream.m_pPointer->GetScalar((char *)"Speed", this->m_fSpeed);
	propertiesStream.m_pPointer->GetScalar((char *)"Acceleration", this->m_fAcceleration);
	propertiesStream.m_pPointer->GetScalar((char *)"Traction", this->m_fTraction);
	propertiesStream.m_pPointer->GetScalar((char *)"Hand Of Tom", this->m_handOfTom);
	propertiesStream.m_pPointer->GetFlags((char *)"Flags", flags);
	this->m_bIgnoreLanelessRoads = (((unsigned int)flags >> 0x18) & 1) != 0;
	this->m_bDriveAsCiv = ((flags >> 0x13) & 1) != 0;
	this->m_bIgnoreMajorRoads = ((flags >> 0x14) & 1) != 0;
	this->m_bIgnoreMinorRoads = ((flags >> 0x15) & 1) != 0;
	this->m_bIgnoreOneWarWrongWay = ((flags >> 0x16) & 1) != 0;
	this->m_bIgnoreFootPaths = ((flags >> 0x17) & 1) != 0;
}

// 0x1b88e0 CLifeNode_VehicleAIWander::OnEnable
void CLifeNode_VehicleAIWander::OnEnable() {
	if (this->IsEnabled()) {
		return;
	}
	CLifeSystem_AIChaseCoordinator *coord = (CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7];
	TPursuerPointer got = coord->GetPursuer(this->m_pActor);
	this->m_pursuer.m_pPointer = got.m_pPointer;
	if (got.m_pPointer == (struct CLife_AIPursuer *)0) {
		return;
	}
	AIChasePursuerClass *p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_rDesiredChaseSpeed = this->m_fSpeed;
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_rAccelerationMultiplier = this->m_fAcceleration;
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_rTractionMultiplier = this->m_fTraction;
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_rHOGMultiplier = this->m_handOfTom;
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_bDriveAsCiv = this->m_bDriveAsCiv;
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_ui8PermittedRoadTypeFlags = this->m_bIgnoreMajorRoads ? (p->m_ui8PermittedRoadTypeFlags | 1) : (p->m_ui8PermittedRoadTypeFlags & 0xfe);
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_ui8PermittedRoadTypeFlags = this->m_bIgnoreMinorRoads ? (p->m_ui8PermittedRoadTypeFlags | 2) : (p->m_ui8PermittedRoadTypeFlags & 0xfd);
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_ui8PermittedRoadTypeFlags = this->m_bIgnoreOneWarWrongWay ? (p->m_ui8PermittedRoadTypeFlags | 4) : (p->m_ui8PermittedRoadTypeFlags & 0xfb);
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_ui8PermittedRoadTypeFlags = this->m_bIgnoreFootPaths ? (p->m_ui8PermittedRoadTypeFlags | 8) : (p->m_ui8PermittedRoadTypeFlags & 0xf7);
	p = this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer;
	p->m_ui8PermittedRoadTypeFlags = this->m_bIgnoreLanelessRoads ? (p->m_ui8PermittedRoadTypeFlags | 0x10) : (p->m_ui8PermittedRoadTypeFlags & 0xef);
	this->m_pursuer.m_pPointer->m_pPursuer.m_pPointer->m_eCheatSettings = eD3Default;
	coord = (CLifeSystem_AIChaseCoordinator *)_7hamster_g_aSingletons[0xa7];
	coord->StartRandomWander(this->m_pursuer);
}

// 0x1b8bc0 CLifeNode_VehicleAIWander::~CLifeNode_VehicleAIWander
CLifeNode_VehicleAIWander::~CLifeNode_VehicleAIWander() {

  (((BaseLifeNode *)this))->BaseLifeNode::Disable();

  return;
}

// 0x1b8c08 CLifeNode_VehicleAIWander::OnDisable
void CLifeNode_VehicleAIWander::OnDisable() {
  if ((this->m_pursuer).m_pPointer != (CLife_AIPursuer *)0x0) {
    ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::StopRandomWander(this->m_pursuer);
    (this->m_pursuer).m_pPointer = (CLife_AIPursuer *)0x0;
  }
  return;
}

