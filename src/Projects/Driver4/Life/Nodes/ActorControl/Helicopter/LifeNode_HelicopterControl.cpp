// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Helicopter/LifeNode_HelicopterControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Helicopter/LifeNode_HelicopterControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c85e8 CLifeNode_HelicopterControl::OnInitialise
void CLifeNode_HelicopterControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ pActor;
	// struct ILifeActor *p;
  CAutoPtr_ILifeActor_int_ pActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  (*(uint32_t *)&this->m_value) = 0x3f800000;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Helicopter", pActor);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Value", *(((float *)&this->m_value)));
  (*(ILifeActor **)&this->m_pHelicopterActor.m_pPointer) = pActor.m_pPointer;
  return;
}

// 0x1c8670 CLifeNode_HelicopterControl::OnEnable
void CLifeNode_HelicopterControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_AIHelicopterClass_int_ pAIHelicopter;
	// MAreal rVulnerability;
  int activity;
  CAutoPtr_AIHelicopterClass_int_ aIHelicopterObject;
  
  aIHelicopterObject = ((CLifeActor_Helicopter *)((this->m_pHelicopterActor).m_pPointer))->GetAIHelicopterObject();
  activity = this->m_activity;
  if (activity == 4) {
    (aIHelicopterObject.m_pPointer)->m_bCanShoot = false;
  }
  else if (activity < 5) {
    if (activity != 3) {
      enabled = false;
      goto LAB_001c86f0;
    }
    (aIHelicopterObject.m_pPointer)->m_bCanShoot = true;
  }
  else {
    if (activity != 5) {
      enabled = false;
      goto LAB_001c86f0;
    }
    (aIHelicopterObject.m_pPointer)->m_rDamageScale = this->m_value;
  }
  enabled = false;
LAB_001c86f0:
  wireToFire = eWire_Success;
  return;
}

// 0x1c8710 CLifeNode_HelicopterControl::OnDisable
void CLifeNode_HelicopterControl::OnDisable() {
  return;
}

// 0x1c8718 CLifeNode_HelicopterControl::OnUpdate
int CLifeNode_HelicopterControl::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	auto *param_2 = &unused0;
	auto *param_3 = &unused1;
  return 0x78;
}

