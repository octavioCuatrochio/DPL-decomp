// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/SlideTexture.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/SlideTexture.h
#include "dpl.h"

// 0x3acd88 SlideTexture::~SlideTexture
SlideTexture::~SlideTexture() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}

// 0x3acdb8 SlideTexture::GetValue
float SlideTexture::GetValue() {
	return m_fValue.target;
}
