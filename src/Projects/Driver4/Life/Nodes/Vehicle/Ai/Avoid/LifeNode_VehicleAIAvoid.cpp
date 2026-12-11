// STATUS: PORTED
// note (regression 2026-12-11): OnEnable 1/40 port crash inside the real CLifeSystem_AIChaseCoordinator::GetPursuer/GetAntiTarget -> GetCageFreeSlotCount on the tester-randomised singleton node global (see LifeSystem_AIChaseCoordinator.cpp note)
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Avoid/LifeNode_VehicleAIAvoid.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Avoid/LifeNode_VehicleAIAvoid.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b8c68 CLifeNode_VehicleAIAvoid::OnEnable
void CLifeNode_VehicleAIAvoid::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal inRepulsionStrength;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bVar1;
  TPursuerPointer TVar2;
  TAntiTargetPointer this_00;
  CAutoPtr_AIChaseAntiTargetClass_int_ CVar3;
  
  bVar1 = (this)->IsEnabled();
  if (!bVar1) {
    TVar2 = ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::GetPursuer(CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((this->m_pChaseActor).m_pPointer)});
    (this->m_pursuer).m_pPointer = TVar2.m_pPointer;
    this_00 = ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::GetAntiTarget(CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((this->m_pTargetActor).m_pPointer)});
    (this->m_target).m_pPointer = this_00.m_pPointer;
    if (((this->m_pursuer).m_pPointer != (CLife_AIPursuer *)0x0) && (this_00.m_pPointer != (CLife_AIAntiTarget *)0x0)) {
      CVar3 = ((CLife_AIAntiTarget *)(this_00.m_pPointer))->CLife_AIAntiTarget::GetAIObject();
      (CVar3.m_pPointer)->m_rRepulsionStrength = this->m_strength;
      CVar3 = ((CLife_AIAntiTarget *)((this->m_target).m_pPointer))->CLife_AIAntiTarget::GetAIObject();
      (CVar3.m_pPointer)->m_rRepulsionRangeSquared = this->m_range * this->m_range;
      ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::LinkPursuerToAntiTarget(this->m_pursuer, this->m_target);
    }
  }
  return;
}

// 0x1b8e80 CLifeNode_VehicleAIAvoid::~CLifeNode_VehicleAIAvoid
CLifeNode_VehicleAIAvoid::~CLifeNode_VehicleAIAvoid() {

  (((BaseLifeNode *)this))->BaseLifeNode::Disable();

  return;
}

// 0x1b8ed8 CLifeNode_VehicleAIAvoid::OnInitialise
void CLifeNode_VehicleAIAvoid::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Chaser", this->m_pChaseActor);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Anti-Target", this->m_pTargetActor);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Strength", this->m_strength);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Range", this->m_range);
  (this->m_target).m_pPointer = (CLife_AIAntiTarget *)0x0;
  (this->m_pursuer).m_pPointer = (CLife_AIPursuer *)0x0;
  return;
}

// 0x1b8f60 CLifeNode_VehicleAIAvoid::OnUpdate
int CLifeNode_VehicleAIAvoid::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

// 0x1b8f68 CLifeNode_VehicleAIAvoid::OnDisable
void CLifeNode_VehicleAIAvoid::OnDisable() {
  bool bVar1;
  
  bVar1 = (this)->IsEnabled();
  if ((!bVar1) && ((this->m_pursuer).m_pPointer != (CLife_AIPursuer *)0x0)) {
    ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromAntiTarget(this->m_pursuer, this->m_target);
  }
  return;
}

