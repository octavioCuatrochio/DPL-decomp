// STATUS: NOT STARTED

#include "IntegerArray.h"

__vtbl_ptr_type IntegerArray virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IntegerArray::~IntegerArray,
		/* .__delta2 = */ -12976
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IntegerArray::Initialise,
		/* .__delta2 = */ 30848
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IntegerArray::AddValue,
		/* .__delta2 = */ 30872
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IntegerArray::SetValue,
		/* .__delta2 = */ 30904
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IntegerArray::GetValue,
		/* .__delta2 = */ -12928
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IntegerArray::Update,
		/* .__delta2 = */ 30928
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

void IntegerArray::~IntegerArray(int __in_chrg) {
	NumberArray *this;
}

float IntegerArray::GetValue() {}

IntegerArray* IntegerArray::IntegerArray(COverlays *pcOvl, int *pIDs, float fFactor, float fMax) {
	NumberArray *this;
}

void IntegerArray::Initialise(float value) {
	MAreal x;
	MAreal y;
}

void IntegerArray::AddValue(float value) {
	MAreal x;
}

void IntegerArray::SetValue(float value) {
	MAreal x;
	MAreal y;
}

void IntegerArray::Update() {
	int v;
}

void IntegerArray::SetNumber(int overlay, int number) {}

void NumberArray::~NumberArray(int __in_chrg) {}

void NumberArray::Initialise() {}

void NumberArray::AddValue() {}

void NumberArray::SetValue() {}

float NumberArray::GetValue() {}

void NumberArray::Update() {}
