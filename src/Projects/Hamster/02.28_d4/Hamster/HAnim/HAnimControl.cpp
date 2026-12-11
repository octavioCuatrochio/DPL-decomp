// STATUS: PORTED (retest 2026-12-11 OK)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x2bd9a0 HAnimControl::PlayAnimationInternal
struct HAnimInstance HAnimControl::PlayAnimationInternal(struct HAnimClip clip, int iSlot, float fBlendInTime, float fBlendOutTime) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HAnimInstance anim;
	// t_AnimationOp op;
	// struct HAnimInstance instance;
	// struct HAnimControl *pToCopy;
	// struct HAnimControl *from;
	// struct HAnimControl *p;
	bool noClip;
	if (clip.m_piClipIndex != nullptr) {
		noClip = (clip.m_piClipIndex->GetClip() == nullptr);
	} else {
		noClip = true;
	}
	if (!noClip) {
		clip.m_piClipIndex->GetClip();
	}
	int op = e_ReplaceAnimationOp;
	HAnimInstance anim;
	if (iSlot != 0) {
		if ((clip.m_piClipIndex->GetClip()->GetClipFlags() & 1) != 0) {
			op = e_BlendAnimationOp;
		} else if ((clip.m_piClipIndex->GetClip()->GetClipFlags() & 8) != 0) {
			op = e_AddAnimationOp;
		}
	}
	CAutoPtr_SubAnimation_int_ noNext;
	noNext.m_pPointer = nullptr;
	CAutoPtr_SubAnimation_int_ piSubAnim = CreateSubAnimation(clip.m_piClipIndex, fBlendInTime, fBlendOutTime, noNext, this->m_piSkeleton, 0.0f, nullptr, true, true, (t_AnimationOp)op);
	CAutoPtr_HAnimControl_int_ piAnimControl;
	piAnimControl.m_pPointer = this;
	HAnimInstance instance(piSubAnim, piAnimControl, _12HAnimControl_HAnimControl_uiUniqueIndex);
	_12HAnimControl_HAnimControl_uiUniqueIndex = _12HAnimControl_HAnimControl_uiUniqueIndex + 1;
	anim = instance;
	if (this->m_bBaseInitialised == false) {
		this->m_internal.Initialise(anim.m_piSubAnim, vu0_from_bits(0x3d088889u));
		this->m_bBaseInitialised = true;
	} else {
		this->m_internal.Add(anim.m_piSubAnim, iSlot);
	}
	anim.m_ucState = 1;
	return HAnimInstance(anim);
}

// 0x2be158 HAnimControl::~HAnimControl
HAnimControl::~HAnimControl() {
  (this->m_piSkeleton).m_pPointer = nullptr;

  return;
}

// 0x2be1a8 HAnimControl::Initialise
void HAnimControl::Initialise(uint32 uiSkeletonIndex) {
  CAutoPtr_const_CSkeleton_int_ skeleton;
  
  skeleton = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(uiSkeletonIndex);
  (this->m_piSkeleton).m_pPointer = skeleton.m_pPointer;
  return;
}

// 0x2be1d8 HAnimControl::Release
void HAnimControl::Release() {
  (this->m_piSkeleton).m_pPointer = nullptr;
  ((CAnimation *)(&this->m_internal))->Release();
  this->m_bBaseInitialised = false;
  return;
}

// 0x2be208 HAnimControl::Step
void HAnimControl::Step() {
  ((CAnimation *)(&this->m_internal))->UpdateTimeState();
  return;
}

// 0x2be228 HAnimControl::GetJointCount
unsigned int HAnimControl::GetJointCount() {
  return ((this->m_piSkeleton).m_pPointer)->m_pSkeletonHeader->nBones;
}

// 0x2be238 HAnimControl::GetAnimationEvents
uint32 HAnimControl::GetAnimationEvents() {
  uint32 animationEvents;
  
  animationEvents = ((CAnimation *)(&this->m_internal))->GetAnimationEvents();
  return animationEvents;
}

// 0x2be258 HAnimControl::CalculateJointState
void HAnimControl::CalculateJointState(float stepFraction) {
  ((CAnimation *)(&this->m_internal))->CalculateJointState(stepFraction);
  return;
}

// 0x2be278 HAnimControl::GetJointMatrix
struct MAm4 HAnimControl::GetJointMatrix(unsigned int iJoint) {
	return this->m_internal.GetJointMatrix(iJoint);
}

// 0x2be2a0 HAnimControl::GetJointState
struct AnimLib__CJointState *HAnimControl::GetJointState(unsigned int iJoint) {
  AnimLib__CJointState *jointState;
  
  jointState = ((CAnimation *)(&this->m_internal))->GetJointState(iJoint);
  return jointState;
}

// 0x2be2c0 HAnimControl::PlayAnimation
struct HAnimInstance HAnimControl::PlayAnimation(struct AnimLib__Id &id, int iSlot, float fBlendInTime) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HAnimClip clip;
	HAnimClip clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
	bool valid;
	if (clip.m_piClipIndex != nullptr) {
		valid = (clip.m_piClipIndex->GetClip() != nullptr);
	} else {
		valid = false;
	}
	if (valid) {
		return this->PlayAnimation(clip, iSlot, fBlendInTime);
	}
	return HAnimInstance();
}

// 0x2be368 HAnimControl::PlayAnimation
struct HAnimInstance HAnimControl::PlayAnimation(struct HAnimClip clip, int iSlot, float fBlendInTime) {
	return this->PlayAnimationInternal(clip, iSlot, fBlendInTime, 0.0f);
}

// 0x2be398 HAnimControl::PlayTerminalAnimation
void HAnimControl::PlayTerminalAnimation(struct AnimLib__Id &id, int iSlot, float fSpeed, float fStartPos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HAnimClip clip;
	auto *id__p = &id;
  bool bVar1;
  HAnimClip clip_00;
  AnimLib__CAnimClip *pCVar2;
  
  clip_00 = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->HAnimSystem::GetClip(*(id__p));
  if (clip_00.m_piClipIndex != (AnimLib__CAnimClipIndex *)0x0) {
    pCVar2 = ((AnimLib__CAnimClipIndex *)(clip_00.m_piClipIndex))->AnimLib__CAnimClipIndex::GetClip();
    bVar1 = true;
    if (pCVar2 != (AnimLib__CAnimClip *)0x0) goto LAB_002be3ec;
  }
  bVar1 = false;
LAB_002be3ec:
  if (bVar1) {
    this->PlayTerminalAnimation(clip_00, iSlot, fSpeed, fStartPos);
  }
  return;
}

// 0x2be428 HAnimControl::PlayTerminalAnimation
void HAnimControl::PlayTerminalAnimation(struct HAnimClip clip, int iSlot, float fSpeed, float fStartPos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HAnimInstance hanim;
	HAnimInstance hanim = this->PlayAnimationInternal(clip, iSlot, -1.0f, -1.0f);
	if (!(fSpeed == 1.0f)) {
		hanim.SetPlaybackSpeed(fSpeed);
	}
	if (!(fStartPos == 0.0f)) {
		hanim.SetClipTime(fStartPos);
	}
	this->StopAnimation(hanim);
}

// 0x2be4f8 HAnimControl::StopAnimation
void HAnimControl::StopAnimation(struct HAnimInstance &anim) {
  bool bVar1;
  
  bVar1 = ((&anim))->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    anim.m_ucState = '\x02';
    ((HAnimInstance *)((&anim)))->SetStopFlag();
    ((&anim))->__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  }
  return;
}

// 0x2be548 HAnimControl::GetSlotBlend
float HAnimControl::GetSlotBlend(uint32 slot) {
  MAreal slotBlendValue;
  
  slotBlendValue = ((CAnimation *)(&this->m_internal))->GetSlotBlendValue(slot, 1.0f);
  return slotBlendValue;
}

// 0x2be570 HAnimControl::SetSlotBlend
void HAnimControl::SetSlotBlend(unsigned int slot, float value) {
  ((CAnimation *)(&this->m_internal))->SetSlotBlendValue(slot, value);
  return;
}

// 0x2be590 HAnimControl::RemoveAnimation
void HAnimControl::RemoveAnimation(struct HAnimInstance &anim, float fBlendOutTime) {
  ((HAnimInstance *)((&anim)))->ForceBlendOut(fBlendOutTime);
  ((&anim))->__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  return;
}

