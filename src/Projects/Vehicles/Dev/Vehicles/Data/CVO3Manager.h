// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Data/CVO3Manager.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Data/CVO3Manager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3cc260 CVO3Manager::~CVO3Manager
CVO3Manager::~CVO3Manager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_void____12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IChunkDataModule_int__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar2 = &(this->m_VO3Store).m_list.m_end;
  pfVar1 = (this->m_VO3Store).m_list.m_end.next;
  if (pfVar1 == pfVar2) {
    pfVar1 = (this->m_lModules).m_end.next;
  }
  else {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
    pfVar1 = (this->m_lModules).m_end.next;
  }
  pfVar2 = &(this->m_lModules).m_end;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }

  return;
}

// 0x3cf238 CVO3Module::~CVO3Module
CVO3Module::~CVO3Module() {

  return;
}

