// STATUS: NOT STARTED

#include "cBlobShadows.h"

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

__vtbl_ptr_type cBlobShadows virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cBlobShadows::~cBlobShadows,
		/* .__delta2 = */ 3264
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &cBlobShadows::Draw,
		/* .__delta2 = */ 3568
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

void cBlobShadows::Shutdown() {}

void cBlobShadows::Initialise() {
	SRTModel createmodel;
	cBlobShadows *pToCopy;
	cBlobShadows *from;
	cBlobShadows *p;
	IDrawToModelContainer *from;
	unsigned int containerId;
	cBlobShadows *pToCopy;
	cBlobShadows *from;
	cBlobShadows *p;
	IDrawToModelContainer *from;
	unsigned int containerId;
}

void cBlobShadows::AddBlobShadow(sBlobShadow &req) {
	MAv4 v1;
	MAv4 v2;
	MAv4 v3;
	MAv4 v4;
	MAv4 col;
	MAv4 *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 v1;
	MAv4 v2;
	MAv4 v3;
	MAv4 v4;
	MAv4 col;
	MAv4 *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
}

cBlobShadows* cBlobShadows::cBlobShadows() {
	IDrawToModelContainer *this;
	IInterface *this;
}

bool cBlobShadows::Valid() {}

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	bool bDone;
	CAutoPtr<IModelContainer,int> *this;
}

void cBlobShadows::~cBlobShadows(int __in_chrg) {
	IDrawToModelContainer *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void cBlobShadows::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	MAm4 matid;
}

void cBlobShadows::PreDraw() {}

void cBlobShadows::Draw(CAutoPtr<IModelContainer,int> piMC) {}

void cBlobShadows::Step() {}
