// STATUS: NOT STARTED

#include "libgcc2.h"

struct eh_full_context {
	eh_context c;
	void *top_elt[2];
};

typedef int ptr_type;

func_ptr __CTOR_LIST__[2] = {
	/* [0] = */ 0x1c5,
	/* [1] = */ &_GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_Car_AICivilianCar.cppPQaaaa
};

func_ptr __DTOR_LIST__[2] = {
	/* [0] = */ 0x1,
	/* [1] = */ &sn_dereg_frame
};

void (*__terminate_func)(/* parameters unknown */) = &__default_terminate;
static eh_context* (*get_eh_context)(/* parameters unknown */) = &eh_context_initialize;

static UQItype __clz_tab[0] = {
};

static UQItype __clz_tab[0] = {
};

static UQItype __clz_tab[0] = {
};

static UQItype __clz_tab[0] = {
};

void __do_global_dtors() {}

void __do_global_ctors() {}

void __main() {}

void exit(int status) {}

void __pure_virtual() {}

void __default_terminate() {}

void __terminate() {}

void* __throw_type_match(void *catch_type, void *throw_type, void *obj) {}

void __empty() {}

static void* new_eh_context() {}

void* __get_eh_context() {}

void** __get_eh_info() {}

static eh_context* eh_context_initialize() {}

static eh_context* eh_context_static() {}

void*** __get_dynamic_handler_chain() {}

void __sjthrow() {}

void __sjpopnthrow() {}

int __eh_rtime_match(void *rtime) {}

short int __get_eh_table_version(exception_descriptor *table) {}

short int __get_eh_table_language(exception_descriptor *table) {}

static void* old_find_exception_handler(void *pc, old_exception_table *table) {}

static void* find_exception_handler(void *pc, exception_descriptor *table, __eh_info *eh_info, int rethrow, int *cleanup) {}

static word_type* get_reg_addr(unsigned int reg, frame_state *udata, frame_state *sub_udata) {}

static void copy_reg(unsigned int reg, frame_state *udata, frame_state *target_udata) {}

static void* next_stack_level(void *pc, frame_state *udata, frame_state *caller_udata) {}

void __unwinding_cleanup() {}

static void* throw_helper(eh_context *eh, void *pc, frame_state *my_udata, frame_state **udata_p) {}

void __throw() {}

void __rethrow(void *index) {}

DItype __muldi3(DItype u, DItype v) {}

DItype __divdi3(DItype u, DItype v) {}

DItype __fixdfdi(DFtype a) {}

DItype __fixunsdfdi(DFtype a) {}

DItype __fixunssfdi(SFtype original_a) {}

DFtype __floatdidf(DItype u) {}

SFtype __floatdisf(DItype u) {}

DItype __moddi3(DItype u, DItype v) {}

UDItype __udivdi3(UDItype n, UDItype d) {}

UDItype __umoddi3(UDItype u, UDItype v) {}
