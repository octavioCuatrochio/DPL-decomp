// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/LifeProgression.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeProgression.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a0888 CLifeProgression::~CLifeProgression
CLifeProgression::~CLifeProgression() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// empty in original (behaviourally)
	// PS2: count-down loops over m_incidentalEvents, m_waitingToLogicStop and m_activeLifeEvents destroying
	// trivially-destructible elements (no observable effect), then `__in_chrg & 1 -> delete` (C++'s job).
}

