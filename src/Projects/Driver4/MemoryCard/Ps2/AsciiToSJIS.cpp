// STATUS: PORTED untested: 0x1db2b8(ASCII2SJIS: PS2 crashes on every random input - needs a >=64-byte sjis buffer; reviewed twice vs asm: 32-entry clear, signed char, unsigned range checks, delay-slot k=0x3f default, k-table index c-(k+0x1f), byte swap)
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/AsciiToSJIS.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/AsciiToSJIS.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1db2b8 ASCII2SJIS
void ASCII2SJIS(uint16 *sjis, char *ascii) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int stmp;
	// int stmp2;
	// int sjis_code;
	// int ascii_code;
	uint16 *clear = sjis;
	for (int i = 0x1f; i >= 0; i--) {
		*clear = 0;
		clear++;
	}
	while (*ascii != '\0') {
		int asciiCode = (int)(signed char)*ascii;
		ascii++;
		int tableIndex = 0; // ascii_table row: 0 digits, 1 upper case, 2 lower case
		int kTableBase = 0; // != 0: punctuation, looked up in ascii_k_table
		if ((unsigned int)(asciiCode - 0x20) < 0x10) {
			kTableBase = 1;
		} else if ((unsigned int)(asciiCode - 0x30) < 10) {
			// digit: ascii_table[0]
		} else if ((unsigned int)(asciiCode - 0x3a) < 7) {
			kTableBase = 0xb;
		} else if ((unsigned int)(asciiCode - 0x41) < 0x1a) {
			tableIndex = 1;
		} else if ((unsigned int)(asciiCode - 0x5b) < 6) {
			kTableBase = 0x25;
		} else if ((unsigned int)(asciiCode - 0x61) < 0x1a) {
			tableIndex = 2;
		} else {
			kTableBase = 0x3f;
			if ((unsigned int)(asciiCode - 0x7b) >= 4) {
				asciiCode = 0x3f; // unknown character -> '?'
				kTableBase = 0xb;
			}
		}
		unsigned int sjisCode;
		if (kTableBase != 0) {
			sjisCode = (unsigned short)ascii_k_table[asciiCode - (kTableBase + 0x1f)];
		} else {
			sjisCode = ((unsigned int)(unsigned short)ascii_table[tableIndex][0] + asciiCode) -
			           (unsigned int)(unsigned short)ascii_table[tableIndex][1];
		}
		sjisCode &= 0xffff;
		*sjis = (uint16)(((sjisCode >> 8) & 0xff) | ((sjisCode & 0xff) << 8)); // big-endian SJIS
		sjis++;
	}
}

