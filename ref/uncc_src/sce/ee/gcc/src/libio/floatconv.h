// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_FLOATCONV_H
#define SCE_EE_GCC_SRC_LIBIO_FLOATCONV_H

typedef unsigned int _G_uint32_t;

double _IO_strtod(char *s00, char **se);
char* _IO_dtoa(double d, int mode, int ndigits, int *decpt, int *sign, char **rve);

#endif // SCE_EE_GCC_SRC_LIBIO_FLOATCONV_H
