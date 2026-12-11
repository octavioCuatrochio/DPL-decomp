// STATUS: NOT STARTED

#include "SpeedOverlay.h"

struct SpeedOverlay : NumberArray {
private:
	IntegerArray *m_pcValue;
	SGameOverlaySpec **m_pOverlays;
	int m_nOverlays;
	float m_fDivider;
	
public:
	SpeedOverlay& operator=();
	SpeedOverlay(COverlays *pcOverlays, int *pIDs, float fScalar, int *pIDs2, int count, float fDivider, float fMax);
	SpeedOverlay();
	/* vtable[1] */ virtual SpeedOverlay(SpeedOverlay*, int, void);
	/* vtable[2] */ virtual void Initialise(float value);
	/* vtable[3] */ virtual void AddValue(float fValue);
	/* vtable[4] */ virtual void SetValue(float fValue);
	/* vtable[5] */ virtual float GetValue();
	/* vtable[6] */ virtual void Update();
};

__vtbl_ptr_type SpeedOverlay virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedOverlay::~SpeedOverlay,
		/* .__delta2 = */ -20088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedOverlay::Initialise,
		/* .__delta2 = */ -19952
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedOverlay::AddValue,
		/* .__delta2 = */ -19904
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedOverlay::SetValue,
		/* .__delta2 = */ -19856
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedOverlay::GetValue,
		/* .__delta2 = */ -19808
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpeedOverlay::Update,
		/* .__delta2 = */ -19760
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

SpeedOverlay* SpeedOverlay::SpeedOverlay(COverlays *pcOverlays, int *pIDs, float fScalar, int *pIDs2, int count, float fDivider, float fMax) {
	NumberArray *this;
	int i;
}

void SpeedOverlay::~SpeedOverlay(int __in_chrg) {
	NumberArray *this;
	int __in_chrg;
}

void SpeedOverlay::Initialise(float value) {}

void SpeedOverlay::AddValue(float fValue) {}

void SpeedOverlay::SetValue(float fValue) {}

float SpeedOverlay::GetValue() {}

void SpeedOverlay::Update() {
	int num;
	int i;
}

void NumberArray::~NumberArray(int __in_chrg) {}

void NumberArray::Initialise() {}

void NumberArray::AddValue() {}

void NumberArray::SetValue() {}

float NumberArray::GetValue() {}

void NumberArray::Update() {}
