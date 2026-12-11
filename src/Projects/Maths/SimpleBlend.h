// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Maths/SimpleBlend.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/SimpleBlend.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b7fb8 maSimpleBlend
struct MAm4 maSimpleBlend(MAm4ref from, MAm4ref to, float fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 *result;
	// MAint dummy;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar1 = AP_F4((to.m_Matrix).col[0])[1];
  fVar2 = AP_F4((to.m_Matrix).col[0])[2];
  fVar3 = AP_F4((to.m_Matrix).col[0])[3];
  fVar4 = AP_F4((from.m_Matrix).col[0])[0];
  fVar5 = AP_F4((from.m_Matrix).col[0])[1];
  fVar6 = AP_F4((from.m_Matrix).col[0])[2];
  fVar7 = AP_F4((from.m_Matrix).col[0])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] =
       (fVar4 * 1.0f - fVar4 * fraction) + AP_F4((to.m_Matrix).col[0])[0] * fraction;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = (fVar5 * 1.0f - fVar5 * fraction) + fVar1 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = (fVar6 * 1.0f - fVar6 * fraction) + fVar2 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = (fVar7 * 1.0f - fVar7 * fraction) + fVar3 * fraction
  ;
  fVar5 = AP_F4((to.m_Matrix).col[1])[1];
  fVar6 = AP_F4((to.m_Matrix).col[1])[2];
  fVar7 = AP_F4((to.m_Matrix).col[1])[3];
  fVar1 = AP_F4((from.m_Matrix).col[1])[0];
  fVar2 = AP_F4((from.m_Matrix).col[1])[1];
  fVar3 = AP_F4((from.m_Matrix).col[1])[2];
  fVar4 = AP_F4((from.m_Matrix).col[1])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] =
       (fVar1 * 1.0f - fVar1 * fraction) + AP_F4((to.m_Matrix).col[1])[0] * fraction;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = (fVar2 * 1.0f - fVar2 * fraction) + fVar5 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = (fVar3 * 1.0f - fVar3 * fraction) + fVar6 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = (fVar4 * 1.0f - fVar4 * fraction) + fVar7 * fraction
  ;
  fVar1 = AP_F4((to.m_Matrix).col[2])[1];
  fVar2 = AP_F4((to.m_Matrix).col[2])[2];
  fVar3 = AP_F4((to.m_Matrix).col[2])[3];
  fVar4 = AP_F4((from.m_Matrix).col[2])[0];
  fVar5 = AP_F4((from.m_Matrix).col[2])[1];
  fVar6 = AP_F4((from.m_Matrix).col[2])[2];
  fVar7 = AP_F4((from.m_Matrix).col[2])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] =
       (fVar4 * 1.0f - fVar4 * fraction) + AP_F4((to.m_Matrix).col[2])[0] * fraction;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = (fVar5 * 1.0f - fVar5 * fraction) + fVar1 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = (fVar6 * 1.0f - fVar6 * fraction) + fVar2 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = (fVar7 * 1.0f - fVar7 * fraction) + fVar3 * fraction
  ;
  fVar4 = AP_F4((from.m_Matrix).col[3])[0];
  fVar5 = AP_F4((from.m_Matrix).col[3])[1];
  fVar6 = AP_F4((from.m_Matrix).col[3])[2];
  fVar7 = AP_F4((from.m_Matrix).col[3])[3];
  fVar1 = AP_F4((to.m_Matrix).col[3])[1];
  fVar2 = AP_F4((to.m_Matrix).col[3])[2];
  fVar3 = AP_F4((to.m_Matrix).col[3])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] =
       (fVar4 * 1.0f - fVar4 * fraction) + AP_F4((to.m_Matrix).col[3])[0] * fraction;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = (fVar5 * 1.0f - fVar5 * fraction) + fVar1 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = (fVar6 * 1.0f - fVar6 * fraction) + fVar2 * fraction
  ;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = (fVar7 * 1.0f - fVar7 * fraction) + fVar3 * fraction
  ;
  return __ret;
}

