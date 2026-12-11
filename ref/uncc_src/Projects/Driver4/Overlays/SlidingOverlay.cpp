// STATUS: NOT STARTED

#include "SlidingOverlay.h"

struct SlidingOverlay : NumberArray {
private:
	SGameOverlayGraphic *m_pGraphic;
	ESlideDirection m_eSlide;
	float m_fValue;
	
public:
	SlidingOverlay& operator=();
	SlidingOverlay(COverlays *pcOverlay, int id, ESlideDirection eDirection);
	/* vtable[1] */ virtual SlidingOverlay(SlidingOverlay*, int, void);
	SlidingOverlay();
	/* vtable[2] */ virtual void Initialise(float value);
	/* vtable[3] */ virtual void AddValue(float value);
	/* vtable[4] */ virtual void SetValue(float value);
	/* vtable[5] */ virtual float GetValue();
	/* vtable[6] */ virtual void Update();
};

__vtbl_ptr_type SlidingOverlay virtual table[8];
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

void SlidingOverlay::~SlidingOverlay(int __in_chrg) {
	NumberArray *this;
}

float SlidingOverlay::GetValue() {}

SlidingOverlay* SlidingOverlay::SlidingOverlay(COverlays *pcOverlay, int id, ESlideDirection eDirection) {
	NumberArray *this;
}

void SlidingOverlay::Initialise(float value) {
	MAreal y;
}

void SlidingOverlay::AddValue(float value) {}

void SlidingOverlay::SetValue(float value) {
	MAreal y;
}

void SlidingOverlay::Update() {}

void NumberArray::~NumberArray(int __in_chrg) {}

void NumberArray::Initialise() {}

void NumberArray::AddValue() {}

void NumberArray::SetValue() {}

float NumberArray::GetValue() {}

void NumberArray::Update() {}
