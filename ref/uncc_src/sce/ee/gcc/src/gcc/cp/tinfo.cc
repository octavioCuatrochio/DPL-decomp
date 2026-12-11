// STATUS: NOT STARTED

#include "tinfo.h"

struct type_info {
protected:
	char *_name;
public:
	__vtbl_ptr_type *$vf33;
	
private:
	type_info& operator=();
	type_info(char *n);
protected:
	type_info();
public:
	/* vtable[1] */ virtual type_info(type_info*, int, void);
	bool before(type_info &arg);
	char* name();
	bool operator==(type_info &arg);
	bool operator!=(type_info &arg);
};

struct bad_cast : exception {
};

struct bad_typeid : exception {
};

__vtbl_ptr_type __class_type_info virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__class_type_info type_info function,
		/* .__delta2 = */ -23664
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__class_type_info::~__class_type_info,
		/* .__delta2 = */ -23584
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__class_type_info::dcast,
		/* .__delta2 = */ -24168
	}
};

__vtbl_ptr_type __si_type_info virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__si_type_info type_info function,
		/* .__delta2 = */ -23520
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__si_type_info::~__si_type_info,
		/* .__delta2 = */ -23440
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__si_type_info::dcast,
		/* .__delta2 = */ -24320
	}
};

__vtbl_ptr_type __user_type_info virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__user_type_info type_info function,
		/* .__delta2 = */ -23384
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__user_type_info::~__user_type_info,
		/* .__delta2 = */ -23304
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__user_type_info::dcast,
		/* .__delta2 = */ -24368
	}
};

__vtbl_ptr_type bad_typeid virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &bad_typeid type_info function,
		/* .__delta2 = */ -23200
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &bad_typeid::~bad_typeid,
		/* .__delta2 = */ -23272
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &exception::what,
		/* .__delta2 = */ -24912
	}
};

__vtbl_ptr_type bad_cast virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &bad_cast type_info function,
		/* .__delta2 = */ -23048
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &bad_cast::~bad_cast,
		/* .__delta2 = */ -23120
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &exception::what,
		/* .__delta2 = */ -24912
	}
};

__vtbl_ptr_type type_info virtual table[2] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &type_info type_info function,
		/* .__delta2 = */ -22904
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &type_info::~type_info,
		/* .__delta2 = */ -24584
	}
};

unsigned char __class_type_info type_info node[12];
unsigned char __si_type_info type_info node[12];
unsigned char __user_type_info type_info node[12];
unsigned char bad_typeid type_info node[12];
unsigned char bad_cast type_info node[12];
unsigned char type_info type_info node[8];

void type_info::~type_info(int __in_chrg) {}

bool type_info::operator==(type_info &arg) {
	type_info *this;
	type_info *this;
}

void __rtti_class(void *addr, char *name, base_info *bl, size_t bn) {
	void *place;
	char *name;
	base_info *bl;
	size_t bn;
	char *n;
	char *n;
}

void __rtti_si(void *addr, char *n, type_info *ti) {
	void *place;
	char *n;
	__user_type_info &b;
	char *n;
	char *n;
}

void __rtti_user(void *addr, char *name) {
	void *place;
	char *n;
	char *n;
}

void* __user_type_info::dcast(type_info &to, void *addr) {}

void* __si_type_info::dcast(type_info &to, int require_public, void *addr, type_info *sub, void *subptr) {}

void* __class_type_info::dcast(type_info &desired, int is_public, void *objptr, type_info *sub, void *subptr) {
	void *match_found;
	size_t i;
	void *p;
	void *os;
	void *ns;
}

__class_type_info* __class_type_info::__class_type_info(char *name, base_info *bl, size_t bn) {
	__user_type_info *this;
	type_info *this;
	__user_type_info *this;
}

type_info& __class_type_info type_info function() {}

void __class_type_info::~__class_type_info(int __in_chrg) {}

__si_type_info* __si_type_info::__si_type_info(char *n, __user_type_info &b) {
	__user_type_info *this;
	type_info *this;
	__user_type_info *this;
}

type_info& __si_type_info type_info function() {}

void __si_type_info::~__si_type_info(int __in_chrg) {}

__user_type_info* __user_type_info::__user_type_info(char *n) {
	type_info *this;
}

type_info& __user_type_info type_info function() {}

void __user_type_info::~__user_type_info(int __in_chrg) {}

void bad_typeid::~bad_typeid(int __in_chrg) {
	exception *this;
}

bad_typeid* bad_typeid::bad_typeid() {
	exception *this;
	exception *this;
}

type_info& bad_typeid type_info function() {}

void bad_cast::~bad_cast(int __in_chrg) {
	exception *this;
}

bad_cast* bad_cast::bad_cast() {
	exception *this;
	exception *this;
}

type_info& bad_cast type_info function() {}

bool type_info::operator!=(type_info &arg) {}

char* type_info::name() {}

type_info* type_info::type_info(char *n) {}

type_info& type_info type_info function() {}
