// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_GCC_LIBGCC2_H
#define SCE_EE_GCC_SRC_GCC_LIBGCC2_H

typedef void (*func_ptr)(/* parameters unknown */);

struct eh_context {
	void *handler_label;
	void **dynamic_handler_chain;
	void *info;
	void *table_index;
};

typedef struct {
	void *start_region;
	void *end_region;
	void *exception_handler;
	void *match_info;
} exception_table;

typedef struct {
	short int language;
	short int version;
} exception_lang_info;

typedef struct {
	void *runtime_id_field;
	exception_lang_info lang;
	exception_table table[1];
} exception_descriptor;

typedef long int DItype;
typedef long unsigned int UDItype;
extern func_ptr __CTOR_LIST__[2];
extern func_ptr __DTOR_LIST__[2];
extern void (*__terminate_func)(/* parameters unknown */);

void __do_global_dtors();
void __do_global_ctors();
void __main();
void exit(int status);
void __pure_virtual();
void __default_terminate();
void __terminate();
void* __throw_type_match(void *catch_type, void *throw_type, void *obj);
void __empty();
void* __get_eh_context();
void** __get_eh_info();
void*** __get_dynamic_handler_chain();
void __sjthrow();
void __sjpopnthrow();
int __eh_rtime_match(void *rtime);
short int __get_eh_table_version(exception_descriptor *table);
short int __get_eh_table_language(exception_descriptor *table);
void __unwinding_cleanup();
void __throw();
void __rethrow(void *index);
DItype __muldi3(DItype u, DItype v);
DItype __divdi3(DItype u, DItype v);
DItype __fixdfdi(DFtype a);
DItype __fixunsdfdi(DFtype a);
DItype __fixunssfdi(SFtype original_a);
DFtype __floatdidf(DItype u);
SFtype __floatdisf(DItype u);
DItype __moddi3(DItype u, DItype v);
UDItype __udivdi3(UDItype n, UDItype d);
UDItype __umoddi3(UDItype u, UDItype v);

#endif // SCE_EE_GCC_SRC_GCC_LIBGCC2_H
