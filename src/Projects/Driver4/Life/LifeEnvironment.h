// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/LifeEnvironment.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeEnvironment.h
#include "dpl.h"

// 0x39f858 CLifeEnvironment::~CLifeEnvironment
CLifeEnvironment::~CLifeEnvironment() {
	// empty in original: only member destructors (the three CLifeMood members, the m_moods
	// array in reverse order, m_fileParser), which C++ runs itself in the same order.
}
