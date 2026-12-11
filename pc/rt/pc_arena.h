// The game's memory arena: a fixed range below 256 MB (see pc_arena.cpp), with a boundary-tag allocator.
#pragma once
#include <cstddef>

namespace pcarena {
void *alloc(size_t n, size_t align);   // nullptr when the arena is full
void free(void *p);
size_t usable(void *p);                // bytes usable in an arena block
bool contains(const void *p);
size_t used_bytes();
}  // namespace pcarena
