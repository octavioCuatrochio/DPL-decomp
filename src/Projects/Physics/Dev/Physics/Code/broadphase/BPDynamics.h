// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPDynamics.h
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPDynamics.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3da5f0 BPDynamics::GetNextSOCLPair
unsigned int BPDynamics::GetNextSOCLPair(struct BPObjectPair **p1) {
	if (m_soclIndex < m_soclCount) {
		*p1 = &m_soclPairs[m_soclIndex];
		m_soclIndex = m_soclIndex + 1;
		return 1;
	}
	*p1 = nullptr;
	return 0;
}

