// The game's floating-point mode (pc_fpmode.h) and the C library calls that run in the host default under it.
// Linked with -Wl,--wrap= for each (CMakeLists.txt): the symbols the objects reference (atof is inlined to strtod;
// glibc 2.38+ redirects sscanf to __isoc23_sscanf).
#include "pc_fpmode.h"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>

namespace pcfp {

void enter_ps2_mode() {
	if (getenv("DPL_PC_ROUND_NEAREST")) return;
	_mm_setcsr(kPs2Mxcsr | (_mm_getcsr() & 0x3f));
}

}  // namespace pcfp

extern "C" {

double __real_strtod(const char *s, char **end);
double __wrap_strtod(const char *s, char **end) {
	pcfp::HostFp g;
	return __real_strtod(s, end);
}

int __isoc23_vsscanf(const char *s, const char *fmt, va_list ap);
int __wrap___isoc23_sscanf(const char *s, const char *fmt, ...) {
	pcfp::HostFp g;
	va_list ap;
	va_start(ap, fmt);
	int r = __isoc23_vsscanf(s, fmt, ap);
	va_end(ap);
	return r;
}

int __real_vsprintf(char *buf, const char *fmt, va_list ap);
int __wrap_vsprintf(char *buf, const char *fmt, va_list ap) {
	pcfp::HostFp g;
	return __real_vsprintf(buf, fmt, ap);
}

int __real_vsnprintf(char *buf, size_t n, const char *fmt, va_list ap);
int __wrap_vsnprintf(char *buf, size_t n, const char *fmt, va_list ap) {
	pcfp::HostFp g;
	return __real_vsnprintf(buf, n, fmt, ap);
}

int __wrap_sprintf(char *buf, const char *fmt, ...) {
	pcfp::HostFp g;
	va_list ap;
	va_start(ap, fmt);
	int r = __real_vsprintf(buf, fmt, ap);
	va_end(ap);
	return r;
}

int __wrap_snprintf(char *buf, size_t n, const char *fmt, ...) {
	pcfp::HostFp g;
	va_list ap;
	va_start(ap, fmt);
	int r = __real_vsnprintf(buf, n, fmt, ap);
	va_end(ap);
	return r;
}

int __wrap_fprintf(FILE *f, const char *fmt, ...) {
	pcfp::HostFp g;
	va_list ap;
	va_start(ap, fmt);
	int r = vfprintf(f, fmt, ap);
	va_end(ap);
	return r;
}

}  // extern "C"
