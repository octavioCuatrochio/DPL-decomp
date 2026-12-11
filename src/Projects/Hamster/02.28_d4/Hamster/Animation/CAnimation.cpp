// STATUS: PORTED untested: 0x2a5b28(CalculateJointState: PS2 crashes on every random input; hand-reviewed twice vs asm); tester gap: GetSubAnimation 0x2a5468, FindSlot 0x2a5588, Add 0x2a74c8, GetJointMatrix 0x2a7580, GetJointState 0x2a75b8 fail only on garbage slot/joint indices (PS2 reads or computes an out-of-bounds 32-bit address that the port cannot map); all valid-index trials match
// note (retest 2026-12-11, ticked per policy): Release/~CAnimation port crash = garbage trials (random m_nAdditionalClips > 4 overruns the clip array in SHamsterDelete, PC layout differs; chain aliasing reads deleted objects); Release matches the asm
// bucket: broken   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CAnimation.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CAnimation.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x2a5468 CAnimation::GetSubAnimation
struct CAutoPtr_SubAnimation_int_ CAnimation::GetSubAnimation(uint32 iSubAnimation, bool findFirstVisible) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_SubAnimation_int_ result;
	// bool found;
  bool bVar1;
  bool bVar2;
  float fVar3;
  CAutoPtr_CAnimationState_int_ CVar4;
  CAutoPtr_SubAnimation_int_ this_00;
  CAutoPtr_SubAnimation_int_ CVar5;
  MAreal MVar6;
  
                    /* end of inlined section */
  bVar2 = false;
  fVar3 = 0.02f;
  this_00.m_pPointer = (this->m_subAnimations).elems[(int32_t)iSubAnimation].m_pPointer; // PS2: 32-bit wrapping address maths
  while( true ) {
    bVar1 = false;
    if (this_00.m_pPointer != (SubAnimation *)0x0) {
      CVar5 = ((SubAnimation *)(this_00.m_pPointer))->SubAnimation::GetNextSubAnimation();
      if (CVar5.m_pPointer != (SubAnimation *)0x0) {
        bVar1 = !bVar2;
      }
    }
    if (!bVar1) break;
    if (findFirstVisible) {
      CVar4 = ((SubAnimation *)(this_00.m_pPointer))->SubAnimation::GetAnimationState();
      MVar6 = ((CAnimationState *)(CVar4.m_pPointer))->CAnimationState::GetBlendAlpha();
      if ((fVar3 < MVar6) && (CVar5 = ((SubAnimation *)(this_00.m_pPointer))->SubAnimation::GetNextSubAnimation(), CVar5.m_pPointer != (SubAnimation *)0x0)) {
        CVar5 = ((SubAnimation *)(this_00.m_pPointer))->SubAnimation::GetNextSubAnimation();
        CVar4 = ((SubAnimation *)(CVar5.m_pPointer))->SubAnimation::GetAnimationState();
        MVar6 = ((CAnimationState *)(CVar4.m_pPointer))->CAnimationState::GetBlendAlpha();
        if (MVar6 < 0.98f) {
          bVar2 = true;
        }
      }
    }
    else {
      this_00 = ((SubAnimation *)(this_00.m_pPointer))->SubAnimation::GetNextSubAnimation();
    }
  }
  return CAutoPtr_SubAnimation_int_{(decltype(CAutoPtr_SubAnimation_int_::m_pPointer))(this_00.m_pPointer)};
}

// 0x2a5588 CAnimation::FindSlot
uint32 CAnimation::FindSlot(struct CAutoPtr_const_SubAnimation_int_ addedAnimation, int32 iPreferredSlot) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 slot;
	// struct CAutoPtr_SubAnimation_int_ *iSubAnimation;
	uint32 slot = 0xfffe;
	if (iPreferredSlot >= 0) {
		CAutoPtr_SubAnimation_int_ *preferred = this->m_subAnimations.elems + iPreferredSlot;
		if (preferred->m_pPointer == nullptr) {
			slot = (uint32)iPreferredSlot;
		} else {
			t_SubAnimationType existingType = preferred->m_pPointer->GetSubAnimationType();
			t_SubAnimationType addedType = addedAnimation.m_pPointer->GetSubAnimationType();
			if (((uint32)existingType ^ (uint32)addedType) == 0) {
				slot = (uint32)iPreferredSlot;
			}
		}
	}
	if (slot == 0xfffe) {
		CAutoPtr_SubAnimation_int_ *begin = this->m_subAnimations.elems;
		CAutoPtr_SubAnimation_int_ *end = begin + 4;
		if (begin != end) {
			CAutoPtr_SubAnimation_int_ *it = begin;
			if (it->m_pPointer != nullptr) {
				// first empty slot after index 0
				++it;
				while (it != end && it->m_pPointer != nullptr) {
					++it;
				}
			}
			if (it != end) {
				slot = (uint32)(it - begin);
			}
		}
	}
	return slot;
}

// 0x2a5678 CAnimation::HasBlendedOut
bool CAnimation::HasBlendedOut(struct CAutoPtr_const_SubAnimation_int_ subAnimationToCheck) {
	// locals in the PS2 build (incl. inlined callees):
	// bool isLast;
	// bool isBlendingOut;
	CAutoPtr_SubAnimation_int_ next = subAnimationToCheck.m_pPointer->GetNextSubAnimation();
	bool isLast = (next.m_pPointer == nullptr);
	bool isBlendingOut = subAnimationToCheck.m_pPointer->GetAnimationState__c().m_pPointer->IsBlendingOut();
	bool blendOutLongEnough = (vu0_from_bits(0x3d088889u) <= subAnimationToCheck.m_pPointer->GetAnimationState__c().m_pPointer->GetBlendOutTime());
	bool alphaLow = (subAnimationToCheck.m_pPointer->GetAnimationState__c().m_pPointer->GetBlendAlpha() <= vu0_from_bits(0x3ca3d70au));
	if (isLast && alphaLow) {
		return true;
	}
	if (isBlendingOut && alphaLow && blendOutLongEnough) {
		return true;
	}
	return false;
}

// 0x2a5768 CAnimation::UpdateSubAnimationTime
struct CAutoPtr_SubAnimation_int_ CAnimation::UpdateSubAnimationTime(struct CAutoPtr_SubAnimation_int_ sub_animation_to_update) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CAnimationState_int_ animstate;
  bool bVar1;
  CAutoPtr_CAnimationState_int_ animstate;
  AnimLib__CAnimClip *this_01;
  uint32 uVar2;
  CAutoPtr_SubAnimation_int_ CVar3;
  MAreal fTimeStart;
  float fTimeEnd;
  
  ((SubAnimation *)(sub_animation_to_update.m_pPointer))->SubAnimation::UpdateTimeState(this->m_StepTime);
  animstate = ((SubAnimation *)(sub_animation_to_update.m_pPointer))->SubAnimation::GetAnimationState();
  bVar1 = ((CAnimationState *)(animstate.m_pPointer))->CAnimationState::IsPlayingBackward();
  if (bVar1) {
    this_01 = ((SubAnimation *)(sub_animation_to_update.m_pPointer))->SubAnimation::GetClip();
    fTimeStart = ((CAnimationState *)(animstate.m_pPointer))->CAnimationState::GetTimeAlpha();
    fTimeEnd = ((CAnimationState *)(animstate.m_pPointer))->CAnimationState::GetPreviousTimeAlpha();
  }
  else {
    this_01 = ((SubAnimation *)(sub_animation_to_update.m_pPointer))->SubAnimation::GetClip();
    fTimeStart = ((CAnimationState *)(animstate.m_pPointer))->CAnimationState::GetPreviousTimeAlpha();
    fTimeEnd = ((CAnimationState *)(animstate.m_pPointer))->CAnimationState::GetTimeAlpha();
  }
  uVar2 = ((AnimLib__CAnimClip *)(this_01))->AnimLib__CAnimClip::GetEventsBetween(fTimeStart, fTimeEnd);
  this->m_uiEventBitCode = this->m_uiEventBitCode | uVar2;
  CVar3 = ((SubAnimation *)(sub_animation_to_update.m_pPointer))->SubAnimation::GetNextSubAnimation();
  return CAutoPtr_SubAnimation_int_{(decltype(CAutoPtr_SubAnimation_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x2a5840 CAnimation::UpdateTimeState
void CAnimation::UpdateTimeState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_SubAnimation_int_ *iSubAnimation;
	// struct CAutoPtr_SubAnimation_int_ sub_animation_to_update;
	// struct CAutoPtr_SubAnimation_int_ previous_sub_animation;
	// struct CAutoPtr_SubAnimation_int_ last_invisible_animation;
	// struct CAutoPtr_SubAnimation_int_ next_sub_animation_to_update;
	// struct SubAnimation *p;
	// struct SubAnimation *from;
	// bool isLast;
	// uint32 iSlot;
	// struct CAutoPtr_SubAnimation_int_ sub_animation_to_clear;
	// size_t i;
	this->m_uiEventBitCode = 0;
	CAutoPtr_SubAnimation_int_ *begin = this->m_subAnimations.elems;
	CAutoPtr_SubAnimation_int_ *end = begin + 4;
	for (CAutoPtr_SubAnimation_int_ *it = begin; it != end; ++it) {
		CAutoPtr_SubAnimation_int_ sub;
		sub.m_pPointer = it->m_pPointer;
		if (sub.m_pPointer == nullptr) {
			continue;
		}
		// update the time state of the whole chain
		do {
			sub = this->UpdateSubAnimationTime(sub);
		} while (sub.m_pPointer != nullptr);
		sub.m_pPointer = it->m_pPointer;
		SubAnimation *previous = nullptr;
		int slot = (int)(it - begin);
		if (sub.m_pPointer != nullptr) {
			do {
				if (previous != nullptr && slot > 0) {
					if (previous->GetAnimationState().m_pPointer->IsAnimationStopped()) {
						bool startBlendOut = false;
						if (sub.m_pPointer->GetAnimationState().m_pPointer->IsBlendingOut()) {
							startBlendOut = !previous->GetAnimationState().m_pPointer->IsBlendingOut();
						}
						if (startBlendOut) {
							previous->SetBlendOutTime(vu0_from_bits(0x3d888889u));
							previous->GetAnimationState().m_pPointer->StartBlendingOut();
						}
					}
				}
				CAutoPtr_const_SubAnimation_int_ toCheck;
				toCheck.m_pPointer = sub.m_pPointer;
				if (this->HasBlendedOut(toCheck)) {
					CAutoPtr_SubAnimation_int_ next = sub.m_pPointer->GetNextSubAnimation();
					if (previous != nullptr) {
						previous->SetNextSubAnimation(next);
					} else {
						this->m_subAnimations.elems[slot].m_pPointer = next.m_pPointer;
					}
					RemoveSubAnimation(sub);
					sub = next;
				} else {
					previous = sub.m_pPointer;
					sub = previous->GetNextSubAnimation();
				}
			} while (sub.m_pPointer != nullptr);
		}
		sub.m_pPointer = it->m_pPointer;
		SubAnimation *lastInvisible = nullptr;
		if (sub.m_pPointer != nullptr) {
			do {
				SubAnimation *current = sub.m_pPointer;
				CAutoPtr_SubAnimation_int_ next = current->GetNextSubAnimation();
				bool isLast = (next.m_pPointer == nullptr);
				bool hidden = false;
				if (!isLast) {
					CAutoPtr_SubAnimation_int_ nextAnim = current->GetNextSubAnimation();
					if (vu0_from_bits(0x3f7ae148u) <= nextAnim.m_pPointer->GetAnimationState().m_pPointer->GetBlendAlpha()) {
						CAutoPtr_SubAnimation_int_ nextAnim2 = current->GetNextSubAnimation();
						if (vu0_from_bits(0x3f7ae148u) <= nextAnim2.m_pPointer->GetAnimationState().m_pPointer->GetPreviousBlendAlpha()) {
							hidden = true;
						}
					}
				}
				if (hidden) {
					lastInvisible = current;
				}
				sub = current->GetNextSubAnimation();
			} while (sub.m_pPointer != nullptr);
		}
		if (lastInvisible != nullptr) {
			CAutoPtr_SubAnimation_int_ keep = lastInvisible->GetNextSubAnimation();
			CAutoPtr_SubAnimation_int_ head;
			head.m_pPointer = this->m_subAnimations.elems[slot].m_pPointer;
			if (keep.m_pPointer != head.m_pPointer) {
				do {
					CAutoPtr_SubAnimation_int_ headNext = head.m_pPointer->GetNextSubAnimation();
					this->m_subAnimations.elems[slot].m_pPointer = headNext.m_pPointer;
					CAutoPtr_SubAnimation_int_ none;
					none.m_pPointer = nullptr;
					head.m_pPointer->SetNextSubAnimation(none);
					RemoveSubAnimation(head);
					head.m_pPointer = this->m_subAnimations.elems[slot].m_pPointer;
				} while (keep.m_pPointer != head.m_pPointer);
			}
		}
	}
}

// 0x2a5b28 CAnimation::CalculateJointState
void CAnimation::CalculateJointState(MAreal step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// struct CAutoPtr_SubAnimation_int_ *iSubAnimation;
	// struct CMatrixPalette slotMatrixPalette;
	// struct CAutoPtr_SubAnimation_int_ firstActiveSubAnimation;
	// MAreal slot_blend;
	// float a_fBlendFactors[22];
	AnimLib__CJointState *states = (AnimLib__CJointState *)_10CAnimation_m_MatrixPalette.m_pMatrixPalette;
	_10CAnimation_m_MatrixPalette.Clear();
	for (uint32 i = 0; i < 0x16; ++i) {
		float *joint = (float *)(states + i);
		joint[0] = _14CMatrixPalette_m_magic_unused_value;
		joint[4] = _14CMatrixPalette_m_magic_unused_value;
	}
	CAutoPtr_SubAnimation_int_ *begin = this->m_subAnimations.elems;
	CAutoPtr_SubAnimation_int_ *end = begin + 4;
	if (begin == end) {
		return;
	}
	CAutoPtr_SubAnimation_int_ *it = begin;
	do {
		CAutoPtr_SubAnimation_int_ *next = it + 1;
		CMatrixPalette slotMatrixPalette;
		slotMatrixPalette = _10CAnimation_m_MatrixPalette;
		SubAnimation *cur = it->m_pPointer;
		MAreal slot_blend = this->GetSlotBlendValue((uint32)(it - begin), step_fraction);
		float a_fBlendFactors[22];
		for (int i = 0; i < 22; ++i) {
			a_fBlendFactors[i] = 1.0f;
		}
		if (cur != nullptr && vu0_from_bits(0x3ca3d70au) < slot_blend) {
			do {
				bool visible = false;
				if (vu0_from_bits(0x3ca3d70au) <= cur->GetAnimationState().m_pPointer->GetInterpolatedBlendAlpha(step_fraction)) {
					visible = true;
				} else {
					CAutoPtr_SubAnimation_int_ following = cur->GetNextSubAnimation();
					if (following.m_pPointer != nullptr) {
						CAutoPtr_SubAnimation_int_ following2 = cur->GetNextSubAnimation();
						if (following2.m_pPointer->GetAnimationState().m_pPointer->GetInterpolatedBlendAlpha(step_fraction) <= vu0_from_bits(0x3f7ae148u)) {
							visible = true;
						}
					}
				}
				if (visible) {
					cur->CalculateJointState((AnimLib__CJointState *)slotMatrixPalette.m_pMatrixPalette, step_fraction, a_fBlendFactors);
				}
				CAutoPtr_SubAnimation_int_ following3 = cur->GetNextSubAnimation();
				cur = following3.m_pPointer;
				if (cur == nullptr) {
					break;
				}
			} while (vu0_from_bits(0x3ca3d70au) < slot_blend);
		}
		if (it->m_pPointer == nullptr || it == begin) {
			_10CAnimation_m_MatrixPalette = slotMatrixPalette;
		} else {
			_10CAnimation_m_MatrixPalette.blend(slotMatrixPalette, slot_blend, a_fBlendFactors);
		}
		it = next;
	} while (it != end);
}

// 0x2a5db0 CAnimation::Release
void CAnimation::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_SubAnimation_int_ *sub_animation;
	// struct CAutoPtr_SubAnimation_int_ subAnimationList;
	// struct CAutoPtr_SubAnimation_int_ &subAnimation;
	// struct CAutoPtr_SubAnimation_int_ nextSubAnimation;
  CAutoPtr_SubAnimation_int_ CVar1;
  SubAnimation *this_00;
  CAnimation *subAnimation;
  CAnimation *pCVar2;
  CAutoPtr_SubAnimation_int_ subAnimationList;
  
                    /* inlined from Z:/SDK/boost/boost/array.hpp */
                    /* end of inlined section */
  if (this != (CAnimation *)&this->m_slot_blend_values) {
    this_00 = (this->m_subAnimations).elems[0].m_pPointer;
    subAnimation = this;
    while( true ) {
      pCVar2 = (CAnimation *)((subAnimation->m_subAnimations).elems + 1);
      if (this_00 != (SubAnimation *)0x0) {
        subAnimationList = ((SubAnimation *)(this_00))->SubAnimation::GetNextSubAnimation();
        RemoveSubAnimation(*((CAutoPtr_SubAnimation_int_ *)subAnimation));
        (subAnimation->m_subAnimations).elems[0].m_pPointer = (SubAnimation *)0x0;
                    /* inlined from
                       z:/Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Hacky_Release_Policy_Remover.h
                        */
                    /* end of inlined section */
        while (subAnimationList.m_pPointer != (SubAnimation *)0x0) {
          CVar1 = ((SubAnimation *)(subAnimationList.m_pPointer))->SubAnimation::GetNextSubAnimation();
          RemoveSubAnimation(subAnimationList);
          (subAnimation->m_subAnimations).elems[0].m_pPointer = (SubAnimation *)0x0;
          subAnimationList = CVar1;
        }
      }
      if (pCVar2 == (CAnimation *)&this->m_slot_blend_values) break;
      this_00 = (pCVar2->m_subAnimations).elems[0].m_pPointer;
      subAnimation = pCVar2;
    }
  }
  return;
}

// 0x2a73e0 CAnimation::CAnimation
CAnimation::CAnimation() {
	// PS2: the vtable pointer store (CAnimation_virtual_table) has no PC equivalent.
	for (int i = 0; i < 4; ++i) {
		this->m_subAnimations.elems[i].m_pPointer = nullptr;
	}
}

// 0x2a7440 CAnimation::Initialise
bool CAnimation::Initialise(struct CAutoPtr_SubAnimation_int_ baseAnimation, MAreal stepTime) {
	for (int i = 0; i < 4; ++i) {
		this->m_subAnimations.elems[i].m_pPointer = nullptr;
		this->m_slot_blend_values.elems[i] = 1.0f;
		this->m_slot_blend_values_last.elems[i] = 1.0f;
	}
	baseAnimation.m_pPointer->GetAnimationState().m_pPointer->SkipBlendIn();
	this->m_subAnimations.elems[0].m_pPointer = baseAnimation.m_pPointer;
	this->m_StepTime = stepTime;
	this->m_uiEventBitCode = 0;
	return true;
}

// 0x2a74c8 CAnimation::Add
uint32 CAnimation::Add(struct CAutoPtr_SubAnimation_int_ addedAnimation, int32 iPreferredSlot) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 slot;
	// struct CAutoPtr_SubAnimation_int_ *iSubAnimation;
	// uint32 subAnimationIndex;
	// struct CAutoPtr_SubAnimation_int_ previousAnimation;
  uint32 iSubAnimation;
  CAutoPtr_SubAnimation_int_ *pCVar1;
  CAutoPtr_SubAnimation_int_ previousAnimation;
  CAutoPtr_CAnimationState_int_ this_01;
  
  iSubAnimation =
       this->FindSlot(CAutoPtr_const_SubAnimation_int_{(decltype(CAutoPtr_const_SubAnimation_int_::m_pPointer))(addedAnimation.m_pPointer)}, iPreferredSlot);
  if (iSubAnimation == 0xfffe) {
    iSubAnimation = 0;
  }
  else {
    pCVar1 = (this->m_subAnimations).elems + iSubAnimation;
    if (pCVar1->m_pPointer != (SubAnimation *)0x0) {
      previousAnimation = this->GetSubAnimation(iSubAnimation, false);
      this_01 = ((SubAnimation *)(previousAnimation.m_pPointer))->SubAnimation::GetAnimationState();
      ((CAnimationState *)(this_01.m_pPointer))->CAnimationState::SingleShotThisAnimation();
      ((SubAnimation *)(previousAnimation.m_pPointer))->SubAnimation::SetNextSubAnimation(addedAnimation);
      return iSubAnimation;
    }
    pCVar1->m_pPointer = addedAnimation.m_pPointer;
  }
  return iSubAnimation;
}

// 0x2a7580 CAnimation::GetJointMatrix
struct MAm4 CAnimation::GetJointMatrix(uint32 iJoint) {
	AnimLib__CJointState *states = (AnimLib__CJointState *)_10CAnimation_m_MatrixPalette.m_pMatrixPalette;
	return states[iJoint].GetMatrix();
}

// 0x2a75b8 CAnimation::GetJointState
struct AnimLib__CJointState *CAnimation::GetJointState(uint32 iJoint) {
	AnimLib__CJointState *states = (AnimLib__CJointState *)_10CAnimation_m_MatrixPalette.m_pMatrixPalette;
	return states + iJoint;
}

// 0x2a75d8 CAnimation::GetAnimationEvents
uint32 CAnimation::GetAnimationEvents() {
  return this->m_uiEventBitCode;
}

// 0x2a75e0 CAnimation::GetSlotBlendValue
MAreal CAnimation::GetSlotBlendValue(uint32 slot, float fStepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
  if (slot < 4) {
    return (this->m_slot_blend_values).elems[slot] * fStepFraction +
           (this->m_slot_blend_values_last).elems[slot] * (1.0f - fStepFraction);
  }
  return 0.0f;
}

// 0x2a7628 CAnimation::SetSlotBlendValue
void CAnimation::SetSlotBlendValue(uint32 slot, MAreal blend) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
  float *pfVar1;
  
  if (slot < 4) {
    pfVar1 = (this->m_slot_blend_values).elems + slot;
    (this->m_slot_blend_values_last).elems[slot] = *pfVar1;
    *pfVar1 = blend;
  }
  return;
}

// 0x2a7658 CAnimation::~CAnimation
CAnimation::~CAnimation() {

  this->Release();
  return;
}

