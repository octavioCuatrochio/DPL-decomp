// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Visuals/Camera/CMatrixOffsetCamera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CMatrixOffsetCamera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// vf5 = m.col[0]*v.x + m.col[1]*v.y + m.col[2]*v.z + m.col[3]*v.w (vmulax / vmadday / vmaddaz / vmaddw)
static MAv4 TransformByMatrix(MAm4 &m, MAv4 v) {
  float *c0 = AP_F4(m.m_Matrix.col[0]), *c1 = AP_F4(m.m_Matrix.col[1]), *c2 = AP_F4(m.m_Matrix.col[2]), *c3 = AP_F4(m.m_Matrix.col[3]);
  float *x = AP_F4(v.m_Vector);
  MAv4 r;
  float *o = AP_F4(r.m_Vector);
  for (int i = 0; i < 4; i++) {
    float acc = vu0_mul(c0[i], x[0]);
    acc = vu0_add(acc, vu0_mul(c1[i], x[1]));
    acc = vu0_add(acc, vu0_mul(c2[i], x[2]));
    o[i] = vu0_add(acc, vu0_mul(c3[i], x[3]));
  }
  return r;
}
static MAv4 UpVector() {
  MAv4 up;
  AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
  return up;
}

// 0x29d9f8 CMatrixOffsetCamera::Initialise
struct IMatrixOffsetCamera *CMatrixOffsetCamera::Initialise(struct IGetMatrix *piAttach, struct MAv4 &vecOffset, struct IGetPosition *piInterest) {
  m_piAttach = piAttach;
  m_piInterest = piInterest;
  m_matOffset.m_Matrix.col[3] = vecOffset.m_Vector;
  MAm4 attachMatrix = piAttach->GetMatrix();
  MAv4 offset = vecOffset;
  MAv4 eye = TransformByMatrix(attachMatrix, offset);
  MAv4 target = piInterest->GetPosition();
  MAm4 lookAt = CreateLookAtMatrix(eye, target, UpVector());
  m_matPrevious = lookAt;
  m_matCamera = lookAt;
  return this;
}

// 0x29db00 CMatrixOffsetCamera::Step
void CMatrixOffsetCamera::Step() {
  m_matPrevious = m_matCamera;
  MAm4 result;
  if (m_piInterest != nullptr) {
    MAm4 attachMatrix = m_piAttach->GetMatrix();
    MAv4 offset;
    offset.m_Vector = m_matOffset.m_Matrix.col[3];
    MAv4 eye = TransformByMatrix(attachMatrix, offset);
    MAv4 target = m_piInterest->GetPosition();
    result = CreateLookAtMatrix(eye, target, UpVector());
  } else {
    MAm4 attachMatrix = m_piAttach->GetMatrix();
    result = attachMatrix.operator*(m_matOffset);
  }
  m_matCamera = result;
}

// 0x29dc78 CMatrixOffsetCamera::Initialise
struct IMatrixOffsetCamera *CMatrixOffsetCamera::Initialise(struct IGetMatrix *piAttach, struct MAm4 &matOffset) {
  m_piAttach = piAttach;
  m_matOffset = matOffset;
  m_piInterest = nullptr;
  MAm4 attachMatrix = piAttach->GetMatrix();
  MAm4 result = attachMatrix.operator*(matOffset);
  m_matPrevious = result;
  m_matCamera = result;
  return this;
}

// 0x29dd38 CMatrixOffsetCamera::GetMatrix
struct MAm4 CMatrixOffsetCamera::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_matCamera).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_matCamera).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_matCamera).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_matCamera).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matCamera).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_matCamera).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_matCamera).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_matCamera).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matCamera).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_matCamera).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_matCamera).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_matCamera).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matCamera).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_matCamera).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_matCamera).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_matCamera).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x29dd60 CMatrixOffsetCamera::Draw
void CMatrixOffsetCamera::Draw(struct SCameraDrawData &rDrawData) {
	auto *rDrawData__p = &rDrawData;
  MAm4 MStack_50;
  
  MStack_50 = LinearInterpolate(this->m_matPrevious, this->m_matCamera, *(MAreal *)_7hamster_g_aSingletons[0x25], 1, 2);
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

// 0x3c3360 CMatrixOffsetCamera::~CMatrixOffsetCamera
CMatrixOffsetCamera::~CMatrixOffsetCamera() {

  return;
}

