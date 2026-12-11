// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_FLOATARRAY_H
#define PROJECTS_DRIVER4_OVERLAYS_FLOATARRAY_H

extern __vtbl_ptr_type FloatArray virtual table[8];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type NumberArray virtual table[8];

void FloatArray::~FloatArray(int __in_chrg);
void NumberArray::~NumberArray(int __in_chrg);

#endif // PROJECTS_DRIVER4_OVERLAYS_FLOATARRAY_H
