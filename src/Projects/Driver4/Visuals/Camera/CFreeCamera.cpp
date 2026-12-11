// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/CFreeCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CFreeCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x29d640 CFreeCamera::~CFreeCamera
CFreeCamera::~CFreeCamera() {
	// locals in the PS2 build (incl. inlined callees):
	// struct IInputMap *piObject;
	// int __in_chrg;
  void_hamster__SHamsterDelete aSStack_30 [16];
  
  aSStack_30[0] = void_hamster__SHamsterDelete();

  (aSStack_30)->operator()(this->m_piInputMap);

  return;
}

// 0x29d6a8 CFreeCamera::Initialise
struct IFreeCamera *CFreeCamera::Initialise(struct MAm4 &m4Matrix, GAMEPAD_ID ePadID) {
  IInputMap *camera__CreateFreeCameraInputMap2;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = AP_F4((m4Matrix.m_Matrix).col[0])[1];
  fVar3 = AP_F4((m4Matrix.m_Matrix).col[0])[2];
  fVar4 = AP_F4((m4Matrix.m_Matrix).col[0])[3];
  AP_SET4((this->m_m4CurrentMatrix).m_Matrix.col[0], AP_F4((m4Matrix.m_Matrix).col[0])[0], fVar2, fVar3, fVar4);
  fVar2 = AP_F4((m4Matrix.m_Matrix).col[1])[1];
  fVar3 = AP_F4((m4Matrix.m_Matrix).col[1])[2];
  fVar4 = AP_F4((m4Matrix.m_Matrix).col[1])[3];
  AP_SET4((this->m_m4CurrentMatrix).m_Matrix.col[1], AP_F4((m4Matrix.m_Matrix).col[1])[0], fVar2, fVar3, fVar4);
  fVar2 = AP_F4((m4Matrix.m_Matrix).col[2])[1];
  fVar3 = AP_F4((m4Matrix.m_Matrix).col[2])[2];
  fVar4 = AP_F4((m4Matrix.m_Matrix).col[2])[3];
  AP_SET4((this->m_m4CurrentMatrix).m_Matrix.col[2], AP_F4((m4Matrix.m_Matrix).col[2])[0], fVar2, fVar3, fVar4);
  fVar2 = AP_F4((m4Matrix.m_Matrix).col[3])[1];
  fVar3 = AP_F4((m4Matrix.m_Matrix).col[3])[2];
  fVar4 = AP_F4((m4Matrix.m_Matrix).col[3])[3];
  AP_SET4((this->m_m4CurrentMatrix).m_Matrix.col[3], AP_F4((m4Matrix.m_Matrix).col[3])[0], fVar2, fVar3, fVar4);
  camera__CreateFreeCameraInputMap2 = camera__CreateFreeCameraInputMap(ePadID,true);
  this->m_piInputMap = camera__CreateFreeCameraInputMap2;
  return (IFreeCamera *)this;
}

// 0x29d700 CFreeCamera::GetMatrix
struct MAm4 CFreeCamera::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x29d728 CFreeCamera::Step
void CFreeCamera::Step() {
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  
  fVar14 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[1];
  fVar15 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[2];
  fVar16 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[3];
  fVar2 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[0];
  fVar3 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[1];
  fVar4 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[2];
  fVar5 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[1])[3];
  fVar6 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[0];
  fVar7 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[1];
  fVar8 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[2];
  fVar9 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[2])[3];
  fVar10 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[0];
  fVar11 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[1];
  fVar12 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[2];
  fVar13 = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[3])[3];
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[0])[0] = AP_F4((this->m_m4CurrentMatrix).m_Matrix.col[0])[0];
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[0])[1] = fVar14;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[0])[2] = fVar15;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[0])[3] = fVar16;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[1])[0] = fVar2;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[1])[1] = fVar3;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[1])[2] = fVar4;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[1])[3] = fVar5;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[2])[0] = fVar6;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[2])[1] = fVar7;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[2])[2] = fVar8;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[2])[3] = fVar9;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[3])[0] = fVar10;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[3])[1] = fVar11;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[3])[2] = fVar12;
  AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[3])[3] = fVar13;
  (this->m_piInputMap)->Step();
  camera__MoveCamera(this->m_m4CurrentMatrix, this->m_piInputMap, 1.0f);
  return;
}

// 0x29d7a0 CFreeCamera::Draw
void CFreeCamera::Draw(struct SCameraDrawData &rDrawData) {
	auto *rDrawData__p = &rDrawData;
  MAm4 MStack_50;
  
  MStack_50 = LinearInterpolate(this->m_m4PreviousMatrix, this->m_m4CurrentMatrix, *(MAreal *)_7hamster_g_aSingletons[0x25], 1, 2);
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[0] = AP_F4(MStack_50.m_Matrix.col[0])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[1] = AP_F4(MStack_50.m_Matrix.col[0])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[2] = AP_F4(MStack_50.m_Matrix.col[0])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[3] = AP_F4(MStack_50.m_Matrix.col[0])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[0] = AP_F4(MStack_50.m_Matrix.col[3])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[1] = AP_F4(MStack_50.m_Matrix.col[3])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[2] = AP_F4(MStack_50.m_Matrix.col[3])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[3] = AP_F4(MStack_50.m_Matrix.col[3])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[0] = AP_F4(MStack_50.m_Matrix.col[1])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[1] = AP_F4(MStack_50.m_Matrix.col[1])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[2] = AP_F4(MStack_50.m_Matrix.col[1])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[3] = AP_F4(MStack_50.m_Matrix.col[1])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[0] = AP_F4(MStack_50.m_Matrix.col[2])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[1] = AP_F4(MStack_50.m_Matrix.col[2])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[2] = AP_F4(MStack_50.m_Matrix.col[2])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[3] = AP_F4(MStack_50.m_Matrix.col[2])[3];
  return;
}

