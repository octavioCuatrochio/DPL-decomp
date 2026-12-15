// The game's memory arena: a fixed range below 256 MB (see pc_arena.cpp), with a boundary-tag allocator.
#pragma once
#include <cstddef>
#include <cstdint>

namespace pcarena {
void *alloc(size_t n, size_t align);   // nullptr when the arena is full
void free(void *p);
size_t usable(void *p);                // bytes usable in an arena block
size_t block_usable(const void *p);    // p the start of a used arena block (checked against its neighbours' tags): its usable bytes, else 0
bool contains(const void *p);
size_t used_bytes();
uint64_t hash_used();             // debug: FNV-1a of every used block
void dump(const char *path);       // debug: raw arena image up to the last used block
// snapshots (pc_snapshot.cpp): the allocator's state besides the arena bytes; the arena range and the high-water mark
struct State { void *bins[64 * 4]; size_t used; uintptr_t high; };
uintptr_t base();
uintptr_t end();
uintptr_t high_water();
void get_state(State &st);
void for_each_used(void (*fn)(void *payload, size_t usable, void *ctx), void *ctx);
void set_state(const State &st);
}  // namespace pcarena
