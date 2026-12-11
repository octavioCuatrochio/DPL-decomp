// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/Interfaces/Instances/ILifeInstance_Vehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Interfaces/Instances/ILifeInstance_Vehicle.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a3358 ILifeInstance_Vehicle::~ILifeInstance_Vehicle
ILifeInstance_Vehicle::~ILifeInstance_Vehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

	// empty in original (behaviourally)
	// PS2: vtable pointer stores, then ~VehicleInstanceActorInterfaces(this + 0xc, 0): C++ runs that base
	// destructor implicitly after this body. `__in_chrg & 1 -> delete` is C++ delete's job.
}

// 0x3a34f0 ILifeInstance_Vehicle::ILifeInstance_Vehicle
ILifeInstance_Vehicle::ILifeInstance_Vehicle() {
	// empty in original (behaviourally)
	// PS2: vtable pointer stores and the VehicleInstanceActorInterfaces(this + 0xc) base constructor call,
	// which C++ runs implicitly before this body.
}

// 0x3a36d8 VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces
VehicleInstanceActorInterfaces::~VehicleInstanceActorInterfaces() {
	// empty in original (behaviourally)
	// PS2: IInterface vtable pointer stores and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3a3750 VehicleInstanceActorInterfaces::VehicleInstanceActorInterfaces
VehicleInstanceActorInterfaces::VehicleInstanceActorInterfaces() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

