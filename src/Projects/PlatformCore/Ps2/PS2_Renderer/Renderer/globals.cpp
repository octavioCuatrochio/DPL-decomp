// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/globals.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/globals.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x333138 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x333178 _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_globals.cppgsaaaa
void _GLOBAL__I_z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_globals_cppgsaaaa() {
	// inlined static initialisation (0x333138, initialize = 1, priority 0xffff)
	AP_SET4(sunTint.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	AP_SET4(ambientTint.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
}

