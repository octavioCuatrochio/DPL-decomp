// STATUS: NOT STARTED

#include "MemoryTrack.h"

bool g_InitTried;
bool g_bLogging = false;
unsigned int g_MEMUID = 0;
char *memloginfo = 0x42ada0;
int memlogline = -1;
unsigned int memlogaddress = 0;
int memlogsize = 0;
int loghandle = -1;
int StaticLogHandle = -1;
char logstr[300];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void memorylogging_initialise() {
	unsigned int uiStackStart;
	unsigned int uiHeapStart;
	unsigned int uiHeapSize;
}

void memorylogging_write(int _mode) {}

void memorylogging_log(char *_string) {}

void memorylogging_openlog() {}

void memorylogging_marker(char *_string) {}

void memorylogging_opentag(char *_tag) {}

void memorylogging_closetag() {}

void memorylogging_alloc(void *_address, unsigned int _size) {}

void memorylogging_dealloc(void *_address) {}
