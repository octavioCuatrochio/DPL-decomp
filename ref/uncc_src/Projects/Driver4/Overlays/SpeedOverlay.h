// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_SPEEDOVERLAY_H
#define PROJECTS_DRIVER4_OVERLAYS_SPEEDOVERLAY_H

struct NumberArray {
	__vtbl_ptr_type *$vf13352;
	
	NumberArray& operator=();
	NumberArray();
	NumberArray();
	/* vtable[1] */ virtual NumberArray(NumberArray*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void AddValue();
	/* vtable[4] */ virtual void SetValue();
	/* vtable[5] */ virtual float GetValue();
	/* vtable[6] */ virtual void Update();
};

extern __vtbl_ptr_type SpeedOverlay virtual table[8];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type NumberArray virtual table[8];

void SpeedOverlay::~SpeedOverlay(int __in_chrg);
void NumberArray::~NumberArray(int __in_chrg);

#endif // PROJECTS_DRIVER4_OVERLAYS_SPEEDOVERLAY_H
