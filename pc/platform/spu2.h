// SPU2 (the PS2 sound processor) for the PC build: 2 cores x 24 voices playing PS-ADPCM out of 2 MB of sound RAM,
// with ADSR envelopes, loop points, ENDX and the IRQ address, mixed to 48 kHz stereo. Driven through the libsd
// interface (sceSdSetParam / SetSwitch / SetAddr / SetCoreAttr entries) by the IOP emulation (iop.cpp).
#pragma once
#include <cstdint>

namespace spu2 {

void reset();
uint8_t *ram();                         // 2 MB sound RAM, byte addressed

// libsd entries: core = entry & 1, voice = (entry >> 1) & 0x1f, register = entry >> 8
void set_param(uint32_t entry, uint32_t value);
uint32_t get_param(uint32_t entry);
void set_switch(uint32_t entry, uint32_t value);
uint32_t get_switch(uint32_t entry);
void set_addr(uint32_t entry, uint32_t value);   // byte addresses
uint32_t get_addr(uint32_t entry);
void set_core_attr(uint32_t entry, uint32_t value);
uint32_t get_core_attr(uint32_t entry);
void set_effect_mode(int core, uint32_t mode, int depthL, int depthR, int delay, int feedback);
void set_effect_params(int core, int depthL, int depthR, int delay, int feedback);

// IRQ: called (from inside mix) when a voice reads the IRQ address of a core with its IRQ enabled
void set_irq_callback(void (*cb)(int coreBits));

// mix n stereo frames (48 kHz) into out (interleaved L R)
void mix(int16_t *out, int n);

}  // namespace spu2
