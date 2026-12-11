// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_GENOPS_H
#define SCE_EE_GCC_SRC_LIBIO_GENOPS_H

struct _IO_marker {
	_IO_marker *_next;
	_IO_FILE *_sbuf;
	int _pos;
};

typedef struct {
	int _flags;
	char *_IO_read_ptr;
	char *_IO_read_end;
	char *_IO_read_base;
	char *_IO_write_base;
	char *_IO_write_ptr;
	char *_IO_write_end;
	char *_IO_buf_base;
	char *_IO_buf_end;
	char *_IO_save_base;
	char *_IO_backup_base;
	char *_IO_save_end;
	_IO_marker *_markers;
	_IO_FILE *_chain;
	int _fileno;
	int _blksize;
	_G_off_t _offset;
	short unsigned int _cur_column;
	char _unused;
	char _shortbuf[1];
} _IO_FILE;

typedef unsigned int _G_size_t;
void _IO_un_link(_IO_FILE *fp);
void _IO_link_in(_IO_FILE *fp);
void _IO_switch_to_main_get_area(_IO_FILE *fp);
void _IO_switch_to_backup_area(_IO_FILE *fp);
int _IO_switch_to_get_mode(_IO_FILE *fp);
void _IO_free_backup_area(_IO_FILE *fp);
int __overflow(_IO_FILE *f, int ch);
int __underflow(_IO_FILE *fp);
int __uflow(_IO_FILE *fp);
void _IO_setb(_IO_FILE *f, char *b, char *eb, int a);
void _IO_doallocbuf(_IO_FILE *fp);
int _IO_default_underflow(_IO_FILE *fp);
int _IO_default_uflow(_IO_FILE *fp);
_G_size_t _IO_default_xsputn(_IO_FILE *f, void *data, _G_size_t n);
_G_size_t _IO_sgetn(_IO_FILE *fp, void *data, _G_size_t n);
_G_size_t _IO_default_xsgetn(_IO_FILE *fp, void *data, _G_size_t n);
_IO_FILE* _IO_default_setbuf(_IO_FILE *fp, char *p, _G_ssize_t len);
_G_fpos_t _IO_default_seekpos(_IO_FILE *fp, _G_fpos_t pos, int mode);
int _IO_default_doallocate(_IO_FILE *fp);
void _IO_init(_IO_FILE *fp, int flags);
int _IO_default_sync(_IO_FILE *fp);
void _IO_default_finish(_IO_FILE *fp, int dummy);
_G_fpos_t _IO_default_seekoff(_IO_FILE *fp, _G_off_t offset, int dir, int mode);
int _IO_sputbackc(_IO_FILE *fp, int c);
int _IO_sungetc(_IO_FILE *fp);
unsigned int _IO_adjust_column(unsigned int start, char *line, int count);
int _IO_flush_all();
void _IO_flush_all_linebuffered();
void _IO_cleanup();
void _IO_init_marker(_IO_marker *marker, _IO_FILE *fp);
void _IO_remove_marker(_IO_marker *marker);
int _IO_marker_difference(_IO_marker *mark1, _IO_marker *mark2);
int _IO_marker_delta(_IO_marker *mark);
int _IO_seekmark(_IO_FILE *fp, _IO_marker *mark, int delta);
void _IO_unsave_markers(_IO_FILE *fp);
int _IO_default_pbackfail(_IO_FILE *fp, int c);
_G_fpos_t _IO_default_seek(_IO_FILE *fp, _G_off_t offset, int dir);
int _IO_default_stat(_IO_FILE *fp, void *st);
_G_ssize_t _IO_default_read(_IO_FILE *fp, void *data, _G_ssize_t n);
_G_ssize_t _IO_default_write(_IO_FILE *fp, void *data, _G_ssize_t n);

#endif // SCE_EE_GCC_SRC_LIBIO_GENOPS_H
