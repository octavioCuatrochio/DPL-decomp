// ps2_data.h: PS2 game data blobs (chunk files) loaded in place.
// Their headers hold 32-bit offsets that the PS2 code relocates to pointers IN PLACE (same 4 bytes).
// dpl.h keeps those fields in the 4-byte PS2 form (uint32_t); ports relocate and dereference through these helpers.
// PORT CONSTRAINT: a relocated pointer is stored in 32 bits, so the PC build must load data chunks below 4 GB
// (the behaviour tester's object arena is). A later loader that converts the format changes only this file.
#pragma once
#include <cstdint>

// offset `off` from `base` as the 32-bit value the PS2 stores in place of the offset
inline uint32_t dpl_reloc32(const void *base, uint32_t off) {
	return (uint32_t)(uintptr_t)((const char *)base + off);
}
// a relocated 32-bit field (dpl_reloc32's value) as a pointer
template <class T> inline T *dpl_ptr32(uint32_t v) { return (T *)(uintptr_t)v; }
// offset `off` from `base` as a typed pointer (no in-place store)
template <class T> inline T *dpl_reloc(const void *base, uint32_t off) {
	return (T *)((const char *)base + off);
}
// a pointer as the 32-bit word the PS2 keeps for it (in-place data, free-list links in raw memory)
inline uint32_t dpl_word32(const void *p) { return (uint32_t)(uintptr_t)p; }
// raw (possibly unaligned) PS2 memory: store / load a 32-bit pointer word at `at`
inline void dpl_store32(void *at, const void *p) { uint32_t v = dpl_word32(p); __builtin_memcpy(at, &v, 4); }
template <class T> inline T *dpl_load32(const void *at) { uint32_t v; __builtin_memcpy(&v, at, 4); return dpl_ptr32<T>(v); }
