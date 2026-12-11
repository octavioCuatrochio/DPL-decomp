// STATUS: PORTED intended: PC sizes (~CParticleEffectGFXMemoryManager / BeginModelContainerCreation: operator new of PC-sized objects, 8->24 and 20->40 bytes)
// bucket: auto   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectGfxMemoryManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectGfxMemoryManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2169c0 CParticleEffectGFXMemoryManager::CParticleEffectGFXMemoryManager
CParticleEffectGFXMemoryManager::CParticleEffectGFXMemoryManager() {
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *this3;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *this4;
  SParticleGroupHeader *this2;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *this5;
  int iVar5;
  CEmitterInstance *this_00;
  CParticleEffectInstance *this_01;
  
  iVar5 = 0x3b;
  this5 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)this->m_Size20QuadBlocks;
  (this->m_Size20QuadBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size20QuadBlockChain;
  (this->m_Size50QuadBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size50QuadBlockChain;
  (this->m_Size100QuadBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size100QuadBlockChain;
  (this->m_Size250QuadBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size250QuadBlockChain;
  (this->m_Size20LineBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size20LineBlockChain;
  (this->m_Size50LineBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size50LineBlockChain;
  (this->m_Size100LineBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size100LineBlockChain;
  (this->m_Size250LineBlockChain).m_next =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size250LineBlockChain;
  (this->m_EmitterInstanceChain).m_next =
       (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EmitterInstanceChain;
  (this->m_EffectInstanceChain).m_next =
       (link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EffectInstanceChain
  ;
  (this->m_Size20QuadBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size20QuadBlockChain;
  (this->m_Size50QuadBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size50QuadBlockChain;
  (this->m_Size100QuadBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size100QuadBlockChain;
  (this->m_Size250QuadBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size250QuadBlockChain;
  (this->m_Size20LineBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size20LineBlockChain;
  (this->m_Size50LineBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size50LineBlockChain;
  (this->m_Size100LineBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size100LineBlockChain;
  (this->m_Size250LineBlockChain).m_prev =
       (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this->m_Size250LineBlockChain;
  (this->m_EmitterInstanceChain).m_prev =
       (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EmitterInstanceChain;
  (this->m_EffectInstanceChain).m_prev =
       (link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EffectInstanceChain
  ;
  this2 = (SParticleGroupHeader *)this5;
  do {
    this2->m_prev = this5;
    iVar5 = iVar5 + -1;
    this2->m_next = this5;
    (this2->m_hParticleModel).handle_m = 0xcccccccc;
    this5 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this5[2].m_prev;
    this2 = this2 + 1;
  } while (iVar5 != -1);
  this5 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)this->m_Size50QuadBlocks;
  iVar5 = 0x18;
  this3 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)this->m_Size100QuadBlocks;
  this4 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)this->m_Size250QuadBlocks;
  this_00 = this->m_ParticleEmitterInstances;
  this2 = (SParticleGroupHeader *)this5;
  do {
    this2->m_prev = this5;
    iVar5 = iVar5 + -1;
    this2->m_next = this5;
    (this2->m_hParticleModel).handle_m = 0xcccccccc;
    this5 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this5[2].m_prev;
    this2 = this2 + 1;
  } while (iVar5 != -1);
  iVar5 = 9;
  this2 = (SParticleGroupHeader *)this3;
  do {
    this2->m_prev = this3;
    iVar5 = iVar5 + -1;
    this2->m_next = this3;
    (this2->m_hParticleModel).handle_m = 0xcccccccc;
    this3 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this3[2].m_prev;
    this2 = this2 + 1;
  } while (iVar5 != -1);
  iVar5 = 3;
  this2 = (SParticleGroupHeader *)this4;
  do {
    this2->m_prev = this4;
    iVar5 = iVar5 + -1;
    this2->m_next = this4;
    (this2->m_hParticleModel).handle_m = 0xcccccccc;
    this4 = (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)&this4[2].m_prev;
    this2 = this2 + 1;
  } while (iVar5 != -1);
  this->m_uiTotalNumParticlesFree = 0;
  iVar5 = 0x59;
  do {
    iVar5 = iVar5 + -1;
    new ((void *)(this_00)) CEmitterInstance();
    this_00 = this_00 + 1;
  } while (iVar5 != -1);
  iVar5 = 0x2c;
  this_01 = this->m_ParticleEffectInstances;
  do {
    iVar5 = iVar5 + -1;
    new ((void *)(this_01)) CParticleEffectInstance();
    this_01 = this_01 + 1;
  } while (iVar5 != -1);
}

// 0x216bb0 CParticleEffectGFXMemoryManager::~CParticleEffectGFXMemoryManager
CParticleEffectGFXMemoryManager::~CParticleEffectGFXMemoryManager() {
	if (this->m_piParticlesMC.m_pPointer != nullptr) {
		CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Driver4/Sfx/ParticleEffects/ParticleEffectGfxMemoryManager.cpp"), 0x1d);
		new (task) CDeleteRuntimeModelContainer();   // PS2: vtable store only
		IModelContainer *container = this->m_piParticlesMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piParticlesMC.m_pPointer = nullptr;
	}
	TParticleEffectBlockChain *chains[8] = {
		&this->m_Size20QuadBlockChain, &this->m_Size50QuadBlockChain, &this->m_Size100QuadBlockChain,
		&this->m_Size250QuadBlockChain, &this->m_Size20LineBlockChain, &this->m_Size50LineBlockChain,
		&this->m_Size100LineBlockChain, &this->m_Size250LineBlockChain};
	for (int i = 0; i < 8; i++) {
		chains[i]->m_prev = chains[i];
		chains[i]->m_next = chains[i];
	}
	// PS2: the CParticleEffectInstance / CEmitterInstance destructors (reverse order) run here; C++ runs them
	// automatically as member destructors after this body.
	for (int i = 3; i >= 0; i--) void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(this->m_Size250QuadBlocks[i]);
	for (int i = 9; i >= 0; i--) void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(this->m_Size100QuadBlocks[i]);
	for (int i = 24; i >= 0; i--) void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(this->m_Size50QuadBlocks[i]);
	for (int i = 59; i >= 0; i--) void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(this->m_Size20QuadBlocks[i]);
	void_ri__chain__unlink_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(this->m_EffectInstanceChain);
	void_ri__chain__unlink_CEmitterInstance__ri__chain__impl__DefaultGroupId_(this->m_EmitterInstanceChain);
	for (int i = 7; i >= 4; i--) void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*chains[i]);
	for (int i = 3; i >= 0; i--) void_ri__chain__unlink_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*chains[i]);
}

// 0x216eb8 CParticleEffectGFXMemoryManager::AllocateParticleGroupBlocks
bool CParticleEffectGFXMemoryManager::AllocateParticleGroupBlocks(uint uiNumParticles, TParticleEffectBlockChain *pMemBlockChain) {
	// locals in the PS2 build (incl. inlined callees):
	// int32_t iNumSize20Blocks;
	// int32_t iNumSize50Blocks;
	// int32_t iNumSize100Blocks;
	// int32_t iNumSize250Blocks;
	// uint32_t uiNumParticlesAdded;
	// uint uiCurMemTotal;
	// size_t count;
	// struct link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *i;
	// int32_t iCur20Block;
	// int32_t iCur50Block;
	// int32_t iCur100Block;
	// int32_t iCur250Block;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar1;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar7;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar8;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar9;
  uint uVar10;
  TParticleEffectBlockChain *pTVar11;
  TParticleEffectBlockChain *pTVar12;
  TParticleEffectBlockChain *pTVar13;
  TParticleEffectBlockChain *pTVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  
  if (uiNumParticles <= this->m_uiTotalNumParticlesFree) {
    iVar15 = 0;
    iVar16 = 0;
    iVar17 = 0;
    uVar10 = 0;
    iVar18 = 0;
    pTVar11 = &this->m_Size20QuadBlockChain;
    plVar1 = (this->m_Size20QuadBlockChain).m_next;
    pTVar12 = &this->m_Size50QuadBlockChain;
    plVar7 = (this->m_Size50QuadBlockChain).m_next;
    pTVar13 = &this->m_Size100QuadBlockChain;
    plVar8 = (this->m_Size100QuadBlockChain).m_next;
    pTVar14 = &this->m_Size250QuadBlockChain;
    plVar9 = (this->m_Size250QuadBlockChain).m_next;
    if (uiNumParticles != 0) {
      uVar6 = uiNumParticles;
      do {
        if (uVar6 < 0x14) {
          iVar15 = iVar15 + 1;
          uVar6 = uVar6 - 0x14;
          uVar10 = uVar10 + 0x14;
        }
        else if ((uVar6 < 0x32) || (uVar6 < 100)) {
          iVar16 = iVar16 + 1;
          uVar6 = uVar6 - 0x32;
          uVar10 = uVar10 + 0x32;
        }
        else if (uVar6 < 0xfa) {
          iVar17 = iVar17 + 1;
          uVar6 = uVar6 - 100;
          uVar10 = uVar10 + 100;
        }
        else {
          iVar18 = iVar18 + 1;
          uVar6 = uVar6 - 0xfa;
          uVar10 = uVar10 + 0xfa;
        }
      } while (uVar10 < uiNumParticles);
    }
    uVar10 = 0;
LAB_00216fb0:
    iVar4 = 0;
    for (plVar2 = plVar1; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar11; plVar2 = plVar2->m_next) {
      iVar4 = iVar4 + 1;
    }
    if (iVar15 <= iVar4) {
      uVar10 = 0;
      goto LAB_002170c8;
    }
    iVar4 = 0;
    for (plVar2 = plVar7; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar12; plVar2 = plVar2->m_next) {
      iVar4 = iVar4 + 1;
    }
    if (iVar4 < iVar16 + 1) {
      iVar4 = 0;
      for (plVar2 = plVar8; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar13; plVar2 = plVar2->m_next) {
        iVar4 = iVar4 + 1;
      }
      if (iVar4 < iVar17 + 1) {
        iVar4 = 0;
        for (plVar2 = plVar9; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar14; plVar2 = plVar2->m_next) {
          iVar4 = iVar4 + 1;
        }
        if (iVar4 < iVar18 + 1) goto LAB_002174bc;
        uVar10 = uVar10 + 0xfa;
        iVar18 = iVar18 + 1;
      }
      else {
        uVar10 = uVar10 + 100;
        iVar17 = iVar17 + 1;
      }
    }
    else {
      uVar10 = uVar10 + 0x32;
      iVar16 = iVar16 + 1;
    }
    if (0x13 < uVar10) {
      iVar15 = iVar15 + -1;
    }
    goto LAB_00216fb0;
  }
LAB_002174bc:
  iVar5 = 0;
LAB_002175a8:
  return SUB41(iVar5,0);
LAB_002170c8:
  iVar4 = 0;
  for (plVar2 = plVar7; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar12; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  if (iVar16 <= iVar4) {
    uVar10 = 0;
    goto LAB_002171e0;
  }
  iVar4 = 0;
  for (plVar2 = plVar1; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar11; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  if (iVar4 < iVar15 + 1) {
    iVar4 = 0;
    for (plVar2 = plVar8; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar13; plVar2 = plVar2->m_next) {
      iVar4 = iVar4 + 1;
    }
    if (iVar4 < iVar17 + 1) {
      iVar4 = 0;
      for (plVar2 = plVar9; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar14; plVar2 = plVar2->m_next) {
        iVar4 = iVar4 + 1;
      }
      if (iVar4 < iVar18 + 1) goto LAB_002174bc;
      uVar10 = uVar10 + 0xfa;
      iVar18 = iVar18 + 1;
    }
    else {
      uVar10 = uVar10 + 100;
      iVar17 = iVar17 + 1;
    }
  }
  else {
    uVar10 = uVar10 + 0x14;
    iVar15 = iVar15 + 1;
  }
  if (0x31 < uVar10) {
    iVar16 = iVar16 + -1;
  }
  goto LAB_002170c8;
LAB_002171e0:
  iVar4 = 0;
  for (plVar2 = plVar8; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar13; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  if (iVar17 <= iVar4) {
    uVar10 = 0;
    goto LAB_002172f8;
  }
  iVar4 = 0;
  for (plVar2 = plVar1; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar11; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  if (iVar4 < iVar15 + 1) {
    iVar4 = 0;
    for (plVar2 = plVar7; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar12; plVar2 = plVar2->m_next) {
      iVar4 = iVar4 + 1;
    }
    if (iVar4 < iVar16 + 1) {
      iVar4 = 0;
      for (plVar2 = plVar9; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar14; plVar2 = plVar2->m_next) {
        iVar4 = iVar4 + 1;
      }
      if (iVar4 < iVar18 + 1) goto LAB_002174bc;
      uVar10 = uVar10 + 0xfa;
      iVar18 = iVar18 + 1;
    }
    else {
      uVar10 = uVar10 + 0x32;
      iVar16 = iVar16 + 1;
    }
  }
  else {
    uVar10 = uVar10 + 0x14;
    iVar15 = iVar15 + 1;
  }
  if (99 < uVar10) {
    iVar17 = iVar17 + -1;
  }
  goto LAB_002171e0;
LAB_002172f8:
  iVar4 = 0;
  for (plVar2 = plVar9; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar14; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  if (iVar18 <= iVar4) {
    iVar4 = 0;
    for (; plVar1 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar11; plVar1 = plVar1->m_next) {
      iVar4 = iVar4 + 1;
    }
    iVar5 = 0;
    if (iVar4 < iVar15) goto LAB_002175a8;
    if (plVar7 == (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar12) {
      bVar3 = 0 < iVar16;
    }
    else {
      do {
        plVar7 = plVar7->m_next;
        iVar5 = iVar5 + 1;
      } while (plVar7 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar12);
      bVar3 = iVar5 < iVar16;
    }
    iVar5 = 0;
    if (bVar3) goto LAB_002175a8;
    if (plVar8 == (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar13) {
      bVar3 = 0 < iVar17;
    }
    else {
      do {
        plVar8 = plVar8->m_next;
        iVar5 = iVar5 + 1;
      } while (plVar8 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar13);
      bVar3 = iVar5 < iVar17;
    }
    iVar5 = 0;
    if (bVar3) goto LAB_002175a8;
    if (plVar9 == (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar14) {
      bVar3 = 0 < iVar18;
    }
    else {
      do {
        plVar9 = plVar9->m_next;
        iVar5 = iVar5 + 1;
      } while (plVar9 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar14);
      bVar3 = iVar5 < iVar18;
    }
    if (!bVar3) {
      if (0 < iVar15) {
        do {
          iVar15 = iVar15 + -1;
          this->ClearParticleBlock((SParticleGroupHeader *)(this->m_Size20QuadBlockChain).m_prev);
          void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pMemBlockChain), *((this->m_Size20QuadBlockChain).m_prev));
          this->m_uiTotalNumParticlesFree = this->m_uiTotalNumParticlesFree - 0x14;
        } while (iVar15 != 0);
      }
      if (0 < iVar16) {
        do {
          iVar16 = iVar16 + -1;
          this->ClearParticleBlock((SParticleGroupHeader *)(this->m_Size50QuadBlockChain).m_prev);
          void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pMemBlockChain), *((this->m_Size50QuadBlockChain).m_prev));
          this->m_uiTotalNumParticlesFree = this->m_uiTotalNumParticlesFree - 0x32;
        } while (iVar16 != 0);
      }
      if (0 < iVar17) {
        do {
          iVar17 = iVar17 + -1;
          this->ClearParticleBlock((SParticleGroupHeader *)(this->m_Size100QuadBlockChain).m_prev);
          void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pMemBlockChain), *((this->m_Size100QuadBlockChain).m_prev));
          this->m_uiTotalNumParticlesFree = this->m_uiTotalNumParticlesFree - 100;
        } while (iVar17 != 0);
      }
      if (0 < iVar18) {
        do {
          iVar18 = iVar18 + -1;
          this->ClearParticleBlock((SParticleGroupHeader *)(this->m_Size250QuadBlockChain).m_prev);
          void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pMemBlockChain), *((this->m_Size250QuadBlockChain).m_prev));
          this->m_uiTotalNumParticlesFree = this->m_uiTotalNumParticlesFree - 0xfa;
        } while (iVar18 != 0);
      }
      iVar5 = 1;
      goto LAB_002175a8;
    }
    goto LAB_002174bc;
  }
  iVar4 = 0;
  for (plVar2 = plVar8; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar13; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  if (iVar17 + 1 <= iVar4) {
    uVar10 = uVar10 + 100;
    iVar17 = iVar17 + 1;
    goto LAB_002173e8;
  }
  iVar4 = 0;
  for (plVar2 = plVar7; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar12; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  if (iVar4 < iVar16 + 1) {
    iVar4 = 0;
    for (plVar2 = plVar1; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pTVar11; plVar2 = plVar2->m_next) {
      iVar4 = iVar4 + 1;
    }
    if (iVar4 < iVar15 + 1) goto LAB_002174bc;
    uVar10 = uVar10 + 0x14;
    iVar15 = iVar15 + 1;
  }
  else {
    uVar10 = uVar10 + 0x32;
    iVar16 = iVar16 + 1;
  }
LAB_002173e8:
  if (0xf9 < uVar10) {
    iVar18 = iVar18 + -1;
  }
  goto LAB_002172f8;
}

// 0x2175d0 CParticleEffectGFXMemoryManager::ClearParticleBlock
void CParticleEffectGFXMemoryManager::ClearParticleBlock(struct SParticleGroupHeader *pParticleGroupHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SUpdateParticle UpdateParticles;
	// struct SParticle Particle;
	// uint32_t uiCurParticle;
	SUpdateParticle UpdateParticles;
	SParticle Particle;
	UpdateParticles.hParticleGroup.handle_m = 0xcccccccc;
	memset(&Particle, 0, sizeof(Particle));
	UpdateParticles.hParticleGroup.handle_m = pParticleGroupHeader->m_hParticleModel.handle_m;
	UpdateParticles.nNumParticles = 1;
	if (pParticleGroupHeader->m_uiNumParticles != 0) {
		UpdateParticles.nFirstParticle = 0;
		UpdateParticles.pParticles = &Particle;
		while (true) {
			uint32_t uVar2 = UpdateParticles.nFirstParticle + 1;
			((CParticleEffectGFXMemoryManager *)_7hamster_g_aSingletons[0x7d])->m_piParticlesMC.m_pPointer->UpdateParticles(&UpdateParticles);
			if (pParticleGroupHeader->m_uiNumParticles <= uVar2) break;
			UpdateParticles.nFirstParticle = uVar2;
		}
	}
}

// 0x2176b8 CParticleEffectGFXMemoryManager::NumEffectsAvailable
uint32_t CParticleEffectGFXMemoryManager::NumEffectsAvailable() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t count;
	// struct link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *i;
  link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *i;
  uint32_t count;
  
  count = 0;
  for (i = (this->m_EffectInstanceChain).m_next; i != (link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *) &this->m_EffectInstanceChain; i = i->m_next) {
    count = count + 1;
  }
                    /* end of inlined section */
  return count;
}

// 0x2176e8 CParticleEffectGFXMemoryManager::NumEmittersAvailable
uint32_t CParticleEffectGFXMemoryManager::NumEmittersAvailable() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t count;
	// struct link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *i;
  link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *i;
  uint32_t count;
  
  count = 0;
  for (i = (this->m_EmitterInstanceChain).m_next; i != (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *) &this->m_EmitterInstanceChain; i = i->m_next) {
    count = count + 1;
  }
  return count;
}

// 0x217718 CParticleEffectGFXMemoryManager::NumParticlesAvailable
uint32_t CParticleEffectGFXMemoryManager::NumParticlesAvailable() {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiNumVerySmallParticleGroups;
	// uint uiNumSmallParticleGroups;
	// uint uiNumMediumParticleGroups;
	// uint uiNumLargeParticleGroups;
	// size_t count;
	// struct link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *i;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar1;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar2;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar3;
  int iVar4;
  int count2;
  int count3;
  int count4;
  
  count2 = 0;
  for (plVar1 = (this->m_Size20QuadBlockChain).m_next; plVar1 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size20QuadBlockChain; plVar1 = plVar1->m_next) {
    count2 = count2 + 1;
  }
  plVar2 = (this->m_Size250QuadBlockChain).m_next;
  plVar3 = (this->m_Size100QuadBlockChain).m_next;
  count3 = 0;
  for (plVar1 = (this->m_Size50QuadBlockChain).m_next; plVar1 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size50QuadBlockChain; plVar1 = plVar1->m_next) {
    count3 = count3 + 1;
  }
  count4 = 0;
  for (; plVar3 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size100QuadBlockChain; plVar3 = plVar3->m_next) {
    count4 = count4 + 1;
  }
  iVar4 = 0;
  for (; plVar2 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size250QuadBlockChain; plVar2 = plVar2->m_next) {
    iVar4 = iVar4 + 1;
  }
  return count2 * 0x14 + count3 * 0x32 + count4 * 100 + iVar4 * 0xfa;
}

// 0x2177f8 CParticleEffectGFXMemoryManager::Initialise
void CParticleEffectGFXMemoryManager::Initialise() {
  this->CreateParticleEffectInstances();
  this->CreateParticleEmitterInstances();
  this->BeginModelContainerCreation();
  this->CreateParticleGroups(0x3c, 0x14, this->m_Size20QuadBlockChain, this->m_Size20QuadBlocks, EParticleType_Quad);
  this->CreateParticleGroups(0x19, 0x32, this->m_Size50QuadBlockChain, this->m_Size50QuadBlocks, EParticleType_Quad);
  this->CreateParticleGroups(10, 100, this->m_Size100QuadBlockChain, this->m_Size100QuadBlocks, EParticleType_Quad);
  this->CreateParticleGroups(4, 0xfa, this->m_Size250QuadBlockChain, this->m_Size250QuadBlocks, EParticleType_Quad);
  this->EndModelContainerCreation();
  return;
}

// 0x2178a8 CParticleEffectGFXMemoryManager::GetModelContainer
struct CAutoPtr_IModelContainer_int_ CParticleEffectGFXMemoryManager::GetModelContainer() {
  return CAutoPtr_IModelContainer_int_{(decltype(CAutoPtr_IModelContainer_int_::m_pPointer))((this->m_piParticlesMC).m_pPointer)};
}

// 0x2178b0 CParticleEffectGFXMemoryManager::CreateParticleEffectInstances
void CParticleEffectGFXMemoryManager::CreateParticleEffectInstances() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t uiCurEffectInst;
  link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *what;
  uint uiCurEffectInst;
  
  what = (link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)
         this->m_ParticleEffectInstances;
  uiCurEffectInst = 0;
  do {
    void_ri__chain__insert_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(*((link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *) &this->m_EffectInstanceChain), *(what));
    uiCurEffectInst = uiCurEffectInst + 1;
    what = what + 0xe;
  } while (uiCurEffectInst < 0x2d);
  return;
}

// 0x217910 CParticleEffectGFXMemoryManager::CreateParticleEmitterInstances
void CParticleEffectGFXMemoryManager::CreateParticleEmitterInstances() {
	// insert every emitter instance (PS2 stride 0x1b0 = sizeof(CEmitterInstance)) into the chain, in array order
	uint uiCurEmitterInst = 0;
	do {
		void_ri__chain__insert_CEmitterInstance__ri__chain__impl__DefaultGroupId_(*((link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *) &this->m_EmitterInstanceChain), this->m_ParticleEmitterInstances[uiCurEmitterInst]);
		uiCurEmitterInst = uiCurEmitterInst + 1;
	} while (uiCurEmitterInst < 0x5a);
	return;
}

// 0x217968 CParticleEffectGFXMemoryManager::BeginModelContainerCreation
void CParticleEffectGFXMemoryManager::BeginModelContainerCreation() {
  IModelContainer *pIVar1;
  
  pIVar1 = (IModelContainer *)((((IRenderer *)(_7hamster_g_aSingletons[4]))->CreateModelContainer((EModelContainer)(2), 0)).m_pPointer);
  (this->m_piParticlesMC).m_pPointer = pIVar1;
  (pIVar1)->BeginParticleGroupCreation();
  return;
}

// 0x2179c8 CParticleEffectGFXMemoryManager::CreateParticleGroups
void CParticleEffectGFXMemoryManager::CreateParticleGroups(uint32_t uiNumGroups, uint32_t uiNumParticles, TParticleEffectBlockChain &Chain, struct SParticleGroupHeader *pParticleGroupHeader, EParticleType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// uint uiCurGroup;
	auto *Chain__p = &Chain;
  uint uiCurGroup;
  
  uiCurGroup = 0;
  if (uiNumGroups != 0) {
    do {
      uiCurGroup = uiCurGroup + 1;
      this->CreateParticleGroup(uiNumParticles, *(Chain__p), pParticleGroupHeader, eType);
      pParticleGroupHeader = pParticleGroupHeader + 1;
    } while (uiCurGroup < uiNumGroups);
  }
  return;
}

// 0x217a60 CParticleEffectGFXMemoryManager::CreateParticleGroup
void CParticleEffectGFXMemoryManager::CreateParticleGroup(uint32_t uiNumParticles, TParticleEffectBlockChain &Chain, struct SParticleGroupHeader *pParticleGroupHeader, EParticleType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SParticleGroup ParticleGroup;
	// struct link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ &what;
	auto *Chain__p = &Chain;
  IModelContainer *pIVar1;
  PI_MODEL_HANDLE PVar3;
  SParticleGroup ParticleGroup;
  
  ParticleGroup.hMaterial.handle_m = 0;
  ParticleGroup.eType = EParticleType_Quad;
  pIVar1 = (this->m_piParticlesMC).m_pPointer;
  ParticleGroup.nNumParticles = uiNumParticles;
  PVar3 = (pIVar1)->AddParticleGroup(&ParticleGroup);
  pParticleGroupHeader->m_eType = eType;
  pParticleGroupHeader->m_uiNumParticles = uiNumParticles;
  (pParticleGroupHeader->m_hParticleModel).handle_m = PVar3.handle_m;
  void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)Chain__p), *((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)pParticleGroupHeader));
  this->m_uiTotalNumParticlesFree =
       this->m_uiTotalNumParticlesFree + pParticleGroupHeader->m_uiNumParticles;
  return;
}

// 0x217b08 CParticleEffectGFXMemoryManager::EndModelContainerCreation
void CParticleEffectGFXMemoryManager::EndModelContainerCreation() {
  IModelContainer *pIVar1;
  
  pIVar1 = (this->m_piParticlesMC).m_pPointer;
  (pIVar1)->EndParticleGroupCreation();
  return;
}

// 0x217b38 CParticleEffectGFXMemoryManager::AllocateEmitterMemory
bool CParticleEffectGFXMemoryManager::AllocateEmitterMemory(TEmitterInstanceChain &MemBlockChain) {
	auto *MemBlockChain__p = &MemBlockChain;
  link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *what;
  bool bVar1;
  
  what = (this->m_EmitterInstanceChain).m_next;
  bVar1 = false;
  if (what == (link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *) &this->m_EmitterInstanceChain) {
    bVar1 = (this->m_EmitterInstanceChain).m_prev == what;
  }
  if (!bVar1) {
    void_ri__chain__insert_CEmitterInstance__ri__chain__impl__DefaultGroupId_(*((link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)MemBlockChain__p), *(what));
  }
  return !bVar1;
}

// 0x217b88 CParticleEffectGFXMemoryManager::AllocateEffectMemory
bool CParticleEffectGFXMemoryManager::AllocateEffectMemory(TEffectInstanceChain &MemBlockChain) {
	auto *MemBlockChain__p = &MemBlockChain;
  link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *what;
  bool bVar1;
  
  what = (this->m_EffectInstanceChain).m_next;
  bVar1 = false;
  if (what == (link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *) &this->m_EffectInstanceChain) {
    bVar1 = (this->m_EffectInstanceChain).m_prev == what;
  }
  if (!bVar1) {
    void_ri__chain__insert_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(*((link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)MemBlockChain__p), *(what));
  }
  return !bVar1;
}

// 0x217bd8 CParticleEffectGFXMemoryManager::ReleaseParticleGroupBlocks
void CParticleEffectGFXMemoryManager::ReleaseParticleGroupBlocks(TParticleEffectBlockChain &MemBlockChain) {
	auto *MemBlockChain__p = &MemBlockChain;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *what;
  link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *plVar1;
  bool bVar2;
  uint32_t uVar3;
  
  while( true ) {
    what = MemBlockChain__p->m_next;
    bVar2 = false;
    if (what == (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)MemBlockChain__p) {
      bVar2 = (TParticleEffectBlockChain *)MemBlockChain__p->m_prev == MemBlockChain__p;
    }
    if (bVar2) break;
    plVar1 = what[1].m_next;
    if (plVar1 == (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)0x32) {
      void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size50QuadBlockChain), *(what));
      uVar3 = this->m_uiTotalNumParticlesFree + 0x32;
    }
    else if (plVar1 < (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)0x33) {
      if (plVar1 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)0x14) {
        return;
      }
      void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size20QuadBlockChain), *(what));
      uVar3 = this->m_uiTotalNumParticlesFree + 0x14;
    }
    else if (plVar1 == (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)0x64) {
      void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size100QuadBlockChain), *(what));
      uVar3 = this->m_uiTotalNumParticlesFree + 100;
    }
    else {
      if (plVar1 != (link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *)0xfa) {
        return;
      }
      void_ri__chain__insert_SParticleGroupHeader__ri__chain__impl__DefaultGroupId_(*((link_SParticleGroupHeader_ri__chain__impl__DefaultGroupId_ *) &this->m_Size250QuadBlockChain), *(what));
      uVar3 = this->m_uiTotalNumParticlesFree + 0xfa;
    }
    this->m_uiTotalNumParticlesFree = uVar3;
  }
  return;
}

// 0x217cf0 CParticleEffectGFXMemoryManager::ReleaseEmitterMemory
void CParticleEffectGFXMemoryManager::ReleaseEmitterMemory(struct CEmitterInstance &EmitterInst) {
	auto *EmitterInst__p = &EmitterInst;
  void_ri__chain__insert_CEmitterInstance__ri__chain__impl__DefaultGroupId_(*((link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)&this->m_EmitterInstanceChain), *((link_CEmitterInstance_ri__chain__impl__DefaultGroupId_ *)EmitterInst__p));
  return;
}

// 0x217d10 CParticleEffectGFXMemoryManager::ReleaseEffectMemory
void CParticleEffectGFXMemoryManager::ReleaseEffectMemory(struct CParticleEffectInstance &EffectInst) {
	auto *EffectInst__p = &EffectInst;
  void_ri__chain__insert_CParticleEffectInstance__ri__chain__impl__DefaultGroupId_(*((link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *) &this->m_EffectInstanceChain), *((link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *)EffectInst__p));
  return;
}

