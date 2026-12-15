// The PS2 IPU's intra decode (IDEC) for the PC build: an XAV movie frame (MovieFrame::startFrameDma: 8 flag bits,
// then MPEG-2 intra macroblocks) -> RGBA (PS2 alpha, 0x80 = opaque), as FDEC/IDEC/CSC produce it on the console.
#pragma once
#include <cstdint>

namespace ipu {

// decode a w x h frame (multiples of 16) into rgba[w * h]; false when the bitstream is malformed
bool decode_frame(const uint8_t *data, uint32_t size, int w, int h, uint32_t *rgba);

}  // namespace ipu
