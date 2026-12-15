// The game-struct side of pc/platform/sdk.cpp (needs dpl.h, which sdk.cpp cannot include).
#include "dpl.h"
#include <cstdlib>
#include <cstring>

extern "C" void pc_sdk_fill_cdlfile(void *p, uint32_t lsn, uint32_t size, const char *name) {
	sceCdlFILE *fp = (sceCdlFILE *)p;
	fp->lsn = lsn;
	fp->size = size;
	memset(fp->name, 0, sizeof fp->name);
	strncpy(fp->name, name, sizeof fp->name - 1);
}

// An RPC client is bound once the SIF fills its server pointer: any non-null value (the PC has no IOP server
// structure; the emulated servers are looked up by request id).
static struct _sif_serve_data g_pc_serve_placeholder;
extern "C" void pc_sdk_bind_client(void *client) {
	((sceSifClientData *)client)->serve = &g_pc_serve_placeholder;
}

// The dongle check (MCProtection.cpp MemCardProtection, called at the end of InitPlatform): it polls the Datel dongle
// card in port 1 for the encrypted "PADDING" file, and on success loads the real SOUNDM.IRX from it. The PC has no
// dongle and needs no IOP sound driver (pc/platform/iop.cpp), so it is bypassed exactly as the dongle-free PS2 build
// (ps2iso/dongle_free/FF17FA9E.pnach) does: return true at once. Running it instead spins 10000 tries against the
// empty port and steps CGamepad's shared padDelay counter 10001 times, which shifts the frame every later pad read
// lands in. DPL_PC_RUN_PROTECTION=1 runs the original.
extern "C" bool __real__Z17MemCardProtectionv();
extern "C" bool __wrap__Z17MemCardProtectionv() {
	if (getenv("DPL_PC_RUN_PROTECTION")) return __real__Z17MemCardProtectionv();
	return true;
}
