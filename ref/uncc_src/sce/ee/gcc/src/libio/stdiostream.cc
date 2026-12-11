// STATUS: NOT STARTED

#include "stdiostream.h"

struct stdiobuf : filebuf {
protected:
	FILE *_file;
	
public:
	stdiobuf& operator=();
	stdiobuf(FILE *f);
	FILE* stdiofile();
	stdiobuf();
	/* vtable[1] */ virtual stdiobuf(stdiobuf*, int, void);
	int buffered();
	void buffered(stdiobuf*, int, void);
	/* vtable[13] */ virtual streamsize sys_read(char *buf, streamsize size);
	/* vtable[15] */ virtual streampos sys_seek(streamoff offset, _seek_dir dir);
	/* vtable[14] */ virtual streamsize sys_write(char *buf, streamsize n);
	/* vtable[16] */ virtual int sys_close();
	/* vtable[11] */ virtual int sync();
	/* vtable[2] */ virtual int overflow(int c);
	/* vtable[6] */ virtual streamsize xsputn(char *s, streamsize n);
};

struct istdiostream : istream {
private:
	stdiobuf _file;
	
public:
	istdiostream& operator=();
	istdiostream(int __in_chrg, FILE *__f);
	/* vtable[1] */ virtual istdiostream(istdiostream*, int, void);
	istdiostream();
	stdiobuf* rdbuf();
	int buffered();
	void buffered(istdiostream*, int, void);
};

struct ostdiostream : ostream {
private:
	stdiobuf _file;
	
public:
	ostdiostream& operator=();
	ostdiostream(int __in_chrg, FILE *__f);
	/* vtable[1] */ virtual ostdiostream(ostdiostream*, int, void);
	ostdiostream();
	stdiobuf* rdbuf();
	int buffered();
	void buffered(ostdiostream*, int, void);
};

__vtbl_ptr_type ostdiostream::ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ -104,
		/* .__index = */ 0,
		/* .__pfn = */ &ostdiostream type_info function,
		/* .__delta2 = */ -19432
	},
	/* [1] = */ {
		/* .__delta = */ -104,
		/* .__index = */ 0,
		/* .__pfn = */ &ostdiostream::~ostdiostream,
		/* .__delta2 = */ -19344
	}
};

__vtbl_ptr_type istdiostream::ios virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ -104,
		/* .__index = */ 0,
		/* .__pfn = */ &istdiostream type_info function,
		/* .__delta2 = */ -18640
	},
	/* [1] = */ {
		/* .__delta = */ -104,
		/* .__index = */ 0,
		/* .__pfn = */ &istdiostream::~istdiostream,
		/* .__delta2 = */ -18552
	}
};

__vtbl_ptr_type stdiobuf virtual table[18] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &stdiobuf type_info function,
		/* .__delta2 = */ -18288
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &stdiobuf::~stdiobuf,
		/* .__delta2 = */ -20688
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &stdiobuf::overflow,
		/* .__delta2 = */ -20176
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
		/* .__pfn = */ &stdiobuf::xsputn,
		/* .__delta2 = */ -20096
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
		/* .__pfn = */ &stdiobuf::sync,
		/* .__delta2 = */ -20272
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
		/* .__pfn = */ &stdiobuf::sys_read,
		/* .__delta2 = */ -20600
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &stdiobuf::sys_write,
		/* .__delta2 = */ -20448
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &stdiobuf::sys_seek,
		/* .__delta2 = */ -20352
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &stdiobuf::sys_close,
		/* .__delta2 = */ -20320
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &filebuf::sys_stat,
		/* .__delta2 = */ 27152
	}
};

unsigned char ostdiostream type_info node[16];
unsigned char istdiostream type_info node[16];
unsigned char stdiobuf type_info node[12];

stdiobuf* stdiobuf::stdiobuf(FILE *f) {}

void stdiobuf::~stdiobuf(int __in_chrg) {}

streamsize stdiobuf::sys_read(char *buf, streamsize size) {
	int ch;
}

streamsize stdiobuf::sys_write(char *buf, streamsize n) {
	_G_ssize_t count;
}

streampos stdiobuf::sys_seek(streamoff offset, _seek_dir dir) {}

int stdiobuf::sys_close() {}

int stdiobuf::sync() {
	streambuf *this;
}

int stdiobuf::overflow(int c) {}

streamsize stdiobuf::xsputn(char *s, streamsize n) {
	stdiobuf *this;
}

void stdiobuf::buffered(int b) {}

void ostdiostream::buffered(int _i) {}

int ostdiostream::buffered() {}

stdiobuf* ostdiostream::rdbuf() {}

ostdiostream* ostdiostream::ostdiostream(int __in_chrg, FILE *__f) {
	__vtbl_ptr_type _vt$12ostdiostream$3ios[2];
	ostream *this;
	ios *this;
	ostream *this;
}

type_info& ostdiostream type_info function() {}

void ostdiostream::~ostdiostream(int __in_chrg) {
	ostream *this;
}

void istdiostream::buffered(int _i) {}

int istdiostream::buffered() {}

stdiobuf* istdiostream::rdbuf() {}

istdiostream* istdiostream::istdiostream(int __in_chrg, FILE *__f) {
	__vtbl_ptr_type _vt$12istdiostream$3ios[2];
	istream *this;
	__vtbl_ptr_type _vt$7istream$3ios[2];
	ios *this;
	istream *this;
}

type_info& istdiostream type_info function() {}

void istdiostream::~istdiostream(int __in_chrg) {
	istream *this;
}

int stdiobuf::buffered() {}

FILE* stdiobuf::stdiofile() {}

type_info& stdiobuf type_info function() {}
