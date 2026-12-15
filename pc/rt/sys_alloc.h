// PC-only data (renderer caches, decoded meshes and textures) on the system heap: the global operator new of the
// PC build serves the game's objects from the small fixed game arena (pc_alloc.cpp).
#pragma once
#include <cstddef>
#include <new>
#include <unordered_map>
#include <vector>

extern "C" void *__real_malloc(size_t);
extern "C" void __real_free(void *);

namespace pcrt {
template <class T>
struct sys_allocator {
	using value_type = T;
	sys_allocator() = default;
	template <class U>
	sys_allocator(const sys_allocator<U> &) {}
	T *allocate(size_t n) {
		void *p = __real_malloc(n * sizeof(T));
		if (!p) throw std::bad_alloc();
		return (T *)p;
	}
	void deallocate(T *p, size_t) { __real_free(p); }
	template <class U>
	bool operator==(const sys_allocator<U> &) const { return true; }
	template <class U>
	bool operator!=(const sys_allocator<U> &) const { return false; }
};
template <class T>
using vector = std::vector<T, sys_allocator<T>>;
template <class K, class V, class H = std::hash<K>>
using unordered_map = std::unordered_map<K, V, H, std::equal_to<K>, sys_allocator<std::pair<const K, V>>>;
// While one is alive, every allocation of the main thread goes to the system heap, not the game arena. The PC
// runtime's own work (SDK calls, the IOP, pads, the renderer's sorting and movie decoding, snapshots) runs in one:
// the game arena holds the game's memory only, so its layout (which the game depends on: it hashes and orders by
// address) does not depend on what the host side does, e.g. on DPL_PC_PRESS's length, debug variables, whether a
// frame is drawn (DPL_PC_FAST_UNTIL), and snapshots need not save PC-side containers with the arena.
// GameHeapScope: the game's code called back from inside one (an RPC end function) allocates in the arena again.
extern int g_sysHeapDepth;
struct SysHeapScope {
	SysHeapScope() { g_sysHeapDepth++; }
	~SysHeapScope() { g_sysHeapDepth--; }
	SysHeapScope(const SysHeapScope &) = delete;
	SysHeapScope &operator=(const SysHeapScope &) = delete;
};
struct GameHeapScope {
	int saved;
	GameHeapScope() : saved(g_sysHeapDepth) { g_sysHeapDepth = 0; }
	~GameHeapScope() { g_sysHeapDepth = saved; }
	GameHeapScope(const GameHeapScope &) = delete;
	GameHeapScope &operator=(const GameHeapScope &) = delete;
};
}  // namespace pcrt
