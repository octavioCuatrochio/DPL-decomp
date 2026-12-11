// STATUS: PARTIAL GetRegionId returns 0 in the port for nonzero region ids (PS2 returns the sign-extended bytes; asm matches the code, union return suspected tester side); GetAttractorToWorld and GetRotation: lanes differ, callee MAm4::initFromQandV3 (VU0, not ported) leaves garbage in the port; GetExtents UNTESTED (FPU special values)
// note (retest 2026-12-11, ticked per policy): GetExtents fixed (GetRotation result was dropped); GetRegionId FAIL = tester reads the union RegionId return differently (asm returns the halfword in $v0)
// bucket: broken   PS2 file: Projects/Shared-D4/Include/CrossPlatform/Attractor/Components.cpp
// Bodies: python3 -I tools/agent.py body Projects/Shared-D4/Include/CrossPlatform/Attractor/Components.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x15c578 attractor::Base::GetPosition
struct MAv4 attractor__Base::GetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
	// int x;
	// int y;
	// int z;
  ushort uVar1;
  MAv4 MVar2;
  MAv4 MVar3;
  ulong uVar4;
  
  if (((ushort)this->m_flags >> 3 & 1) == 0) {
    uVar1 = this->m_position_y;
    AP_F4(MVar2.m_Vector)[1] = (float)(int)((uVar1 & 0xfff) - 0x514) * 0.07692308f;
    AP_F4(MVar2.m_Vector)[0] =
         (float)(int)(((uVar1 & 0x3000) << 4 | (uint)(ushort)this->m_position_x) - 0x1ef00) *
         0.045454547f;
    uVar4 = SUB168(ZEXT416(0x3f800000),0) << 0x20 |
            (ulong)BITCAST(uint,(float)(int)(((uVar1 & 0xc000) << 2 | (uint)(ushort)this->m_position_z) - 0x1ef00) * 0.045454547f);
    AP_F4(MVar2.m_Vector)[2] = BITCAST(float,(int)uVar4);
    AP_F4(MVar2.m_Vector)[3] = BITCAST(float,(int)(uVar4 >> 0x20));
    return AP_VEC<MAv4>(MVar2.m_Vector);
  }
  uVar4 = SUB168(ZEXT416(0x3f800000),0) << 0x20 |
          (ulong)BITCAST(uint,(float)(int)((ushort)this->m_position_z - 0x7e00) * 0.023809524f);
  AP_F4(MVar3.m_Vector)[1] = (float)(int)((ushort)this->m_position_y - 0x7e00) * 0.023809524f;
  AP_F4(MVar3.m_Vector)[0] = (float)(int)((ushort)this->m_position_x - 0x7e00) * 0.023809524f;
  AP_F4(MVar3.m_Vector)[2] = BITCAST(float,(int)uVar4);
  AP_F4(MVar3.m_Vector)[3] = BITCAST(float,(int)(uVar4 >> 0x20));
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x15c6c0 attractor::Base::SetPosition
void attractor__Base::SetPosition(MAv4ref pos, bool model_relative) {
	// locals in the PS2 build (incl. inlined callees):
	// bool state;
	// int x;
	// int y;
	// int z;
	// MAreal result;
  int iVar1;
  ushort uVar2;
  int iVar3;
  
  if (model_relative) {
    uVar2 = this->m_flags | 8;
  }
  else {
    uVar2 = this->m_flags & 0xfff7;
  }
  this->m_flags = uVar2;
  if (model_relative) {
    this->m_position_z = (short)(int)(AP_F4(pos.m_Vector)[2] * 42.0f) + 0x7e00;
    this->m_position_x = (short)(int)(AP_F4(pos.m_Vector)[0] * 42.0f) + 0x7e00;
    this->m_position_y = (short)(int)(AP_F4(pos.m_Vector)[1] * 42.0f) + 0x7e00;
    return;
  }
  iVar3 = (int)(AP_F4(pos.m_Vector)[0] * 22.0f) + 0x1ef00;
  iVar1 = (int)(AP_F4(pos.m_Vector)[2] * 22.0f) + 0x1ef00;
  this->m_position_x = (uint16_t)iVar3;
  this->m_position_y =
       (short)(int)(AP_F4(pos.m_Vector)[1] * 13.0f) + 0x514U & 0xfff | (ushort)(iVar3 >> 4) & 0x3000 |
       (ushort)(iVar1 >> 2) & 0xc000;
  this->m_position_z = (uint16_t)iVar1;
  return;
}

// 0x15c800 attractor::CubeVolume::GetExtents
struct MAm4 attractor__CubeVolume::GetExtents() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 lengths;
	// struct MAm4 rot;
	// float scale_rootz;
	// float scale_rooty;
	// float scale_rootx;
	// uint32_t extents;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// MAreal dummy;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  MAm4 rot;
  
  fVar3 = (float)(ushort)(((ushort)this->m_extents_hi >> 4 & 0x3ff) * 0x14) * 0.0009775171f;
  fVar1 = (float)((CONCAT22(this->m_extents_hi,this->m_extents_lo) >> 10 & 0x3ff) * 0x14) *
          0.0009775171f;
  fVar3 = fVar3 * fVar3;
  fVar1 = fVar1 * fVar1;
  fVar2 = (float)(ushort)((this->m_extents_lo & 0x3ffU) * 0x14) * 0.0009775171f;
  fVar2 = fVar2 * fVar2;
  rot = this->m_orientation.GetRotation();   // asm: $4 = &rot (hidden result), $5 = this (m_orientation at +0)
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(rot.m_Matrix.col[0])[0] * fVar3;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(rot.m_Matrix.col[0])[1] * fVar3;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(rot.m_Matrix.col[0])[2] * fVar3;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(rot.m_Matrix.col[0])[3] * fVar3;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4(rot.m_Matrix.col[3])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = AP_F4(rot.m_Matrix.col[3])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = AP_F4(rot.m_Matrix.col[3])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = AP_F4(rot.m_Matrix.col[3])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4(rot.m_Matrix.col[1])[0] * fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = AP_F4(rot.m_Matrix.col[1])[1] * fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = AP_F4(rot.m_Matrix.col[1])[2] * fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = AP_F4(rot.m_Matrix.col[1])[3] * fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4(rot.m_Matrix.col[2])[0] * fVar2;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = AP_F4(rot.m_Matrix.col[2])[1] * fVar2;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = AP_F4(rot.m_Matrix.col[2])[2] * fVar2;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = AP_F4(rot.m_Matrix.col[2])[3] * fVar2;
  return __ret;
}

// 0x15c9c0 attractor::Base::SetType
void attractor__Base::SetType(EAttractorType type) {
                    /* end of inlined section */
  this->m_flags = this->m_flags & 0x3ffU | (ushort)(type << 10);
  return;
}

// 0x15c9d8 attractor::Base::GetSubType
EAttractorSubType attractor__Base::GetSubType() {
	// PS2: type = (m_flags >> 10) for both lookups; if first == last there is no subtype
	uint32_t type = (uint32_t)((uint16_t)this->m_flags >> 10);
	EAttractorSubType first = EAttractorSubType_attractor__impl__GetFirstSubTypeFor_void_(type);
	EAttractorSubType last = EAttractorSubType_attractor__impl__GetLastSubTypeFor_void_(type);
	if (first == last) {
		return EAttractorSubType_None;
	}
	return (EAttractorSubType)(((uint16_t)this->m_flags >> 4 & 0x3f) + (int)first);
}

// 0x15ca38 attractor::Direction::GetDirection
struct MAv4 attractor__Direction::GetDirection() {
  MAv4 MVar1;
  
  MVar1 = DecompressNormal16_1(this->m_direction);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x15ca60 attractor::RegionId::GetRegionId
union RegionId attractor__RegionId::GetRegionId() {
	// PS2: low half = m_region_id low byte sign-extended; high half = high byte sign-extended
	int32_t lo = (int8_t)(uint8_t)(this->m_region_id & 0xff);
	int32_t hi = (int8_t)(uint8_t)(this->m_region_id >> 8);
	union RegionId r;
	r.xz = ((uint32_t)hi << 16) | ((uint32_t)lo & 0xffffu);
	return r;
}

// 0x15ca88 attractor::Colour::GetColour
struct MAv4 attractor__Colour::GetColour() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t2;
	// uint128_t t1;
  ushort uVar1;
  ulong uVar2;
  MAv4 MVar3;
  
  uVar1 = this->m_colour;
  AP_F4(MVar3.m_Vector)[1] = (float)(uVar1 >> 5 & 0x3f) * 0.015873017f;
  AP_F4(MVar3.m_Vector)[0] = (float)(uVar1 >> 0xb) * 0.032258064f;
  uVar2 = SUB168(ZEXT416(0x3f800000),0) << 0x20 |
          (ulong)BITCAST(uint,(float)(uVar1 & 0x1f) * 0.032258064f);
  AP_F4(MVar3.m_Vector)[2] = BITCAST(float,(int)uVar2);
  AP_F4(MVar3.m_Vector)[3] = BITCAST(float,(int)(uVar2 >> 0x20));
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x15cb18 attractor::Orientation::GetAttractorToWorld
struct MAm4 attractor__Orientation::GetAttractorToWorld(MAv4ref position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq quat;
	// struct MAm4 result;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  MAv3 v;
  MAq MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAm4 result;
  MAq quat;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  
  fVar2 = 0.0f;
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  MVar1 = DecompressQuat32(CONCAT22(this->m_orientation_hi,this->m_orientation_lo));
  fStack_20 = AP_F4(position.m_Vector)[0];
  fStack_1c = AP_F4(position.m_Vector)[1];
  fStack_18 = AP_F4(position.m_Vector)[2];
  AP_F4(v.m_Vector)[1] = fVar3 + fStack_1c;
  AP_F4(v.m_Vector)[0] = fVar2 + fStack_20;
  AP_F4(quat.m_Quaternion)[0] = AP_F4(MVar1.m_Quaternion)[0];
  AP_F4(quat.m_Quaternion)[1] = AP_F4(MVar1.m_Quaternion)[1];
  AP_F4(quat.m_Quaternion)[2] = AP_F4(MVar1.m_Quaternion)[2];
  AP_F4(quat.m_Quaternion)[3] = AP_F4(MVar1.m_Quaternion)[3];
  AP_F4(v.m_Vector)[2] = fVar4 + fStack_18;
  AP_F4(v.m_Vector)[3] = fVar5 - fVar5;
  ((MAm4 *)(&result))->MAm4::initFromQandV3(quat, v);
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(result.m_Matrix.col[0])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(result.m_Matrix.col[0])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(result.m_Matrix.col[0])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(result.m_Matrix.col[0])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4(result.m_Matrix.col[1])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = AP_F4(result.m_Matrix.col[1])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = AP_F4(result.m_Matrix.col[1])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = AP_F4(result.m_Matrix.col[1])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4(result.m_Matrix.col[2])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = AP_F4(result.m_Matrix.col[2])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = AP_F4(result.m_Matrix.col[2])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = AP_F4(result.m_Matrix.col[2])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4(result.m_Matrix.col[3])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = AP_F4(result.m_Matrix.col[3])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = AP_F4(result.m_Matrix.col[3])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = AP_F4(result.m_Matrix.col[3])[3];
  return __ret;
}

// 0x15cbb0 attractor::Orientation::GetRotation
struct MAm4 attractor__Orientation::GetRotation() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq quat;
	// uint128_t t2;
	// uint128_t t1;
	// struct MAm4 result;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  MAq MVar1;
  MAm4 result;
  MAq quat;
  
  MVar1 = DecompressQuat32(CONCAT22(this->m_orientation_hi,this->m_orientation_lo));
  AP_F4(quat.m_Quaternion)[0] = AP_F4(MVar1.m_Quaternion)[0];
  AP_F4(quat.m_Quaternion)[1] = AP_F4(MVar1.m_Quaternion)[1];
  AP_F4(quat.m_Quaternion)[2] = AP_F4(MVar1.m_Quaternion)[2];
  AP_F4(quat.m_Quaternion)[3] = AP_F4(MVar1.m_Quaternion)[3];
  ((MAm4 *)(&result))->MAm4::initFromQandV3(quat, AP_VEC<MAv3>(ZEXT816(0)));
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(result.m_Matrix.col[0])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(result.m_Matrix.col[0])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(result.m_Matrix.col[0])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(result.m_Matrix.col[0])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4(result.m_Matrix.col[1])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = AP_F4(result.m_Matrix.col[1])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = AP_F4(result.m_Matrix.col[1])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = AP_F4(result.m_Matrix.col[1])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4(result.m_Matrix.col[2])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = AP_F4(result.m_Matrix.col[2])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = AP_F4(result.m_Matrix.col[2])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = AP_F4(result.m_Matrix.col[2])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4(result.m_Matrix.col[3])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = AP_F4(result.m_Matrix.col[3])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = AP_F4(result.m_Matrix.col[3])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = AP_F4(result.m_Matrix.col[3])[3];
  return __ret;
}

// 0x15cc30 attractor::CubeVolume::GetAxisLengths
struct MAv4 attractor__CubeVolume::GetAxisLengths() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t extents;
	// float scale_rootx;
	// float scale_rooty;
	// float scale_rootz;
	// uint128_t t2;
	// uint128_t t1;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar4 = (float)(ushort)(((ushort)this->m_extents_hi >> 4 & 0x3ff) * 0x14) * 0.0009775171f;
  fVar2 = (float)((CONCAT22(this->m_extents_hi,this->m_extents_lo) >> 10 & 0x3ff) * 0x14) *
          0.0009775171f;
  fVar3 = (float)(ushort)((this->m_extents_lo & 0x3ffU) * 0x14) * 0.0009775171f;
  AP_F4(MVar1.m_Vector)[1] = fVar2 * fVar2;
  AP_F4(MVar1.m_Vector)[0] = fVar4 * fVar4;
  AP_F4(MVar1.m_Vector)[2] = fVar3 * fVar3;
  AP_F4(MVar1.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

