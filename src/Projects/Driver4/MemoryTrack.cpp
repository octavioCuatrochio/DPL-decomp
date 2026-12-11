// STATUS: PORTED intended: PC pointers (logstr prints the allocation address: native vs PS2 address text; matches asm)
// bucket: manual   PS2 file: Projects/Driver4/MemoryTrack.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryTrack.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <stdio.h>
#include <string.h>

// inlined in every PS2 writer: append logstr to the log file (through the static handle if it is open)
static void memorylogging_flush() {
	if (StaticLogHandle < 0) {
		int fd = sceOpen("host0:Logs\\MemoryLog.txt", 2);
		loghandle = fd;
		if (fd >= 0) {
			sceLseek(fd, 0, 2);
			int len = (int)strlen(logstr);
			sceWrite(loghandle, logstr, len);
			sceClose(loghandle);
		}
	} else {
		int len = (int)strlen(logstr);
		sceWrite(StaticLogHandle, logstr, len);
	}
}

// 0x100570 memorylogging_initialise
void memorylogging_initialise() {
	int fd = sceOpen("host0:Logs\\MemoryLog.txt", 0x602);
	loghandle = fd;
	if (fd < 0) return;
	// PS2 link-time memory map: stack 0x1ff0000..0x2000000, big heap from 0x4d471c (end of bss) to the stack
	const unsigned int uiStackStart = 0x2000000u - 0x10000u;
	const unsigned int uiHeapStart = 0x4d471cu;
	const unsigned int uiHeapSize = uiStackStart - uiHeapStart;
	g_bLogging = true;
	sprintf(logstr, "*$MEMBLOCK$*,\"STACK\",%d,%d,0,50,0\n", uiStackStart, 0x10000);
	memorylogging_flush();
	sprintf(logstr, "*$MEMBLOCK$*,\"BIGHEAP\",%d,%d,0,0,50\n", uiHeapStart, uiHeapSize);
	memorylogging_flush();
	sceClose(loghandle);
}

// 0x100738 memorylogging_write
void memorylogging_write(int _mode) {
	if (_mode == 1) {
		sprintf(logstr, "*$DEALLOC$*,%d,0,%d,-1,\"\"\n", g_MEMUID, memlogaddress);
	} else if (_mode == 0) {
		sprintf(logstr, "*$ALLOC$*,%d,%d,%d,%d,\"%s\"\n", g_MEMUID, memlogsize, memlogaddress, memlogline, memloginfo);
	} else if (_mode == 2) {
		sprintf(logstr, "*$TAGOPEN$*,%d,0,0,0,\"%s\"\n", g_MEMUID, memloginfo);
	} else if (_mode == 3) {
		sprintf(logstr, "*$TAGCLOSE$*,%d,0,0,0,\"%s\"\n", g_MEMUID, memloginfo);
	} else {
		sprintf(logstr, "*$$*,,,,,\"\"\n");
	}
	memorylogging_flush();
	memloginfo = (char *)"Unknown";
	memlogline = -1;
	g_MEMUID = g_MEMUID + 1;
	memlogaddress = 0;
	memlogsize = 0;
}

// 0x100970 memorylogging_openlog
void memorylogging_openlog() {
	if (g_bLogging) {
		int fd = sceOpen("host0:Logs\\MemoryLog.txt", 2);
		StaticLogHandle = fd;
		if (fd < 0) {
			g_bLogging = false;
		} else {
			sceLseek(loghandle, 0, 2);
		}
	}
}

// 0x1009c8 memorylogging_marker
void memorylogging_marker(char *_string) {
	sprintf(logstr, "*$MARKER$*,%d,\"%s\"\n", g_MEMUID, _string);
	memorylogging_flush();
	g_MEMUID = g_MEMUID + 1;
}

// 0x100aa0 memorylogging_opentag
void memorylogging_opentag(char *_tag) {
  if (g_bLogging) {
    memloginfo = _tag;
    memorylogging_write(2);
  }
  return;
}

// 0x100ad0 memorylogging_closetag
void memorylogging_closetag() {
  if (g_bLogging) {
    memorylogging_write(3);
  }
  return;
}

// 0x100af8 memorylogging_alloc
void memorylogging_alloc(void *_address, unsigned int _size) {
  if (g_bLogging) {
    memlogaddress = (unsigned int)(uintptr_t)_address;
    memlogsize = (int)_size;
    memorylogging_write(0);
  }
}

// 0x100b30 memorylogging_dealloc
void memorylogging_dealloc(void *_address) {
  if (g_bLogging) {
    memlogaddress = (unsigned int)(uintptr_t)_address;
    memorylogging_write(1);
  }
}

