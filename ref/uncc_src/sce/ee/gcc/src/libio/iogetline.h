// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_IOGETLINE_H
#define SCE_EE_GCC_SRC_LIBIO_IOGETLINE_H

_G_size_t _IO_getline(_IO_FILE *fp, char *buf, _G_size_t n, int delim, int extract_delim);
_G_size_t _IO_getline_info(_IO_FILE *fp, char *buf, _G_size_t n, int delim, int extract_delim, int *eof);

#endif // SCE_EE_GCC_SRC_LIBIO_IOGETLINE_H
