// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_GCC_CP_EXCEPTION_H
#define SCE_EE_GCC_SRC_GCC_CP_EXCEPTION_H

typedef struct {
	__eh_matcher match_function;
	short int language;
	short int version;
} __eh_info;

typedef void (*terminate_handler)(/* parameters unknown */);
typedef void (*unexpected_handler)(/* parameters unknown */);
extern __vtbl_ptr_type bad_exception virtual table[3];
extern __vtbl_ptr_type exception virtual table[3];
extern unsigned char bad_exception type_info node[12];
extern unsigned char exception type_info node[8];

void terminate();
void __default_unexpected();
terminate_handler set_terminate(terminate_handler func);
unexpected_handler set_unexpected(unexpected_handler func);
void unexpected();
void* __cp_exception_info();
cp_eh_info* __cp_eh_info();
cp_eh_info* __start_cp_handler();
void* __eh_alloc(size_t size);
void __eh_free(void *p);
void* __cplus_type_matcher(cp_eh_info *info, rtimetype match_info, exception_descriptor *exception_table);
void __cp_push_exception(void *value, void *type, void (*cleanup)(/* parameters unknown */));
void __cp_pop_exception(cp_eh_info *p);
void __uncatch_exception();
void __check_eh_spec(int n, void **spec);
void __throw_bad_cast();
void __throw_bad_typeid();
bool uncaught_exception();
void bad_exception::~bad_exception(int __in_chrg);
bad_exception* bad_exception::bad_exception();
type_info& bad_exception type_info function();
void exception::~exception(int __in_chrg);
type_info& exception type_info function();

#endif // SCE_EE_GCC_SRC_GCC_CP_EXCEPTION_H
