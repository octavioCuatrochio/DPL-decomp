// STATUS: NOT STARTED

#include "SlideTexture.h"

struct SlideTexture : NumberArray {
private:
	SGameOverlayGraphic *m_pGraphic;
	float m_fBaseU;
	float m_fWidth;
	CNumberSlew m_fValue;
	
public:
	SlideTexture& operator=();
	SlideTexture(COverlays *pcOvl, int id, float fMax);
	/* vtable[1] */ virtual SlideTexture(SlideTexture*, int, void);
	SlideTexture();
	/* vtable[2] */ virtual void Initialise(float value);
	/* vtable[4] */ virtual void SetValue(float value);
	/* vtable[5] */ virtual float GetValue();
	/* vtable[6] */ virtual void Update();
};

__vtbl_ptr_type SlideTexture virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SlideTexture::~SlideTexture,
		/* .__delta2 = */ -12920
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SlideTexture::Initialise,
		/* .__delta2 = */ -20520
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
		/* .__pfn = */ &SlideTexture::SetValue,
		/* .__delta2 = */ -20464
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SlideTexture::GetValue,
		/* .__delta2 = */ -12872
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SlideTexture::Update,
		/* .__delta2 = */ -20912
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

void SlideTexture::Update() {
	CNumberSlew *this;
}

void NumberArray::AddValue() {}

void SlideTexture::~SlideTexture(int __in_chrg) {
	NumberArray *this;
}

float SlideTexture::GetValue() {}

SlideTexture* SlideTexture::SlideTexture(COverlays *pcOvl, int id, float fMax) {
	NumberArray *this;
	float tMax;
}

void SlideTexture::Initialise(float value) {
	float t;
}

void SlideTexture::SetValue(float value) {
	float t;
}

void NumberArray::~NumberArray(int __in_chrg) {}

void NumberArray::Initialise() {}

void NumberArray::SetValue() {}

float NumberArray::GetValue() {}

void NumberArray::Update() {}
