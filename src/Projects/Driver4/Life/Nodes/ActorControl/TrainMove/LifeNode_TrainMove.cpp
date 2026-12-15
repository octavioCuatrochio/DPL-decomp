// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/TrainMove/LifeNode_TrainMove.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/TrainMove/LifeNode_TrainMove.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c7cb8 CLifeNode_TrainMove::OnInitialise
void CLifeNode_TrainMove::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ pActor;
	// struct ILifeActor *p;
  CAutoPtr_ILifeActor_int_ pActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  this->m_pTrainActor.m_pPointer = 0;
  (*(uint32_t *)&this->m_topSpeed) = 0;
  (*(uint32_t *)&this->m_targetParameter) = 0;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Train", pActor);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Top Speed", *(((float *)&this->m_topSpeed)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetScalar((char *)"Target Position", *(((float *)&this->m_targetParameter)));
  (*(uint8_t *)&this->m_bDone) = 0;
  (*(ILifeActor **)&this->m_pTrainActor.m_pPointer) = pActor.m_pPointer;
  return;
}

// 0x1c7d50 CLifeNode_TrainMove::OnEnable
void CLifeNode_TrainMove::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  CLifeActor_Train *this_00;
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    this_00 = (this->m_pTrainActor).m_pPointer;
    this->m_bDone = false;
    this_00->SetTargetParameter(this->m_targetParameter);
    ((CLifeActor_Train *)((this->m_pTrainActor).m_pPointer))->SetTopSpeed(this->m_topSpeed);
  }
  return;
}

// 0x1c7da8 CLifeNode_TrainMove::OnDisable
void CLifeNode_TrainMove::OnDisable() {
  if (this->m_bDone == false) {
    ((CLifeActor_Train *)((this->m_pTrainActor).m_pPointer))->SetTopSpeed(0.0f);
  }
  return;
}

// 0x1c7dd8 CLifeNode_TrainMove::OnUpdate
int CLifeNode_TrainMove::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  CLifeActor_Train *this_00;
  
  this_00 = (this->m_pTrainActor).m_pPointer;
  if (this_00->m_step_parameter == this->m_targetParameter) {
    this->m_bDone = true;
    this_00->SetTopSpeed(0.0f);
    enabled = false;
    wireToFire = eWire_Success;
  }
  return 1;
}

