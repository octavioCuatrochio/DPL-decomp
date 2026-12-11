// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Spooling/CitySpoolLoader.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/CitySpoolLoader.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <new>

// 0x3beb18 CitySpoolLoader::CitySpoolLoader
CitySpoolLoader::CitySpoolLoader() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  // m_cityFileChunker: its constructor runs first (member initialisation)
  fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_ from;
  fuz_inline::init(from);
  // m_buffers.c_ is built as a copy of the empty temporary
  new (&m_buffers.c_) fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_(from);
  // the temporary's destructor loop over its (empty) list does nothing
  m_vBusyBuffers.m_size = 0;
}

// 0x3c1c58 CitySpoolLoader::~CitySpoolLoader
CitySpoolLoader::~CitySpoolLoader() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar2 = &(this->m_buffers).c_.m_end;
  pfVar1 = (this->m_buffers).c_.m_end.next;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }

  return;
}

