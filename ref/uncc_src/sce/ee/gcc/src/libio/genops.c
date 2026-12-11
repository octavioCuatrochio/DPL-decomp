// STATUS: NOT STARTED

#include "genops.h"

void _IO_un_link(_IO_FILE *fp) {
	_IO_FILE **f;
}

void _IO_link_in(_IO_FILE *fp) {}

static _G_size_t _IO_least_marker(_IO_FILE *fp) {
	_G_ssize_t least_so_far;
	_IO_marker *mark;
}

void _IO_switch_to_main_get_area(_IO_FILE *fp) {
	char *tmp;
}

void _IO_switch_to_backup_area(_IO_FILE *fp) {
	char *tmp;
}

int _IO_switch_to_get_mode(_IO_FILE *fp) {}

void _IO_free_backup_area(_IO_FILE *fp) {}

int __overflow(_IO_FILE *f, int ch) {}

static int save_for_backup(_IO_FILE *fp) {
	int least_mark;
	int needed_size;
	int current_Bsize;
	int avail;
	int delta;
	_IO_marker *mark;
	char *new_buffer;
}

int __underflow(_IO_FILE *fp) {}

int __uflow(_IO_FILE *fp) {}

void _IO_setb(_IO_FILE *f, char *b, char *eb, int a) {}

void _IO_doallocbuf(_IO_FILE *fp) {}

int _IO_default_underflow(_IO_FILE *fp) {}

int _IO_default_uflow(_IO_FILE *fp) {}

_G_size_t _IO_default_xsputn(_IO_FILE *f, void *data, _G_size_t n) {
	char *s;
	_G_size_t more;
	_G_ssize_t count;
	char *p;
	_G_ssize_t i;
}

_G_size_t _IO_sgetn(_IO_FILE *fp, void *data, _G_size_t n) {}

_G_size_t _IO_default_xsgetn(_IO_FILE *fp, void *data, _G_size_t n) {
	_G_size_t more;
	char *s;
	_G_ssize_t count;
	char *p;
	int i;
}

_IO_FILE* _IO_default_setbuf(_IO_FILE *fp, char *p, _G_ssize_t len) {}

_G_fpos_t _IO_default_seekpos(_IO_FILE *fp, _G_fpos_t pos, int mode) {}

int _IO_default_doallocate(_IO_FILE *fp) {
	char *buf;
}

void _IO_init(_IO_FILE *fp, int flags) {}

int _IO_default_sync(_IO_FILE *fp) {}

void _IO_default_finish(_IO_FILE *fp, int dummy) {
	_IO_marker *mark;
}

_G_fpos_t _IO_default_seekoff(_IO_FILE *fp, _G_off_t offset, int dir, int mode) {}

int _IO_sputbackc(_IO_FILE *fp, int c) {
	int result;
}

int _IO_sungetc(_IO_FILE *fp) {
	int result;
}

unsigned int _IO_adjust_column(unsigned int start, char *line, int count) {
	char *ptr;
}

int _IO_flush_all() {
	int result;
	_IO_FILE *fp;
}

void _IO_flush_all_linebuffered() {
	_IO_FILE *fp;
}

static void _IO_unbuffer_all() {
	_IO_FILE *fp;
}

void _IO_cleanup() {}

void _IO_init_marker(_IO_marker *marker, _IO_FILE *fp) {}

void _IO_remove_marker(_IO_marker *marker) {
	_IO_marker **ptr;
}

int _IO_marker_difference(_IO_marker *mark1, _IO_marker *mark2) {}

int _IO_marker_delta(_IO_marker *mark) {
	int cur_pos;
}

int _IO_seekmark(_IO_FILE *fp, _IO_marker *mark, int delta) {}

void _IO_unsave_markers(_IO_FILE *fp) {
	_IO_marker *mark;
}

int _IO_default_pbackfail(_IO_FILE *fp, int c) {
	char *bbuf;
	_G_size_t new_size;
	_G_size_t old_size;
	char *new_buf;
}

_G_fpos_t _IO_default_seek(_IO_FILE *fp, _G_off_t offset, int dir) {}

int _IO_default_stat(_IO_FILE *fp, void *st) {}

_G_ssize_t _IO_default_read(_IO_FILE *fp, void *data, _G_ssize_t n) {}

_G_ssize_t _IO_default_write(_IO_FILE *fp, void *data, _G_ssize_t n) {}
