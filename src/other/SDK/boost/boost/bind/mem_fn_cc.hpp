// STATUS: PARTIAL boost::mem_fn: PS2 pointer-to-member is 8 bytes, PC is 16 (dpl mf0 layout); bodies copy it, tester cannot map the return
// note (2026-12-11): tester now passes the 8-byte pmf in its register (DImode) and __delta/__index match; the only diff left is __pfn: a random 32-bit garbage function pointer in the input that no native function maps to (port 0x0)
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: dpl.h/tester: pointer-to-member argument is 8 bytes on PS2 (passed in $a1) vs 16 bytes on PC (dpl_anon_0); return copy cannot match test input mapping
// bucket: manual   PS2 file: other/SDK/boost/boost/bind/mem_fn_cc.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/boost/boost/bind/mem_fn_cc.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3beba0 boost::_mfi::mf0<bool, CitySpoolBuffer> boost::mem_fn<bool, CitySpoolBuffer>
struct mf0_bool_CitySpoolBuffer_ boost___mfi__mf0_bool__CitySpoolBuffer__boost__mem_fn_bool__CitySpoolBuffer_(dpl_anon_0 f) {
	// locals in the PS2 build (incl. inlined callees):
	// dpl_anon_0 f;
	// PS2 asm: the 8-byte pointer-to-member is copied to the returned storage unchanged
	mf0_bool_CitySpoolBuffer_ result;
	memcpy((void *)&result, (const void *)&f, sizeof(result));
	return result;
}

// 0x3c2430 boost::_mfi::mf0<void, SpoolManagerBufferHandler> boost::mem_fn<void, SpoolManagerBufferHandler>
struct mf0_void_SpoolManagerBufferHandler_ boost___mfi__mf0_void__SpoolManagerBufferHandler__boost__mem_fn_void__SpoolManagerBufferHandler_(dpl_anon_1 f) {
	// locals in the PS2 build (incl. inlined callees):
	// dpl_anon_1 f;
	// PS2 asm: the 8-byte pointer-to-member is copied to the returned storage unchanged
	mf0_void_SpoolManagerBufferHandler_ result;
	memcpy((void *)&result, (const void *)&f, sizeof(result));
	return result;
}

