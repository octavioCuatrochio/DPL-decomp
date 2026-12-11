// STATUS: PORTED (retest 2026-12-11: RESULT OK; earlier tester-gap notes resolved) untested: 0x2a70f0 (reviewed vs asm)
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/SubAnimations/SubAnimation.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/SubAnimations/SubAnimation.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a7010 SubAnimation::UpdateTimeState
void SubAnimation::UpdateTimeState(MAreal stepTime) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SubAnimation *pToCopy;
	// struct SubAnimation *from;
	// struct SubAnimation *p;
	// MAreal stepTime;
	// uint32 additionalClipCount;
	// struct CAutoPtr_CAnimationState_int_ thisAnimationState;
	// uint32 iClip;
  byte nAdditionalClips;
  char cVar2;
  CAutoPtr_CAnimationState_int_ thisAnimationState;
  uint uVar3;
  bool *pbVar4;
  MAreal MVar5;
  float fVar6;
  
  nAdditionalClips = this->m_nAdditionalClips;
  thisAnimationState = this->GetAnimationState();
  uVar3 = 0;
  for (uVar3 = 0; uVar3 < nAdditionalClips; uVar3++) {
    CAdditionalClip &clip = this->m_AdditionalClips[uVar3];
    if (!clip.m_blendAlphaUpdated) clip.m_previousBlendAlpha = clip.m_blendAlpha;
    if (!clip.m_timeAlphaUpdated) clip.m_previousTimeAlpha = clip.m_timeAlpha;
    clip.m_timeAlphaUpdated = false;
    clip.m_blendAlphaUpdated = false;
  }
  if ((thisAnimationState.m_pPointer)->m_timeAlphaUpdated == false) {
    MVar5 = ((CAnimationInterpolator *)(&(thisAnimationState.m_pPointer)->m_AnimationInterpolator))->GetAlpha();
    (thisAnimationState.m_pPointer)->m_PreviousTimeAlpha = MVar5;
    cVar2 = (thisAnimationState.m_pPointer)->m_blendAlphaUpdated;
  }
  else {
    cVar2 = (thisAnimationState.m_pPointer)->m_blendAlphaUpdated;
  }
  if (cVar2 == '\0') {
    MVar5 = ((CAnimationInterpolator *)(&(thisAnimationState.m_pPointer)->m_AnimationInterpolator))->GetBlendAlpha();
    (thisAnimationState.m_pPointer)->m_PreviousBlendAlpha = MVar5;
    fVar6 = (thisAnimationState.m_pPointer)->m_PlaybackSpeed;
  }
  else {
    fVar6 = (thisAnimationState.m_pPointer)->m_PlaybackSpeed;
  }
  ((CAnimationInterpolator *)(&(thisAnimationState.m_pPointer)->m_AnimationInterpolator))->Step(stepTime * fVar6);
  (thisAnimationState.m_pPointer)->m_blendAlphaUpdated = false;
  (thisAnimationState.m_pPointer)->m_timeAlphaUpdated = false;
  return;
}

// 0x2a70f0 SubAnimation::CalculateJointState
void SubAnimation::CalculateJointState(struct AnimLib__CJointState *FinalJointStates, MAreal stepFraction, MAreal *p_fBlendFactorArray) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fBlendAlpha;
	// MAreal stepFraction;
	// struct SubAnimation *pToCopy;
	// struct SubAnimation *from;
	// struct SubAnimation *p;
	// struct AnimLib__CJointState *FinalJointStates;
	// t_AnimationOp op;
	// MAreal blendCoefficent;
	// struct CAdditionalClip *additionalClips;
	// struct AnimLib__CAnimClip *animationclip;
	// uint32 i;
	// uint32 iBone;
  // The PS2 passes the scratchpad address 0x70000600 as the temporary joint array; here it is a static buffer.
  alignas(16) static unsigned char s_scratchBytes[32 * sizeof(AnimLib__CJointState)];
  AnimLib__CJointState *s_scratchJointStates = (AnimLib__CJointState *)s_scratchBytes;
  MAreal blendAlpha = ((CAnimationInterpolator *)this)->GetBlendAlpha();
  MAreal previousBlendAlpha = m_AnimationState.m_PreviousBlendAlpha;
  MAreal fBlendAlpha = previousBlendAlpha + (blendAlpha - previousBlendAlpha) * stepFraction;
  CBoneJointMap *pJointMap = GetBoneJointMap();
  CAutoPtr_const_CSkeleton_int_ underlyingSkeleton;
  underlyingSkeleton.m_pPointer = m_underlyingSkeleton.m_pPointer;
  uint32 additionalClipCount = m_nAdditionalClips;
  t_AnimationOp op = m_op;
  AnimLib__CAnimClip *clip = GetClip();
  CAutoPtr_const_CAnimationState_int_ state = GetAnimationState__c();
  MAreal timeAlpha = state.m_pPointer->GetInterpolatedTimeAlpha(stepFraction);
  CKeyFrameSubAnimationImpl__CalculateJoints(underlyingSkeleton, clip, timeAlpha, stepFraction, FinalJointStates, s_scratchJointStates, pJointMap, additionalClipCount, m_AdditionalClips);
  CKeyFrameSubAnimationImpl__ComposeJoints(underlyingSkeleton, clip, op, FinalJointStates, s_scratchJointStates, fBlendAlpha, pJointMap, nullptr);
  if (p_fBlendFactorArray != nullptr && GetBoneJointMap() != nullptr) {
    for (uint32 i = 0; i < 0x16; i++) {
      if (((GetBoneJointMap()->m_jointMap >> (i & 0x1f)) & 1) == 0) {
        p_fBlendFactorArray[i] = p_fBlendFactorArray[i] * (1.0f - fBlendAlpha);
      } else {
        p_fBlendFactorArray[i] = 1.0f;
      }
    }
  }
}

// 0x2a8848 SubAnimation::Initialise
void SubAnimation::Initialise(struct AnimLib__CAnimClipIndex *p_clipIndex, struct CAutoPtr_const_CSkeleton_int_ UnderlyingSkeleton, t_AnimationOp op) {
  bool bVar1;
  AnimLib__CAnimClip *pCVar2;
  uint32 uVar3;
  uint32 nonWTMJointCount;
  MAreal MVar5;
  MAreal blendTime;
  
  pCVar2 = p_clipIndex->GetClip();
  this->m_op = op;
  (this->m_underlyingSkeleton).m_pPointer = UnderlyingSkeleton.m_pPointer;
  this->m_nAdditionalClips = '\0';
  this->m_Clip = pCVar2;
  MVar5 = pCVar2->GetDuration();
  blendTime = ((AnimLib__CAnimClip *)(this->m_Clip))->GetBlendIn();
  (this->m_AnimationState).m_PlaybackSpeed = 1.0f;
  (((CAnimationInterpolator *)this))->CAnimationInterpolator::Initialise(MVar5);
  (((CAnimationInterpolator *)this))->CAnimationInterpolator::SetBlendInTime(blendTime);
  MVar5 = ((CAnimationState *)(&this->m_AnimationState))->GetTimeAlpha();
  pCVar2 = this->m_Clip;
  (this->m_AnimationState).m_PreviousBlendAlpha = 0.0f;
  (this->m_AnimationState).m_blendAlphaUpdated = false;
  (this->m_AnimationState).m_timeAlphaUpdated = false;
  (this->m_AnimationState).m_PreviousTimeAlpha = MVar5;
  MVar5 = pCVar2->GetBlendOut();
  (((CAnimationInterpolator *)this))->CAnimationInterpolator::SetBlendOutTime(MVar5);
  bVar1 = ((AnimLib__CAnimClip *)(this->m_Clip))->GetClipFlag(2);
  if ((bVar1) && (bVar1 = (((CInterpolator *)this))->CInterpolator::IsRepeating(), !bVar1)) {
    (((CInterpolator *)this))->CInterpolator::Repeat();
  }
  uVar3 = ((AnimLib__CAnimClip *)(this->m_Clip))->GetJointCount();
  nonWTMJointCount = ((AnimLib__CAnimClip *)(this->m_Clip))->GetNonWTMJointCount();
  if (uVar3 == nonWTMJointCount) {
    (this->m_jointMap).m_jointMap = 0;
    uVar3 = ((AnimLib__CAnimClip *)(this->m_Clip))->GetBoneJointMap();
    (this->m_jointMap).m_jointMap = uVar3;
    (this->m_nextSubAnimation).m_pPointer = nullptr;
  }
  else {
    (this->m_nextSubAnimation).m_pPointer = nullptr;
  }
  return;
}

// 0x2a8970 SubAnimation::AddClip
struct CAdditionalClip *SubAnimation::AddClip(struct AnimLib__CAnimClipIndex *p_clipIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CAnimClip *aClip;
	// struct AnimLib__CAnimClip *clip;
  byte bVar1;
  AnimLib__CAnimClip *clip2;
  CAdditionalClip *pCVar3;
  MAreal blendAlpha;
  
  clip2 = p_clipIndex->GetClip();
  if (this->m_nAdditionalClips < 4) {
    bVar1 = this->m_nAdditionalClips;
    this->m_AdditionalClips[bVar1].m_blendAlpha = 0.0f;
    this->m_AdditionalClips[bVar1].m_previousTimeAlpha = -1.0f;
    blendAlpha = this->m_AdditionalClips[bVar1].m_blendAlpha;
    this->m_AdditionalClips[bVar1].m_op = 2;
    this->m_AdditionalClips[bVar1].m_previousBlendAlpha = blendAlpha;
    this->m_AdditionalClips[bVar1].m_clip = clip2;
    this->m_AdditionalClips[bVar1].m_blendAlphaUpdated = false;
    this->m_AdditionalClips[bVar1].m_timeAlpha = -1.0f;
    this->m_AdditionalClips[bVar1].m_timeAlphaUpdated = false;
    bVar1 = this->m_nAdditionalClips + 1;
    this->m_nAdditionalClips = bVar1;
    pCVar3 = this->m_AdditionalClips + (bVar1 - 1);
  }
  else {
    pCVar3 = nullptr;
  }
  return pCVar3;
}

// 0x2a8a10 SubAnimation::GetAdditionalClipCount
int32 SubAnimation::GetAdditionalClipCount() {
  return (int32)this->m_nAdditionalClips;
}

// 0x2a8a18 SubAnimation::GetAdditionalClip
struct CAdditionalClip *SubAnimation::GetAdditionalClip(int32 index) {
  if (index < (int)(uint)this->m_nAdditionalClips) {
    return this->m_AdditionalClips + index;
  }
  return nullptr;
}

// 0x2a8a48 SubAnimation::GetSubAnimationType
t_SubAnimationType SubAnimation::GetSubAnimationType() {
  return GenericSubAnimationType;
}

// 0x2a8a50 SubAnimation::GetClip
struct AnimLib__CAnimClip *SubAnimation::GetClip() {
  return this->m_Clip;
}

// 0x2a8a58 SubAnimation::GetAnimationState
struct CAutoPtr_CAnimationState_int_ SubAnimation::GetAnimationState() {
  return CAutoPtr_CAnimationState_int_{(decltype(CAutoPtr_CAnimationState_int_::m_pPointer))(&this->m_AnimationState)};
}

// 0x2a8a60 SubAnimation::GetAnimationState
struct CAutoPtr_const_CAnimationState_int_ SubAnimation::GetAnimationState__c() {
  return CAutoPtr_const_CAnimationState_int_{(decltype(CAutoPtr_const_CAnimationState_int_::m_pPointer))(&this->m_AnimationState)};
}

// 0x2a8a70 SubAnimation::SetBlendInTime
void SubAnimation::SetBlendInTime(MAreal bt) {
  (((CAnimationInterpolator *)this))->CAnimationInterpolator::SetBlendInTime(bt);
  return;
}

// 0x2a8a98 SubAnimation::SetBlendOutTime
void SubAnimation::SetBlendOutTime(MAreal bt) {
  (((CAnimationInterpolator *)this))->CAnimationInterpolator::SetBlendOutTime(bt);
  return;
}

// 0x2a8ab8 SubAnimation::SetPreferredSlot
void SubAnimation::SetPreferredSlot(int32 slot) {
  this->m_slotNumber = (int8)slot;
  return;
}

// 0x2a8ac0 SubAnimation::SetNextSubAnimation
void SubAnimation::SetNextSubAnimation(struct CAutoPtr_SubAnimation_int_ nextSubAnimation) {
  (this->m_nextSubAnimation).m_pPointer = nextSubAnimation.m_pPointer;
  return;
}

// 0x2a8ac8 SubAnimation::GetBoneJointMap
struct CBoneJointMap *SubAnimation::GetBoneJointMap() {
  uint32 jointCount;
  uint32 nonWTMJointCount;
  CBoneJointMap *pCVar3;
  
  jointCount = ((AnimLib__CAnimClip *)(this->m_Clip))->GetJointCount();
  nonWTMJointCount = ((AnimLib__CAnimClip *)(this->m_Clip))->GetNonWTMJointCount();
  pCVar3 = nullptr;
  if (jointCount == nonWTMJointCount) {
    pCVar3 = &this->m_jointMap;
  }
  return pCVar3;
}

// 0x2a8b10 SubAnimation::GetNextSubAnimation
struct CAutoPtr_SubAnimation_int_ SubAnimation::GetNextSubAnimation() {
  return CAutoPtr_SubAnimation_int_{(decltype(CAutoPtr_SubAnimation_int_::m_pPointer))((this->m_nextSubAnimation).m_pPointer)};
}

