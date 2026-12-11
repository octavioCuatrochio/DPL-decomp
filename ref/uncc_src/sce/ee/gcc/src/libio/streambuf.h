// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_STREAMBUF_H
#define SCE_EE_GCC_SRC_LIBIO_STREAMBUF_H

typedef long int _G_fpos_t;
typedef long int _G_ssize_t;
typedef _G_fpos_t streampos;
typedef _G_ssize_t streamsize;
typedef long unsigned int __fmtflags;
typedef unsigned char __iostate;

enum state_value {
	_good = 0,
	_eof = 1,
	_fail = 2,
	_bad = 4
};

extern __io_defs io_defs__;
extern __vtbl_ptr_type filebuf virtual table[18];
extern __vtbl_ptr_type streambuf virtual table[18];
extern __vtbl_ptr_type ios virtual table[2];
extern unsigned char filebuf type_info node[12];
extern unsigned char streambuf type_info node[12];
extern unsigned char ios type_info node[12];
extern unsigned char _ios_fields type_info node[8];
extern unsigned char _IO_FILE type_info node[8];

int __overflow(streambuf *sb, int c);
void streambuf::~streambuf(int __in_chrg);
void streammarker::~streammarker(int __in_chrg);
void global destructors keyed to streambuf::_un_link();
void global constructors keyed to streambuf::_un_link();
void ios::~ios(int __in_chrg);
type_info& filebuf type_info function();
type_info& streambuf type_info function();
Init* ios::Init::Init();
type_info& ios type_info function();
type_info& _ios_fields type_info function();
type_info& _IO_FILE type_info function();

#endif // SCE_EE_GCC_SRC_LIBIO_STREAMBUF_H
