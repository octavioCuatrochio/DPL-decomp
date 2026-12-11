// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Simulation/ResidentArea/ResidentArea.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/ResidentArea/ResidentArea.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b5aa0 ResidentAreaClass::~ResidentAreaClass
ResidentAreaClass::~ResidentAreaClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaDependantDataClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar2 = &(this->m_residentAreaDependantDataList).m_end;
  pfVar1 = (this->m_residentAreaDependantDataList).m_end.next;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }
  return;
}

