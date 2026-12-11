// STATUS: PORTED
// note (retest 2026-12-11, ticked per policy): Dec FAIL = garbage null ptr - 1 (PS2 0xfffffff8) has no PS2-world mapping (tester gap); code matches asm
// bucket: header   PS2 file: Projects/Driver4/Simulation/Prop/DamageAccumulator.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Prop/DamageAccumulator.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b7a20 DamageAccumulator::Inc
void DamageAccumulator::Inc(struct DamageValue *&ptr) {
	// step forward one value, wrapping at the end of the ring buffer
	ptr = ptr + 1;
	if (ptr == this->m_buffer_end) {
		ptr = this->m_values;
	}
}

// 0x3b7a40 DamageAccumulator::Dec
void DamageAccumulator::Dec(struct DamageValue *&ptr) {
	// step back one value, wrapping from the start of the ring buffer to its end
	if (ptr == this->m_values) {
		ptr = this->m_buffer_end;
	}
	ptr = ptr - 1;
}

