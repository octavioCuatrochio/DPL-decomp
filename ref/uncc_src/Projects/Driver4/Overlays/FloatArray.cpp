// STATUS: NOT STARTED

#include "FloatArray.h"

struct FloatArray : NumberArray {
private:
	SGameOverlayGraphic *m_pOvl[5];
	CNumberSlew m_cValue;
	float m_fFactor;
	float m_fMax;
	bool m_bRoundToInt;
	
public:
	FloatArray& operator=();
	FloatArray(COverlays *pcOvl, int *pIDs, float fFactor, float fMax, float fIncSpeed, float fDecSpeed, bool bRoundToInt);
	/* vtable[1] */ virtual FloatArray(FloatArray*, int, void);
	FloatArray();
	/* vtable[2] */ virtual void Initialise(float value);
	/* vtable[3] */ virtual void AddValue(float value);
	/* vtable[4] */ virtual void SetValue(float value);
	/* vtable[5] */ virtual float GetValue();
	/* vtable[6] */ virtual void Update();
private:
	void SetNumber(SGameOverlayGraphic *pOvl, float value);
};

__vtbl_ptr_type FloatArray virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FloatArray::~FloatArray,
		/* .__delta2 = */ -13168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FloatArray::Initialise,
		/* .__delta2 = */ 27648
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FloatArray::AddValue,
		/* .__delta2 = */ 27704
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FloatArray::SetValue,
		/* .__delta2 = */ 27768
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FloatArray::GetValue,
		/* .__delta2 = */ -13120
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FloatArray::Update,
		/* .__delta2 = */ 26824
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type NumberArray virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NumberArray::~NumberArray,
		/* .__delta2 = */ -13112
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NumberArray::Initialise,
		/* .__delta2 = */ -13064
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NumberArray::AddValue,
		/* .__delta2 = */ -13056
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NumberArray::SetValue,
		/* .__delta2 = */ -13048
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NumberArray::GetValue,
		/* .__delta2 = */ -13040
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NumberArray::Update,
		/* .__delta2 = */ -13024
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void FloatArray::Update() {
	float fV;
	float v10000;
	float v01000;
	float v00100;
	float v00010;
	float v00001;
	float vr;
	int val;
	CNumberSlew *this;
}

void FloatArray::~FloatArray(int __in_chrg) {
	NumberArray *this;
}

float FloatArray::GetValue() {}

FloatArray* FloatArray::FloatArray(COverlays *pcOvl, int *pIDs, float fFactor, float fMax, float fIncSpeed, float fDecSpeed, bool bRoundToInt) {
	NumberArray *this;
	float tUp;
	float tDn;
	float tMax;
}

void FloatArray::Initialise(float value) {
	float t;
}

void FloatArray::AddValue(float value) {}

void FloatArray::SetValue(float value) {
	float old;
	float t;
}

void FloatArray::SetNumber(SGameOverlayGraphic *pOvl, float value) {
	int number;
	float rem;
}

void NumberArray::~NumberArray(int __in_chrg) {}

void NumberArray::Initialise() {}

void NumberArray::AddValue() {}

void NumberArray::SetValue() {}

float NumberArray::GetValue() {}

void NumberArray::Update() {}
