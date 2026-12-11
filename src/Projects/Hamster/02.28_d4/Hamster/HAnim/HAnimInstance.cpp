// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimInstance.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimInstance.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bdb68 HAnimInstance::GetClip
struct HAnimClip HAnimInstance::GetClip(int iClip) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HAnimClip clip;
	// struct AnimLib__Id id;
	AnimLib__Id id;
	if (iClip == 0) {
		AnimLib__CAnimClip *clipPtr = this->m_piSubAnim.m_pPointer->GetClip();
		id = clipPtr->GetClipId();
	} else {
		CAdditionalClip *additional = this->m_piSubAnim.m_pPointer->GetAdditionalClip(iClip - 1);
		AnimLib__CAnimClip *clipPtr = additional->GetClip();
		id = clipPtr->GetClipId();
	}
	// PS2: the returned HAnimClip is one word (the CAnimClipIndex pointer); build it without running HAnimClip's ctor.
	AnimLib__CAnimClipIndex *entry = ((CAnimIndexManager *)(_7hamster_g_aSingletons[0x19]))->GetClipIndexEntry(id);
	return *reinterpret_cast<HAnimClip *>(&entry);
}

// 0x2bdc20 HAnimInstance::SetNormalisedClipBlends
void HAnimInstance::SetNormalisedClipBlends(MAreal *p_fBlends, int iNumBlends, bool bModifyPlaybackRate, bool splat) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fBlendTotal;
	// int i;
	// MAreal fBlend;
	// int iClip;
	// bool splat;
	// MAreal fDuration;
	// MAreal fSpeedFactor;
	// MAreal multiplier;
  SubAnimation *this_00;
  CAdditionalClip *pCVar1;
  AnimLib__CAnimClip *pCVar3;
  CAutoPtr_CAnimationState_int_ this_01;
  MAreal *pMVar4;
  int iVar5;
  int index;
  int32 index_00;
  float fVar6;
  MAreal duration;
  MAreal duration2;
  float fVar9;
  
  fVar9 = *p_fBlends;
  if (1 < iNumBlends) {
    index_00 = 0;
    index = 0;
    iVar5 = iNumBlends + -1;
    pMVar4 = p_fBlends;
    do {
      pMVar4 = pMVar4 + 1;
      fVar9 = fVar9 + *pMVar4;
      this_00 = (this->m_piSubAnim).m_pPointer;
      if (0.0f < fVar9) {
        fVar6 = *pMVar4 / fVar9;
        pCVar1 = this_00->GetAdditionalClip(index);
        pCVar1->SetBlendAlpha(fVar6, splat);
      }
      else {
        pCVar1 = this_00->GetAdditionalClip(index_00);
        pCVar1->SetBlendAlpha(0.0f, false);
      }
      index_00 = index_00 + 1;
      index = index + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  if (bModifyPlaybackRate) {
    // PS2 inlines HAnimClip's trivial ctor/dtor: keep the temporaries in raw storage so no ctor/dtor call is made.
    alignas(HAnimClip) unsigned char clipBuf[sizeof(HAnimClip)];
    HAnimClip *HVar2 = new (clipBuf) HAnimClip(this->GetClip(0));
    fVar9 = 0.0f;
    iVar5 = 0;
    pCVar3 = ((AnimLib__CAnimClipIndex *)(HVar2->m_piClipIndex))->GetClip();
    duration = pCVar3->GetDuration();
    if (0 < iNumBlends) {
      do {
        HVar2 = new (clipBuf) HAnimClip(this->GetClip(iVar5));
        iVar5 = iVar5 + 1;
        pCVar3 = ((AnimLib__CAnimClipIndex *)(HVar2->m_piClipIndex))->GetClip();
        duration2 = pCVar3->GetDuration();
        fVar6 = *p_fBlends;
        p_fBlends = p_fBlends + 1;
        fVar9 = fVar9 + (duration / duration2) * fVar6;
      } while (iVar5 < iNumBlends);
    }
    this_01 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
    ((CAnimationState *)(this_01.m_pPointer))->SetPlaybackSpeed(fVar9);
  }
  return;
}

// 0x2be5d0 HAnimInstance::HAnimInstance
HAnimInstance::HAnimInstance() {
                    /* end of inlined section */
  (this->m_piSubAnim).m_pPointer = nullptr;
  this->m_ucState = '\0';
}

// 0x2be5e0 HAnimInstance::HAnimInstance
HAnimInstance::HAnimInstance(struct HAnimInstance &other) {
  if (this != (&other)) {
    (this->m_piSubAnim).m_pPointer = (other.m_piSubAnim).m_pPointer;
    this->m_ucState = other.m_ucState;
  }
}

// 0x2be608 HAnimInstance::HAnimInstance
HAnimInstance::HAnimInstance(struct CAutoPtr_SubAnimation_int_ piSubAnim, struct CAutoPtr_HAnimControl_int_ piAnimControl, uint32 ulUID) {
  (this->m_piSubAnim).m_pPointer = piSubAnim.m_pPointer;
  this->m_ucState = '\0';
}

// 0x2be618 HAnimInstance::~HAnimInstance
HAnimInstance::~HAnimInstance() {
  if ((this->m_piSubAnim).m_pPointer != nullptr) {
    (this->m_piSubAnim).m_pPointer = nullptr;
  }
  return;
}

// 0x2be660 HAnimInstance::AddClip
int HAnimInstance::AddClip(struct HAnimClip clip) {
	// locals in the PS2 build (incl. inlined callees):
	// int iClipCount;
  int32 iClipCount;
  
  iClipCount = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAdditionalClipCount();
  ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->AddClip(clip.m_piClipIndex);
  return iClipCount + 1;
}

// 0x2be6a8 HAnimInstance::GetClipTime
MAreal HAnimInstance::GetClipTime(int iClip) {
  CAutoPtr_CAnimationState_int_ this_00;
  CAdditionalClip *this_01;
  MAreal MVar1;
  
  if (iClip < 1) {
    this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
    MVar1 = ((CAnimationState *)(this_00.m_pPointer))->GetTimeAlpha();
  }
  else {
    this_01 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAdditionalClip(iClip + -1);
    MVar1 = this_01->GetTimeAlpha();
  }
  return MVar1;
}

// 0x2be6f0 HAnimInstance::SetInputDrivenClipTime
void HAnimInstance::SetInputDrivenClipTime(MAreal newAlpha, int iClip, bool splat) {
  CAdditionalClip *this_00;
  CAutoPtr_CAnimationState_int_ this_01;
  
  if (iClip < 1) {
    this_01 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
    ((CAnimationState *)(this_01.m_pPointer))->SetTimeAlpha(newAlpha, splat);
  }
  else {
    this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAdditionalClip(iClip + -1);
    this_00->SetTimeAlpha(newAlpha, splat);
  }
  return;
}

// 0x2be760 HAnimInstance::SetClipTime
void HAnimInstance::SetClipTime(MAreal newAlpha) {
  CAutoPtr_CAnimationState_int_ CVar1;
  
  CVar1 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(CVar1.m_pPointer))->MakeThisAnimationInputDriven();
  CVar1 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(CVar1.m_pPointer))->SetTimeAlpha(newAlpha, false);
  CVar1 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(CVar1.m_pPointer))->MakeThisAnimationTimeDriven();
  return;
}

// 0x2be7c8 HAnimInstance::GetClipBlend
MAreal HAnimInstance::GetClipBlend(int iClip) {
  CAutoPtr_CAnimationState_int_ this_00;
  CAdditionalClip *this_01;
  MAreal MVar1;
  
  if (iClip < 1) {
    this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
    MVar1 = ((CAnimationState *)(this_00.m_pPointer))->GetBlendAlpha();
  }
  else {
    this_01 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAdditionalClip(iClip + -1);
    MVar1 = this_01->GetBlendAlpha();
  }
  return MVar1;
}

// 0x2be810 HAnimInstance::IsUnstarted
bool HAnimInstance::IsUnstarted() {
  return this->m_ucState == '\0';
}

// 0x2be820 HAnimInstance::IsPlaying
bool HAnimInstance::IsPlaying() {
  bool isPlaying;
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  isPlaying = ((CAnimationState *)(this_00.m_pPointer))->IsPlaying();
  return isPlaying;
}

// 0x2be848 HAnimInstance::IsFinished
bool HAnimInstance::IsFinished() {
  bool isEnded;
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  isEnded = ((CAnimationState *)(this_00.m_pPointer))->IsEnded();
  return isEnded;
}

// 0x2be870 HAnimInstance::SetPlaybackSpeed
void HAnimInstance::SetPlaybackSpeed(MAreal multiplier) {
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(this_00.m_pPointer))->SetPlaybackSpeed(multiplier);
  return;
}

// 0x2be8a8 HAnimInstance::GetPlaybackSpeed
MAreal HAnimInstance::GetPlaybackSpeed() {
  CAutoPtr_CAnimationState_int_ this_00;
  MAreal playbackSpeed;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  playbackSpeed = ((CAnimationState *)(this_00.m_pPointer))->GetPlaybackSpeed();
  return playbackSpeed;
}

// 0x2be8d8 HAnimInstance::DisableTimerUpdates
void HAnimInstance::DisableTimerUpdates() {
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(this_00.m_pPointer))->MakeThisAnimationInputDriven();
  return;
}

// 0x2be900 HAnimInstance::EnableTimerUpdates
void HAnimInstance::EnableTimerUpdates() {
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(this_00.m_pPointer))->MakeThisAnimationTimeDriven();
  return;
}

// 0x2be930 HAnimInstance::IsPlayingForwards
bool HAnimInstance::IsPlayingForwards() {
  bool isPlayingBackward;
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  isPlayingBackward = ((CAnimationState *)(this_00.m_pPointer))->IsPlayingBackward();
  return !isPlayingBackward;
}

// 0x2be960 HAnimInstance::PlayBackwards
void HAnimInstance::PlayBackwards() {
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(this_00.m_pPointer))->PlayBackwards();
  return;
}

// 0x2be988 HAnimInstance::PlayForwards
void HAnimInstance::PlayForwards() {
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(this_00.m_pPointer))->PlayForwards();
  return;
}

// 0x2be9b0 HAnimInstance::ForceBlendOut
void HAnimInstance::ForceBlendOut(float fDuration) {
  CAutoPtr_CAnimationState_int_ CVar1;
  
  if (fDuration < 0.033333335f) {
    fDuration = 0.033333335f;
  }
  CVar1 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(CVar1.m_pPointer))->SetBlendOutTime(fDuration);
  CVar1 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(CVar1.m_pPointer))->StartBlendingOut();
  return;
}

// 0x2bea18 HAnimInstance::SetBlendIn
void HAnimInstance::SetBlendIn(float fDuration) {
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(this_00.m_pPointer))->SetBlendInTime(fDuration);
  return;
}

// 0x2bea60 HAnimInstance::SetStopFlag
void HAnimInstance::SetStopFlag() {
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  ((CAnimationState *)(this_00.m_pPointer))->StopAnimation();
  return;
}

// 0x2bea88 HAnimInstance::IsInputDriven
bool HAnimInstance::IsInputDriven() {
  bool isInputDriven;
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  isInputDriven = ((CAnimationState *)(this_00.m_pPointer))->IsInputDriven();
  return isInputDriven;
}

// 0x2beab0 HAnimInstance::IsTimeDriven
bool HAnimInstance::IsTimeDriven() {
  bool isInputDriven;
  CAutoPtr_CAnimationState_int_ this_00;
  
  this_00 = ((SubAnimation *)((this->m_piSubAnim).m_pPointer))->GetAnimationState();
  isInputDriven = ((CAnimationState *)(this_00.m_pPointer))->IsInputDriven();
  return !isInputDriven;
}

// 0x2beae8 HAnimInstance::operator=
struct HAnimInstance &HAnimInstance::operator=(struct HAnimInstance &other) {
	auto *other__p = &other;
  if (other__p != this) {
    (this->m_piSubAnim).m_pPointer = (other__p->m_piSubAnim).m_pPointer;
    this->m_ucState = other__p->m_ucState;
  }
  return *(this);
}

// 0x2beb08 __eq__13HAnimInstancePOQ213HAnimInstance8NullType_i
bool HAnimInstance::__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i() {
  return (this->m_piSubAnim).m_pPointer == nullptr;
}

// 0x2beb18 __ne__13HAnimInstancePOQ213HAnimInstance8NullType_i
bool HAnimInstance::__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i() {
  return (this->m_piSubAnim).m_pPointer != nullptr;
}

// 0x2beb28 __as__13HAnimInstancePOQ213HAnimInstance8NullType_i
struct HAnimInstance &HAnimInstance::__as__13HAnimInstancePOQ213HAnimInstance8NullType_i() {
  (this->m_piSubAnim).m_pPointer = (SubAnimation *)0x0;
  return *(this);
}

