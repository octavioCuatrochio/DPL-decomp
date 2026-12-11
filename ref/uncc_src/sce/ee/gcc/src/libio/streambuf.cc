// STATUS: NOT STARTED

#include "streambuf.h"

struct _ios_fields {
	streambuf *_strbuf;
	ostream *_tie;
	int _width;
	__fmtflags _flags;
	short int _fill;
	__iostate _state;
	__iostate _exceptions;
	int _precision;
	void *_arrays;
};

struct Init {
};

struct ios : _ios_fields {
	__vtbl_ptr_type *$vf118;
	
private:
	ios& operator=();
	ios(streambuf *sb, ostream *tie_to);
public:
	ostream* tie();
	ostream* tie();
	short int fill();
	short int fill();
	__fmtflags flags();
	__fmtflags flags();
	int precision();
	int precision();
	__fmtflags setf(__fmtflags val);
	__fmtflags setf();
	__fmtflags unsetf(__fmtflags mask);
	int width();
	int width();
	void _throw_failure();
	void clear(int state);
	void set(int flag);
	void setstate(int flag);
	int good();
	int eof();
	int fail();
	int bad();
	int rdstate();
	void* operator void *();
	int operator!();
	int exceptions();
	void exceptions();
	streambuf* rdbuf();
	streambuf* rdbuf();
	static int sync_with_stdio(/* parameters unknown */);
	static void sync_with_stdio(/* parameters unknown */);
	static __fmtflags bitalloc(/* parameters unknown */);
	static int xalloc(/* parameters unknown */);
	void*& pword();
	void* pword();
	long int& iword();
	long int iword();
	void unset(state_value flag);
	void close();
	int is_open();
	int readable();
	int writable();
protected:
	ios();
	/* vtable[1] */ virtual ios();
	void init(streambuf *sb, ostream *tie_to);
};

struct streammarker : private _IO_marker {
	streammarker& operator=();
	streammarker(streambuf *sb);
private:
	void set_offset(int offset);
public:
	streammarker();
	streammarker();
	int saving();
	int delta();
	int delta();
};

struct streambuf : _IO_FILE {
protected:
	static streambuf *_list_all;
public:
	__vtbl_ptr_type *$vf99;
	
	streambuf& operator=();
	streambuf(int flags);
	void*& _vtable();
protected:
	_IO_FILE*& xchain();
	void _un_link();
	void _link_in();
	char* gptr();
	char* pptr();
	char* egptr();
	char* epptr();
	char* pbase();
	char* eback();
	char* base();
	char* ebuf();
	int blen();
	void xput_char(char c);
	int xflags();
	int xflags();
	void xsetflags(int f);
	void xsetflags();
	void gbump(int n);
	void pbump(int n);
	void setb(char *b, char *eb, int a);
	void setp(char *p, char *ep);
	void setg(char *eb, char *g, char *eg);
	char* shortbuf();
	int in_backup();
	char* Gbase();
	char* eGptr();
	char* Bbase();
	char* Bptr();
	char* eBptr();
	char* Nbase();
	char* eNptr();
	int have_backup();
	int have_markers();
	void free_backup_area();
	void unsave_markers();
	int put_mode();
	int switch_to_get_mode();
	streambuf();
public:
	static int flush_all(/* parameters unknown */);
	static void flush_all_linebuffered(/* parameters unknown */);
	/* vtable[1] */ virtual streambuf();
	/* vtable[2] */ virtual int overflow();
	/* vtable[3] */ virtual int underflow();
	/* vtable[4] */ virtual int uflow();
	/* vtable[5] */ virtual int pbackfail(int c);
	/* vtable[6] */ virtual streamsize xsputn(char *s, streamsize n);
	/* vtable[7] */ virtual streamsize xsgetn(char *s, streamsize n);
	/* vtable[8] */ virtual streampos seekoff();
	/* vtable[9] */ virtual streampos seekpos(streampos pos, int mode);
	streampos pubseekoff(streamoff o, _seek_dir d, int mode);
	streampos pubseekpos(streampos pos, int mode);
	streampos sseekoff(streamoff o, _seek_dir d, int m);
	streampos sseekpos(streampos pos, int mode);
	/* vtable[10] */ virtual streambuf* setbuf(char *p, int len);
	/* vtable[11] */ virtual int sync();
	/* vtable[12] */ virtual int doallocate();
	int seekmark(streammarker &mark, int delta);
	int sputbackc(char c);
	int sungetc();
	int unbuffered();
	int linebuffered();
	void unbuffered();
	void linebuffered();
	int allocate();
	void allocbuf();
	void doallocbuf();
	int in_avail();
	int out_waiting();
	streamsize sputn(char *s, streamsize n);
	streamsize padn(char pad, streamsize n);
	streamsize sgetn(char *s, streamsize n);
	int ignore(int n);
	int get_column();
	int set_column(int i);
	long int sgetline();
	int sputc(int c);
	int sbumpc();
	int sgetc();
	int snextc();
	void stossc();
	int vscan(char *fmt0, _G_va_list ap, ios *stream);
	int scan(char *format);
	int vform();
	int form();
	/* vtable[13] */ virtual streamsize sys_read();
	/* vtable[14] */ virtual streamsize sys_write();
	/* vtable[15] */ virtual streampos sys_seek();
	/* vtable[16] */ virtual int sys_close();
	/* vtable[17] */ virtual int sys_stat();
};

struct filebuf : streambuf {
	static int openprot;
	
	filebuf& operator=();
	filebuf(int fd, char *p, int len);
protected:
	void init();
public:
	filebuf();
	filebuf();
	filebuf();
	/* vtable[1] */ virtual filebuf(filebuf*, int, void);
	filebuf* attach(int fd);
	filebuf* open(char *filename, char *mode);
	filebuf* open();
	/* vtable[3] */ virtual int underflow();
	/* vtable[2] */ virtual int overflow(int c);
	int is_open();
	int fd();
	filebuf* close();
	/* vtable[12] */ virtual int doallocate();
	/* vtable[8] */ virtual streampos seekoff(streamoff offset, _seek_dir dir, int mode);
	/* vtable[10] */ virtual streambuf* setbuf(char *p, int len);
	/* vtable[6] */ virtual streamsize xsputn(char *s, streamsize n);
	/* vtable[7] */ virtual streamsize xsgetn(char *s, streamsize n);
	/* vtable[11] */ virtual int sync();
protected:
	int is_reading();
	char* cur_ptr();
	char* file_ptr();
	/* vtable[13] */ virtual streamsize sys_read(char *buf, streamsize size);
	/* vtable[15] */ virtual streampos sys_seek(streamoff offset, _seek_dir dir);
	/* vtable[14] */ virtual streamsize sys_write(char *buf, streamsize n);
	/* vtable[17] */ virtual int sys_stat(void *st);
	/* vtable[16] */ virtual int sys_close();
};

struct __io_defs {
};

__io_defs io_defs__;

__vtbl_ptr_type filebuf virtual table[18] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf type_info function,
		/* .__delta2 = */ 12816
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::~filebuf,
		/* .__delta2 = */ 26272
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::overflow,
		/* .__delta2 = */ 26880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::underflow,
		/* .__delta2 = */ 26912
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::uflow,
		/* .__delta2 = */ 10816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::pbackfail,
		/* .__delta2 = */ 11096
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::xsputn,
		/* .__delta2 = */ 27216
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::xsgetn,
		/* .__delta2 = */ 27264
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::seekoff,
		/* .__delta2 = */ 26976
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::seekpos,
		/* .__delta2 = */ 11352
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::setbuf,
		/* .__delta2 = */ 26816
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::sync,
		/* .__delta2 = */ 26944
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::doallocate,
		/* .__delta2 = */ 26848
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::sys_read,
		/* .__delta2 = */ 27056
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::sys_write,
		/* .__delta2 = */ 27120
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::sys_seek,
		/* .__delta2 = */ 27088
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::sys_close,
		/* .__delta2 = */ 27184
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::sys_stat,
		/* .__delta2 = */ 27152
	}
};

__vtbl_ptr_type streambuf virtual table[18] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf type_info function,
		/* .__delta2 = */ 14328
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::~streambuf,
		/* .__delta2 = */ 11584
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::overflow,
		/* .__delta2 = */ 10848
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::underflow,
		/* .__delta2 = */ 10808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::uflow,
		/* .__delta2 = */ 10816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::pbackfail,
		/* .__delta2 = */ 11096
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::xsputn,
		/* .__delta2 = */ 10856
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::xsgetn,
		/* .__delta2 = */ 10904
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::seekoff,
		/* .__delta2 = */ 11672
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::seekpos,
		/* .__delta2 = */ 11352
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::setbuf,
		/* .__delta2 = */ 11128
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::sync,
		/* .__delta2 = */ 11088
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::doallocate,
		/* .__delta2 = */ 11464
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::sys_read,
		/* .__delta2 = */ 11960
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::sys_write,
		/* .__delta2 = */ 11968
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::sys_seek,
		/* .__delta2 = */ 11976
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::sys_close,
		/* .__delta2 = */ 11984
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &streambuf::sys_stat,
		/* .__delta2 = */ 11920
	}
};

__vtbl_ptr_type ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ios type_info function,
		/* .__delta2 = */ 14904
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ios::~ios,
		/* .__delta2 = */ 12360
	}
};

unsigned char filebuf type_info node[12];
unsigned char streambuf type_info node[12];
unsigned char ios type_info node[12];
unsigned char _ios_fields type_info node[8];
unsigned char _IO_FILE type_info node[8];

void streambuf::_un_link() {}

void streambuf::_link_in() {}

int streambuf::switch_to_get_mode() {}

void streambuf::free_backup_area() {}

int __overflow(streambuf *sb, int c) {}

int streambuf::underflow() {}

int streambuf::uflow() {}

int streambuf::overflow() {}

streamsize streambuf::xsputn(char *s, streamsize n) {}

streamsize streambuf::xsgetn(char *s, streamsize n) {}

int streambuf::ignore(int n) {
	int more;
	int count;
}

int streambuf::sync() {}

int streambuf::pbackfail(int c) {}

streambuf* streambuf::setbuf(char *p, int len) {
	streambuf *this;
	streambuf *this;
	streambuf *this;
	streambuf *this;
}

streampos streambuf::seekpos(streampos pos, int mode) {}

streampos streambuf::sseekpos(streampos pos, int mode) {}

void streambuf::setb(char *b, char *eb, int a) {}

int streambuf::doallocate() {}

void streambuf::doallocbuf() {}

streambuf* streambuf::streambuf(int flags) {}

void streambuf::~streambuf(int __in_chrg) {}

streampos streambuf::seekoff() {}

streampos streambuf::sseekoff(streamoff o, _seek_dir d, int m) {}

int streambuf::sputbackc(char c) {}

int streambuf::sungetc() {}

int streambuf::get_column() {
	streambuf *this;
	streambuf *this;
	streambuf *this;
}

int streambuf::set_column(int i) {}

int streambuf::flush_all() {}

void streambuf::flush_all_linebuffered() {}

int streambuf::sys_stat() {}

streamsize streambuf::sys_read() {}

streamsize streambuf::sys_write() {}

streampos streambuf::sys_seek() {}

int streambuf::sys_close() {}

streammarker* streammarker::streammarker(streambuf *sb) {}

void streammarker::~streammarker(int __in_chrg) {}

int streammarker::delta(streammarker &other_mark) {}

int streammarker::delta() {}

int streambuf::seekmark(streammarker &mark, int delta) {}

void streambuf::unsave_markers() {}

int ios::readable() {}

int ios::writable() {}

int ios::is_open() {}

void global destructors keyed to streambuf::_un_link() {}

void global constructors keyed to streambuf::_un_link() {}

void ios::~ios(int __in_chrg) {}

ios* ios::ios(streambuf *sb, ostream *tie_to) {
	ios *this;
	streambuf *sb;
	ostream *tie_to;
}

void ios::init(streambuf *sb, ostream *tie_to) {}

char* filebuf::file_ptr() {
	streambuf *this;
	streambuf *this;
}

char* filebuf::cur_ptr() {
	filebuf *this;
	streambuf *this;
	streambuf *this;
	streambuf *this;
	streambuf *this;
}

int filebuf::is_reading() {
	streambuf *this;
	streambuf *this;
}

int filebuf::fd() {}

int filebuf::is_open() {}

type_info& filebuf type_info function() {}

void streambuf::stossc() {}

int streambuf::snextc() {
	streambuf *this;
}

int streambuf::sgetc() {}

int streambuf::sbumpc() {}

int streambuf::sputc(int c) {}

streamsize streambuf::sgetn(char *s, streamsize n) {}

streamsize streambuf::padn(char pad, streamsize n) {}

streamsize streambuf::sputn(char *s, streamsize n) {}

int streambuf::out_waiting() {}

int streambuf::in_avail() {}

void streambuf::allocbuf() {
	streambuf *this;
}

int streambuf::allocate() {
	streambuf *this;
	streambuf *this;
}

void streambuf::linebuffered(int i) {}

void streambuf::unbuffered(int i) {}

int streambuf::linebuffered() {}

int streambuf::unbuffered() {}

streampos streambuf::pubseekpos(streampos pos, int mode) {}

streampos streambuf::pubseekoff(streamoff o, _seek_dir d, int mode) {}

int streambuf::put_mode() {}

int streambuf::have_markers() {}

int streambuf::have_backup() {}

char* streambuf::eNptr() {}

char* streambuf::Nbase() {}

char* streambuf::eBptr() {
	streambuf *this;
}

char* streambuf::Bptr() {}

char* streambuf::Bbase() {
	streambuf *this;
}

char* streambuf::eGptr() {
	streambuf *this;
}

char* streambuf::Gbase() {
	streambuf *this;
}

int streambuf::in_backup() {}

char* streambuf::shortbuf() {}

void streambuf::setg(char *eb, char *g, char *eg) {}

void streambuf::setp(char *p, char *ep) {}

void streambuf::pbump(int n) {}

void streambuf::gbump(int n) {}

void streambuf::xsetflags(int f, int mask) {}

void streambuf::xsetflags(int f) {}

int streambuf::xflags(int f) {
	int fl;
}

int streambuf::xflags() {}

void streambuf::xput_char(char c) {}

int streambuf::blen() {}

char* streambuf::ebuf() {}

char* streambuf::base() {}

char* streambuf::eback() {}

char* streambuf::pbase() {}

char* streambuf::epptr() {}

char* streambuf::egptr() {}

char* streambuf::pptr() {}

char* streambuf::gptr() {}

_IO_FILE*& streambuf::xchain() {}

void*& streambuf::_vtable() {}

type_info& streambuf type_info function() {}

int streammarker::saving() {}

void streammarker::set_offset(int offset) {}

Init* ios::Init::Init() {}

void ios::unset(state_value flag) {}

void ios::sync_with_stdio() {}

streambuf* ios::rdbuf(streambuf *_s) {
	streambuf *_old;
	ios *this;
	ios *this;
}

streambuf* ios::rdbuf() {}

void ios::exceptions(int enable) {}

int ios::exceptions() {}

int ios::operator!() {}

void* ios::operator void *() {}

int ios::rdstate() {}

int ios::bad() {}

int ios::fail() {}

int ios::eof() {}

int ios::good() {}

void ios::setstate(int flag) {
	ios *this;
}

void ios::set(int flag) {
	ios *this;
}

void ios::clear(int state) {
	ios *this;
}

void ios::_throw_failure() {}

int ios::width(int val) {
	int save;
}

int ios::width() {}

__fmtflags ios::unsetf(__fmtflags mask) {
	__fmtflags oldbits;
}

__fmtflags ios::setf(__fmtflags val, __fmtflags mask) {
	__fmtflags oldbits;
}

__fmtflags ios::setf(__fmtflags val) {
	__fmtflags oldbits;
}

int ios::precision(int newp) {}

int ios::precision() {}

__fmtflags ios::flags(__fmtflags new_val) {
	__fmtflags old_val;
}

__fmtflags ios::flags() {}

short int ios::fill(short int newf) {}

short int ios::fill() {}

ostream* ios::tie(ostream *val) {
	ostream *save;
}

ostream* ios::tie() {}

type_info& ios type_info function() {}

type_info& _ios_fields type_info function() {}

type_info& _IO_FILE type_info function() {}
