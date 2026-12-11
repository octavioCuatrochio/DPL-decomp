// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_STDIOSTREAM_H
#define SCE_EE_GCC_SRC_LIBIO_STDIOSTREAM_H

extern __vtbl_ptr_type ostdiostream::ios virtual table[2];
extern __vtbl_ptr_type istdiostream::ios virtual table[2];
extern __vtbl_ptr_type stdiobuf virtual table[18];
extern unsigned char ostdiostream type_info node[16];
extern unsigned char istdiostream type_info node[16];
extern unsigned char stdiobuf type_info node[12];

void stdiobuf::~stdiobuf(int __in_chrg);
type_info& ostdiostream type_info function();
void ostdiostream::~ostdiostream(int __in_chrg);
type_info& istdiostream type_info function();
void istdiostream::~istdiostream(int __in_chrg);
type_info& stdiobuf type_info function();

#endif // SCE_EE_GCC_SRC_LIBIO_STDIOSTREAM_H
