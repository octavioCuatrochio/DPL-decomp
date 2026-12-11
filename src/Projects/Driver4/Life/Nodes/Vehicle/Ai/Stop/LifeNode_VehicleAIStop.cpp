// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Vehicle/Ai/Stop/LifeNode_VehicleAIStop.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Vehicle/Ai/Stop/LifeNode_VehicleAIStop.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b94b8 CLifeNode_VehicleAIStop::OnInitialise
void CLifeNode_VehicleAIStop::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Character", *(((CAutoPtr_ILifeActor_int_ *)&this->m_pCharacterActor)));
  return;
}

// 0x1b94e0 CLifeNode_VehicleAIStop::OnEnable
void CLifeNode_VehicleAIStop::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bVar1;
  float fVar2;
  
  bVar1 = (this)->IsEnabled();
  if (!bVar1) {
    fVar2 = ((CLifeActor_Character *)((CLifeActor_Character *)(this->m_pCharacterActor).m_pPointer))->CLifeActor_Character::health();
    if (fVar2 == 0.0f) {
      *wireToFire__p = eWire_Fail;
    }
    else {
      ((CLifeSystem_AIChaseCoordinator *)(_7hamster_g_aSingletons[0xa7]))->CLifeSystem_AIChaseCoordinator::Stop(CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((this->m_pCharacterActor).m_pPointer)});
      *wireToFire__p = eWire_Success;
    }
    *enabled__p = false;
  }
  return;
}

// 0x1b9578 CLifeNode_VehicleAIStop::OnDisable
void CLifeNode_VehicleAIStop::OnDisable() {
  return;
}

// 0x1b9580 CLifeNode_VehicleAIStop::OnUpdate
int CLifeNode_VehicleAIStop::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

