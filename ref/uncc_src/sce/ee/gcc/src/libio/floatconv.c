// STATUS: NOT STARTED

#include "floatconv.h"

typedef _G_uint32_t unsigned32;

union doubleword {
	double d;
	unsigned32 u[2];
};

typedef struct {
	Bigint *next;
	int k;
	int maxwds;
	short int on_stack;
	short int sign;
	int wds;
	unsigned32 x[8];
} Bigint;

static double tens[0] = {
};

static double bigtens[0] = {
};

static double tinytens[0] = {
};

static Bigint* Binit(Bigint *v) {}

static Bigint* Balloc(int k) {
	int x;
}

static void Bfree(Bigint *v) {}

static void Bcopy(Bigint *x, Bigint *y) {
	unsigned32 *xp;
	unsigned32 *yp;
	int i;
}

static Bigint* Brealloc(Bigint *b, int k) {
	Bigint *rv;
}

static Bigint* multadd(Bigint *b, int m, int a) {
	int i;
	int wds;
	unsigned32 *x;
	unsigned32 y;
	unsigned32 xi;
	unsigned32 z;
}

static Bigint* s2b(Bigint *result, char *s, int nd0, int nd, unsigned32 y9) {
	int i;
	int k;
	_G_int32_t y;
}

static int hi0bits(unsigned32 x) {
	int k;
}

static int lo0bits(unsigned32 *y) {
	int k;
	unsigned32 x;
}

static Bigint* i2b(Bigint *result, int i) {}

static Bigint* mult(Bigint *c, Bigint *a, Bigint *b) {
	int k;
	int wc;
	unsigned32 carry;
	unsigned32 y;
	unsigned32 z;
	unsigned32 *x;
	unsigned32 *xa;
	unsigned32 *xae;
	unsigned32 *xb;
	unsigned32 *xbe;
	unsigned32 *xc;
	unsigned32 *xc0;
	unsigned32 z2;
	Bigint *tmp;
}

static Bigint* pow5mult(Bigint *b, int k) {
	static int p05[6] = {
		/* [0] = */ 5,
		/* [1] = */ 25,
		/* [2] = */ 125,
		/* [3] = */ 625,
		/* [4] = */ 3125,
		/* [5] = */ 15625
	};
}

static Bigint* lshift(Bigint *b, int k) {
	int i;
	unsigned32 *x;
	unsigned32 *x1;
	unsigned32 *xe;
	int old_wds;
	int n;
	int k1;
	int n1;
	int k1;
	unsigned32 z;
	unsigned32 w;
}

static int cmp(Bigint *a, Bigint *b) {
	unsigned32 *xa;
	unsigned32 *xa0;
	unsigned32 *xb;
	unsigned32 *xb0;
	int i;
	int j;
}

static Bigint* diff(Bigint *c, Bigint *a, Bigint *b) {
	int i;
	int wa;
	int wb;
	_G_int32_t borrow;
	_G_int32_t y;
	unsigned32 *xa;
	unsigned32 *xae;
	unsigned32 *xb;
	unsigned32 *xbe;
	unsigned32 *xc;
	_G_int32_t z;
	Bigint *tmp;
}

static double ulp(double x) {
	_G_int32_t L;
	double a;
	doubleword _du;
	doubleword _du;
	doubleword _du;
}

static double b2d(Bigint *a, int *e) {
	unsigned32 *xa;
	unsigned32 *xa0;
	unsigned32 w;
	unsigned32 y;
	unsigned32 z;
	int k;
	double d;
	unsigned32 d0;
	unsigned32 d1;
	doubleword _du;
}

static Bigint* d2b(Bigint *result, double d, _G_int32_t *e, _G_int32_t *bits) {
	int de;
	int i;
	int k;
	unsigned32 *x;
	unsigned32 y;
	unsigned32 z;
	unsigned32 d0;
	doubleword _du;
	doubleword _du;
}

static double ratio(Bigint *a, Bigint *b) {
	double da;
	double db;
	int k;
	int ka;
	int kb;
	doubleword _du;
	doubleword _du;
}

double _IO_strtod(char *s00, char **se) {
	_G_int32_t bb2;
	_G_int32_t bb5;
	_G_int32_t bbe;
	_G_int32_t bd2;
	_G_int32_t bd5;
	_G_int32_t bbbits;
	_G_int32_t bs2;
	_G_int32_t c;
	_G_int32_t dsign;
	_G_int32_t e;
	_G_int32_t e1;
	_G_int32_t esign;
	_G_int32_t i;
	_G_int32_t j;
	_G_int32_t k;
	_G_int32_t nd;
	_G_int32_t nd0;
	_G_int32_t nf;
	_G_int32_t nz;
	_G_int32_t nz0;
	_G_int32_t sign;
	char *s;
	char *s0;
	char *s1;
	double aadj;
	double aadj1;
	double rv;
	double rv0;
	_G_int32_t L;
	unsigned32 y;
	unsigned32 z;
	Bigint _bb;
	Bigint _b_avail;
	Bigint _bd;
	Bigint _bd0;
	Bigint _bs;
	Bigint _delta;
	Bigint *bb;
	Bigint *bd;
	Bigint *bd0;
	Bigint *bs;
	Bigint *b_avail;
	Bigint *delta;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
}

static int quorem(Bigint *b, Bigint *S) {
	int n;
	_G_int32_t borrow;
	_G_int32_t y;
	unsigned32 carry;
	unsigned32 q;
	unsigned32 ys;
	unsigned32 *bx;
	unsigned32 *bxe;
	unsigned32 *sx;
	unsigned32 *sxe;
	_G_int32_t z;
	unsigned32 si;
	unsigned32 zs;
}

char* _IO_dtoa(double d, int mode, int ndigits, int *decpt, int *sign, char **rve) {
	_G_int32_t bbits;
	_G_int32_t b2;
	_G_int32_t b5;
	_G_int32_t be;
	_G_int32_t dig;
	_G_int32_t i;
	_G_int32_t ieps;
	_G_int32_t ilim;
	_G_int32_t ilim0;
	_G_int32_t ilim1;
	_G_int32_t j;
	_G_int32_t j1;
	_G_int32_t k;
	_G_int32_t k0;
	_G_int32_t k_check;
	_G_int32_t leftright;
	_G_int32_t m2;
	_G_int32_t m5;
	_G_int32_t s2;
	_G_int32_t s5;
	_G_int32_t spec_case;
	_G_int32_t try_quick;
	_G_int32_t L;
	int denorm;
	Bigint _b_avail;
	Bigint _b;
	Bigint _mhi;
	Bigint _mlo;
	Bigint _S;
	Bigint *b_avail;
	Bigint *b;
	Bigint *S;
	Bigint *mhi;
	Bigint *mlo;
	double d2;
	double ds;
	double eps;
	char *s;
	char *s0;
	static Bigint *result = NULL;
	static int result_k;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	unsigned32 x;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
	doubleword _du;
}
