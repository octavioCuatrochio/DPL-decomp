// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/InputMap/CSIM_detail.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/InputMap/CSIM_detail.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b58d8 CSIM_detail::impl::Reconnect
void CSIM_detail__impl::Reconnect() {
  (((InputManager *)&this->m_manager))->InputManager::Reconnect();
  return;
}

// 0x3b58f8 CSIM_detail::impl::Reconnect
void CSIM_detail__impl::Reconnect(struct CAutoPtr_const_Input_impl_int_ input) {
  (((InputManager *)&this->m_manager))->InputManager::Reconnect(input);
  return;
}

// 0x3b5918 CSIM_detail::impl::get_input
struct CAutoPtr_const_Input_impl_int_ CSIM_detail__impl::get_input(EInputAction eAction) {
  CAutoPtr_const_Input_impl_int_ CVar1;
  
  CVar1 = ((InputManager *)((InputManager *)&this->m_manager))->InputManager::get_input(eAction);
  return CAutoPtr_const_Input_impl_int_{(decltype(CAutoPtr_const_Input_impl_int_::m_pPointer))(CVar1.m_pPointer)};
}

