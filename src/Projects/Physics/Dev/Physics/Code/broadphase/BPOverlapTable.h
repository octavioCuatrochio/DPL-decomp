// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/broadphase/BPOverlapTable.h
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/broadphase/BPOverlapTable.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3da648 BPOverlapTable::GetOverlapTableIndex
int BPOverlapTable::GetOverlapTableIndex(unsigned char p1, unsigned char p2) {
	// index of the pair (hi, lo) in a triangular table: hi*(hi-1)/2 + lo, hi = the larger id
	uint32 hi = p1;
	uint32 lo = p2;
	if (hi < lo) {
		hi = p2;
		lo = p1;
	}
	int n = (int)(hi * (hi - 1));
	return (int)((uint32)(n / 2) + lo); // signed /2 (srl 31 + sra 1)
}

