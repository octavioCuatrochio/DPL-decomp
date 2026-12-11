// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/GameState/CInGameMovie.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CInGameMovie.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39c678 CInGameMovie::~CInGameMovie
CInGameMovie::~CInGameMovie() {
	// empty in original (behaviourally)
	// PS2: only the IInterface vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

