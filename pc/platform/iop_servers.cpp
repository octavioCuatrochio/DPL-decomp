// The IOP side of the game's SIF RPC servers (the game's own IRX modules, not part of the port), reimplemented for
// the PC build. Called by sceSifCallRpc (sdk.cpp): `recv` receives the reply, as the SIF DMA did.
//   0x27f81031  sound          (SoundPS2.cpp)
//   0x27f81033  music / movie  (CMusicPS2.cpp, CMoviePS2.cpp)
//   0x27f81035  bank loader    (CBankLoaderPS2.cpp)
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" unsigned char *pc_iop_ram();

namespace {
bool verbose() { static int v = getenv("DPL_PC_VERBOSE") ? 1 : 0; return v; }
uint8_t *iop(uint32_t addr) { return pc_iop_ram() + (addr & 0x1fffff); }
void reply_word(void *recv, int rsize, uint32_t v) { if (recv && rsize >= 4) memcpy(recv, &v, 4); }

int bank_server(uint32_t fno, const void *send, int ssize, void *recv, int rsize) {
	if (fno == 0x1000000) {             // SPU transfer status: 1 = done
		reply_word(recv, rsize, 1);
		return 0;
	}
	uint32_t cmd = fno >> 24;
	if (cmd == 0 || cmd == 6) {         // upload bank (fno & 0xffffff) from the IOP copy at send[0]
		uint32_t header = 0;
		if (send && ssize >= 4) memcpy(&header, send, 4);
		const uint8_t *b = iop(header);
		if (verbose()) {
			fprintf(stderr, "dpl_pc: iop bank %u at 0x%x:", fno & 0xffffff, header);
			for (int i = 0; i < 64; i++) fprintf(stderr, "%s%02x", i % 4 ? "" : " ", b[i]);
			fprintf(stderr, "\n");
		}
		if (recv && rsize > 0) memset(recv, 0, (size_t)rsize);
		reply_word(recv, rsize, 1);
		return 0;
	}
	if (recv && rsize > 0) memset(recv, 0, (size_t)rsize);
	return 0;
}
}  // namespace

extern "C" bool pc_iop_call(uint32_t sid, uint32_t fno, const void *send, int ssize, void *recv, int rsize);

extern "C" int pc_iop_rpc(uint32_t server, uint32_t fno, const void *send, int ssize, void *recv, int rsize) {
	// the game's sound module (SOUNDM.IRX) runs in the IOP emulation (iop.cpp); without it, the stand-ins below
	if (!getenv("DPL_PC_NO_IOP") && pc_iop_call(server, fno, send, ssize, recv, rsize)) return 0;
	switch (server) {
	case 0x27f81035: return bank_server(fno, send, ssize, recv, rsize);
	default:
		if (verbose()) {
			static uint32_t seen[64]; static int n = 0;
			uint32_t key = server ^ (fno & 0xff000000);
			bool fresh = true;
			for (int i = 0; i < n; i++) fresh &= seen[i] != key;
			if (fresh && n < 64) { seen[n++] = key; fprintf(stderr, "dpl_pc: iop rpc 0x%x fno 0x%x (not emulated)\n", server, fno); }
		}
		if (recv && rsize > 0) memset(recv, 0, (size_t)rsize);
		return 0;
	}
}
