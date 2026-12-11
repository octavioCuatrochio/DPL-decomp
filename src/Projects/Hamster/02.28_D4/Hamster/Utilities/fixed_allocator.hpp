// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Utilities/fixed_allocator.hpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Utilities/fixed_allocator.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c46e0 in_range__H1ZUi_15fixed_allocatorRCX01N21_b
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end) {
  bool bVar1;
  
  bVar1 = false;
  if (begin <= test) {
    bVar1 = test < end;
  }
  return bVar1;
}

