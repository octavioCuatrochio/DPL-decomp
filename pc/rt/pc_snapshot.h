// Game-state snapshots of the PC build (pc_snapshot.cpp; PC_PORT.md: DPL_PC_SNAPSHOT_SAVE / _LOAD).
// Each pc/ module that keeps state the game can observe writes it into its own chunk (save) and reads it back
// (load) through these helpers. Plain byte streams: same build family, same host; no endianness concerns.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "sys_alloc.h"

namespace pcsnap {

struct Writer {
	pcrt::vector<uint8_t> b;
	void raw(const void *p, size_t n) { b.insert(b.end(), (const uint8_t *)p, (const uint8_t *)p + n); }
	template <class T> void put(const T &v) { raw(&v, sizeof v); }
	void str(const std::string &s) { put<uint64_t>(s.size()); raw(s.data(), s.size()); }
	template <class V> void vec(const V &v) {   // a vector of trivially copyable elements
		put<uint64_t>(v.size());
		if (!v.empty()) raw(v.data(), v.size() * sizeof v[0]);
	}
};

struct Reader {
	const uint8_t *p = nullptr, *end = nullptr;
	bool bad = false;
	void raw(void *d, size_t n) {
		if ((size_t)(end - p) < n) { bad = true; memset(d, 0, n); return; }
		memcpy(d, p, n);
		p += n;
	}
	template <class T> T get() { T v; raw(&v, sizeof v); return v; }
	template <class T> void get(T &v) { raw(&v, sizeof v); }
	std::string str() {
		uint64_t n = get<uint64_t>();
		if ((uint64_t)(end - p) < n) { bad = true; return {}; }
		std::string s((const char *)p, n);
		p += n;
		return s;
	}
	template <class V> void vec(V &v) {
		uint64_t n = get<uint64_t>();
		if ((uint64_t)(end - p) < n * sizeof(typename V::value_type)) { bad = true; v.clear(); return; }
		v.resize(n);
		if (n) raw(v.data(), n * sizeof v[0]);
	}
};

// a code / data address of the executable as "symbol+offset" text (saved state that holds host function pointers,
// e.g. the INTC handlers), and back. relocate_code returns nullptr (and reports) when the symbol is gone.
std::string code_ref(const void *p);
void *code_addr(const std::string &ref);

bool loading();   // a snapshot load is in progress
uint64_t frame_now();                          // gl_device.cpp: the frame counter
void resume_cop0(unsigned int loopPrevious);   // gl_device.cpp: the first COP0 read after a load returns this
void save(const char *path, unsigned int loopPrevious);
size_t ps2_section_count();                    // pc_rt.cpp: the PS2 ELF's data sections, as loaded
uint8_t *ps2_section(size_t i, size_t *size, uint32_t *addr);
bool load(const char *path);                   // (exits on an unreadable file)
// the game's stack (pc_rt.cpp): a fixed range, so the stack addresses the game keeps (pointers to locals) do not
// depend on the environment's size or on how the game was started. A snapshot saves the part above the game loop's
// frame and the loop's CFA; a load restores it, and pc_rt.cpp's main calls Run_impl with that same CFA.
uintptr_t game_stack_top();
uintptr_t loop_cfa();      // after load(): IFramework::Run_impl's CFA in the saving run (0: unknown)
void *loop_function();     // IFramework::Run_impl

// host files the game has open (memory card, IOP ioman, sifdev): path, access mode and position; reopened on load
// (nullptr / -1 when the file was not open, or cannot be reopened: reported)
void put_file(Writer &w, FILE *f);
FILE *get_file(Reader &r);
void put_fd(Writer &w, int fd);
int get_fd(Reader &r);

}  // namespace pcsnap
