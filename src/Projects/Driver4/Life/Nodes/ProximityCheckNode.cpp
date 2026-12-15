// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ProximityCheckNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ProximityCheckNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a8828 CProximityCheckNode::OnInitialise
void CProximityCheckNode::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ piStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ piActor1;
	// struct CAutoPtr_ILifeActor_int_ piActor2;
  bool bVar1;
  CAutoPtr_ILifeActor_int_ piActor1 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  CAutoPtr_ILifeActor_int_ piActor2 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  piActor1.m_pPointer = (ILifeActor *)0x0;
  piActor2.m_pPointer = (ILifeActor *)0x0;
  bVar1 = ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"First Actor", piActor1);
  if ((((bVar1) && (bVar1 = ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Second Actor", piActor2) , bVar1)) && (bVar1 = ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Threshold", this->m_fThreshold), bVar1)) && ((bVar1 = ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", this->m_iFlags), bVar1 && (bVar1 = ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Check Type", this->m_iCheckType), bVar1)))) {
    bVar1 = ((CLifePropertyStream *)(piStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
    if (bVar1) {
      (this->m_piActor1).m_pPointer = piActor1.m_pPointer;
      (this->m_piActor2).m_pPointer = piActor2.m_pPointer;
      this->m_ePreviousState = EnumState_Inactive;
      this->m_eCurrentState = EnumState_Inactive;
    }
  }
  return;
}

// 0x1a8910 CProximityCheckNode::IsInRange
bool CProximityCheckNode::IsInRange() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piPosition1;
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piPosition2;
	// struct QueryGameInterface_IGetPosition_ *result;
	// struct MAv4 v4Position1;
	// MAreal result;
  // QueryGameInterface<IGetPosition>: the IQueryActorInterface subobject of the interface found (null stays null)
  IQueryActorInterface *q1 = m_piActor1.m_pPointer->QueryInterface(EActorInterface_GetPosition).m_pPointer;
  QueryGameInterface_IGetPosition_ *piPosition1 = (q1 == nullptr) ? nullptr : static_cast<QueryGameInterface_IGetPosition_ *>(q1);
  IQueryActorInterface *q2 = m_piActor2.m_pPointer->QueryInterface(EActorInterface_GetPosition).m_pPointer;
  QueryGameInterface_IGetPosition_ *piPosition2 = (q2 == nullptr) ? nullptr : static_cast<QueryGameInterface_IGetPosition_ *>(q2);
  if (piPosition1 == nullptr || piPosition2 == nullptr) return false;
  MAv4 v4Position1 = piPosition1->GetPosition();
  MAv4 v4Position2 = piPosition2->GetPosition();
  float *a = AP_F4(v4Position1.m_Vector);
  float *b = AP_F4(v4Position2.m_Vector);
  float dx = a[0] - b[0];
  float dy = a[1] - b[1];
  float dz = a[2] - b[2];
  float dw = a[3] - b[3];
  return __builtin_sqrtf(dx * dx + dy * dy + dz * dz + dw * dw) < m_fThreshold;
}

// 0x1a8a60 CProximityCheckNode::~CProximityCheckNode
CProximityCheckNode::~CProximityCheckNode() {


  return;
}

// 0x1a8ab0 CProximityCheckNode::OnEnable
void CProximityCheckNode::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  EnumState EVar2;
  
  if (((this->m_eCurrentState != EnumState_Invalid) && (bVar1 = (this)->IsEnabled(), !bVar1 )) && ((this->m_bHasBeenUsed == false || ((this->m_iFlags & 2U) != 0)))) {
    bVar1 = this->IsInRange();
    EVar2 = EnumState_NotInRange;
    if (bVar1) {
      EVar2 = EnumState_InRange;
    }
    this->m_bHasBeenUsed = true;
    this->m_ePreviousState = EVar2;
    this->m_eCurrentState = EVar2;
    bVar1 = this->CheckCondition();
    if (((bVar1) && ((this->m_iFlags & 4U) != 0)) && (wireToFire = eWire_Success, (this->m_iFlags & 1U) != 0)) {
      enabled = false;
    }
    else {
      bVar1 = this->CheckCondition();
      if (((!bVar1) && ((this->m_iFlags & 8U) != 0)) && (wireToFire = eWire_Fail, (this->m_iFlags & 1U) != 0)) {
        enabled = false;
      }
    }
  }
  return;
}

// 0x1a8bc0 CProximityCheckNode::OnDisable
void CProximityCheckNode::OnDisable() {
  bool bVar1;
  
  if ((this->m_eCurrentState != EnumState_Invalid) && (bVar1 = (this)->IsEnabled(), bVar1))
  {
    this->m_eCurrentState = EnumState_Inactive;
  }
  return;
}

// 0x1a8c10 CProximityCheckNode::OnUpdate
int CProximityCheckNode::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSuccess;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bSuccess;
  EnumState EVar2;
  
  if (this->m_eCurrentState == EnumState_Inactive) {
    return 10;
  }
  bSuccess = this->IsInRange();
  EVar2 = EnumState_NotInRange;
  if (bSuccess) {
    EVar2 = EnumState_InRange;
  }
  this->m_eCurrentState = EVar2;
  if (EVar2 == this->m_ePreviousState) {
    return 10;
  }
  bSuccess = false;
  this->m_ePreviousState = EVar2;
  if (this->m_iCheckType == 1) {
    EVar2 = (EnumState)(EVar2 ^ EnumState_InRange);
  }
  else {
    EVar2 = (EnumState)(EVar2 ^ EnumState_NotInRange);
    if (this->m_iCheckType != 2) goto LAB_001a8c88;
  }
  bSuccess = true;
  if (EVar2 != EnumState_Inactive) {
    bSuccess = false;
  }
LAB_001a8c88:
  if (bSuccess) {
    *wireToFire__p = eWire_Success;
  }
  else {
    *wireToFire__p = eWire_Fail;
  }
  if ((this->m_iFlags & 1U) != 0) {
    *enabled__p = false;
  }
  return 10;
}

// 0x1a8cc8 CProximityCheckNode::CheckCondition
bool CProximityCheckNode::CheckCondition() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInRange;
  bool isInRange;
  bool bVar2;
  
  isInRange = this->IsInRange();
  if (this->m_iCheckType == 1) {
    bVar2 = isInRange;
  }
  else {
    bVar2 = false;
    if ((this->m_iCheckType == 2) && (!isInRange)) {
      bVar2 = true;
    }
  }
  return bVar2;
}

