// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_FILEOPS_H
#define SCE_EE_GCC_SRC_LIBIO_FILEOPS_H

typedef void (*_IO_finish_t)(/* parameters unknown */);
typedef int (*_IO_overflow_t)(/* parameters unknown */);
typedef int (*_IO_underflow_t)(/* parameters unknown */);
typedef int (*_IO_pbackfail_t)(/* parameters unknown */);
typedef _G_size_t (*_IO_xsputn_t)(/* parameters unknown */);
typedef _G_size_t (*_IO_xsgetn_t)(/* parameters unknown */);
typedef _G_fpos_t (*_IO_seekoff_t)(/* parameters unknown */);
typedef _G_fpos_t (*_IO_seekpos_t)(/* parameters unknown */);
typedef _IO_FILE* (*_IO_setbuf_t)(/* parameters unknown */);
typedef int (*_IO_sync_t)(/* parameters unknown */);
typedef int (*_IO_doallocate_t)(/* parameters unknown */);
typedef _G_ssize_t (*_IO_read_t)(/* parameters unknown */);
typedef _G_ssize_t (*_IO_write_t)(/* parameters unknown */);
typedef _G_fpos_t (*_IO_seek_t)(/* parameters unknown */);
typedef int (*_IO_close_t)(/* parameters unknown */);
typedef int (*_IO_stat_t)(/* parameters unknown */);

struct _IO_jump_t {
	struct {
		short int delta1;
		short int delta2;
		_G_size_t pfn;
	} __dummy;
	struct {
		short int delta1;
		short int delta2;
		_IO_finish_t pfn;
	} __finish;
	struct {
		short int delta1;
		short int delta2;
		_IO_overflow_t pfn;
	} __overflow;
	struct {
		short int delta1;
		short int delta2;
		_IO_underflow_t pfn;
	} __underflow;
	struct {
		short int delta1;
		short int delta2;
		_IO_underflow_t pfn;
	} __uflow;
	struct {
		short int delta1;
		short int delta2;
		_IO_pbackfail_t pfn;
	} __pbackfail;
	struct {
		short int delta1;
		short int delta2;
		_IO_xsputn_t pfn;
	} __xsputn;
	struct {
		short int delta1;
		short int delta2;
		_IO_xsgetn_t pfn;
	} __xsgetn;
	struct {
		short int delta1;
		short int delta2;
		_IO_seekoff_t pfn;
	} __seekoff;
	struct {
		short int delta1;
		short int delta2;
		_IO_seekpos_t pfn;
	} __seekpos;
	struct {
		short int delta1;
		short int delta2;
		_IO_setbuf_t pfn;
	} __setbuf;
	struct {
		short int delta1;
		short int delta2;
		_IO_sync_t pfn;
	} __sync;
	struct {
		short int delta1;
		short int delta2;
		_IO_doallocate_t pfn;
	} __doallocate;
	struct {
		short int delta1;
		short int delta2;
		_IO_read_t pfn;
	} __read;
	struct {
		short int delta1;
		short int delta2;
		_IO_write_t pfn;
	} __write;
	struct {
		short int delta1;
		short int delta2;
		_IO_seek_t pfn;
	} __seek;
	struct {
		short int delta1;
		short int delta2;
		_IO_close_t pfn;
	} __close;
	struct {
		short int delta1;
		short int delta2;
		_IO_stat_t pfn;
	} __stat;
};

extern _IO_jump_t _IO_file_jumps;

void _IO_file_init(_IO_FILE *fp);
int _IO_file_close_it(_IO_FILE *fp);
void _IO_file_finish(_IO_FILE *fp, int dummy);
_IO_FILE* _IO_file_fopen(_IO_FILE *fp, char *filename, char *mode);
_IO_FILE* _IO_file_attach(_IO_FILE *fp, int fd);
_IO_FILE* _IO_file_setbuf(_IO_FILE *fp, char *p, _G_ssize_t len);
int _IO_do_write(_IO_FILE *fp, char *data, _G_size_t to_do);
int _IO_file_underflow(_IO_FILE *fp);
int _IO_file_overflow(_IO_FILE *f, int ch);
int _IO_file_sync(_IO_FILE *fp);
_G_fpos_t _IO_file_seekoff(_IO_FILE *fp, _G_off_t offset, int dir, int mode);
_G_ssize_t _IO_file_read(_IO_FILE *fp, void *buf, _G_ssize_t size);
_G_fpos_t _IO_file_seek(_IO_FILE *fp, _G_off_t offset, int dir);
int _IO_file_stat(_IO_FILE *fp, void *st);
int _IO_file_close(_IO_FILE *fp);
_G_ssize_t _IO_file_write(_IO_FILE *f, void *data, _G_ssize_t n);
_G_size_t _IO_file_xsputn(_IO_FILE *f, void *data, _G_size_t n);

#endif // SCE_EE_GCC_SRC_LIBIO_FILEOPS_H
