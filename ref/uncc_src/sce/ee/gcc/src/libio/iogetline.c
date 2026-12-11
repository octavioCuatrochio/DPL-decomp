// STATUS: NOT STARTED

#include "iogetline.h"

_G_size_t _IO_getline(_IO_FILE *fp, char *buf, _G_size_t n, int delim, int extract_delim) {}

_G_size_t _IO_getline_info(_IO_FILE *fp, char *buf, _G_size_t n, int delim, int extract_delim, int *eof) {
	char *ptr;
	_G_ssize_t len;
	int c;
	char *t;
	_G_size_t old_len;
}
