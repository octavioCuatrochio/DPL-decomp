// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/CAutoPtr_extensions.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/CAutoPtr_extensions.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3ca3b8 hamster::CAutoPtr<Input_impl, int> hamster::addr<Input_impl>
struct CAutoPtr_Input_impl_int_ hamster__CAutoPtr_Input_impl__int__hamster__addr_Input_impl_(struct CAutoObject_Input_impl_ &obj) {
	auto *obj__p = &obj;
  return CAutoPtr_Input_impl_int_{(decltype(CAutoPtr_Input_impl_int_::m_pPointer))((Input_impl *)obj__p)};
}

// 0x3ca3c0 hamster::CAutoPtr<Input_impl, int> hamster::addr<Input_impl>
struct CAutoPtr_const_Input_impl_int_ hamster__CAutoPtr_Input_impl__int__hamster__addr_Input_impl___c(struct CAutoObject_Input_impl_ &obj) {
	// const overload (addr<Input_impl>(CAutoObject<Input_impl> const &)): asm `move $2,$4`, returns its argument
	return CAutoPtr_const_Input_impl_int_{(Input_impl *)&obj};
}

