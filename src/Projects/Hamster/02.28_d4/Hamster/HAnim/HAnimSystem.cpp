// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimSystem.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/HAnim/HAnimSystem.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bddd0 HAnimSystem::Initialise
void HAnimSystem::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
                    /* end of inlined section */
  _7hamster_g_aSingletons[0x18] = hamster__CreateObject(ESingletonType_AnimClipsManager);
  _7hamster_g_aSingletons[0x19] = hamster__CreateObject(ESingletonType_AnimIndexManager);
  _7hamster_g_aSingletons[0x16] = hamster__CreateObject(ESingletonType_SkeletonManager);
  (this->m_p_SkeletonManager).m_pPointer = (struct CSkeletonManager *)(_7hamster_g_aSingletons[0x16]);
  InitialiseSubAnimationFactory();
  _7hamster_g_aSingletons[0x17] = hamster__CreateObject(ESingletonType_BinaryAnimationLoader);
  hamster__CreateCageObject(ECageType_HAnimControl,0x40);
  return;
}

// 0x2beb40 HAnimSystem::~HAnimSystem
HAnimSystem::~HAnimSystem() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CSkeletonManager_int_ &r;
  hamster__DeleteCageObject(ECageType_HAnimControl);
  void_hamster__DeleteSingletonObjectVar_CBinaryKeyFrameAnimationLoader_(ESingletonType_BinaryAnimationLoader);
  DeleteSubAnimationFactory();
  (this->m_p_SkeletonManager).m_pPointer = nullptr;
  void_hamster__DeleteSingletonObjectVar_CSkeletonManager_(ESingletonType_SkeletonManager);
  void_hamster__DeleteSingletonObjectVar_CAnimIndexManager_(ESingletonType_AnimIndexManager);
  void_hamster__DeleteSingletonObjectVar_CAnimClipsManager_(ESingletonType_AnimClipsManager);
  return;
}

// 0x2bebb0 HAnimSystem::GetSkeleton
struct CAutoPtr_const_CSkeleton_int_ HAnimSystem::GetSkeleton(uint32 skeletonIndex) {
  CAutoPtr_const_CSkeleton_int_ CVar1;
  
  CVar1 = ((CSkeletonManager *)((this->m_p_SkeletonManager).m_pPointer))->CSkeletonManager::GetSkeleton(skeletonIndex);
  return CAutoPtr_const_CSkeleton_int_{(decltype(CAutoPtr_const_CSkeleton_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x2bebd0 HAnimSystem::GetClip
struct HAnimClip HAnimSystem::GetClip(struct AnimLib__Id &id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HAnimClip clip;
	AnimLib__CAnimClipIndex *pCVar1 = ((CAnimIndexManager *)_7hamster_g_aSingletons[0x19])->GetClipIndexEntry(id);
	// PS2 asm: the returned pointer is the whole HAnimClip (one word, returned in $2)
	return *reinterpret_cast<HAnimClip *>(&pCVar1);
}

