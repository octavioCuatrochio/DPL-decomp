// STATUS: NOT STARTED

#include "fileops.h"

_IO_jump_t _IO_file_jumps;

void _IO_file_init(_IO_FILE *fp) {}

int _IO_file_close_it(_IO_FILE *fp) {
	int write_status;
	int close_status;
}

void _IO_file_finish(_IO_FILE *fp, int dummy) {}

_IO_FILE* _IO_file_fopen(_IO_FILE *fp, char *filename, char *mode) {
	int oflags;
	int omode;
	int read_write;
	int fdesc;
}

_IO_FILE* _IO_file_attach(_IO_FILE *fp, int fd) {}

_IO_FILE* _IO_file_setbuf(_IO_FILE *fp, char *p, _G_ssize_t len) {}

int _IO_do_write(_IO_FILE *fp, char *data, _G_size_t to_do) {
	_G_size_t count;
	_G_fpos_t new_pos;
}

int _IO_file_underflow(_IO_FILE *fp) {
	_G_ssize_t count;
}

int _IO_file_overflow(_IO_FILE *f, int ch) {}

int _IO_file_sync(_IO_FILE *fp) {
	_G_size_t delta;
	int retval;
}

_G_fpos_t _IO_file_seekoff(_IO_FILE *fp, _G_off_t offset, int dir, int mode) {
	_G_fpos_t result;
	_G_off_t delta;
	_G_off_t new_offset;
	long int count;
	int must_be_exact;
	stat st;
	_G_fpos_t rel_offset;
}

_G_ssize_t _IO_file_read(_IO_FILE *fp, void *buf, _G_ssize_t size) {}

_G_fpos_t _IO_file_seek(_IO_FILE *fp, _G_off_t offset, int dir) {}

int _IO_file_stat(_IO_FILE *fp, void *st) {}

int _IO_file_close(_IO_FILE *fp) {}

_G_ssize_t _IO_file_write(_IO_FILE *f, void *data, _G_ssize_t n) {
	_G_ssize_t to_do;
	_G_ssize_t count;
}

_G_size_t _IO_file_xsputn(_IO_FILE *f, void *data, _G_size_t n) {
	char *s;
	_G_size_t to_do;
	int must_flush;
	_G_size_t count;
	char *p;
	char *p;
	int i;
	_G_size_t block_size;
	_G_size_t dont_write;
}
