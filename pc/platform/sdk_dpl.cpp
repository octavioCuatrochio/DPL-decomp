// The game-struct side of pc/platform/sdk.cpp (needs dpl.h, which sdk.cpp cannot include).
#include "dpl.h"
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
