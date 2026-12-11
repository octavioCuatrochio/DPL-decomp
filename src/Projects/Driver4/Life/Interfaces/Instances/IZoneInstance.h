// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/Interfaces/Instances/IZoneInstance.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Interfaces/Instances/IZoneInstance.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a1e20 IZoneInstance::~IZoneInstance
IZoneInstance::~IZoneInstance() {
	// empty in original (behaviourally)
	// PS2: six IInterface vtable pointer stores and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3a2938 IZoneInstance::IZoneInstance
IZoneInstance::IZoneInstance() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

