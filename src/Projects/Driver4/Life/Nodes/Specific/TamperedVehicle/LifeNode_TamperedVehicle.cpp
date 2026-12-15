// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Specific/TamperedVehicle/LifeNode_TamperedVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Specific/TamperedVehicle/LifeNode_TamperedVehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1cc290 CLifeNode_TamperedVehicle::OnInitialise
void CLifeNode_TamperedVehicle::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ pActor;
	// struct ILifeActor *p;
  CAutoPtr_ILifeActor_int_ pActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Vehicle", pActor);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetBoolean((char *)"Brakes Knackered", *(((bool *)&this->m_brakesKnackered)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetBoolean((char *)"Throttle Jammed", *(((bool *)&this->m_throttleJammed)));
  (*(ILifeActor **)&this->m_pVehicleActor.m_pPointer) = pActor.m_pPointer;
  return;
}

// 0x1cc300 CLifeNode_TamperedVehicle::OnEnable
void CLifeNode_TamperedVehicle::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool isEnabled;
  CAutoPtr_IVehicle_int_ CVar2;
  
  isEnabled = (this)->IsEnabled();
  if ((!isEnabled) && (CVar2 = ((CLifeActor_Vehicle *)((this->m_pVehicleActor).m_pPointer))->IVehiclePtr(), CVar2.m_pPointer != nullptr)) {
    enabled = false;
    wireToFire = eWire_Success;
  }
  return;
}

// 0x1cc368 CLifeNode_TamperedVehicle::OnDisable
void CLifeNode_TamperedVehicle::OnDisable() {
  return;
}

// 0x1cc370 CLifeNode_TamperedVehicle::OnUpdate
int CLifeNode_TamperedVehicle::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x4b0;
}

