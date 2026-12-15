// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Animation/02.12/Animation/src/animClip.cpp
// Bodies: python3 -I tools/agent.py body Projects/Animation/02.12/Animation/src/animClip.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// The PS2 pointer arithmetic wraps at 32 bits: add the offset as a signed 32-bit value.
static inline struct AnimLib__CAnimJoint *ac_joint_off(void *p, uint32 off) {
	return (struct AnimLib__CAnimJoint *)((uint8 *)p + (int32_t)off);
}

// 0x37e838 AnimLib::CAnimClipIndex::SetClip
void AnimLib__CAnimClipIndex::SetClip(struct AnimLib__CAnimClip *clip) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CAnimJoint *wtm_joint;
	// uint32 index;
	// uint8 *bytePtr;
	// uint32 uiRootJointOffset;
	this->m_clipId = clip->m_pClipId;
	this->m_p_Clip = dpl_word32(clip);   // PS2 in-place 32-bit pointer
	struct AnimLib__CAnimJoint *wtm_joint = nullptr;
	if ((clip->m_ClipFlags & 9) == 0) {
		uint32 remaining = (uint32)clip->m_nJoints - 1;
		struct AnimLib__CAnimJoint *joint = nullptr;
		if (clip->m_nJoints != 0) {
			// inlined GetFirstJoint
			uint16 numEvents = clip->GetNumEvents();
			joint = ac_joint_off(clip, 0x1c + (uint32)numEvents * 8);
			currentJoint = joint;
			currentJointIndex = 1;
		}
		if (joint != nullptr && remaining < (uint32)clip->m_nJoints) {
			remaining = remaining - 1;
			if (remaining == 0xffffffffu) {
				wtm_joint = joint;
			} else {
				do {
					size_t size = joint->GetJointSize();
					remaining = remaining - 1;
					joint = ac_joint_off(joint, (uint32)size);
				} while (remaining != 0xffffffffu);
				wtm_joint = joint;
			}
		}
	}
	if (wtm_joint != nullptr) this->m_usRootJointOffset = (uint16)((uint8 *)wtm_joint - (uint8 *)clip);
	else this->m_usRootJointOffset = 0;
}

// 0x37e938 AnimLib::CAnimClip::CAnimClip
AnimLib__CAnimClip::AnimLib__CAnimClip() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x37e968 AnimLib::CAnimClip::GetPreferredSlot
int16 AnimLib__CAnimClip::GetPreferredSlot() {
  return this->m_PreferredSlot;
}

// 0x37e970 AnimLib::CAnimClip::GetDuration
MAreal AnimLib__CAnimClip::GetDuration() {
  return this->m_Duration;
}

// 0x37e978 AnimLib::CAnimClip::GetBlendIn
MAreal AnimLib__CAnimClip::GetBlendIn() {
  return this->m_BlendIn;
}

// 0x37e980 AnimLib::CAnimClip::GetBlendOut
MAreal AnimLib__CAnimClip::GetBlendOut() {
  return this->m_BlendOut;
}

// 0x37e988 AnimLib::CAnimClip::GetClipId
struct AnimLib__Id &AnimLib__CAnimClip::GetClipId() {
  return this->m_pClipId;
}

// 0x37e990 AnimLib::CAnimClip::GetClipFlag
bool AnimLib__CAnimClip::GetClipFlag(uint32 mask) {
  return ((ushort)this->m_ClipFlags & mask) != 0;
}

// 0x37e9a0 AnimLib::CAnimClip::GetClipFlags
uint32 AnimLib__CAnimClip::GetClipFlags() {
  return (uint32)(ushort)this->m_ClipFlags;
}

// 0x37e9a8 AnimLib::CAnimClip::GetJointCount
uint32 AnimLib__CAnimClip::GetJointCount() {
  return (uint32)(ushort)this->m_nJoints;
}

// 0x37e9b0 AnimLib::CAnimClip::GetNonWTMJointCount
uint32 AnimLib__CAnimClip::GetNonWTMJointCount() {
  uint32 uVar1;
  
  uVar1 = (ushort)this->m_nJoints - 1;
  if ((this->m_ClipFlags & 9U) != 0) {
    uVar1 = (uint)(ushort)this->m_nJoints;
  }
  return uVar1;
}

// 0x37e9c8 AnimLib::CAnimClip::GetClipSize
size_t AnimLib__CAnimClip::GetClipSize() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t result;
	// struct AnimLib__CAnimJoint *joint;
  uint16 joint2;
  AnimLib__CAnimJoint *joint;
  size_t jointSize;
  size_t sVar3;
  
  joint2 = this->GetNumEvents();
  sVar3 = joint2 * 8 + 0x1c;
  for (joint = this->GetFirstJoint(); joint != nullptr; joint = this->GetNextJoint()) {
    jointSize = joint->GetJointSize();
    sVar3 = sVar3 + jointSize;
  }
  return sVar3;
}

// 0x37ea30 AnimLib::CAnimClip::GetFirstJoint
struct AnimLib__CAnimJoint *AnimLib__CAnimClip::GetFirstJoint() {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *bytePtr;
  uint16 numEvents;
  AnimLib__CAnimJoint *pCVar2;
  
  if (this->m_nJoints == 0) {
    pCVar2 = nullptr;
  }
  else {
    numEvents = this->GetNumEvents();
    pCVar2 = (AnimLib__CAnimJoint *)(&this[1].m_Duration + numEvents * 2);
    currentJointIndex = 1;
    currentJoint = pCVar2;
  }
  return pCVar2;
}

// 0x37ea88 AnimLib::CAnimClip::GetNextJoint
struct AnimLib__CAnimJoint *AnimLib__CAnimClip::GetNextJoint() {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *bytePtr;
	if (currentJointIndex < (uint32)this->m_nJoints) {
		struct AnimLib__CAnimJoint *joint = currentJoint;
		size_t size = joint->GetJointSize();
		currentJoint = ac_joint_off(joint, (uint32)size);
		struct AnimLib__CAnimJoint *result = currentJoint;
		currentJointIndex = currentJointIndex + 1;
		return result;
	}
	return nullptr;
}

// 0x37eaf8 AnimLib::CAnimClip::GetNextJoint
struct AnimLib__CAnimJoint *AnimLib__CAnimClip::GetNextJoint(struct AnimLib__CAnimJoint *prevJoint) {
	size_t size = prevJoint->GetJointSize();
	return ac_joint_off(prevJoint, (uint32)size);
}

// 0x37eb28 AnimLib::CAnimClip::GetJoint
struct AnimLib__CAnimJoint *AnimLib__CAnimClip::GetJoint(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *bytePtr;
	struct AnimLib__CAnimJoint *first = nullptr;
	if (this->m_nJoints != 0) {
		// inlined GetFirstJoint
		uint16 numEvents = this->GetNumEvents();
		first = ac_joint_off(this, 0x1c + (uint32)numEvents * 8);
		currentJoint = first;
		currentJointIndex = 1;
	}
	if (first == nullptr) return nullptr;
	if (!(index < (uint32)this->m_nJoints)) return nullptr;
	uint32 remaining = index - 1;
	if (remaining == 0xffffffffu) return first;
	struct AnimLib__CAnimJoint *joint = first;
	do {
		size_t size = joint->GetJointSize();
		remaining = remaining - 1;
		joint = ac_joint_off(joint, (uint32)size);
	} while (remaining != 0xffffffffu);
	return joint;
}

// 0x37ebf8 AnimLib::CAnimClip::GetNumEvents
uint16 AnimLib__CAnimClip::GetNumEvents() {
  return this->m_NumEvents;
}

// 0x37ec00 AnimLib::CAnimClip::GetEvent
struct CAnimClipEvent *AnimLib__CAnimClip::GetEvent(uint32 index) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *bytePtr;
  return (CAnimClipEvent *)((uint8 *)this + (int32_t)(uint32)(0x1c + index * 8));
}

// 0x37ec10 AnimLib::CAnimClip::GetEventsBetween
uint32 AnimLib__CAnimClip::GetEventsBetween(float fTimeStart, float fTimeEnd) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 uiCode;
	// int i;
	// uint32 index;
  uint uVar1;
  uint uVar2;
  AnimLib__CAnimClip *pCVar3;
  int iVar4;
  uint uVar5;
  
  uVar5 = 0;
  if (fTimeStart <= fTimeEnd) {
    iVar4 = 0;
    if ((ushort)this->m_NumEvents != 0) {
      pCVar3 = this + 1;
      do {
        iVar4 = iVar4 + 1;
        if ((fTimeStart <= pCVar3->m_Duration) && (pCVar3->m_Duration < fTimeEnd)) {
          AP_LNSET<0,2>(uVar1, pCVar3->m_ClipFlags);
          AP_LNSET<2,2>(uVar1, pCVar3->m_nJoints);
          uVar5 = uVar5 | 1 << (uVar1 & 0x1f);
        }
        pCVar3 = (AnimLib__CAnimClip *)&pCVar3->m_BlendIn;
      } while (iVar4 < (int)(uint)(ushort)this->m_NumEvents);
      return uVar5;
    }
  }
  else {
    iVar4 = 0;
    if ((ushort)this->m_NumEvents != 0) {
      pCVar3 = this + 1;
      do {
        if (pCVar3->m_Duration < fTimeStart) {
          if (pCVar3->m_Duration < fTimeEnd) {
            AP_LNSET<0,2>(uVar2, pCVar3->m_ClipFlags);
            AP_LNSET<2,2>(uVar2, pCVar3->m_nJoints);
            goto LAB_0037ecc0;
          }
        }
        else {
          AP_LNSET<0,2>(uVar2, pCVar3->m_ClipFlags);
          AP_LNSET<2,2>(uVar2, pCVar3->m_nJoints);
LAB_0037ecc0:
          uVar5 = uVar5 | 1 << (uVar2 & 0x1f);
        }
        iVar4 = iVar4 + 1;
        pCVar3 = (AnimLib__CAnimClip *)&pCVar3->m_BlendIn;
      } while (iVar4 < (int)(uint)(ushort)this->m_NumEvents);
    }
  }
  return uVar5;
}

// 0x37ece8 AnimLib::CAnimClip::GetBoneJointMap
uint32 AnimLib__CAnimClip::GetBoneJointMap() {
  return this->m_uiBoneJointMap;
}

// 0x37ed00 AnimLib::CAnimClipIndex::Release
void AnimLib__CAnimClipIndex::Release() {
  this->m_p_Clip = 0;
  return;
}

// 0x37ed10 AnimLib::CAnimClipIndex::GetClipId
struct AnimLib__Id &AnimLib__CAnimClipIndex::GetClipId() {
  return this->m_clipId;
}

// 0x37ed18 AnimLib::CAnimClipIndex::GetClip
struct AnimLib__CAnimClip *AnimLib__CAnimClipIndex::GetClip() {
  return dpl_ptr32<AnimLib__CAnimClip>(this->m_p_Clip);
}

// 0x37ed20 AnimLib::CAnimClipIndex::IsValid
bool AnimLib__CAnimClipIndex::IsValid() {
  return this->m_p_Clip != 0;
}

// 0x37ed38 AnimLib::CAnimClipIndex::GetRootPositions
void AnimLib__CAnimClipIndex::GetRootPositions(struct MAv4 &start, struct MAv4 &end) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CAnimJoint *wtm_joint;
	struct AnimLib__CAnimJoint *joint = (struct AnimLib__CAnimJoint *)(dpl_ptr32<uint8>(this->m_p_Clip) + this->m_usRootJointOffset);
	if (this->m_usRootJointOffset == 0 || joint->GetPositionKeyCount() == 0) {
		AP_SET4(start.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(end.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	} else {
		start = joint->GetPositionKey(0);
		if (joint->GetPositionKeyCount() < 2) {
			end = start;
		} else {
			size_t count = joint->GetPositionKeyCount();
			end = joint->GetPositionKey((uint32)(count - 1));
		}
	}
}

// 0x37ede8 AnimLib::CAnimClipIndex::GetRootRotations
void AnimLib__CAnimClipIndex::GetRootRotations(struct MAq &start, struct MAq &end) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CAnimJoint *wtm_joint;
	struct AnimLib__CAnimJoint *joint = (struct AnimLib__CAnimJoint *)(dpl_ptr32<uint8>(this->m_p_Clip) + this->m_usRootJointOffset);
	if (this->m_usRootJointOffset == 0 || joint->GetRotationKeyCount() == 0) {
		AP_SET4(start.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(end.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	} else {
		start = joint->GetRotationKey(0);
		if (joint->GetRotationKeyCount() < 2) {
			end = start;
		} else {
			size_t count = joint->GetRotationKeyCount();
			end = joint->GetRotationKey((uint32)(count - 1));
		}
	}
}

