// Reading a PS2 va_list by hand (the game's own printf-like formatters, e.g. CGameFont::MakeString).
// On the PS2 a va_list is a char * into 8-byte argument slots; the behaviour tester hands the port exactly that.
// The standalone PC build (DPL_PC_BUILD) gets a real x86-64 va_list (a __va_list_tag *), which must be read
// with va_arg. dpl_va hides the difference: one call per conversion, in format order.
#pragma once
#include <cstdarg>
#include <cstdint>
#include <cstring>

#ifdef DPL_PC_BUILD
struct dpl_va {
	va_list ap;
	explicit dpl_va(va_list m) { va_copy(ap, m); }
	~dpl_va() { va_end(ap); }
	dpl_va(const dpl_va &) = delete;
	dpl_va &operator=(const dpl_va &) = delete;
	uint32_t w() { return (uint32_t)va_arg(ap, int); }            // int / char / id: low 32 bits of the slot
	const void *p() { return va_arg(ap, const void *); }          // pointer
	double d() { return va_arg(ap, double); }                     // float promoted to double
};
#else
struct dpl_va {
	const char *va;
	explicit dpl_va(va_list m) : va(reinterpret_cast<const char *>(m)) {}
	uint32_t w() { uint32_t v; memcpy(&v, va, 4); va += 8; return v; }
	const void *p() { return (const void *)(uintptr_t)w(); }     // PS2 pointers are 32-bit
	double d() { double v; memcpy(&v, va, 8); va += 8; return v; }
};
#endif
