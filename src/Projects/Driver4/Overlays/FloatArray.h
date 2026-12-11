// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/FloatArray.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/FloatArray.h
#include "dpl.h"

// 0x3acc90 FloatArray::~FloatArray
FloatArray::~FloatArray() {
	// empty in original: the compiler resets the vptrs and deletes `this` when (__in_chrg & 1).
}

// 0x3accc0 FloatArray::GetValue
float FloatArray::GetValue() {
	return this->m_cValue.target;
}
