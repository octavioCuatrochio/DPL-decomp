// STATUS: NOT STARTED

#include "stdstrbufs.h"

struct _IO_fake_stdiobuf {
	struct {
		_IO_FILE file;
		void *vtable;
	} s;
	FILE *stdio_file;
};

_IO_FILE_plus _IO_stdin_ = {
	/* .file = */ {
		/* ._flags = */ -72540024,
		/* ._IO_read_ptr = */ NULL,
		/* ._IO_read_end = */ NULL,
		/* ._IO_read_base = */ NULL,
		/* ._IO_write_base = */ NULL,
		/* ._IO_write_ptr = */ NULL,
		/* ._IO_write_end = */ NULL,
		/* ._IO_buf_base = */ NULL,
		/* ._IO_buf_end = */ NULL,
		/* ._IO_save_base = */ NULL,
		/* ._IO_backup_base = */ NULL,
		/* ._IO_save_end = */ NULL,
		/* ._markers = */ NULL,
		/* ._chain = */ NULL,
		/* ._fileno = */ 0,
		/* ._blksize = */ 0,
		/* ._offset = */ 0,
		/* ._cur_column = */ 0,
		/* ._unused = */ 0,
		/* ._shortbuf = */ {
			/* [0] = */ 0
		}
	},
	/* .vtable = */ filebuf virtual table
};

_IO_FILE_plus _IO_stdout_ = {
	/* .file = */ {
		/* ._flags = */ -72540028,
		/* ._IO_read_ptr = */ NULL,
		/* ._IO_read_end = */ NULL,
		/* ._IO_read_base = */ NULL,
		/* ._IO_write_base = */ NULL,
		/* ._IO_write_ptr = */ NULL,
		/* ._IO_write_end = */ NULL,
		/* ._IO_buf_base = */ NULL,
		/* ._IO_buf_end = */ NULL,
		/* ._IO_save_base = */ NULL,
		/* ._IO_backup_base = */ NULL,
		/* ._IO_save_end = */ NULL,
		/* ._markers = */ NULL,
		/* ._chain = */ &_IO_stdin_,
		/* ._fileno = */ 1,
		/* ._blksize = */ 0,
		/* ._offset = */ 0,
		/* ._cur_column = */ 0,
		/* ._unused = */ 0,
		/* ._shortbuf = */ {
			/* [0] = */ 0
		}
	},
	/* .vtable = */ filebuf virtual table
};

_IO_FILE_plus _IO_stderr_ = {
	/* .file = */ {
		/* ._flags = */ -72540026,
		/* ._IO_read_ptr = */ NULL,
		/* ._IO_read_end = */ NULL,
		/* ._IO_read_base = */ NULL,
		/* ._IO_write_base = */ NULL,
		/* ._IO_write_ptr = */ NULL,
		/* ._IO_write_end = */ NULL,
		/* ._IO_buf_base = */ NULL,
		/* ._IO_buf_end = */ NULL,
		/* ._IO_save_base = */ NULL,
		/* ._IO_backup_base = */ NULL,
		/* ._IO_save_end = */ NULL,
		/* ._markers = */ NULL,
		/* ._chain = */ &_IO_stdout_,
		/* ._fileno = */ 2,
		/* ._blksize = */ 0,
		/* ._offset = */ 0,
		/* ._cur_column = */ 0,
		/* ._unused = */ 0,
		/* ._shortbuf = */ {
			/* [0] = */ 0
		}
	},
	/* .vtable = */ filebuf virtual table
};

_IO_fake_stdiobuf _IO_stdin_buf = {
	/* .s = */ {
		/* .file = */ {
			/* ._flags = */ 0,
			/* ._IO_read_ptr = */ NULL,
			/* ._IO_read_end = */ NULL,
			/* ._IO_read_base = */ NULL,
			/* ._IO_write_base = */ NULL,
			/* ._IO_write_ptr = */ NULL,
			/* ._IO_write_end = */ NULL,
			/* ._IO_buf_base = */ NULL,
			/* ._IO_buf_end = */ NULL,
			/* ._IO_save_base = */ NULL,
			/* ._IO_backup_base = */ NULL,
			/* ._IO_save_end = */ NULL,
			/* ._markers = */ NULL,
			/* ._chain = */ NULL,
			/* ._fileno = */ 0,
			/* ._blksize = */ 0,
			/* ._offset = */ 0,
			/* ._cur_column = */ 0,
			/* ._unused = */ 0,
			/* ._shortbuf = */ {
				/* [0] = */ 0
			}
		},
		/* .vtable = */ NULL
	},
	/* .stdio_file = */ NULL
};

_IO_fake_stdiobuf _IO_stdout_buf = {
	/* .s = */ {
		/* .file = */ {
			/* ._flags = */ 0,
			/* ._IO_read_ptr = */ NULL,
			/* ._IO_read_end = */ NULL,
			/* ._IO_read_base = */ NULL,
			/* ._IO_write_base = */ NULL,
			/* ._IO_write_ptr = */ NULL,
			/* ._IO_write_end = */ NULL,
			/* ._IO_buf_base = */ NULL,
			/* ._IO_buf_end = */ NULL,
			/* ._IO_save_base = */ NULL,
			/* ._IO_backup_base = */ NULL,
			/* ._IO_save_end = */ NULL,
			/* ._markers = */ NULL,
			/* ._chain = */ NULL,
			/* ._fileno = */ 0,
			/* ._blksize = */ 0,
			/* ._offset = */ 0,
			/* ._cur_column = */ 0,
			/* ._unused = */ 0,
			/* ._shortbuf = */ {
				/* [0] = */ 0
			}
		},
		/* .vtable = */ NULL
	},
	/* .stdio_file = */ NULL
};

_IO_fake_stdiobuf _IO_stderr_buf = {
	/* .s = */ {
		/* .file = */ {
			/* ._flags = */ 0,
			/* ._IO_read_ptr = */ NULL,
			/* ._IO_read_end = */ NULL,
			/* ._IO_read_base = */ NULL,
			/* ._IO_write_base = */ NULL,
			/* ._IO_write_ptr = */ NULL,
			/* ._IO_write_end = */ NULL,
			/* ._IO_buf_base = */ NULL,
			/* ._IO_buf_end = */ NULL,
			/* ._IO_save_base = */ NULL,
			/* ._IO_backup_base = */ NULL,
			/* ._IO_save_end = */ NULL,
			/* ._markers = */ NULL,
			/* ._chain = */ NULL,
			/* ._fileno = */ 0,
			/* ._blksize = */ 0,
			/* ._offset = */ 0,
			/* ._cur_column = */ 0,
			/* ._unused = */ 0,
			/* ._shortbuf = */ {
				/* [0] = */ 0
			}
		},
		/* .vtable = */ NULL
	},
	/* .stdio_file = */ NULL
};

_IO_FILE *_IO_list_all = &_IO_stderr_buf;

void global constructors keyed to _IO_stdin_() {}
