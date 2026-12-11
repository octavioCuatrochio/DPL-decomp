// STATUS: NOT STARTED

#ifndef SCE_EE_GCC_SRC_GCC_CP_TINFO_H
#define SCE_EE_GCC_SRC_GCC_CP_TINFO_H

struct __user_type_info : type_info {
	__user_type_info& operator=();
	__user_type_info(char *n);
	/* vtable[1] */ virtual __user_type_info(__user_type_info*, int, void);
	__user_type_info();
	/* vtable[2] */ virtual void* dcast(type_info &to, void *addr);
};

struct __si_type_info : __user_type_info {
private:
	__user_type_info &base;
	
public:
	__si_type_info& operator=();
	__si_type_info(char *n, __user_type_info &b);
	/* vtable[1] */ virtual __si_type_info(__si_type_info*, int, void);
	__si_type_info();
	/* vtable[2] */ virtual void* dcast(type_info &to, int require_public, void *addr, type_info *sub, void *subptr);
};

enum access {
	PUBLIC = 1,
	PROTECTED = 2,
	PRIVATE = 3
};

struct base_info {
	__user_type_info *base;
	USItype offset : 29;
	bool is_virtual : 1;
	access access;
};

struct __class_type_info : __user_type_info {
	base_info *base_list;
	size_t n_bases;
	
	__class_type_info& operator=();
	__class_type_info(char *name, base_info *bl, size_t bn);
	/* vtable[1] */ virtual __class_type_info(__class_type_info*, int, void);
	__class_type_info();
	/* vtable[2] */ virtual void* dcast(type_info &desired, int is_public, void *objptr, type_info *sub, void *subptr);
};

extern __vtbl_ptr_type __class_type_info virtual table[3];
extern __vtbl_ptr_type __si_type_info virtual table[3];
extern __vtbl_ptr_type __user_type_info virtual table[3];
extern __vtbl_ptr_type bad_typeid virtual table[3];
extern __vtbl_ptr_type bad_cast virtual table[3];
extern __vtbl_ptr_type type_info virtual table[2];
extern unsigned char __class_type_info type_info node[12];
extern unsigned char __si_type_info type_info node[12];
extern unsigned char __user_type_info type_info node[12];
extern unsigned char bad_typeid type_info node[12];
extern unsigned char bad_cast type_info node[12];
extern unsigned char type_info type_info node[8];

void type_info::~type_info(int __in_chrg);
void __rtti_class(void *addr, char *name, base_info *bl, size_t bn);
void __rtti_si(void *addr, char *n, type_info *ti);
void __rtti_user(void *addr, char *name);
type_info& __class_type_info type_info function();
void __class_type_info::~__class_type_info(int __in_chrg);
type_info& __si_type_info type_info function();
void __si_type_info::~__si_type_info(int __in_chrg);
type_info& __user_type_info type_info function();
void __user_type_info::~__user_type_info(int __in_chrg);
void bad_typeid::~bad_typeid(int __in_chrg);
bad_typeid* bad_typeid::bad_typeid();
type_info& bad_typeid type_info function();
void bad_cast::~bad_cast(int __in_chrg);
bad_cast* bad_cast::bad_cast();
type_info& bad_cast type_info function();
type_info& type_info type_info function();

#endif // SCE_EE_GCC_SRC_GCC_CP_TINFO_H
