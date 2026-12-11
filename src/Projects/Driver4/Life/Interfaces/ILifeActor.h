// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/Interfaces/ILifeActor.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Interfaces/ILifeActor.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a1bf8 ILifeActor::CreateInstance
struct CAutoPtr_ISpoolableMissionObject_int_ ILifeActor::CreateInstance() {
	// base implementation: no instance (null pointer)
	return CAutoPtr_ISpoolableMissionObject_int_{nullptr};
}

