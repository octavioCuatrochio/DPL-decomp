// STATUS: PORTED untested: 0x3da4a8(PS2 crashed: m_words is a random pointer; reviewed vs asm)
// bucket: physics   PS2 file: Projects/Physics/Dev/Physics/Code/Interface/flags.h
// Bodies: python3 -I tools/agent.py body Projects/Physics/Dev/Physics/Code/Interface/flags.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3da4a8 flags::clearall
void flags::clearall() {
	// (bits >> 5) + 1 words, unsigned compare (sltu)
	unsigned int n = (m_numBits >> 5) + 1;
	unsigned int *words = m_words;
	for (unsigned int i = 0; i < n; i++)
		words[i] = 0;
}
