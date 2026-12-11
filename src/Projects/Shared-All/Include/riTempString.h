// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Shared-All/Include/riTempString.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Include/riTempString.h
#include <stdarg.h>
#include <stdio.h>
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c58c8 char * ri::temp_string_c<hamster::memory_tracker>
char *char___ri__temp_string_c_hamster__memory_tracker_(char *format, ...) {
	// locals in the PS2 build (incl. inlined callees):
	// char *format;
	va_list args;
	va_start(args, format);
	vsnprintf(_Q39ri_detail11temp_stringt16buffer_container2ZcZQ27hamster14memory_tracker_buffer, 0x100, format, args);
	va_end(args);
	return _Q39ri_detail11temp_stringt16buffer_container2ZcZQ27hamster14memory_tracker_buffer;
}

