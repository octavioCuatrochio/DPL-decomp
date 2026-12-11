// STATUS: NOT STARTED

#include "exception.h"

// warning: multiple differing types with the same name (size not equal)
struct exception {
	__vtbl_ptr_type *$vf26;
	
	exception& operator=();
	exception();
	exception();
	/* vtable[1] */ virtual exception(exception*, int, void);
	/* vtable[2] */ virtual char* what();
};

struct bad_exception : exception {
};

struct cp_eh_info {
	__eh_info eh_info;
	void *value;
	void *type;
	void (*cleanup)(/* parameters unknown */);
	bool caught;
	cp_eh_info *next;
	long int handlers;
	void *original_value;
};

typedef void* (*rtimetype)(/* parameters unknown */);
static void (*__unexpected_func)(/* parameters unknown */) = &__default_unexpected;

__vtbl_ptr_type bad_exception virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &bad_exception type_info function,
		/* .__delta2 = */ -24800
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &bad_exception::~bad_exception,
		/* .__delta2 = */ -24872
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &exception::what,
		/* .__delta2 = */ -24912
	}
};

__vtbl_ptr_type exception virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &exception type_info function,
		/* .__delta2 = */ -24648
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &exception::~exception,
		/* .__delta2 = */ -24720
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &exception::what,
		/* .__delta2 = */ -24912
	}
};

unsigned char bad_exception type_info node[12];
unsigned char exception type_info node[8];

void terminate() {}

void __default_unexpected() {}

terminate_handler set_terminate(terminate_handler func) {
	terminate_handler old;
}

unexpected_handler set_unexpected(unexpected_handler func) {
	unexpected_handler old;
}

void unexpected() {}

void* __cp_exception_info() {}

cp_eh_info* __cp_eh_info() {}

cp_eh_info* __start_cp_handler() {
	cp_eh_info *p;
}

void* __eh_alloc(size_t size) {
	void *p;
}

void __eh_free(void *p) {}

void* __cplus_type_matcher(cp_eh_info *info, rtimetype match_info, exception_descriptor *exception_table) {
	void *ret;
}

void __cp_push_exception(void *value, void *type, void (*cleanup)(/* parameters unknown */)) {
	cp_eh_info *p;
	cp_eh_info **q;
}

void __cp_pop_exception(cp_eh_info *p) {
	cp_eh_info **q;
}

void __uncatch_exception() {
	cp_eh_info *p;
}

void __check_eh_spec(int n, void **spec) {
	cp_eh_info *p;
	int i;
	cp_eh_info *__exception_info;
	type_info &bad_exc;
	int i;
	int i;
}

void __throw_bad_cast() {}

void __throw_bad_typeid() {}

bool uncaught_exception() {
	cp_eh_info *p;
}

char* exception::what() {}

void bad_exception::~bad_exception(int __in_chrg) {
	exception *this;
}

bad_exception* bad_exception::bad_exception() {
	exception *this;
	exception *this;
}

type_info& bad_exception type_info function() {}

void exception::~exception(int __in_chrg) {}

exception* exception::exception() {}

type_info& exception type_info function() {}
