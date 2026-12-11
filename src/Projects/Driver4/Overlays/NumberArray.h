// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/NumberArray.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/NumberArray.h
#include "dpl.h"

// 0x3accc8 NumberArray::~NumberArray
NumberArray::~NumberArray() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}

// 0x3accf8 NumberArray::Initialise
void NumberArray::Initialise(float unused0) {
	// empty in original
}

// 0x3acd00 NumberArray::AddValue
void NumberArray::AddValue(float unused0) {
	// empty in original
}

// 0x3acd08 NumberArray::SetValue
void NumberArray::SetValue(float unused0) {
	// empty in original
}

// 0x3acd10 NumberArray::GetValue
float NumberArray::GetValue() {
	return 0.0f;
}

// 0x3acd20 NumberArray::Update
void NumberArray::Update() {
	// empty in original
}
