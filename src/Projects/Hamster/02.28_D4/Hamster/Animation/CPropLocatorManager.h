// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Animation/CPropLocatorManager.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Animation/CPropLocatorManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c64e8 CPropLocatorManager::GetPropLocator
struct CAutoPtr_const_CPropLocator_int_ CPropLocatorManager::GetPropLocator(EPropLocatorType type) {
  CAutoPtr_const_CPropLocator_int_ CVar1;
  
  CVar1 = (this)->GetPropLocator((uint32)type); // PS2: virtual slot 4 = GetPropLocator(uint32 PropLocatorID)
  return CAutoPtr_const_CPropLocator_int_{(decltype(CAutoPtr_const_CPropLocator_int_::m_pPointer))((CPropLocator *)((CVar1).m_pPointer))};
}

// 0x3c6510 CPropLocatorManager::GetCount
uint32 CPropLocatorManager::GetCount() {
  return (this->m_PropLocatorVector).m_size;
}

