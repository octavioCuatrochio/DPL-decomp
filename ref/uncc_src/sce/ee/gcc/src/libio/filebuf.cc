// STATUS: NOT STARTED

#include "filebuf.h"

typedef short unsigned int u_short;
typedef long unsigned int u_long;
typedef short unsigned int ushort;
typedef long int fd_mask;

struct _types_fd_set {
	long int fds_bits[1];
};

struct eflock {
	short int l_type;
	short int l_whence;
	long int l_start;
	long int l_len;
	short int l_pid;
	short int l_xxx;
	long int l_rpid;
	long int l_rsys;
};

int filebuf::openprot;

void filebuf::init() {}

filebuf* filebuf::filebuf() {}

filebuf* filebuf::filebuf(int fd) {}

filebuf* filebuf::filebuf(int fd, char *p, int len) {}

void filebuf::~filebuf(int __in_chrg) {
	streambuf *this;
}

filebuf* filebuf::open(char *filename, int mode, int prot) {
	int posix_mode;
	int read_write;
	int fd;
	streambuf *this;
	int f;
	streambuf *this;
}

filebuf* filebuf::open(char *filename, char *mode) {}

filebuf* filebuf::attach(int fd) {}

streambuf* filebuf::setbuf(char *p, int len) {}

int filebuf::doallocate() {}

int filebuf::overflow(int c) {}

int filebuf::underflow() {}

int filebuf::sync() {}

streampos filebuf::seekoff(streamoff offset, _seek_dir dir, int mode) {}

filebuf* filebuf::close() {}

streamsize filebuf::sys_read(char *buf, streamsize size) {}

streampos filebuf::sys_seek(streamoff offset, _seek_dir dir) {}

streamsize filebuf::sys_write(char *buf, streamsize n) {}

int filebuf::sys_stat(void *st) {}

int filebuf::sys_close() {}

streamsize filebuf::xsputn(char *s, streamsize n) {}

streamsize filebuf::xsgetn(char *s, streamsize n) {}
