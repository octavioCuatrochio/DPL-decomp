// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/IntegerArray.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/IntegerArray.h
#include "dpl.h"

// 0x3acd50 IntegerArray::~IntegerArray
IntegerArray::~IntegerArray() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}

// 0x3acd80 IntegerArray::GetValue
float IntegerArray::GetValue() {
	return m_fValue;
}
