// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Hamster/02.28_d4/Hamster/FileChunker/CChunkBuffer.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/FileChunker/CChunkBuffer.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c7328 CChunkBuffer::CChunkBuffer
CChunkBuffer::CChunkBuffer() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  size_t sVar1;
  a4 *paVar2;
  uint64_t *puVar3;
  fixed_list_node_pointers *pfVar4;
  int iVar5;
  uint64_t auStack_90 [16];
  uint32_t uStack_10;
  
  (this->m_registrations).c_.m_size = 0;
  pfVar4 = &(this->m_mModuleMap).m_list.m_end;
  sVar1 = (this->m_registrations).c_.m_size;
  puVar3 = auStack_90;

  (this->m_mModuleMap).m_list.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_mModuleMap;
  (this->m_mModuleMap).m_list.m_end.prev = pfVar4;
  iVar5 = sVar1 - 1;
  (this->m_mModuleMap).m_list.m_allocator.m_num_freed = 0;
  (this->m_mModuleMap).m_list.m_allocator.m_size = 0;
  (this->m_mModuleMap).m_list.m_end.next = pfVar4;
  (this->m_vAreYouDoneYet).m_size = 0;
  uStack_10 = 0;
  if (iVar5 != -1) {
    paVar2 = (a4 *)((this->m_vAreYouDoneYet).m_array + 0xf);
    do {
      paVar2 = paVar2 + 2;
      iVar5 = iVar5 + -1;
      *(uint64_t *)paVar2 = *puVar3;
      puVar3 = puVar3 + 1;
    } while (iVar5 != -1);
  }
  (this->opt_container_id).m_initialized = false;
}

