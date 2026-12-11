// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/Interfaces/ISpoolableMissionObject.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Interfaces/ISpoolableMissionObject.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a3260 ISpoolableMissionObject::~ISpoolableMissionObject
ISpoolableMissionObject::~ISpoolableMissionObject() {
	// empty in original (behaviourally)
	// PS2: only the IInterface vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3a3290 ISpoolableMissionObject::GetOwnerLifeEventID
int ISpoolableMissionObject::GetOwnerLifeEventID() {
  return -1;
}

// 0x3a3298 ISpoolableMissionObject::SetOwnerLifeEventID
void ISpoolableMissionObject::SetOwnerLifeEventID(int unused0) {
	// empty in original
}

