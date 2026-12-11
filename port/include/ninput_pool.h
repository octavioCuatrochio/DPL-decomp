// PC glue: NHamsterInput wrappers (CGetInput_*::operator()) are placement-allocated from the NHamsterInput::CAllocation
// pool. Their PS2 deleting destructor (e.g. asm 0x3c42b0) runs the destructor, then singleton<CAllocation>::get() and
// CAllocation::Deallocate(this): the class operator delete that dpl.h cannot declare. Use this instead of `delete`.
#pragma once
#include "dpl.h"

static inline void ninput_pooled_delete(struct IInput *in) {
	void *full = dynamic_cast<void *>(in);
	in->~IInput();
	NHamsterInput__CAllocation::get().Deallocate(full);
}
