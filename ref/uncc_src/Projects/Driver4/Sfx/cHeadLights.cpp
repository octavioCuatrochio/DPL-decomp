// STATUS: NOT STARTED

#include "cHeadLights.h"

__vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer,
		/* .__delta2 = */ -12392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::AreYouDoneYet,
		/* .__delta2 = */ -12344
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type cHeadLights virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cHeadLights::~cHeadLights,
		/* .__delta2 = */ 8672
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cHeadLights::Draw,
		/* .__delta2 = */ 8792
	},
	/* [3] = */ {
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

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void cHeadLights::Shutdown() {}

void cHeadLights::Initialise() {
	SRTModel createmodel;
	cFixedStack<sHeadlightsOnRoad,10> *this;
	cHeadLights *pToCopy;
	cHeadLights *from;
	cHeadLights *p;
	IDrawToModelContainer *from;
	unsigned int containerId;
}

void cHeadLights::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	MAm4 matid;
	MAv4 v1;
	MAv4 v2;
	MAv4 v3;
	MAv4 v4;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void cHeadLights::AddHeadlights(sHeadlightsOnRoad &req) {
	cFixedStack<sHeadlightsOnRoad,10> *this;
	sHeadlightsOnRoad &_Val;
	float inL;
	uint maxI;
	float maxL;
	int i;
	int index;
	MAreal result;
	int index;
}

cHeadLights* cHeadLights::cHeadLights() {
	IDrawToModelContainer *this;
	IInterface *this;
	cFixedStack<sHeadlightsOnRoad,10> *this;
}

bool cHeadLights::Valid() {}

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	bool bDone;
	CAutoPtr<IModelContainer,int> *this;
}

void cHeadLights::~cHeadLights(int __in_chrg) {
	IDrawToModelContainer *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void cHeadLights::PreDraw() {}

void cHeadLights::Draw(CAutoPtr<IModelContainer,int> piMC) {}

void cHeadLights::Step() {}

void cHeadLights::SetHeadlightsIntensity(float intensity) {}
