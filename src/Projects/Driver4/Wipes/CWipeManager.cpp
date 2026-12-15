// STATUS: PORTED
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: ResetWipes trial 73 (arg0 0x100d750) and ~CWipeManager trial 8 (arg0 0x100fe10): PS2 returns normally, port crash 11 in virtual ~IWipe(2) on garbage wipe object (Step/Draw virtual calls pass); ProcessCommand trial 251 szCommand=NULL: PS2 mocked strcmp ok, port strcmp crashes. asm matches port
// bucket: manual   PS2 file: Projects/Driver4/Wipes/CWipeManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Wipes/CWipeManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

typedef fixed_node_CWipeManager__wipe_pair_fuz__fixed_list_node_pointers_ WipeNode;
static inline wipe_pair &wipev(fixed_list_node_pointers *p) { return static_cast<WipeNode *>(p)->value; }

// Destroy the wipe (PS2: virtual destructor via vtable[1] with flag 2 = no delete) and give its block back to the
// wipe pool of the CWipeManager singleton (Allocator<64,4,16>: 64 byte blocks, free list threaded by block index).
static void releaseWipe(IWipe *piWipe, CWipeManager *mgr) {
	char *begin = (char *)&mgr->m_wipes;
	// virtual ~IWipe(2) through vtable[1], flag 2 = destroy without delete
	piWipe->~IWipe();
	if (piWipe != nullptr) {
		unsigned int address = (unsigned int)(uintptr_t)piWipe;
		unsigned int beginAddr = (unsigned int)(uintptr_t)begin;
		unsigned int endAddr = beginAddr + 0x100;
		if (in_range__H1ZUi_15fixed_allocatorRCX01N21_b(address, beginAddr, endAddr)) {
			unsigned int index = (address - beginAddr) >> 6;
			*(unsigned int *)(begin + index * 0x40) = mgr->m_block_index.n;
			mgr->m_block_index.n = index;
		}
	}
}

// 0x2a4670 CWipeManager::~CWipeManager
CWipeManager::~CWipeManager() {
	// PS2: vtable stores (no PC equivalent); "__in_chrg & 1 -> delete" is C++ delete
	((CLoop *)(_7hamster_g_aSingletons[EObjectType_Loop]))->RemoveTimeFrame(static_cast<ITimeFrame *>(this));
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	ResetWipes();
	// the PS2 then walks m_wipe_ptrs with the (empty) element destructor and unlinks the ITimeFrame chain link (inlined ~ITimeFrame)
	// inlined ~ITimeFrame (chain unlink) at the end of the PS2 body: the ported base destructor does it after this body
}

// 0x2a4758 CWipeManager::SpeedDependentStep
void CWipeManager::SpeedDependentStep() {
	fixed_list_node_pointers *end = &m_wipe_ptrs.m_end;
	fixed_list_node_pointers *p = m_wipe_ptrs.m_end.next;
	if (p != end) {
		for (;;) {
			if (wipev(p).speed_independent != 0) {
				p = p->next;
			} else {
				IWipe *piWipe = wipev(p).piWipe;
				if (piWipe->Step()) {
					p = p->next;
				} else {
					CWipeManager *mgr = (CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager];
					releaseWipe(wipev(p).piWipe, mgr);
					fixed_list_node_pointers *prev = p->prev;
					fixed_list_node_pointers *next = p->next;
					prev->next = next;
					next->prev = prev;
					p->prev = m_wipe_ptrs.m_allocator.m_next_free;
					m_wipe_ptrs.m_allocator.m_next_free = p;
					m_wipe_ptrs.m_allocator.m_num_freed = (uint32)m_wipe_ptrs.m_allocator.m_num_freed + 1;
					m_wipe_ptrs.m_allocator.m_size = (uint32)m_wipe_ptrs.m_allocator.m_size - 1;
					p = p->next;
				}
			}
			if (p == end) break;
		}
	}
}

// 0x2a4898 CWipeManager::ResetWipes
void CWipeManager::ResetWipes() {
	if (m_wipe_ptrs.m_allocator.m_size != 0) {
		for (;;) {
			fixed_list_node_pointers *front = m_wipe_ptrs.m_end.next;
			CWipeManager *mgr = (CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager];
			releaseWipe(wipev(front).piWipe, mgr);
			front = m_wipe_ptrs.m_end.next;
			fixed_list_node_pointers *next = front->next;
			front->prev = m_wipe_ptrs.m_allocator.m_next_free;
			m_wipe_ptrs.m_allocator.m_next_free = front;
			m_wipe_ptrs.m_allocator.m_num_freed = (uint32)m_wipe_ptrs.m_allocator.m_num_freed + 1;
			m_wipe_ptrs.m_allocator.m_size = (uint32)m_wipe_ptrs.m_allocator.m_size - 1;
			next->prev = &m_wipe_ptrs.m_end;
			m_wipe_ptrs.m_end.next = next;
			if (m_wipe_ptrs.m_allocator.m_size == 0) break;
		}
	}
}

// 0x2a49a8 CWipeManager::Draw
void CWipeManager::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	fixed_list_node_pointers *end = &m_wipe_ptrs.m_end;
	m_helper.m_piViewport = (CViewport *)piViewport.m_pPointer;
	fixed_list_node_pointers *p = m_wipe_ptrs.m_end.next;
	m_helper.m_draw_behind_menus = (m_draw_behind_tally == 0);
	if (p != end) {
		do {
			IWipe *piWipe = wipev(p).piWipe;
			p = p->next;
			piWipe->Draw(m_helper);
		} while (p != end);
	}
}

// 0x2a4a20 CWipeManager::Step
void CWipeManager::Step() {
	fixed_list_node_pointers *end = &m_wipe_ptrs.m_end;
	fixed_list_node_pointers *p = m_wipe_ptrs.m_end.next;
	if (p != end) {
		for (;;) {
			if (wipev(p).speed_independent == 0) {
				p = p->next;
			} else {
				IWipe *piWipe = wipev(p).piWipe;
				if (piWipe->Step()) {
					p = p->next;
				} else {
					CWipeManager *mgr = (CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager];
					releaseWipe(wipev(p).piWipe, mgr);
					fixed_list_node_pointers *prev = p->prev;
					fixed_list_node_pointers *next = p->next;
					prev->next = next;
					next->prev = prev;
					p->prev = m_wipe_ptrs.m_allocator.m_next_free;
					m_wipe_ptrs.m_allocator.m_next_free = p;
					m_wipe_ptrs.m_allocator.m_num_freed = (uint32)m_wipe_ptrs.m_allocator.m_num_freed + 1;
					m_wipe_ptrs.m_allocator.m_size = (uint32)m_wipe_ptrs.m_allocator.m_size - 1;
					p = p->next;
				}
			}
			if (p == end) break;
		}
	}
}

// 0x2a4b90 CWipeManager::Initialise
struct CWipeManager *CWipeManager::Initialise() {
	m_draw_behind_tally = 0;
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	((CLoop *)(_7hamster_g_aSingletons[EObjectType_Loop]))->AddTimeFrame(static_cast<ITimeFrame *>(this), 120.0f);
	return this;
}

// 0x2a4c00 WipeDrawHelper::DrawColouredBlock
void WipeDrawHelper::DrawColouredBlock(float x, float y, float width, float height, MAv4ref colour, bool additive) {
  uint uVar1;
  
  (this->m_sSprite).positionX = x;
  (this->m_sSprite).positionY = y;
  (this->m_sSprite).sizeX = width;
  (this->m_sSprite).sizeY = height;
  AP_COPY4((this->m_sSprite).colour.m_Vector, colour.m_Vector);
  if (additive) {
    uVar1 = 0x2c0006;
  }
  else {
    uVar1 = 4;
    if (this->m_draw_behind_menus != false) {
      uVar1 = 5;
    }
    uVar1 = uVar1 | 0x2c0000;
  }
  (this->m_sSpriteInstance).materialID.handle_m = uVar1;
  ((CPS2Viewport *)(this->m_piViewport))->AddSpriteInstance(&this->m_sSpriteInstance);
  return;
}

// 0x2a4c68 CWipeManager::ProcessCommand
void CWipeManager::ProcessCommand(char *szCommand, char *unused1) {
	// the PS2 compares the FIRST string ($5; $6 unused): dpl.h's parameter names are swapped
	int tally;
	if (strcmp(szCommand, "igcs_enter") == 0 || strcmp(szCommand, "ingamemenu_enter") == 0) {
		tally = m_draw_behind_tally + 1;
	} else {
		if (strcmp(szCommand, "igcs_leave") != 0 && strcmp(szCommand, "ingamemenu_leave") != 0) {
			return;
		}
		tally = m_draw_behind_tally - 1;
	}
	m_draw_behind_tally = tally;
}
