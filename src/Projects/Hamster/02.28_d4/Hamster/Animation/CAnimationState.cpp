// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CAnimationState.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CAnimationState.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a6848 CAnimationState::GetInterpolatedTimeAlpha
MAreal CAnimationState::GetInterpolatedTimeAlpha(MAreal stepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// MAreal virtualAlpha;
	// MAreal virtualPreviousAlpha;
  float fVar1;
  bool bVar2;
  MAreal MVar3;
  float fVar4;
  
                    /* end of inlined section */
  bVar2 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsInInputDrivenMode();
  if ((((bVar2) || (bVar2 = (((CInterpolator *)this))->CInterpolator::IsRepeating(), !bVar2)) || ((bVar2 = (((CInterpolator *)this))->CInterpolator::IsPlayingForward(), bVar2 && (MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha(), this->m_PreviousTimeAlpha <= MVar3)))) || ((bVar2 = (((CInterpolator *)this))->CInterpolator::IsPlayingForward(), !bVar2 && (MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha(), MVar3 <= this->m_PreviousTimeAlpha)))) {
    MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
    MVar3 = this->m_PreviousTimeAlpha + (MVar3 - this->m_PreviousTimeAlpha) * stepFraction;
  }
  else {
    bVar2 = (((CInterpolator *)this))->CInterpolator::IsPlayingForward();
    if (bVar2) {
      MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
      MVar3 = this->m_PreviousTimeAlpha + ((MVar3 + 1.0f) - this->m_PreviousTimeAlpha) * stepFraction
      ;
      if (1.0f <= MVar3) {
        MVar3 = MVar3 - 1.0f;
      }
    }
    else {
      fVar1 = 1.0f;
      fVar4 = this->m_PreviousTimeAlpha + 1.0f;
      MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
      MVar3 = fVar4 + (MVar3 - fVar4) * stepFraction;
      if (fVar1 <= MVar3) {
        MVar3 = MVar3 - fVar1;
      }
    }
  }
  return MVar3;
}

// 0x2a8148 CAnimationState::SkipBlendIn
void CAnimationState::SkipBlendIn() {
  this->m_PreviousBlendAlpha = 1.0f;
  ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->SkipBlendIn();
  return;
}

// 0x2a8170 CAnimationState::GetTimeAlpha
MAreal CAnimationState::GetTimeAlpha() {
  MAreal alpha;
  
  alpha = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
  return alpha;
}

// 0x2a8190 CAnimationState::GetPreviousTimeAlpha
MAreal CAnimationState::GetPreviousTimeAlpha() {
  return this->m_PreviousTimeAlpha;
}

// 0x2a8198 CAnimationState::GetBlendAlpha
MAreal CAnimationState::GetBlendAlpha() {
  MAreal blendAlpha;
  
  blendAlpha = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetBlendAlpha();
  return blendAlpha;
}

// 0x2a81b8 CAnimationState::GetPreviousBlendAlpha
MAreal CAnimationState::GetPreviousBlendAlpha() {
  return this->m_PreviousBlendAlpha;
}

// 0x2a81c0 CAnimationState::GetInterpolatedBlendAlpha
MAreal CAnimationState::GetInterpolatedBlendAlpha(MAreal stepFraction) {
  MAreal blendAlpha;
  
  blendAlpha = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetBlendAlpha();
  return this->m_PreviousBlendAlpha + (blendAlpha - this->m_PreviousBlendAlpha) * stepFraction;
}

// 0x2a8200 CAnimationState::SetTimeAlpha
void CAnimationState::SetTimeAlpha(MAreal newAlpha, bool splat) {
  MAreal alpha;
  
  this->m_timeAlphaUpdated = true;
  if (!splat) {
    alpha = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
    this->m_PreviousTimeAlpha = alpha;
  }
  ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->SetAlpha(newAlpha);
  if (splat) {
    this->m_PreviousTimeAlpha = newAlpha;
  }
  return;
}

// 0x2a8270 CAnimationState::IsPlaying
bool CAnimationState::IsPlaying() {
  bool isEnded;
  
  isEnded = this->IsEnded();
  return !isEnded;
}

// 0x2a8298 CAnimationState::IsEnded
bool CAnimationState::IsEnded() {
	// locals in the PS2 build (incl. inlined callees):
	// bool result;
  bool bVar1;
  bool bVar2;
  MAreal MVar3;
  
  bVar1 = (((CInterpolator *)this))->CInterpolator::IsRepeating();
  if (bVar1) {
    bVar1 = false;
    goto LAB_002a8344;
  }
  MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
  if ((MVar3 < 0.99999f) || (bVar1 = this->IsPlayingBackward(), bVar1)) {
    MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
    bVar1 = false;
    if (1e-05f < MVar3) goto LAB_002a8344;
    bVar2 = this->IsPlayingBackward();
    bVar1 = false;
    if (!bVar2) goto LAB_002a8344;
  }
  bVar1 = true;
LAB_002a8344:
  bVar2 = false;
  if (bVar1) {
    MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetBlendOutTime();
    if (1e-05f < MVar3) {
      MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetBlendOutTime();
      bVar2 = false;
      if (1e-05f < MVar3) {
        MVar3 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetBlendAlpha();
        bVar2 = false;
        if (MVar3 <= 1e-05f) {
          bVar2 = true;
        }
      }
    }
    else {
      bVar2 = true;
    }
  }
  bVar1 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsInInputDrivenMode();
  if (bVar1) {
    bVar2 = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsAnimationStopped();
  }
  return bVar2;
}

// 0x2a83f0 CAnimationState::IsPlayingBackward
bool CAnimationState::IsPlayingBackward() {
  bool isPlayingForward;
  
  isPlayingForward = (((CInterpolator *)this))->CInterpolator::IsPlayingForward();
  return !isPlayingForward;
}

// 0x2a8420 CAnimationState::IsInputDriven
bool CAnimationState::IsInputDriven() {
  bool isInInputDrivenMode;
  
  isInInputDrivenMode = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsInInputDrivenMode();
  return isInInputDrivenMode;
}

// 0x2a8440 CAnimationState::SingleShotThisAnimation
void CAnimationState::SingleShotThisAnimation() {
  bool isRepeating;
  
  isRepeating = (((CInterpolator *)this))->CInterpolator::IsRepeating();
  if (isRepeating) {
    (((CInterpolator *)this))->CInterpolator::StopRepeating();
  }
  return;
}

// 0x2a8480 CAnimationState::SetBlendInTime
void CAnimationState::SetBlendInTime(MAreal BlendInTime) {
  ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->SetBlendInTime(BlendInTime);
  return;
}

// 0x2a84a8 CAnimationState::SetBlendOutTime
void CAnimationState::SetBlendOutTime(MAreal BlendOutTime) {
  ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->SetBlendOutTime(BlendOutTime);
  return;
}

// 0x2a84c8 CAnimationState::GetBlendOutTime
MAreal CAnimationState::GetBlendOutTime() {
  MAreal blendOutTime;
  
  blendOutTime = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetBlendOutTime();
  return blendOutTime;
}

// 0x2a84e8 CAnimationState::PlayBackwards
void CAnimationState::PlayBackwards() {
  bool isPlayingForward;
  float fVar2;
  
  isPlayingForward = (((CInterpolator *)this))->CInterpolator::IsPlayingForward();
  if (isPlayingForward) {
    (((CInterpolator *)this))->CInterpolator::RunBackwards();
    fVar2 = this->m_PreviousTimeAlpha;
  }
  else {
    fVar2 = this->m_PreviousTimeAlpha;
  }
  if ((fVar2 == 0.0f) || (fVar2 == 1.0f)) {
    this->m_PreviousTimeAlpha = 1.0f - fVar2;
  }
  return;
}

// 0x2a8568 CAnimationState::PlayForwards
void CAnimationState::PlayForwards() {
  bool isPlayingForward;
  
  isPlayingForward = (((CInterpolator *)this))->CInterpolator::IsPlayingForward();
  if (!isPlayingForward) {
    (((CInterpolator *)this))->CInterpolator::RunForwards();
  }
  return;
}

// 0x2a85a0 CAnimationState::MakeThisAnimationInputDriven
void CAnimationState::MakeThisAnimationInputDriven() {
  bool isInInputDrivenMode;
  MAreal alpha;
  
  isInInputDrivenMode = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsInInputDrivenMode();
  if (!isInInputDrivenMode) {
    alpha = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
    this->m_PreviousTimeAlpha = alpha;
    this->m_timeAlphaUpdated = true;
    ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->SwitchToInputDrivenMode();
  }
  return;
}

// 0x2a85e8 CAnimationState::MakeThisAnimationTimeDriven
void CAnimationState::MakeThisAnimationTimeDriven() {
  bool isInInputDrivenMode;
  MAreal alpha;
  
  isInInputDrivenMode = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsInInputDrivenMode();
  if (isInInputDrivenMode) {
    alpha = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->GetAlpha();
    this->m_PreviousTimeAlpha = alpha;
    this->m_timeAlphaUpdated = true;
    ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->SwitchToTimeDrivenMode();
  }
  return;
}

// 0x2a8648 CAnimationState::SetPlaybackSpeed
void CAnimationState::SetPlaybackSpeed(MAreal multiplier) {
  this->m_PlaybackSpeed = multiplier;
  return;
}

// 0x2a8650 CAnimationState::GetPlaybackSpeed
MAreal CAnimationState::GetPlaybackSpeed() {
  return this->m_PlaybackSpeed;
}

// 0x2a8658 CAnimationState::StopAnimation
void CAnimationState::StopAnimation() {
  ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->StopAnimation();
  return;
}

// 0x2a8678 CAnimationState::IsAnimationStopped
bool CAnimationState::IsAnimationStopped() {
  bool isAnimationStopped;
  
  isAnimationStopped = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsAnimationStopped();
  return isAnimationStopped;
}

// 0x2a8698 CAnimationState::StartBlendingOut
void CAnimationState::StartBlendingOut() {
  ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->StartBlendingOut();
  return;
}

// 0x2a86b8 CAnimationState::IsBlendingOut
bool CAnimationState::IsBlendingOut() {
  bool isBlendingOut;
  
  isBlendingOut = ((CAnimationInterpolator *)(&this->m_AnimationInterpolator))->IsBlendingOut();
  return isBlendingOut;
}

