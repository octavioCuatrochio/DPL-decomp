// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_LIBIO_IOSTREAM_H
#define SCE_EE_GCC_SRC_LIBIO_IOSTREAM_H

typedef long int _G_off_t;
typedef _G_off_t streamoff;

enum seek_dir {
	beg = 0,
	cur = 1,
	end = 2
};

typedef seek_dir _seek_dir;
typedef ios& (*__manip)(/* parameters unknown */);
typedef istream& (*__imanip)(/* parameters unknown */);
typedef ostream& (*__omanip)(/* parameters unknown */);
extern __vtbl_ptr_type _IO_ostream_withassign::ios virtual table[2];
extern __vtbl_ptr_type _IO_istream_withassign::ios virtual table[2];
extern __vtbl_ptr_type iostream::ios virtual table[2];
extern __vtbl_ptr_type istream::ios virtual table[2];
extern __vtbl_ptr_type ostream::ios virtual table[2];
extern unsigned char _IO_ostream_withassign type_info node[16];
extern unsigned char _IO_istream_withassign type_info node[16];
extern unsigned char iostream type_info node[16];
extern unsigned char istream type_info node[16];
extern unsigned char ostream type_info node[16];

int skip_ws(streambuf *sb);
ostream& flush(ostream &outs);
istream& ws(istream &ins);
ostream& ends(ostream &outs);
ostream& endl(ostream &outs);
istream& lock(istream &ins);
istream& unlock(istream &ins);
ostream& lock(ostream &outs);
ostream& unlock(ostream &outs);
iostream* iostream::iostream(int __in_chrg, streambuf *sb, ostream *tied);
ios& oct(ios &i);
ios& hex(ios &i);
ios& dec(ios &i);
_IO_ostream_withassign& _IO_ostream_withassign::operator=(_IO_ostream_withassign &rhs);
type_info& _IO_ostream_withassign type_info function();
void _IO_ostream_withassign::~_IO_ostream_withassign(int __in_chrg);
_IO_istream_withassign& _IO_istream_withassign::operator=(_IO_istream_withassign &rhs);
type_info& _IO_istream_withassign type_info function();
void _IO_istream_withassign::~_IO_istream_withassign(int __in_chrg);
iostream* iostream::iostream(int __in_chrg);
type_info& iostream type_info function();
void iostream::~iostream(int __in_chrg);
type_info& istream type_info function();
void istream::~istream(int __in_chrg);
type_info& ostream type_info function();
void ostream::~ostream(int __in_chrg);

#endif // SCE_EE_GCC_SRC_LIBIO_IOSTREAM_H
