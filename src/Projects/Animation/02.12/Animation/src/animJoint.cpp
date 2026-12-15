// STATUS: PORTED untested: 0x37f730 GetPositionKey (PS2 crashes on random input; reviewed: same 32-bit wrap as GetRotationKey)
// bucket: manual   PS2 file: Projects/Animation/02.12/Animation/src/animJoint.cpp
// Bodies: python3 -I tools/agent.py body Projects/Animation/02.12/Animation/src/animJoint.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// Variable-sized joint: header (4 bytes), rotation timestamps (nRot bytes, padded to 4),
// rotation keys (4 bytes each), position timestamps (nPos bytes, padded to 4), position keys (6 bytes each).
static inline uint32 joint_pad4(uint32 n) {
	return (n & 3u) == 0 ? n : (n & 0xfffcu) + 4u;
}
static inline const uint8 *joint_rot_ts(const AnimLib__CAnimJoint *j) {
	return (const uint8 *)j + 4;
}
static inline const uint8 *joint_rot_keys(const AnimLib__CAnimJoint *j) {
	return (const uint8 *)j + 4 + joint_pad4(j->m_nRotationKeys);
}
static inline const uint8 *joint_pos_ts(const AnimLib__CAnimJoint *j) {
	return joint_rot_keys(j) + (uint32)j->m_nRotationKeys * 4;
}
static inline const uint8 *joint_pos_keys(const AnimLib__CAnimJoint *j) {
	return joint_pos_ts(j) + joint_pad4(j->m_nPositionKeys);
}
// Binary search shared by GetTranslation / GetRotation (asm: NaN compares treated as the asm does).
static void joint_find_keys(const uint8 *ts, uint32 count, float t, size_t &prev, size_t &next, float &ratio) {
	if (count == 2) {
		next = 1;
		prev = 0;
	} else {
		int32_t bot = 0;
		int32_t top = (int32_t)count;
		for (;;) {
			next = (size_t)(int32_t)((bot + top) >> 1);
			if ((int32_t)next == bot) {
				break;
			}
			MAreal tn = *(AnimLib__CompressedTimeStamp *)(ts + next);
			if (!(t < tn)) {
				bot = (int32_t)next;
				continue;
			}
			MAreal tp = *(AnimLib__CompressedTimeStamp *)(ts + (next - 1));
			if (!(tp <= t)) {
				top = (int32_t)next;
				continue;
			}
			break;
		}
		prev = next - 1;
	}
	MAreal a = *(AnimLib__CompressedTimeStamp *)(ts + prev);
	MAreal b = *(AnimLib__CompressedTimeStamp *)(ts + next);
	MAreal c = *(AnimLib__CompressedTimeStamp *)(ts + prev);
	ratio = (t - a) / (b - c);
}

// 0x37efb0 AnimLib::CAnimJoint::GetTranslation
bool AnimLib__CAnimJoint::GetTranslation(struct MAv4 &translation, MAreal animAlpha) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t prev;
	// size_t next;
	// MAreal ratio;
	// struct AnimLib__CompressedRotationKey *rk_ptr;
	// struct AnimLib__CompressedTimeStamp *ts_ptr;
	// MAreal t;
	// size_t &prev;
	// size_t &next;
	// MAreal &ratio;
	// MAreal _t;
	// int32 midkey;
	// int32 botkey;
	// int32 topkey;
	// uint32 index;
	// struct AnimLib__CompressedPositionKey *pk_ptr;
	// MAint dummy;
	uint32 nPos = this->m_nPositionKeys;
	if (nPos == 0) {
		return false;
	}
	if (nPos == 1) {
		translation = *(AnimLib__CompressedPositionKey *)joint_pos_keys(this);
		return true;
	}
	const uint8 *ts = joint_pos_ts(this);
	MAreal last = *(AnimLib__CompressedTimeStamp *)(ts + (nPos - 1));
	float t = last * animAlpha;
	size_t prev;
	size_t next;
	float ratio;
	joint_find_keys(ts, nPos, t, prev, next, ratio);
	const float one = 1.0f;   // vmulaw ACC, k0, vf0w: vf0.w = 1
	MAv4 k0 = *(AnimLib__CompressedPositionKey *)(joint_pos_keys(this) + prev * 6);
	MAv4 k1 = *(AnimLib__CompressedPositionKey *)(joint_pos_keys(this) + next * 6);
	for (int i = 0; i < 4; i++) {
		AP_F4(translation.m_Vector)[i] = (AP_F4(k0.m_Vector)[i] * one - AP_F4(k0.m_Vector)[i] * ratio) + AP_F4(k1.m_Vector)[i] * ratio;
	}
	return true;
}

// 0x37f2f0 AnimLib::CAnimJoint::GetRotation
bool AnimLib__CAnimJoint::GetRotation(struct MAq &rotation, MAreal animAlpha) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t prev;
	// size_t next;
	// MAreal ratio;
	// MAreal t;
	// size_t &prev;
	// size_t &next;
	// MAreal &ratio;
	// MAreal _t;
	// int32 midkey;
	// int32 botkey;
	// int32 topkey;
	// uint32 index;
	// struct AnimLib__CompressedRotationKey *rk_ptr;
	uint32 nRot = this->m_nRotationKeys;
	if (nRot == 0) {
		return false;
	}
	if (nRot == 1) {
		rotation = *(AnimLib__CompressedRotationKey *)joint_rot_keys(this);
		return true;
	}
	const uint8 *ts = joint_rot_ts(this);
	MAreal last = *(AnimLib__CompressedTimeStamp *)(ts + (nRot - 1));
	float t = last * animAlpha;
	size_t prev;
	size_t next;
	float ratio;
	joint_find_keys(ts, nRot, t, prev, next, ratio);
	MAq q0 = *(AnimLib__CompressedRotationKey *)(joint_rot_keys(this) + prev * 4);
	MAq q1 = *(AnimLib__CompressedRotationKey *)(joint_rot_keys(this) + next * 4);
	rotation = AnimLib__nLerp(q0, q1, ratio);
	return true;
}

// 0x37f538 AnimLib::CJointState::CJointState
AnimLib__CJointState::AnimLib__CJointState() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x37f540 AnimLib::CJointState::Blend
void AnimLib__CJointState::Blend(struct AnimLib__CJointState &otherJoint, MAreal by) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CRotatedJointState &otherJoint;
	// MAreal by;
	// MAreal t;
	// MAint dummy;
	auto *otherJoint__p = &otherJoint;
  MAq MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  fVar9 = 1.0f;
  MVar1 = AnimLib__nLerp(*((MAq *)this), *((MAq *)otherJoint__p), by);
  AP_F4((this->m_rotation).rotation.m_Quaternion)[0] = AP_F4(MVar1.m_Quaternion)[0];
  AP_F4((this->m_rotation).rotation.m_Quaternion)[1] = AP_F4(MVar1.m_Quaternion)[1];
  AP_F4((this->m_rotation).rotation.m_Quaternion)[2] = AP_F4(MVar1.m_Quaternion)[2];
  AP_F4((this->m_rotation).rotation.m_Quaternion)[3] = AP_F4(MVar1.m_Quaternion)[3];
  fVar5 = AP_F4((this->m_translation).m_Vector)[0];
  fVar6 = AP_F4((this->m_translation).m_Vector)[1];
  fVar7 = AP_F4((this->m_translation).m_Vector)[2];
  fVar8 = AP_F4((this->m_translation).m_Vector)[3];
  fVar2 = AP_F4((otherJoint__p->m_translation).m_Vector)[1];
  fVar3 = AP_F4((otherJoint__p->m_translation).m_Vector)[2];
  fVar4 = AP_F4((otherJoint__p->m_translation).m_Vector)[3];
  AP_F4((this->m_translation).m_Vector)[0] =
       (fVar5 * fVar9 - fVar5 * by) + AP_F4((otherJoint__p->m_translation).m_Vector)[0] * by;
  AP_F4((this->m_translation).m_Vector)[1] = (fVar6 * fVar9 - fVar6 * by) + fVar2 * by;
  AP_F4((this->m_translation).m_Vector)[2] = (fVar7 * fVar9 - fVar7 * by) + fVar3 * by;
  AP_F4((this->m_translation).m_Vector)[3] = (fVar8 * fVar9 - fVar8 * by) + fVar4 * by;
  return;
}

// 0x37f5a0 AnimLib::CJointState::GetMatrix
struct MAm4 AnimLib__CJointState::GetMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq &q;
	// struct MAm4 result;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  MAv3 v;
  MAm4 result;
  memset(&result, 0, sizeof(result));   // PS2 stack temp: callee fills it
  
  AP_F4(v.m_Vector)[1] = AP_F4((this->m_translation).m_Vector)[1] + 0.0f;
  AP_F4(v.m_Vector)[0] = AP_F4((this->m_translation).m_Vector)[0] + 0.0f;
  AP_F4(v.m_Vector)[2] = AP_F4((this->m_translation).m_Vector)[2] + 0.0f;
  AP_F4(v.m_Vector)[3] = 0.0f;
  ((MAm4 *)(&result))->MAm4::initFromQandV3(*((MAq *)this), v);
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

// 0x37f618 AnimLib::CJointState::SetId
void AnimLib__CJointState::SetId() {
  AP_SET4((this->m_translation).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_rotation).rotation.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
  return;
}

// 0x37f638 AnimLib::CAnimJoint::GetJointSize
size_t AnimLib__CAnimJoint::GetJointSize() {
	uint32 nPos = this->m_nPositionKeys;
	return (size_t)(uint32)(4 + joint_pad4(this->m_nRotationKeys) + (uint32)this->m_nRotationKeys * 4 + joint_pad4(nPos) + joint_pad4(nPos) * 6);
}

// 0x37f6d0 AnimLib::CAnimJoint::GetPositionKeyCount
size_t AnimLib__CAnimJoint::GetPositionKeyCount() {
  return (size_t)(ushort)this->m_nPositionKeys;
}

// 0x37f6d8 AnimLib::CAnimJoint::GetRotationKeyCount
size_t AnimLib__CAnimJoint::GetRotationKeyCount() {
  return (size_t)(ushort)this->m_nRotationKeys;
}

// 0x37f6e8 AnimLib::CAnimJoint::GetRotationKey
struct MAq AnimLib__CAnimJoint::GetRotationKey(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CompressedTimeStamp *ts_ptr;
	// struct AnimLib__CompressedRotationKey *rk_ptr;
	return *(AnimLib__CompressedRotationKey *)(joint_rot_keys(this) + (int32)(index * 4));   // 32-bit addu: the offset wraps
}

// 0x37f730 AnimLib::CAnimJoint::GetPositionKey
struct MAv4 AnimLib__CAnimJoint::GetPositionKey(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CompressedTimeStamp *ts_ptr;
	// struct AnimLib__CompressedRotationKey *rk_ptr;
	// struct AnimLib__CompressedPositionKey *pk_ptr;
	return *(AnimLib__CompressedPositionKey *)(joint_pos_keys(this) + (int32)(index * 6));   // 32-bit addu: the offset wraps
}

// 0x37f7c0 AnimLib::CAnimJoint::GetState
uint32 AnimLib__CAnimJoint::GetState(struct AnimLib__CJointState &state, MAreal animAlpha) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 result;
	auto *state__p = &state;
  bool bVar1;
  bool bVar2;
  uint uVar3;
  
  bVar1 = this->GetRotation(*((MAq *)state__p), animAlpha);
  bVar2 = this->GetTranslation(state__p->m_translation, animAlpha);
  uVar3 = bVar1 | 2;
  if (!bVar2) {
    uVar3 = (uint)bVar1;
  }
  return uVar3;
}

