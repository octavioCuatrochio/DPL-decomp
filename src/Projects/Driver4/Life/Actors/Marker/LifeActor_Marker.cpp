// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/Marker/LifeActor_Marker.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Marker/LifeActor_Marker.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1963b8 CLifeActor_Marker::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Marker::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, unsigned int nObjectIndex, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Marker *pToCopy;
	// struct CLifeActor_Marker *from;
	// struct CLifeActor_Marker *p;
	// struct ILifeActor *from;
  CLifeEventData *pCVar1;
  
                    /* end of inlined section */
  pCVar1 = (pDataObjects->m_lifeEventData).m_pPointer;
  this->m_uid = uid;
  (this->m_pOwner).m_pPointer = pCVar1;
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetMatrix((char *)"Matrix", this->m_matrix);
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((ILifeActor *)this)};
}

// 0x196400 CLifeActor_Marker::Create
bool CLifeActor_Marker::Create() {
  ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Marker", (char *)"Enable");
  return true;
}

// 0x196438 CLifeActor_Marker::Delete
void CLifeActor_Marker::Delete() {
  ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Marker", (char *)"Disable");
  return;
}

// 0x196470 CLifeActor_Marker::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Marker::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x196478 CLifeActor_Marker::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Marker::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x196480 CLifeActor_Marker::GetPosition
struct MAv4 CLifeActor_Marker::GetPosition() {
  return AP_VEC<MAv4>((this->m_matrix).m_Matrix.col[3]);
}

// 0x196490 CLifeActor_Marker::GetMatrix
struct MAm4 CLifeActor_Marker::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_matrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_matrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_matrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_matrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

