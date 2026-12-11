// STATUS: NOT STARTED

#include "iostream.h"

struct ostream : virtual ios {
	ios *$vb107;
	
	ostream& operator=();
	ostream(int __in_chrg);
	/* vtable[1] */ virtual ostream(ostream*, int, void);
private:
	void do_osfx();
public:
	ostream();
	ostream();
	int opfx();
	void osfx();
	ostream& flush();
	ostream& put(char c);
	ostream& put();
	ostream& put();
	ostream& write(unsigned char *s, int n);
	ostream& write();
	ostream& write();
	ostream& write();
	ostream& seekp(streamoff off, _seek_dir dir);
	ostream& seekp();
	streampos tellp();
	ostream& form();
	ostream& vform();
	ostream& operator<<(unsigned char c);
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	ostream& operator<<();
	streambuf* ostreambuf();
};

struct istream : virtual ios {
	ios *$vb107;
protected:
	_G_size_t _gcount;
	
public:
	istream& operator=();
	istream(int __in_chrg);
	/* vtable[1] */ virtual istream(istream*, int, void);
protected:
	int _skip_ws();
public:
	istream();
	istream();
	istream& get(char *buf, int len, char delim);
	istream& get();
	istream& get();
	istream& get();
	istream& getline(char *buf, int len, char delim);
	istream& getline();
	istream& get();
	istream& get();
	istream& getline();
	istream& read(unsigned char *ptr, int n);
	istream& read();
	istream& read();
	istream& read();
	istream& get();
	istream& gets(char **s, char delim);
	int ipfx(int need);
	int ipfx0();
	int ipfx1();
	void isfx();
	int get();
	int peek();
	_G_size_t gcount();
	istream& ignore(int n, int delim);
	int sync();
	istream& seekg(streamoff off, _seek_dir dir);
	istream& seekg();
	streampos tellg();
	istream& putback(char ch);
	istream& unget();
	istream& scan(char *format);
	istream& vscan(char *format, _G_va_list args);
	istream& unget();
	int skip(int i);
	streambuf* istreambuf();
	istream& operator>>(unsigned char *p);
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
	istream& operator>>();
};

struct iostream : istream, ostream {
};

struct _IO_istream_withassign : istream {
};

struct _IO_ostream_withassign : ostream {
};

struct Iostream_init {
};

__vtbl_ptr_type _IO_ostream_withassign::ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &_IO_ostream_withassign type_info function,
		/* .__delta2 = */ 4488
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &_IO_ostream_withassign::~_IO_ostream_withassign,
		/* .__delta2 = */ 4576
	}
};

__vtbl_ptr_type _IO_istream_withassign::ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &_IO_istream_withassign type_info function,
		/* .__delta2 = */ 4832
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &_IO_istream_withassign::~_IO_istream_withassign,
		/* .__delta2 = */ 4920
	}
};

__vtbl_ptr_type iostream::ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &iostream type_info function,
		/* .__delta2 = */ 5432
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &iostream::~iostream,
		/* .__delta2 = */ 5528
	}
};

__vtbl_ptr_type istream::ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &istream type_info function,
		/* .__delta2 = */ 7328
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &istream::~istream,
		/* .__delta2 = */ 7416
	}
};

__vtbl_ptr_type ostream::ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &ostream type_info function,
		/* .__delta2 = */ 8512
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &ostream::~ostream,
		/* .__delta2 = */ 8600
	}
};

unsigned char _IO_ostream_withassign type_info node[16];
unsigned char _IO_istream_withassign type_info node[16];
unsigned char iostream type_info node[16];
unsigned char istream type_info node[16];
unsigned char ostream type_info node[16];

istream* istream::istream(int __in_chrg, streambuf *sb, ostream *tied) {
	streambuf *sb;
	ostream *tie_to;
}

int skip_ws(streambuf *sb) {
	int ch;
	streambuf *this;
}

istream& istream::get(char &c) {
	istream *this;
	ios *this;
	int ch;
	ios *this;
	ios *this;
}

int istream::peek() {
	streambuf *this;
	ios *this;
	ios *this;
}

istream& istream::ignore(int n, int delim) {
	istream *this;
	ios *this;
	streambuf *sb;
	int ch;
	streambuf *this;
	ios *this;
	ios *this;
}

istream& istream::read(char *s, int n) {
	istream *this;
	ios *this;
	char *s;
	ios *this;
	ios *this;
}

int istream::sync() {
	streambuf *sb;
	ios *this;
	ios *this;
	ios *this;
}

istream& istream::seekg(streampos pos) {
	ios *this;
	ios *this;
}

istream& istream::seekg(streamoff off, _seek_dir dir) {
	ios *this;
	ios *this;
}

streampos istream::tellg() {
	streampos pos;
	ios *this;
	ios *this;
}

istream& istream::operator>>(char &c) {
	istream *this;
	int ch;
	ios *this;
	ios *this;
}

istream& istream::operator>>(char *ptr) {
	char *p;
	int w;
	int save;
	istream *this;
	streambuf *sb;
	int ch;
	streambuf *this;
	ios *this;
	ios *this;
	ios *this;
	ios *this;
}

static int read_int(istream &stream, long long unsigned int &val, int &neg) {
	streambuf *sb;
	int base;
	int ndigits;
	int ch;
	istream *this;
	ios *this;
	ios *this;
	streambuf *this;
	streambuf *this;
	int digit;
	streambuf *this;
	ios *this;
	ios *this;
	ios *this;
	ios *this;
}

istream& istream::operator>>(short int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(short unsigned int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(unsigned int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(long int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(long unsigned int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(long long int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(long long unsigned int &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(bool &i) {
	long long unsigned int val;
	int neg;
}

istream& istream::operator>>(long double &x) {
	istream *this;
	double y;
}

istream& istream::operator>>(double &x) {
	istream *this;
}

istream& istream::operator>>(float &x) {
	istream *this;
}

istream& istream::operator>>(streambuf *sbuf) {
	istream *this;
	streambuf *inbuf;
	ios *this;
	int ch;
	streambuf *this;
	ios *this;
	ios *this;
	streambuf *this;
	int c;
	ios *this;
	ios *this;
}

ostream& ostream::operator<<(char c) {
	ostream *this;
	ios *this;
	int c;
	ios *this;
	ios *this;
	ostream *this;
	ios *this;
}

static void write_int(ostream &stream, long long unsigned int val, int sign) {
	char buf[34];
	char *buf_ptr;
	char *show_base;
	int show_base_len;
	int show_pos;
	int buf_len;
	int len;
	int padding;
	streambuf *sbuf;
	__fmtflags pad_kind;
	char fill_char;
	ios *this;
	char *xdigs;
	unsigned int ival;
	int save;
	streambuf *this;
	ostream *this;
	ios *this;
	ios *this;
	ios *this;
	ostream *this;
	ios *this;
}

ostream& ostream::operator<<(int n) {
	ostream *this;
	ios *this;
	int sign;
	unsigned int abs_n;
	ios *this;
}

ostream& ostream::operator<<(unsigned int n) {
	ostream *this;
	ios *this;
}

ostream& ostream::operator<<(long int n) {
	ostream *this;
	ios *this;
	int sign;
	long unsigned int abs_n;
	ios *this;
}

ostream& ostream::operator<<(long unsigned int n) {
	ostream *this;
	ios *this;
}

ostream& ostream::operator<<(long long int n) {
	ostream *this;
	ios *this;
	int sign;
	long long unsigned int abs_n;
	ios *this;
}

ostream& ostream::operator<<(long long unsigned int n) {
	ostream *this;
	ios *this;
}

ostream& ostream::operator<<(double n) {
	ostream *this;
	ios *this;
	int format_char;
	int prec;
	ios *this;
	int save;
	ios *this;
	ios *this;
	ostream *this;
	ios *this;
}

ostream& ostream::operator<<(char *s) {
	ostream *this;
	ios *this;
	int len;
	char fill_char;
	streambuf *sbuf;
	int padding;
	ios *this;
	int save;
	ios *this;
	ios *this;
	ios *this;
	ios *this;
	ios *this;
	ios *this;
	ostream *this;
}

ostream& ostream::operator<<(streambuf *sbuf) {
	ostream *this;
	ios *this;
	char buffer[1024];
	streambuf *outbuf;
	_G_size_t count;
	ios *this;
	ios *this;
	ostream *this;
	ios *this;
}

ostream* ostream::ostream(int __in_chrg, streambuf *sb, ostream *tied) {
	streambuf *sb;
	ostream *tie_to;
}

ostream& ostream::seekp(streampos pos) {
	ios *this;
	ios *this;
}

ostream& ostream::seekp(streamoff off, _seek_dir dir) {
	ios *this;
	ios *this;
}

streampos ostream::tellp() {
	streampos pos;
	ios *this;
	ios *this;
}

ostream& ostream::flush() {
	ios *this;
	ios *this;
}

ostream& flush(ostream &outs) {}

istream& ws(istream &ins) {
	istream *this;
	ios *this;
	int ch;
	ios *this;
	ios *this;
	istream *this;
}

int istream::_skip_ws() {
	int ch;
	ios *this;
	ios *this;
}

ostream& ends(ostream &outs) {
	ostream *this;
}

ostream& endl(ostream &outs) {
	ostream *this;
}

istream& lock(istream &ins) {}

istream& unlock(istream &ins) {}

ostream& lock(ostream &outs) {}

ostream& unlock(ostream &outs) {}

ostream& ostream::write(char *s, int n) {
	ostream *this;
	ios *this;
	ios *this;
	ios *this;
	ostream *this;
	ios *this;
}

void ostream::do_osfx() {}

iostream* iostream::iostream(int __in_chrg, streambuf *sb, ostream *tied) {
	istream *this;
	__vtbl_ptr_type _vt$7istream$3ios[2];
	streambuf *sb;
	ostream *tie_to;
	istream *this;
}

void ios::close() {
	ios *this;
	ios *this;
}

int istream::skip(int i) {
	int old;
}

ios& oct(ios &i) {
	ios *this;
}

ios& hex(ios &i) {
	ios *this;
}

ios& dec(ios &i) {
	ios *this;
}

_IO_ostream_withassign& _IO_ostream_withassign::operator=(_IO_ostream_withassign &rhs) {}

type_info& _IO_ostream_withassign type_info function() {}

void _IO_ostream_withassign::~_IO_ostream_withassign(int __in_chrg) {
	ostream *this;
}

_IO_istream_withassign& _IO_istream_withassign::operator=(_IO_istream_withassign &rhs) {}

type_info& _IO_istream_withassign type_info function() {}

void _IO_istream_withassign::~_IO_istream_withassign(int __in_chrg) {
	istream *this;
}

iostream* iostream::iostream(int __in_chrg) {
	istream *this;
	__vtbl_ptr_type _vt$7istream$3ios[2];
	istream *this;
}

type_info& iostream type_info function() {}

void iostream::~iostream(int __in_chrg) {
	istream *this;
}

istream& istream::operator>>(__imanip func) {}

istream& istream::operator>>(__manip func) {}

istream& istream::operator>>(signed char &c) {}

istream& istream::operator>>(unsigned char &c) {}

istream& istream::operator>>(signed char *p) {}

istream& istream::operator>>(unsigned char *p) {}

streambuf* istream::istreambuf() {}

istream& istream::unget(char ch) {
	istream *this;
	ios *this;
	ios *this;
	ios *this;
}

istream& istream::unget() {
	ios *this;
	ios *this;
	ios *this;
}

istream& istream::putback(char ch) {
	ios *this;
	ios *this;
	ios *this;
}

_G_size_t istream::gcount() {}

int istream::get() {
	istream *this;
	ios *this;
	int ch;
	ios *this;
	ios *this;
}

void istream::isfx() {}

int istream::ipfx1() {
	ios *this;
}

int istream::ipfx0() {}

int istream::ipfx(int need) {
	ios *this;
	ios *this;
}

istream& istream::read(void *ptr, int n) {}

istream& istream::read(signed char *ptr, int n) {}

istream& istream::read(unsigned char *ptr, int n) {}

istream& istream::getline(signed char *ptr, int len, char delim) {}

istream& istream::get(signed char *ptr, int len, char delim) {}

istream& istream::get(signed char &c) {}

istream& istream::getline(unsigned char *ptr, int len, char delim) {}

istream& istream::get(unsigned char &c) {}

istream& istream::get(unsigned char *ptr, int len, char delim) {}

istream* istream::istream(int __in_chrg) {
	__vtbl_ptr_type _vt$7istream$3ios[2];
}

type_info& istream type_info function() {}

void istream::~istream(int __in_chrg) {}

streambuf* ostream::ostreambuf() {}

ostream& ostream::operator<<(__manip func) {}

ostream& ostream::operator<<(__omanip func) {}

ostream& ostream::operator<<(long double n) {}

ostream& ostream::operator<<(float n) {}

ostream& ostream::operator<<(bool b) {}

ostream& ostream::operator<<(short unsigned int n) {}

ostream& ostream::operator<<(short int n) {}

ostream& ostream::operator<<(signed char *s) {}

ostream& ostream::operator<<(unsigned char *s) {}

ostream& ostream::operator<<(signed char c) {}

ostream& ostream::operator<<(unsigned char c) {}

ostream& ostream::write(void *s, int n) {}

ostream& ostream::write(signed char *s, int n) {}

ostream& ostream::write(unsigned char *s, int n) {}

ostream& ostream::put(signed char c) {
	ostream *this;
}

ostream& ostream::put(unsigned char c) {
	ostream *this;
}

ostream& ostream::put(char c) {}

void ostream::osfx() {
	ios *this;
}

int ostream::opfx() {
	ios *this;
}

ostream* ostream::ostream(int __in_chrg) {}

type_info& ostream type_info function() {}

void ostream::~ostream(int __in_chrg) {}
