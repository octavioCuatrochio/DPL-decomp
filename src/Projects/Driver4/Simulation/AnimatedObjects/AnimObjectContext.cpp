// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/AnimatedObjects/AnimObjectContext.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/AnimatedObjects/AnimObjectContext.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x283e10 anim_obj::Context::Initialise
void anim_obj__Context::Initialise(struct AnimData &anim_data) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	auto *anim_data__p = &anim_data;
  int16_t iVar1;
  EType__80_11932 EVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  
  fVar8 = 1.0f;
  fVar7 = 0.0f;
  fVar6 = 0.0f;
  fVar5 = 0.0f;
  ((anim_obj__Component *)(&this->m_trans))->anim_obj__Component::Reset();
  ((anim_obj__Component *)(&this->m_rot))->anim_obj__Component::Reset();
  if (anim_data__p->m_translation_time != 0) {
    fVar4 = anim_data__p->m_translation[1];
    fVar3 = anim_data__p->m_translation[2];
    AP_F4((this->m_trans).m_displacement.m_Vector)[0] = anim_data__p->m_translation[0];
    AP_F4((this->m_trans).m_displacement.m_Vector)[1] = fVar4;
    AP_F4((this->m_trans).m_displacement.m_Vector)[2] = fVar3;
    AP_F4((this->m_trans).m_displacement.m_Vector)[3] = 0.0f;
    iVar1 = anim_data__p->m_translation_time;
    (this->m_trans).m_multiplier = 1.0f;
    (this->m_trans).m_time = 0.0f;
    fVar3 = (float)(int)(short)iVar1 * 0.009979553f;
    (this->m_trans).m_max_time = fVar3;
    EVar2 = (EType__80_11932)(anim_data__p->m_type >> 4);
    (this->m_trans).m_type = EVar2;
    (this->m_trans).m_motion = (EMotion)((uint)(anim_data__p->m_motion >> 4));
    if (EVar2 == EType_PingPongContinuous) {
      (this->m_trans).m_max_time = fVar3 + fVar3;
    }
  }
  if (anim_data__p->m_rotation_time != 0) {
    fVar4 = anim_data__p->m_rotation[1];
    fVar3 = anim_data__p->m_rotation[2];
    AP_F4((this->m_rot).m_displacement.m_Vector)[0] = anim_data__p->m_rotation[0];
    AP_F4((this->m_rot).m_displacement.m_Vector)[1] = fVar4;
    AP_F4((this->m_rot).m_displacement.m_Vector)[2] = fVar3;
    AP_F4((this->m_rot).m_displacement.m_Vector)[3] = 0.0f;
    iVar1 = anim_data__p->m_rotation_time;
    (this->m_rot).m_multiplier = 1.0f;
    (this->m_rot).m_time = 0.0f;
    fVar3 = (float)(int)(short)iVar1 * 0.009979553f;
    (this->m_rot).m_max_time = fVar3;
    EVar2 = (EType__80_11932)(anim_data__p->m_type & 0xf);
    (this->m_rot).m_type = EVar2;
    (this->m_rot).m_motion = (EMotion)(anim_data__p->m_motion & 0xf);
    if (EVar2 == EType_PingPongContinuous) {
      (this->m_rot).m_max_time = fVar3 + fVar3;
    }
  }
  this->m_state = EState_Pause;
  AP_F4((this->m_anim_transform).m_Matrix.col[0])[0] = fVar8;
  AP_F4((this->m_anim_transform).m_Matrix.col[0])[1] = fVar5;
  AP_F4((this->m_anim_transform).m_Matrix.col[0])[2] = fVar6;
  AP_F4((this->m_anim_transform).m_Matrix.col[0])[3] = fVar7;
  AP_F4((this->m_anim_transform).m_Matrix.col[3])[0] = fVar5 * fVar5;
  AP_F4((this->m_anim_transform).m_Matrix.col[3])[1] = fVar6 * fVar6;
  AP_F4((this->m_anim_transform).m_Matrix.col[3])[2] = fVar7 * fVar7;
  AP_F4((this->m_anim_transform).m_Matrix.col[3])[3] = fVar8 * fVar8;
  AP_F4((this->m_anim_transform).m_Matrix.col[2])[0] = fVar6;
  AP_F4((this->m_anim_transform).m_Matrix.col[2])[1] = fVar7;
  AP_F4((this->m_anim_transform).m_Matrix.col[2])[2] = fVar8;
  AP_F4((this->m_anim_transform).m_Matrix.col[2])[3] = fVar5;
  AP_F4((this->m_anim_transform).m_Matrix.col[1])[0] = fVar7;
  AP_F4((this->m_anim_transform).m_Matrix.col[1])[1] = fVar8;
  AP_F4((this->m_anim_transform).m_Matrix.col[1])[2] = fVar5;
  AP_F4((this->m_anim_transform).m_Matrix.col[1])[3] = fVar6;
  return;
}

// 0x283fa0 anim_obj::Context::Step
void anim_obj__Context::Step(uint32_t elapsed_steps) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 translation;
	// struct MAv3 rotation;
	// struct MAv3 dummy;
	// MAreal result;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
  float afVar1 [4];
  MAv3 MVar2;
  uint8_t auVar3 [12];
  float afVar4 [4];
  float fVar5;
  uint64_t uVar6;
  float fVar8;
  float fVar9;
  float afVar7 [4];
  unsigned __int128 auVar10;
  unsigned __int128 auVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  MAq MStack_40;
  MAv3 translation;
  
  fVar15 = 1.0f;
  fVar14 = 0.0f;
  fVar13 = 0.0f;
  fVar12 = 0.0f;
  if (this->m_state == EState_Play) {
    MVar2 = ((anim_obj__Component *)(&this->m_trans))->anim_obj__Component::Step(elapsed_steps);
    AP_F4(translation.m_Vector)[0] = AP_F4(MVar2.m_Vector)[0];
    AP_F4(translation.m_Vector)[1] = AP_F4(MVar2.m_Vector)[1];
    AP_F4(translation.m_Vector)[2] = AP_F4(MVar2.m_Vector)[2];
    AP_F4(translation.m_Vector)[3] = AP_F4(MVar2.m_Vector)[3];
    MVar2 = ((anim_obj__Component *)(&this->m_rot))->anim_obj__Component::Step(elapsed_steps);
    fVar5 = AP_F4(MVar2.m_Vector)[0];
    fVar8 = AP_F4(MVar2.m_Vector)[1];
    fVar9 = AP_F4(MVar2.m_Vector)[2];
    if (!(fVar5 * fVar5 + fVar8 * fVar8 + fVar9 * fVar9 < BITCAST(float, 0x2edbe6feu))) {
      AP_LNSET<4,4>(auVar10, fVar8 * fVar8);
      AP_LNSET<0,4>(auVar10, fVar5 * fVar5);
      AP_LNSET<8,4>(auVar10, fVar9 * fVar9);
      AP_LNSET<12,4>(auVar10, AP_F4(MVar2.m_Vector)[3] * AP_F4(MVar2.m_Vector)[3]);
      fVar12 = fVar15 / SQRT(fVar5 * fVar5 + fVar8 * fVar8 + fVar9 * fVar9);
      AP_LNSET<8,8>(auVar11, AP_LN<8,8>(auVar10));
      AP_LNSET<0,8>(auVar11, (long)BITCAST(int,SQRT(fVar5 * fVar5 + fVar8 * fVar8 + fVar9 * fVar9) * 0.5f));
      auVar10 = AP_VU0_SIN(auVar11);
      auVar11 = AP_VU0_COS(auVar11);
      AP_F4(MStack_40.m_Quaternion)[2] = AP_LN<0,4>(auVar10);
      AP_F4(MStack_40.m_Quaternion)[0] = fVar5 * fVar12 * AP_F4(MStack_40.m_Quaternion)[2];
      AP_F4(MStack_40.m_Quaternion)[1] = fVar8 * fVar12 * AP_F4(MStack_40.m_Quaternion)[2];
      AP_F4(MStack_40.m_Quaternion)[2] = fVar9 * fVar12 * AP_F4(MStack_40.m_Quaternion)[2];
      AP_F4(MStack_40.m_Quaternion)[3] = fVar15 * AP_LN<0,4>(auVar11);
      AP_F4(MVar2.m_Vector)[1] = AP_F4(translation.m_Vector)[1];
      AP_F4(MVar2.m_Vector)[0] = AP_F4(translation.m_Vector)[0];
      AP_F4(MVar2.m_Vector)[2] = AP_F4(translation.m_Vector)[2];
      AP_F4(MVar2.m_Vector)[3] = AP_F4(translation.m_Vector)[3];
      ((MAm4 *)(&this->m_anim_transform))->MAm4::initFromQandV3(MStack_40, MVar2);
    }
    else {
      AP_LNSET<4,4>(auVar3, fVar14);
      AP_LNSET<0,4>(auVar3, fVar13);
      AP_LNSET<8,4>(auVar3, fVar15);
      afVar4[3] = fVar12;
      afVar4[0] = fVar13;
      afVar4[1] = fVar14;
      afVar4[2] = fVar15;
      uVar6 = AP_LN<4,8>(auVar3);
      afVar7[3] = fVar13;
      afVar7[0] = fVar14;
      afVar7[1] = BITCAST(float,(int)((ulong)uVar6 >> 0x20));
      afVar7[2] = fVar12;
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[0] = fVar12 * fVar12;
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[1] = fVar13 * fVar13;
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[2] = fVar14 * fVar14;
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[3] = fVar15 * fVar15;
      afVar1[2] = fVar13;
      afVar1[0] = fVar15;
      afVar1[1] = fVar12;
      afVar1[3] = fVar14;
      memcpy(&(this->m_anim_transform).m_Matrix.col[0], afVar1, 16);
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[0] = AP_F4(translation.m_Vector)[0] * fVar15;
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[1] = AP_F4(translation.m_Vector)[1] * fVar15;
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[2] = AP_F4(translation.m_Vector)[2] * fVar15;
      AP_F4((this->m_anim_transform).m_Matrix.col[3])[3] = 1.0f;
      memcpy(&(this->m_anim_transform).m_Matrix.col[2], afVar4, 16);
      memcpy(&(this->m_anim_transform).m_Matrix.col[1], afVar7, 16);
    }
  }
  return;
}

// 0x284118 anim_obj::Context::Context
anim_obj__Context::anim_obj__Context() {
  this->m_state = EState_NotInitialised;
}

