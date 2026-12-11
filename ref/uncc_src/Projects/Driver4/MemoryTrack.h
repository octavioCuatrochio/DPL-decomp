// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYTRACK_H
#define PROJECTS_DRIVER4_MEMORYTRACK_H

extern bool g_InitTried;
extern bool g_bLogging;
extern unsigned int g_MEMUID;
extern char *memloginfo;
extern int memlogline;
extern unsigned int memlogaddress;
extern int memlogsize;
extern int loghandle;
extern int StaticLogHandle;
extern char logstr[300];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void memorylogging_initialise();
void memorylogging_write(int _mode);
void memorylogging_log(char *_string);
void memorylogging_openlog();
void memorylogging_marker(char *_string);
void memorylogging_opentag(char *_tag);
void memorylogging_closetag();
void memorylogging_alloc(void *_address, unsigned int _size);
void memorylogging_dealloc(void *_address);

#endif // PROJECTS_DRIVER4_MEMORYTRACK_H
