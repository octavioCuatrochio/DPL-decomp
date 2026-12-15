// STATUS: PORTED all 8 bodies written from asm (placement-new of the wipe into the m_wipes pool)
// note (retest 2026-12-11, ticked per policy): FAILs = raw m_wipes pool bytes hold the vptr / PC-size wipe objects (PC vptr != PS2 vtable word)
// bucket: header   PS2 file: Projects/Driver4/IWipeManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/IWipeManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

#include <new>
#include <string.h>

typedef fixed_node_CWipeManager__wipe_pair_fuz__fixed_list_node_pointers_ WipeNode;

// Inlined body shared by every CWipeManager::AddWipe<T> instantiation:
//  - eAddType == EAddWipe_Replace -> ResetWipes()
//  - take a 64-byte block from m_wipes (Allocator<64,4,16>; free list threaded by block index through the
//    first word of each free block, index 4 = exhausted), placement-construct T there (vtable store) and let
//    copyFields copy val's members (the PS2 copies members only, not the IWipe base)
//  - push_back wipe_pair{wipe, bSpeedDependent} on m_wipe_ptrs (fuz::fixed_list<wipe_pair,4>, inlined)
template <class T, class CopyFields>
static T *addWipeImpl(CWipeManager *mgr, T &val, EAddWipe eAddType, bool bSpeedDependent, CopyFields copyFields) {
	if (eAddType == EAddWipe_Replace) {
		mgr->ResetWipes();
	}
	char *begin = (char *)&mgr->m_wipes;
	unsigned int blockIndex = mgr->m_block_index.n;
	char *block = nullptr;
	if (blockIndex != 4) {
		block = begin + blockIndex * 0x40;
		unsigned int nextFree;
		memcpy(&nextFree, block, sizeof nextFree);
		mgr->m_block_index.n = nextFree;
	}
	if (block == nullptr) {
		return nullptr;
	}
	T *wipe = new (block) T; // PS2: vtable pointer store
	copyFields(*wipe, val);

	fixed_list_node_pointers *node = mgr->m_wipe_ptrs.m_allocator.m_next_free;
	if (mgr->m_wipe_ptrs.m_allocator.m_num_freed == 0) {
		mgr->m_wipe_ptrs.m_allocator.m_next_free = static_cast<WipeNode *>(node) + 1;
	} else {
		mgr->m_wipe_ptrs.m_allocator.m_next_free = node->prev;
		mgr->m_wipe_ptrs.m_allocator.m_num_freed = mgr->m_wipe_ptrs.m_allocator.m_num_freed - 1;
	}
	static_cast<WipeNode *>(node)->value.piWipe = static_cast<IWipe *>(wipe);
	static_cast<WipeNode *>(node)->value.speed_independent = bSpeedDependent;
	mgr->m_wipe_ptrs.m_allocator.m_size = mgr->m_wipe_ptrs.m_allocator.m_size + 1;
	node->prev = mgr->m_wipe_ptrs.m_end.prev;
	node->next = &mgr->m_wipe_ptrs.m_end;
	mgr->m_wipe_ptrs.m_end.prev->next = node;
	mgr->m_wipe_ptrs.m_end.prev = node;
	return wipe;
}

// 0x39d660 hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>
struct wipe__fade_from_colour *CWipeManager::AddWipe(struct wipe__fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent) {
	return addWipeImpl(this, val, eAddType, bSpeedDependent, [](wipe__fade_from_colour &dst, wipe__fade_from_colour &src) {
		dst.m_colour = src.m_colour;
		dst.m_duration = src.m_duration;
		dst.m_bAdditive = src.m_bAdditive;
	});
}

// 0x39d8b8 hamster::CManualPtrImpl::ptr<wipe::fade_from_vedit>::type CWipeManager::AddWipe<wipe::fade_from_vedit>
struct wipe__fade_from_vedit *CWipeManager::AddWipe(struct wipe__fade_from_vedit &val, EAddWipe eAddType, bool bSpeedDependent) {
	return addWipeImpl(this, val, eAddType, bSpeedDependent, [](wipe__fade_from_vedit &dst, wipe__fade_from_vedit &src) {
		dst.m_alpha = src.m_alpha;
		dst.m_duration = src.m_duration;
	});
}

// 0x3a7328 hamster::CManualPtrImpl::ptr<fade_node_wipe>::type CWipeManager::AddWipe<fade_node_wipe>
struct fade_node_wipe *CWipeManager::AddWipe(struct fade_node_wipe &val, EAddWipe eAddType, bool bSpeedDependent) {
	return addWipeImpl(this, val, eAddType, bSpeedDependent, [](fade_node_wipe &dst, fade_node_wipe &src) {
		dst.m_colour = src.m_colour;
		dst.m_targetColour = src.m_targetColour;
		dst.m_fDuration = src.m_fDuration;
		dst.m_bFadeToBlack = src.m_bFadeToBlack;
		dst.m_bDying = src.m_bDying;
		dst.m_bFadeAudio = src.m_bFadeAudio;
	});
}

// 0x3a74b8 hamster::CManualPtrImpl::ptr<fade_node_wipe>::type CWipeManager::AddSpeedDependentWipe<fade_node_wipe>
struct fade_node_wipe *CWipeManager::AddSpeedDependentWipe(struct fade_node_wipe &val, EAddWipe eAddType) {
	return this->AddWipe(val, eAddType, false);
}

// 0x3a8698 hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddSpeedDependentWipe<wipe::fade_from_colour>
struct wipe__fade_from_colour *CWipeManager::AddSpeedDependentWipe(struct wipe__fade_from_colour &val, EAddWipe eAddType) {
	return this->AddWipe(val, eAddType, false);
}

// 0x3c2d48 hamster::CManualPtrImpl::ptr<wipe::deathwipe>::type CWipeManager::AddWipe<wipe::deathwipe>
struct wipe__deathwipe *CWipeManager::AddWipe(struct wipe__deathwipe &val, EAddWipe eAddType, bool bSpeedDependent) {
	return addWipeImpl(this, val, eAddType, bSpeedDependent, [](wipe__deathwipe &dst, wipe__deathwipe &src) {
		dst.m_fTime = src.m_fTime;
		dst.m_fBlur = src.m_fBlur;
		dst.m_fAlpha = src.m_fAlpha;
		dst.m_bDead = src.m_bDead;
		dst.m_bComplete = src.m_bComplete;
		_Q24wipe9deathwipe_static_instancecount = _Q24wipe9deathwipe_static_instancecount + 1; // wipe::deathwipe::static_instancecount
	});
}

// 0x3c4708 hamster::CManualPtrImpl::ptr<wipe::crashwipe>::type CWipeManager::AddWipe<wipe::crashwipe>
struct wipe__crashwipe *CWipeManager::AddWipe(struct wipe__crashwipe &val, EAddWipe eAddType, bool bSpeedDependent) {
	return addWipeImpl(this, val, eAddType, bSpeedDependent, [](wipe__crashwipe &dst, wipe__crashwipe &src) {
		dst.m_scale = src.m_scale;
		dst.m_alpha = src.m_alpha;
		dst.m_EffectTime = src.m_EffectTime;
		dst.m_Speed = src.m_Speed;
	});
}

// 0x3c4f68 CWipeManager::CWipeManager
CWipeManager::CWipeManager() {
  bool bVar1;
  Allocator_64_4_16_ *pAVar2;
  uint uVar3;
  fixed_list_node_pointers *pfVar4;
  
  this->m_next = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
  uVar3 = 1;

  pAVar2 = &this->m_wipes;

  this->m_prev = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
  // asm 0x3c4f98..0x3c4fac: free list word i+1 at block i, 0x40-byte stride (same block addressing as
  // addWipeImpl / releaseWipe; the cells of memory_ are not 16 bytes on the PC)
  char *block = (char *)&pAVar2->blocks_.memory_;
  do {
    memcpy(block, &uVar3, sizeof uVar3);
    bVar1 = uVar3 < 4;
    block = block + 0x40;
    uVar3 = uVar3 + 1;
  } while (bVar1);
  pfVar4 = &(this->m_wipe_ptrs).m_end;
  (this->m_wipe_ptrs).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_wipe_ptrs;
  (this->m_wipe_ptrs).m_end.prev = pfVar4;
  (this->m_helper).m_sSpriteInstance.materialID.handle_m = 0xcccccccc;
  (this->m_helper).m_sSpriteInstance.numSprites = 1;
  (this->m_helper).m_sSpriteInstance.sprites = &(this->m_helper).m_sSprite;
  (this->m_wipe_ptrs).m_allocator.m_num_freed = 0;
  (this->m_wipe_ptrs).m_allocator.m_size = 0;
  (this->m_wipe_ptrs).m_end.next = pfVar4;
  (this->m_block_index).n = 0;
  (this->m_helper).m_sSpriteInstance.whichSubstance = 0;
  (this->m_helper).m_sSprite.bottomRightU = 0.0f;
  (this->m_helper).m_sSprite.bottomRightV = 0.0f;
  (this->m_helper).m_sSprite.topLeftU = 0.0f;
  (this->m_helper).m_sSprite.topLeftV = 0.0f;
}

