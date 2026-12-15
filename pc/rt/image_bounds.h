// The executable's memory: its PT_LOAD segments. Not __executable_start / _end: the game's .data/.bss are pinned
// low and the text segment sits far above (pc/CMakeLists.txt, "Image layout"), with the arena and the heap between
// them, so an address range [lowest, highest) would take those for the image too.
#pragma once
#include <cstdint>
#include <link.h>

namespace pcimg {
struct Segments {
	static constexpr int kMax = 16;
	uintptr_t lo[kMax], hi[kMax];
	int n = 0;
};
inline const Segments &segments() {
	static const Segments s = [] {
		Segments r;
		dl_iterate_phdr([](dl_phdr_info *info, size_t, void *p) -> int {
			Segments &x = *(Segments *)p;
			for (int i = 0; i < info->dlpi_phnum && x.n < Segments::kMax; i++) {
				const auto &ph = info->dlpi_phdr[i];
				if (ph.p_type != PT_LOAD) continue;
				x.lo[x.n] = info->dlpi_addr + ph.p_vaddr;
				x.hi[x.n] = x.lo[x.n] + ph.p_memsz;
				x.n++;
			}
			return 1;   // the first object is the executable
		}, &r);
		return r;
	}();
	return s;
}
inline bool in_image(uintptr_t a) {
	const Segments &s = segments();
	for (int i = 0; i < s.n; i++)
		if (a >= s.lo[i] && a < s.hi[i]) return true;
	return false;
}
}  // namespace pcimg
