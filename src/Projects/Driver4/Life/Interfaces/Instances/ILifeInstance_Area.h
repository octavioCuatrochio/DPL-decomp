// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/Interfaces/Instances/ILifeInstance_Area.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Interfaces/Instances/ILifeInstance_Area.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a2a70 ILifeInstance_Area::~ILifeInstance_Area
ILifeInstance_Area::~ILifeInstance_Area() {
	// empty in original (behaviourally)
	// PS2: six vtable pointer stores (no PC equivalent), then ~IZoneInstance(this, __in_chrg), which C++
	// runs implicitly after this body as the base-class destructor.
}

