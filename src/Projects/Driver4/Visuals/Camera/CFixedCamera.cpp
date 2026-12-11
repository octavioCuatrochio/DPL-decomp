// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/CFixedCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CFixedCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x29bdb0 CFixedCamera::Initialise
struct CFixedCamera *CFixedCamera::Initialise(MAm4ref matMatrix, float fZoomMultiplier, float blur, float speed_multiplier) {
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = AP_F4((matMatrix.m_Matrix).col[0])[1];
  fVar3 = AP_F4((matMatrix.m_Matrix).col[0])[2];
  fVar4 = AP_F4((matMatrix.m_Matrix).col[0])[3];
  AP_F4((this->m_matrix).m_Matrix.col[0])[0] = AP_F4((matMatrix.m_Matrix).col[0])[0];
  AP_F4((this->m_matrix).m_Matrix.col[0])[1] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[0])[2] = fVar3;
  AP_F4((this->m_matrix).m_Matrix.col[0])[3] = fVar4;
  fVar2 = AP_F4((matMatrix.m_Matrix).col[1])[1];
  fVar3 = AP_F4((matMatrix.m_Matrix).col[1])[2];
  fVar4 = AP_F4((matMatrix.m_Matrix).col[1])[3];
  AP_F4((this->m_matrix).m_Matrix.col[1])[0] = AP_F4((matMatrix.m_Matrix).col[1])[0];
  AP_F4((this->m_matrix).m_Matrix.col[1])[1] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[1])[2] = fVar3;
  AP_F4((this->m_matrix).m_Matrix.col[1])[3] = fVar4;
  fVar2 = AP_F4((matMatrix.m_Matrix).col[2])[1];
  fVar3 = AP_F4((matMatrix.m_Matrix).col[2])[2];
  fVar4 = AP_F4((matMatrix.m_Matrix).col[2])[3];
  AP_F4((this->m_matrix).m_Matrix.col[2])[0] = AP_F4((matMatrix.m_Matrix).col[2])[0];
  AP_F4((this->m_matrix).m_Matrix.col[2])[1] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[2])[2] = fVar3;
  AP_F4((this->m_matrix).m_Matrix.col[2])[3] = fVar4;
  fVar2 = AP_F4((matMatrix.m_Matrix).col[3])[0];
  fVar3 = AP_F4((matMatrix.m_Matrix).col[3])[1];
  fVar4 = AP_F4((matMatrix.m_Matrix).col[3])[2];
  fVar1 = AP_F4((matMatrix.m_Matrix).col[3])[3];
  this->m_zoom_factor = fZoomMultiplier;
  AP_F4((this->m_matrix).m_Matrix.col[3])[0] = fVar2;
  AP_F4((this->m_matrix).m_Matrix.col[3])[1] = fVar3;
  AP_F4((this->m_matrix).m_Matrix.col[3])[2] = fVar4;
  AP_F4((this->m_matrix).m_Matrix.col[3])[3] = fVar1;
  this->m_blur = blur;
  this->m_speed_multiplier = speed_multiplier;
  return this;
}

// 0x29bde8 CFixedCamera::GetMatrix
struct MAm4 CFixedCamera::GetMatrix() {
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

// 0x29be10 CFixedCamera::Step
void CFixedCamera::Step() {
  return;
}

// 0x29be18 CFixedCamera::Draw
void CFixedCamera::Draw(struct SCameraDrawData &rDrawData) {
  float fVar1;
  float fVar2;
  float fVar3;
  float fov2;
  float speed_multiplier2;
  float blur2;
  
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[0])[3];
  fov2 = rDrawData.fov;
  AP_SET4((rDrawData.matrix).m_Matrix.col[0], AP_F4((this->m_matrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  blur2 = rDrawData.blur;
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[1])[3];
  speed_multiplier2 = rDrawData.speed_multiplier;
  AP_SET4((rDrawData.matrix).m_Matrix.col[1], AP_F4((this->m_matrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[2])[3];
  AP_SET4((rDrawData.matrix).m_Matrix.col[2], AP_F4((this->m_matrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[3])[3];
  AP_SET4((rDrawData.matrix).m_Matrix.col[3], AP_F4((this->m_matrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  rDrawData.fov = fov2 / this->m_zoom_factor;
  rDrawData.blur = blur2 * this->m_blur;
  rDrawData.speed_multiplier = speed_multiplier2 * this->m_speed_multiplier;
  return;
}

