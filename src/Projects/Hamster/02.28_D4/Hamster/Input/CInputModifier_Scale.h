// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_Scale.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_Scale.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c4c48 CInputModifier_Scale<RemappedInput> InputModifier_Scale<RemappedInput>
struct CInputModifier_Scale_RemappedInput_ CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(struct RemappedInput &src, float fScale) {
	// PS2: copy ctor of the RemappedInput (raw pointer copy, the CAutoPtr has no extra work), then fScale at +4
	struct CInputModifier_Scale_RemappedInput_ result;
	result.m_input.impl_.m_pPointer = src.impl_.m_pPointer;
	result.m_fScale = fScale;
	return result;
}

