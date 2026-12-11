// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Input/InputMap.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Input/InputMap.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c9cc8 CInputMap::CInputMap
CInputMap::CInputMap() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar1 = &(this->test).m_list.m_end;
  pfVar2 = &(this->m_mButtons).m_list.m_end;
  pfVar3 = &(this->m_mSticks).m_list.m_end;
  pfVar4 = &(this->m_mGeneric).m_list.m_end;

  (this->test).m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)&this->test;
  (this->test).m_list.m_end.prev = pfVar1;
  (this->m_mButtons).m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_mButtons;
  (this->m_mButtons).m_list.m_end.prev = pfVar2;
  (this->m_mSticks).m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_mSticks;
  (this->m_mSticks).m_list.m_end.prev = pfVar3;
  (this->m_mGeneric).m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_mGeneric;
  (this->m_mGeneric).m_list.m_end.prev = pfVar4;
  (this->test).m_list.m_allocator.m_num_freed = 0;
  (this->test).m_list.m_allocator.m_size = 0;
  (this->test).m_list.m_end.next = pfVar1;
  (this->m_mButtons).m_list.m_allocator.m_num_freed = 0;
  (this->m_mButtons).m_list.m_allocator.m_size = 0;
  (this->m_mButtons).m_list.m_end.next = pfVar2;
  (this->m_mSticks).m_list.m_allocator.m_num_freed = 0;
  (this->m_mSticks).m_list.m_allocator.m_size = 0;
  (this->m_mSticks).m_list.m_end.next = pfVar3;
  (this->m_mGeneric).m_list.m_allocator.m_num_freed = 0;
  (this->m_mGeneric).m_list.m_allocator.m_size = 0;
  (this->m_mGeneric).m_list.m_end.next = pfVar4;
  (this->m_getButton).m_vInputs.m_size = 0;
  (this->m_getStick).m_vInputs.m_size = 0;
}

