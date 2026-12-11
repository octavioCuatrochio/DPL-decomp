// STATUS: NOT STARTED

#include "tinfo2.h"

struct __pointer_type_info : type_info {
	type_info &type;
};

enum cv {
	NONE = 0,
	CONST = 1,
	VOLATILE = 2,
	CONSTVOL = 3
};

struct __attr_type_info : type_info {
	type_info &type;
	cv attr;
};

struct __builtin_type_info : type_info {
};

struct __func_type_info : type_info {
};

struct __ptmf_type_info : type_info {
};

struct __ptmd_type_info : type_info {
};

struct __array_type_info : type_info {
};

__vtbl_ptr_type __array_type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__array_type_info type_info function,
		/* .__delta2 = */ -20168
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__array_type_info::~__array_type_info,
		/* .__delta2 = */ -20088
	}
};

__vtbl_ptr_type __ptmd_type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__ptmd_type_info type_info function,
		/* .__delta2 = */ -20056
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__ptmd_type_info::~__ptmd_type_info,
		/* .__delta2 = */ -19976
	}
};

__vtbl_ptr_type __ptmf_type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__ptmf_type_info type_info function,
		/* .__delta2 = */ -19944
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__ptmf_type_info::~__ptmf_type_info,
		/* .__delta2 = */ -19864
	}
};

__vtbl_ptr_type __func_type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__func_type_info type_info function,
		/* .__delta2 = */ -19832
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__func_type_info::~__func_type_info,
		/* .__delta2 = */ -19752
	}
};

__vtbl_ptr_type __builtin_type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__builtin_type_info type_info function,
		/* .__delta2 = */ -19720
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__builtin_type_info::~__builtin_type_info,
		/* .__delta2 = */ -19640
	}
};

__vtbl_ptr_type __attr_type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__attr_type_info type_info function,
		/* .__delta2 = */ -19608
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__attr_type_info::~__attr_type_info,
		/* .__delta2 = */ -19528
	}
};

__vtbl_ptr_type __pointer_type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pointer_type_info type_info function,
		/* .__delta2 = */ -19496
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pointer_type_info::~__pointer_type_info,
		/* .__delta2 = */ -19416
	}
};

unsigned char __array_type_info type_info node[12];
unsigned char __ptmd_type_info type_info node[12];
unsigned char __ptmf_type_info type_info node[12];
unsigned char __func_type_info type_info node[12];
unsigned char __builtin_type_info type_info node[12];
unsigned char __attr_type_info type_info node[12];
unsigned char __pointer_type_info type_info node[12];

unsigned char void type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char long long type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char long type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char int type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char short type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char bool type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char char type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char wchar_t type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char long double type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char double type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char float type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char unsigned int type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char unsigned long type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char unsigned long long type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char unsigned short type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char unsigned char type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

unsigned char signed char type_info node[8] = {
	/* [0] = */ 0,
	/* [1] = */ 0,
	/* [2] = */ 0,
	/* [3] = */ 0,
	/* [4] = */ 0,
	/* [5] = */ 0,
	/* [6] = */ 0,
	/* [7] = */ 0
};

bool type_info::before(type_info &arg) {}

void* __throw_type_match_rtti(void *catch_type_r, void *throw_type_r, void *objptr) {
	void *new_objptr;
	__user_type_info *p;
	__pointer_type_info *fr;
	__pointer_type_info *to;
	type_info *subfr;
	type_info *subto;
	cv cvfrom;
	cv cvto;
	__attr_type_info *at;
	__attr_type_info *at;
	__user_type_info *p;
	__pointer_type_info *pfr;
	__pointer_type_info *pto;
	bool constp;
	__attr_type_info *at;
	__attr_type_info *at;
}

bool __is_pointer(void *p) {
	__pointer_type_info *pt;
}

void __rtti_ptr(void *addr, char *n, type_info *ti) {
	void *place;
	char *n;
	type_info &ti;
	char *n;
}

void __rtti_attr(void *addr, char *n, int attrval, type_info *ti) {
	void *place;
	char *n;
	cv a;
	type_info &t;
	char *n;
}

void __rtti_func(void *addr, char *name) {
	void *place;
	char *n;
	char *n;
}

void __rtti_ptmf(void *addr, char *name) {
	void *place;
	char *n;
	char *n;
}

void __rtti_ptmd(void *addr, char *name) {
	void *place;
	char *n;
	char *n;
}

void __rtti_array(void *addr, char *name) {
	void *place;
	char *n;
	char *n;
}

void* __dynamic_cast(type_info& (*from)(/* parameters unknown */), type_info& (*to)(/* parameters unknown */), int require_public, void *address, type_info& (*sub)(/* parameters unknown */), void *subptr) {}

type_info& void type_info function() {}

type_info& long long type_info function() {}

type_info& long type_info function() {}

type_info& int type_info function() {}

type_info& short type_info function() {}

type_info& bool type_info function() {}

type_info& char type_info function() {}

type_info& wchar_t type_info function() {}

type_info& long double type_info function() {}

type_info& double type_info function() {}

type_info& float type_info function() {}

type_info& unsigned int type_info function() {}

type_info& unsigned long type_info function() {}

type_info& unsigned long long type_info function() {}

type_info& unsigned short type_info function() {}

type_info& unsigned char type_info function() {}

type_info& signed char type_info function() {}

type_info& __array_type_info type_info function() {}

void __array_type_info::~__array_type_info(int __in_chrg) {}

type_info& __ptmd_type_info type_info function() {}

void __ptmd_type_info::~__ptmd_type_info(int __in_chrg) {}

type_info& __ptmf_type_info type_info function() {}

void __ptmf_type_info::~__ptmf_type_info(int __in_chrg) {}

type_info& __func_type_info type_info function() {}

void __func_type_info::~__func_type_info(int __in_chrg) {}

type_info& __builtin_type_info type_info function() {}

void __builtin_type_info::~__builtin_type_info(int __in_chrg) {}

type_info& __attr_type_info type_info function() {}

void __attr_type_info::~__attr_type_info(int __in_chrg) {}

type_info& __pointer_type_info type_info function() {}

void __pointer_type_info::~__pointer_type_info(int __in_chrg) {}
