// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_STDSTRBUFS_H
#define SCE_EE_GCC_SRC_LIBIO_STDSTRBUFS_H

struct _IO_FILE_plus {
	_IO_FILE file;
	_IO_jump_t *vtable;
};

extern _IO_FILE_plus _IO_stdin_;
extern _IO_FILE_plus _IO_stdout_;
extern _IO_FILE_plus _IO_stderr_;
extern _IO_fake_stdiobuf _IO_stdin_buf;
extern _IO_fake_stdiobuf _IO_stdout_buf;
extern _IO_fake_stdiobuf _IO_stderr_buf;
extern _IO_FILE *_IO_list_all;

void global constructors keyed to _IO_stdin_();

#endif // SCE_EE_GCC_SRC_LIBIO_STDSTRBUFS_H
