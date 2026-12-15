// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Props/PropMove/LifeNode_PropMove.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Props/PropMove/LifeNode_PropMove.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c78f8 CLifeNode_PropMove::OnEnable
void CLifeNode_PropMove::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 propMatrix;
	// MAreal closestDistanceSquared;
	// MAreal closestAISplineLineParameter;
	// struct MAv4 closestPosition;
	// unsigned char closestAISplineLineIndex;
	// struct MAv4 closestAISplineLineStartPosition;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  CLifeActor_Prop *this_00;
  bool bVar1;
  float fVar2;
  MAm4 propMatrix;
  unsigned char closestAISplineLineIndex;
  MAreal closestDistanceSquared;
  MAv4 closestPosition;
  MAreal closestAISplineLineParameter;
  MAv4 closestAISplineLineStartPosition;
  
  bVar1 = (this)->IsEnabled();
  if (!bVar1) {
    this_00 = (CLifeActor_Prop *)(this->m_pPropActor).m_pPointer;
    propMatrix = (this_00)->GetMatrix();
    fVar2 = ((Life__Actor__Path__Class *)((this->m_pPathActor).m_pPointer))->Life__Actor__Path__Class::closestParameter(*((MAv4 *)(propMatrix.m_Matrix.col + 3)), closestDistanceSquared, closestPosition, closestAISplineLineIndex, closestAISplineLineParameter, closestAISplineLineStartPosition);
    this->m_pathParameter = fVar2;
    fVar2 = ((this->m_pPathActor).m_pPointer)->m_length;
    this->m_pathLength = fVar2;
    this->m_pathOffset = 1.0f / fVar2;
    this->m_pathParameterUpdate = (1.0f / (fVar2 / this->m_speed)) * 0.008333334f;
  }
  return;
}

// 0x1c79c0 CLifeNode_PropMove::OnUpdate
int CLifeNode_PropMove::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// struct MAv4 tangent;
	// struct MAv4 normal;
	// struct MAv4 binormal;
	// struct MAm4 matrix;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  ILifeActor_Prop *pIVar1;
  MAv4 MVar3;
  unsigned __int128 auVar4;
  float parameter;
  MAm4 matrix;
  MAv4 tangent;
  MAv4 normal;
  MAv4 binormal;
  
  auVar4 = (unsigned __int128)0x0;
  parameter = this->m_pathParameter + this->m_pathParameterUpdate;
  this->m_pathParameter = parameter;
  if (parameter < 1.0f) {
    MVar3 = ((Life__Actor__Path__Class *)((this->m_pPathActor).m_pPointer))->Life__Actor__Path__Class::position(parameter);
    auVar4 = auVar4 | (unsigned __int128)MVar3.m_Vector;
    ((Life__Actor__Path__Class *)((this->m_pPathActor).m_pPointer))->Life__Actor__Path__Class::coordinateFrame(this->m_pathParameter, tangent, normal, binormal);
    AP_F4(matrix.m_Matrix.col[0])[0] = AP_F4(normal.m_Vector)[0];
    AP_F4(matrix.m_Matrix.col[0])[1] = AP_F4(normal.m_Vector)[1];
    AP_F4(matrix.m_Matrix.col[0])[2] = AP_F4(normal.m_Vector)[2];
    AP_F4(matrix.m_Matrix.col[0])[3] = AP_F4(normal.m_Vector)[3];
    AP_F4(matrix.m_Matrix.col[1])[0] = AP_F4(binormal.m_Vector)[0];
    AP_F4(matrix.m_Matrix.col[1])[1] = AP_F4(binormal.m_Vector)[1];
    AP_F4(matrix.m_Matrix.col[1])[2] = AP_F4(binormal.m_Vector)[2];
    AP_F4(matrix.m_Matrix.col[1])[3] = AP_F4(binormal.m_Vector)[3];
    AP_F4(matrix.m_Matrix.col[2])[0] = AP_F4(tangent.m_Vector)[0];
    AP_F4(matrix.m_Matrix.col[2])[1] = AP_F4(tangent.m_Vector)[1];
    AP_F4(matrix.m_Matrix.col[2])[2] = AP_F4(tangent.m_Vector)[2];
    AP_F4(matrix.m_Matrix.col[2])[3] = AP_F4(tangent.m_Vector)[3];
    AP_F4(matrix.m_Matrix.col[3])[0] = AP_LN<0,4>(auVar4);
    AP_F4(matrix.m_Matrix.col[3])[1] = AP_LN<4,4>(auVar4);
    AP_F4(matrix.m_Matrix.col[3])[2] = AP_LN<8,4>(auVar4);
    AP_F4(matrix.m_Matrix.col[3])[3] = AP_LN<12,4>(auVar4);
    pIVar1 = (this->m_pPropActor).m_pPointer;
    (pIVar1)->Move(matrix);
  }
  else {
    *enabled__p = false;
    *wireToFire__p = eWire_Success;
  }
  return 1;
}

// 0x1c7ac0 CLifeNode_PropMove::OnInitialise
void CLifeNode_PropMove::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ actor;
	// struct ILifeActor *p;
  // GetActor leaves actor unwritten when the property is missing: the PS2 then stores a stack word nothing wrote
  // (sp + 0). Null here: no read of an unset local; real life events always have both actors.
  CAutoPtr_ILifeActor_int_ actor = {};
  
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Prop", actor);
  (this->m_pPropActor).m_pPointer = (ILifeActor_Prop *)actor.m_pPointer;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Path", actor);
  (this->m_pPathActor).m_pPointer = (Life__Actor__Path__Class *)actor.m_pPointer;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Speed", this->m_speed);
  return;
}

// 0x1c7b38 CLifeNode_PropMove::OnDisable
void CLifeNode_PropMove::OnDisable() {
  return;
}

