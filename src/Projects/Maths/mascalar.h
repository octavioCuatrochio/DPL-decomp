// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Maths/mascalar.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/mascalar.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x38b468 maSin
MAreal maSin(MAreal x) {
	// locals in the PS2 build (incl. inlined callees):
	// int128_t vec1;
	return vu0_sin(x);
}

// 0x38b488 maCos
MAreal maCos(MAreal x) {
	// locals in the PS2 build (incl. inlined callees):
	// int128_t vec1;
	return vu0_cos(x);
}

