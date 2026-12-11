// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/Interfaces/Instances/ILifeInstance_Character.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Interfaces/Instances/ILifeInstance_Character.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a2f28 ILifeInstance_Character::~ILifeInstance_Character
ILifeInstance_Character::~ILifeInstance_Character() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

	// empty in original (behaviourally)
	// PS2: vtable pointer stores, then ~CharacterInstanceActorInterfaces(this + 0xc, 0): C++ runs that base
	// destructor implicitly after this body. `__in_chrg & 1 -> delete` is C++ delete's job.
}

// 0x3a3008 ILifeInstance_Character::ILifeInstance_Character
ILifeInstance_Character::ILifeInstance_Character() {
	// empty in original (behaviourally)
	// PS2: vtable pointer stores and the CharacterInstanceActorInterfaces(this + 0xc) base constructor call,
	// which C++ runs implicitly before this body.
}

// 0x3a32a0 CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces
CharacterInstanceActorInterfaces::~CharacterInstanceActorInterfaces() {
	// empty in original (behaviourally)
	// PS2: eight IInterface vtable pointer stores and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3a32f0 CharacterInstanceActorInterfaces::CharacterInstanceActorInterfaces
CharacterInstanceActorInterfaces::CharacterInstanceActorInterfaces() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

