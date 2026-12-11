// STATUS: NOT STARTED

#include "iovfscanf.h"

enum {
	__no_type_class = -1,
	__void_type_class = 0,
	__integer_type_class = 1,
	__char_type_class = 2,
	__enumeral_type_class = 3,
	__boolean_type_class = 4,
	__pointer_type_class = 5,
	__reference_type_class = 6,
	__offset_type_class = 7,
	__real_type_class = 8,
	__complex_type_class = 9,
	__function_type_class = 10,
	__method_type_class = 11,
	__record_type_class = 12,
	__union_type_class = 13,
	__array_type_class = 14,
	__string_type_class = 15,
	__set_type_class = 16,
	__file_type_class = 17,
	__lang_type_class = 18
};

typedef long unsigned int (*strtoulfn)(/* parameters unknown */);

int _IO_vfscanf(_IO_FILE *fp, char *fmt0, _G_va_list ap, int *errp) {
	unsigned char *fmt;
	int c;
	_G_ssize_t width;
	char *p;
	int n;
	int flags;
	char *p0;
	int nassigned;
	int nread;
	int base;
	strtoulfn ccfn;
	char ccltab[256];
	char buf[350];
	int seen_eof;
	static short int basefix[17] = {
		/* [0] = */ 10,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 3,
		/* [4] = */ 4,
		/* [5] = */ 5,
		/* [6] = */ 6,
		/* [7] = */ 7,
		/* [8] = */ 8,
		/* [9] = */ 9,
		/* [10] = */ 10,
		/* [11] = */ 11,
		/* [12] = */ 12,
		/* [13] = */ 13,
		/* [14] = */ 14,
		/* [15] = */ 15,
		/* [16] = */ 16
	};
	_G_size_t sum;
	_G_size_t r;
	long unsigned int res;
	double res;
}

static unsigned char* __sccl(char *tab, unsigned char *fmt) {
	int c;
	int n;
	int v;
}
