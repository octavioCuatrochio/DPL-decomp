// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimClip.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimClip.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bd930 HAnimClip::GetRootRotation
struct MAq HAnimClip::GetRootRotation() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq rstart;
	// struct MAq rend;
  float fVar1;
  MAq MVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAq rstart;
  MAq rend;
  
  fVar6 = 1.0f;
  fVar5 = 0.0f;
  fVar4 = 0.0f;
  fVar3 = 0.0f;
                    /* end of inlined section */
  ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->AnimLib__CAnimClipIndex::GetRootRotations(rstart, rend);
  fVar3 = fVar3 - AP_F4(rstart.m_Quaternion)[0];
  fVar4 = fVar4 - AP_F4(rstart.m_Quaternion)[1];
  fVar5 = fVar5 - AP_F4(rstart.m_Quaternion)[2];
  fVar1 = fVar6 * AP_F4(rstart.m_Quaternion)[3];
  AP_F4(MVar2.m_Quaternion)[0] =
       fVar3 * AP_F4(rend.m_Quaternion)[3] + AP_F4(rend.m_Quaternion)[0] * fVar1 +
       (AP_F4(rend.m_Quaternion)[1] * fVar5 - fVar4 * AP_F4(rend.m_Quaternion)[2]);
  AP_F4(MVar2.m_Quaternion)[1] =
       fVar4 * AP_F4(rend.m_Quaternion)[3] + AP_F4(rend.m_Quaternion)[1] * fVar1 +
       (AP_F4(rend.m_Quaternion)[2] * fVar3 - fVar5 * AP_F4(rend.m_Quaternion)[0]);
  AP_F4(MVar2.m_Quaternion)[2] =
       fVar5 * AP_F4(rend.m_Quaternion)[3] + AP_F4(rend.m_Quaternion)[2] * fVar1 +
       (AP_F4(rend.m_Quaternion)[0] * fVar4 - fVar3 * AP_F4(rend.m_Quaternion)[1]);
  AP_F4(MVar2.m_Quaternion)[3] =
       AP_F4(rend.m_Quaternion)[3] * fVar1 -
       fVar6 * (AP_F4(rend.m_Quaternion)[0] * fVar3 + AP_F4(rend.m_Quaternion)[1] * fVar4 + AP_F4(rend.m_Quaternion)[2] * fVar5);
  return AP_VEC<MAq>(MVar2.m_Quaternion);
}

// 0x2bde98 HAnimClip::HAnimClip
HAnimClip::HAnimClip() {
                    /* end of inlined section */
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x2bdea8 HAnimClip::~HAnimClip
HAnimClip::~HAnimClip() {
  return;
}

// 0x2bded0 HAnimClip::GetId
struct AnimLib__Id &HAnimClip::GetId() {
  return this->m_piClipIndex->AnimLib__CAnimClipIndex::GetClipId();
}

// 0x2bdef0 HAnimClip::GetDuration
float HAnimClip::GetDuration() {
  AnimLib__CAnimClip *this_00;
  MAreal duration;
  
  this_00 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  duration = this_00->GetDuration();
  return duration;
}

// 0x2bdf18 HAnimClip::GetBlendInTime
float HAnimClip::GetBlendInTime() {
  AnimLib__CAnimClip *pCVar1;
  MAreal blendIn;
  MAreal duration;
  
  pCVar1 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  blendIn = pCVar1->GetBlendIn();
  pCVar1 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  duration = pCVar1->GetDuration();
  return blendIn * duration;
}

// 0x2bdf68 HAnimClip::GetRootTranslation
struct MAv4 HAnimClip::GetRootTranslation() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 p1;
	// struct MAv4 p2;
  MAv4 MVar1;
  MAv4 p1;
  MAv4 p2;
  
  ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->AnimLib__CAnimClipIndex::GetRootPositions(p1, p2);
  AP_F4(MVar1.m_Vector)[0] = AP_F4(p2.m_Vector)[0] - AP_F4(p1.m_Vector)[0];
  AP_F4(MVar1.m_Vector)[1] = AP_F4(p2.m_Vector)[1] - AP_F4(p1.m_Vector)[1];
  AP_F4(MVar1.m_Vector)[2] = AP_F4(p2.m_Vector)[2] - AP_F4(p1.m_Vector)[2];
  AP_F4(MVar1.m_Vector)[3] = AP_F4(p2.m_Vector)[3] - AP_F4(p1.m_Vector)[3];
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x2bdfa0 HAnimClip::GetFlags
uint32 HAnimClip::GetFlags() {
  AnimLib__CAnimClip *this_00;
  uint32 clipFlags;
  
  this_00 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  clipFlags = this_00->GetClipFlags();
  return clipFlags;
}

// 0x2bdfc8 HAnimClip::GetJointMatrix
struct MAm4 HAnimClip::GetJointMatrix(uint32 iJoint, float fTime) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CJointState state;
	// struct MAm4 mat;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  AnimLib__CAnimClip *this_00;
  AnimLib__CAnimJoint *this_01;
  AnimLib__CJointState state;
  MAm4 mat;
  
  new ((void *)(&state)) AnimLib__CJointState();
  this_00 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->AnimLib__CAnimClipIndex::GetClip();
  this_01 = ((AnimLib__CAnimClip *)(this_00))->AnimLib__CAnimClip::GetJoint(iJoint);
  ((AnimLib__CAnimJoint *)(this_01))->AnimLib__CAnimJoint::GetState(state, fTime);
  mat = state.AnimLib__CJointState::GetMatrix();
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(mat.m_Matrix.col[0])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(mat.m_Matrix.col[0])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(mat.m_Matrix.col[0])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(mat.m_Matrix.col[0])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4(mat.m_Matrix.col[1])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = AP_F4(mat.m_Matrix.col[1])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = AP_F4(mat.m_Matrix.col[1])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = AP_F4(mat.m_Matrix.col[1])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4(mat.m_Matrix.col[2])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = AP_F4(mat.m_Matrix.col[2])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = AP_F4(mat.m_Matrix.col[2])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = AP_F4(mat.m_Matrix.col[2])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4(mat.m_Matrix.col[3])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = AP_F4(mat.m_Matrix.col[3])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = AP_F4(mat.m_Matrix.col[3])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = AP_F4(mat.m_Matrix.col[3])[3];
  return __ret;
}

// 0x2be070 HAnimClip::GetNumEvents
uint32 HAnimClip::GetNumEvents() {
  uint16 numEvents;
  AnimLib__CAnimClip *this_00;
  
  this_00 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  numEvents = this_00->GetNumEvents();
  return (uint32)numEvents;
}

// 0x2be098 HAnimClip::GetEvent
struct CAnimClipEvent *HAnimClip::GetEvent(uint32 uiEvent) {
  AnimLib__CAnimClip *this_00;
  CAnimClipEvent *event;
  
  this_00 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  event = this_00->GetEvent(uiEvent);
  return event;
}

// 0x2be0d8 __ne__9HAnimClipPOQ29HAnimClip8NullType_i
bool HAnimClip::__ne__9HAnimClipPOQ29HAnimClip8NullType_i() {
  bool bVar1;
  AnimLib__CAnimClip *clip;
  
  if (this->m_piClipIndex == nullptr) {
    bVar1 = false;
  }
  else {
    clip = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
    bVar1 = clip != nullptr;
  }
  return bVar1;
}

// 0x2be108 HAnimClip::GetFirstJoint
struct AnimLib__CAnimJoint *HAnimClip::GetFirstJoint() {
  AnimLib__CAnimClip *this_00;
  AnimLib__CAnimJoint *firstJoint;
  
  this_00 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  firstJoint = this_00->GetFirstJoint();
  return firstJoint;
}

// 0x2be130 HAnimClip::GetNextJoint
struct AnimLib__CAnimJoint *HAnimClip::GetNextJoint() {
  AnimLib__CAnimClip *this_00;
  AnimLib__CAnimJoint *nextJoint;
  
  this_00 = ((AnimLib__CAnimClipIndex *)(this->m_piClipIndex))->GetClip();
  nextJoint = this_00->GetNextJoint();
  return nextJoint;
}

