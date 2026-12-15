// GS local memory addressing (the PS2 Graphics Synthesizer's swizzled 4 MB VRAM), for decoding PS2 textures on the
// CPU: a texture is replayed exactly as the game uploads it (BITBLTBUF/TRXREG host->local transfers in the upload
// format) and read back in the format its TEX0 register names. Data conversion only: no GS rendering.
#pragma once
#include <cstdint>

namespace gsmem {

enum Psm : uint32_t { PSMCT32 = 0x00, PSMCT16 = 0x02, PSMT8 = 0x13, PSMT4 = 0x14 };

struct Memory {
	uint8_t bytes[4 * 1024 * 1024];
	// host -> local transfer of a w x h rectangle at (0,0) of the buffer (bp in 256-byte blocks, bw in 64 pixels)
	void upload(Psm psm, uint32_t bp, uint32_t bw, uint32_t w, uint32_t h, const void *data, uint32_t sizeBytes);
	void write32(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t v);
	void write16(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint16_t v);
	uint32_t read32(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const;
	uint16_t read16(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const;
	uint8_t read8(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const;
	uint8_t read4(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const;
};

bool self_test();   // the tables are permutations, and the 8-bit-in-32-bit swizzle round trips

}  // namespace gsmem
