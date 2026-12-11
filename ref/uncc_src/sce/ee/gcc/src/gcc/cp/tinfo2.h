// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_GCC_CP_TINFO2_H
#define SCE_EE_GCC_SRC_GCC_CP_TINFO2_H

extern __vtbl_ptr_type __array_type_info virtual table[2];
extern __vtbl_ptr_type __ptmd_type_info virtual table[2];
extern __vtbl_ptr_type __ptmf_type_info virtual table[2];
extern __vtbl_ptr_type __func_type_info virtual table[2];
extern __vtbl_ptr_type __builtin_type_info virtual table[2];
extern __vtbl_ptr_type __attr_type_info virtual table[2];
extern __vtbl_ptr_type __pointer_type_info virtual table[2];
extern unsigned char __array_type_info type_info node[12];
extern unsigned char __ptmd_type_info type_info node[12];
extern unsigned char __ptmf_type_info type_info node[12];
extern unsigned char __func_type_info type_info node[12];
extern unsigned char __builtin_type_info type_info node[12];
extern unsigned char __attr_type_info type_info node[12];
extern unsigned char __pointer_type_info type_info node[12];
extern unsigned char void type_info node[8];
extern unsigned char long long type_info node[8];
extern unsigned char long type_info node[8];
extern unsigned char int type_info node[8];
extern unsigned char short type_info node[8];
extern unsigned char bool type_info node[8];
extern unsigned char char type_info node[8];
extern unsigned char wchar_t type_info node[8];
extern unsigned char long double type_info node[8];
extern unsigned char double type_info node[8];
extern unsigned char float type_info node[8];
extern unsigned char unsigned int type_info node[8];
extern unsigned char unsigned long type_info node[8];
extern unsigned char unsigned long long type_info node[8];
extern unsigned char unsigned short type_info node[8];
extern unsigned char unsigned char type_info node[8];
extern unsigned char signed char type_info node[8];

void* __throw_type_match_rtti(void *catch_type_r, void *throw_type_r, void *objptr);
bool __is_pointer(void *p);
void __rtti_ptr(void *addr, char *n, type_info *ti);
void __rtti_attr(void *addr, char *n, int attrval, type_info *ti);
void __rtti_func(void *addr, char *name);
void __rtti_ptmf(void *addr, char *name);
void __rtti_ptmd(void *addr, char *name);
void __rtti_array(void *addr, char *name);
void* __dynamic_cast(type_info& (*from)(/* parameters unknown */), type_info& (*to)(/* parameters unknown */), int require_public, void *address, type_info& (*sub)(/* parameters unknown */), void *subptr);
type_info& void type_info function();
type_info& long long type_info function();
type_info& long type_info function();
type_info& int type_info function();
type_info& short type_info function();
type_info& bool type_info function();
type_info& char type_info function();
type_info& wchar_t type_info function();
type_info& long double type_info function();
type_info& double type_info function();
type_info& float type_info function();
type_info& unsigned int type_info function();
type_info& unsigned long type_info function();
type_info& unsigned long long type_info function();
type_info& unsigned short type_info function();
type_info& unsigned char type_info function();
type_info& signed char type_info function();
type_info& __array_type_info type_info function();
void __array_type_info::~__array_type_info(int __in_chrg);
type_info& __ptmd_type_info type_info function();
void __ptmd_type_info::~__ptmd_type_info(int __in_chrg);
type_info& __ptmf_type_info type_info function();
void __ptmf_type_info::~__ptmf_type_info(int __in_chrg);
type_info& __func_type_info type_info function();
void __func_type_info::~__func_type_info(int __in_chrg);
type_info& __builtin_type_info type_info function();
void __builtin_type_info::~__builtin_type_info(int __in_chrg);
type_info& __attr_type_info type_info function();
void __attr_type_info::~__attr_type_info(int __in_chrg);
type_info& __pointer_type_info type_info function();
void __pointer_type_info::~__pointer_type_info(int __in_chrg);

#endif // SCE_EE_GCC_SRC_GCC_CP_TINFO2_H
