// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CSubAnimationFactory.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CSubAnimationFactory.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a86f0 InitialiseSubAnimationFactory
void InitialiseSubAnimationFactory() {
                    /* end of inlined section */
  hamster__CreateCageObject(ECageType_GenericSubAnimation,0xc0);
  return;
}

// 0x2a8710 CreateSubAnimation
struct CAutoPtr_SubAnimation_int_ CreateSubAnimation(struct AnimLib__CAnimClipIndex *p_ClipIndex, MAreal BlendInTime, MAreal BlendOutTime, struct CAutoPtr_SubAnimation_int_ NextSubAnimation, struct CAutoPtr_const_CSkeleton_int_ UnderlyingSkeleton, MAreal BlendBy, struct AnimLib__CAnimClip *PairAnimation, bool bIgnoreMacros, bool bUseNewInit, t_AnimationOp op) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CAnimClip *p_Clip;
	// creator_function_return_type p;
  int16 iVar1;
  AnimLib__CAnimClip *this_;
  SubAnimation *this_00;
  
  this_ = ((AnimLib__CAnimClipIndex *)(p_ClipIndex))->AnimLib__CAnimClipIndex::GetClip();
  this_00 = (SubAnimation *)(hamster__CreateObject(EFactoryType_GenericSubAnimation));
  hamster__GetFactoryName(EFactoryType_GenericSubAnimation);
  if (this_00 != (SubAnimation *)0x0) {
    ((SubAnimation *)(this_00))->SubAnimation::Initialise(p_ClipIndex, UnderlyingSkeleton, op);
    if (0.0f <= BlendInTime) {
      ((SubAnimation *)(this_00))->SubAnimation::SetBlendInTime(BlendInTime);
    }
    if (0.0f <= BlendOutTime) {
      ((SubAnimation *)(this_00))->SubAnimation::SetBlendOutTime(BlendOutTime);
    }
    iVar1 = ((AnimLib__CAnimClip *)(this_))->AnimLib__CAnimClip::GetPreferredSlot();
    ((SubAnimation *)(this_00))->SubAnimation::SetPreferredSlot((int)(short)iVar1);
  }
  return CAutoPtr_SubAnimation_int_{(decltype(CAutoPtr_SubAnimation_int_::m_pPointer))(this_00)};
}

// 0x2a87f8 RemoveSubAnimation
void RemoveSubAnimation(struct CAutoPtr_SubAnimation_int_ &subAnimation) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_SubAnimation_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_SubAnimation_int_ &r;
  void_hamster__SHamsterDelete d;
  
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(subAnimation.m_pPointer);
  return;
}

// 0x2a8820 DeleteSubAnimationFactory
void DeleteSubAnimationFactory() {
  hamster__DeleteCageObject(ECageType_GenericSubAnimation);
  return;
}

