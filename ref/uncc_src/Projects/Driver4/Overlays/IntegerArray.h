// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_INTEGERARRAY_H
#define PROJECTS_DRIVER4_OVERLAYS_INTEGERARRAY_H

struct IntegerArray : NumberArray {
private:
	SGameOverlaySpec *m_pOvl[5];
	float m_fBaseU[5];
	float m_fWidth[5];
	float m_fValue;
	float m_fFactor;
	float m_fMax;
	
public:
	IntegerArray& operator=();
	IntegerArray(COverlays *pcOvl, int *pIDs, float fFactor, float fMax);
	/* vtable[1] */ virtual IntegerArray(IntegerArray*, int, void);
	IntegerArray();
	/* vtable[2] */ virtual void Initialise(float value);
	/* vtable[3] */ virtual void AddValue(float value);
	/* vtable[4] */ virtual void SetValue(float value);
	/* vtable[5] */ virtual float GetValue();
	/* vtable[6] */ virtual void Update();
private:
	void SetNumber(int overlay, int number);
};

extern __vtbl_ptr_type IntegerArray virtual table[8];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type NumberArray virtual table[8];

void IntegerArray::~IntegerArray(int __in_chrg);
void NumberArray::~NumberArray(int __in_chrg);

#endif // PROJECTS_DRIVER4_OVERLAYS_INTEGERARRAY_H
