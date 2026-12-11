// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Physics/Dev/physics/code/broadphase/bpstaticoverlap.h
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/physics/code/broadphase/bpstaticoverlap.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b3b70 BPStaticOverlaps::Reset
void BPStaticOverlaps::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// MAint i;
  int level;
  
  level = 0;
  this->m_LastResetRegisterCounter = g_ResetRegisterCounter;
  do {
    this->ResetLevel(level);
    level = level + 1;
  } while (level < 0x10);
  this->m_HighestActiveLevel = -1;
  return;
}

// 0x3b3bd0 BPStaticOverlaps::ResetLevel
void BPStaticOverlaps::ResetLevel(MAint level) {
	// locals in the PS2 build (incl. inlined callees):
	// MAint i;
	// MAint index;
	// MAint elementindex;
	this->m_HighestActiveLevel = level;
	if (level == 0) {
		this->m_FirstFreeOverlapAtLevel[0] = 0;
		this->m_HighestActiveLevel = -1;
		this->m_FirstFreeNodeAtLevel[0] = 0;
		this->m_LowestParentAtThisLevel[0] = 0;
	} else {
		this->m_FirstFreeOverlapAtLevel[level] = this->m_FirstFreeOverlapAtLevel[level - 1];
		this->m_FirstFreeNodeAtLevel[level] = this->m_FirstFreeNodeAtLevel[level - 1];
		this->m_LowestParentAtThisLevel[level] = level - 1;
	}
	int firstFree = this->m_FirstFreeOverlapAtLevel[level];
	int idx = firstFree >> 5;
	if ((firstFree & 0x1f) != 0) {
		idx = idx + 1;
	}
	if (idx < 0x10 && this->m_OverlapArray.m_Elements[idx] != nullptr) {
		BPPairListElement **slot = &this->m_OverlapArray.m_Elements[idx];
		do {
			idx = idx + 1;
			g_pOverlapPairsPool->FreeElement(*slot);
			*slot = nullptr;
			slot = slot + 1;
		} while (idx < 0x10 && *slot != nullptr);
	}
}

