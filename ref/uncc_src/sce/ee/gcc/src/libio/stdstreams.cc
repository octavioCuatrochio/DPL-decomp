// STATUS: NOT STARTED

#include "stdstreams.h"

// warning: multiple differing types with the same name (size not equal)
struct myfields {
	_ios_fields *vb;
	_G_ssize_t _gcount;
};

struct _fake_istream {
	myfields mine;
	_ios_fields base;
	char filler[16];
};

// warning: multiple differing types with the same name (size not equal)
struct myfields {
	_ios_fields *vb;
};

struct _fake_ostream {
	myfields mine;
	_ios_fields base;
	char filler[16];
};

static int use_stdiobuf = 1;

_fake_ostream cout = {
	/* .mine = */ {
		/* .vb = */ 0x40fb78
	},
	/* .base = */ {
		/* ._strbuf = */ &_IO_stdout_buf,
		/* ._tie = */ NULL,
		/* ._width = */ 0,
		/* ._flags = */ 17,
		/* ._fill = */ 32,
		/* ._state = */ 0,
		/* ._exceptions = */ 0,
		/* ._precision = */ 6,
		/* ._arrays = */ NULL
	},
	/* .filler = */ {
		/* [0] = */ 0,
		/* [1] = */ 0,
		/* [2] = */ 0,
		/* [3] = */ 0,
		/* [4] = */ 0,
		/* [5] = */ 0,
		/* [6] = */ 0,
		/* [7] = */ 0,
		/* [8] = */ 0,
		/* [9] = */ 0,
		/* [10] = */ 0,
		/* [11] = */ 0,
		/* [12] = */ 0,
		/* [13] = */ 0,
		/* [14] = */ 0,
		/* [15] = */ 0
	}
};

_fake_ostream cerr = {
	/* .mine = */ {
		/* .vb = */ 0x40fbb8
	},
	/* .base = */ {
		/* ._strbuf = */ &_IO_stderr_buf,
		/* ._tie = */ &cout,
		/* ._width = */ 0,
		/* ._flags = */ 8209,
		/* ._fill = */ 32,
		/* ._state = */ 0,
		/* ._exceptions = */ 0,
		/* ._precision = */ 6,
		/* ._arrays = */ NULL
	},
	/* .filler = */ {
		/* [0] = */ 0,
		/* [1] = */ 0,
		/* [2] = */ 0,
		/* [3] = */ 0,
		/* [4] = */ 0,
		/* [5] = */ 0,
		/* [6] = */ 0,
		/* [7] = */ 0,
		/* [8] = */ 0,
		/* [9] = */ 0,
		/* [10] = */ 0,
		/* [11] = */ 0,
		/* [12] = */ 0,
		/* [13] = */ 0,
		/* [14] = */ 0,
		/* [15] = */ 0
	}
};

_fake_istream cin = {
	/* .mine = */ {
		/* .vb = */ 0x40fc00,
		/* ._gcount = */ 0
	},
	/* .base = */ {
		/* ._strbuf = */ &_IO_stdin_buf,
		/* ._tie = */ &cout,
		/* ._width = */ 0,
		/* ._flags = */ 17,
		/* ._fill = */ 32,
		/* ._state = */ 0,
		/* ._exceptions = */ 0,
		/* ._precision = */ 6,
		/* ._arrays = */ NULL
	},
	/* .filler = */ {
		/* [0] = */ 0,
		/* [1] = */ 0,
		/* [2] = */ 0,
		/* [3] = */ 0,
		/* [4] = */ 0,
		/* [5] = */ 0,
		/* [6] = */ 0,
		/* [7] = */ 0,
		/* [8] = */ 0,
		/* [9] = */ 0,
		/* [10] = */ 0,
		/* [11] = */ 0,
		/* [12] = */ 0,
		/* [13] = */ 0,
		/* [14] = */ 0,
		/* [15] = */ 0
	}
};

_fake_ostream clog = {
	/* .mine = */ {
		/* .vb = */ 0x40fc40
	},
	/* .base = */ {
		/* ._strbuf = */ &_IO_stderr_buf,
		/* ._tie = */ &cout,
		/* ._width = */ 0,
		/* ._flags = */ 17,
		/* ._fill = */ 32,
		/* ._state = */ 0,
		/* ._exceptions = */ 0,
		/* ._precision = */ 6,
		/* ._arrays = */ NULL
	},
	/* .filler = */ {
		/* [0] = */ 0,
		/* [1] = */ 0,
		/* [2] = */ 0,
		/* [3] = */ 0,
		/* [4] = */ 0,
		/* [5] = */ 0,
		/* [6] = */ 0,
		/* [7] = */ 0,
		/* [8] = */ 0,
		/* [9] = */ 0,
		/* [10] = */ 0,
		/* [11] = */ 0,
		/* [12] = */ 0,
		/* [13] = */ 0,
		/* [14] = */ 0,
		/* [15] = */ 0
	}
};

int ios::sync_with_stdio(int new_state) {
	int old_state;
}
