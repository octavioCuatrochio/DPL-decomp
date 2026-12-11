// STATUS: NOT STARTED

#include "PauseMapHandler.h"

__vtbl_ptr_type CPauseMapHandler virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPauseMapHandler::~CPauseMapHandler,
		/* .__delta2 = */ -22200
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPauseMapHandler::ProcessCommand,
		/* .__delta2 = */ -22544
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

CPauseMapHandler* CPauseMapHandler::CPauseMapHandler() {
	IUserCommand *this;
	IInterface *this;
	ContiguousActionArray<EInputAction_Pause_MapOrientation,EInputAction_Movie_Skip,ESingletonType_InputManager_Frontend> *this;
	unsigned int n;
}

void CPauseMapHandler::Initialise() {
	COverheadMap *p;
	COverheadMap *from;
	CPauseMapHandler *pToCopy;
	CPauseMapHandler *from;
	CPauseMapHandler *p;
	IUserCommand *from;
}

void CPauseMapHandler::Release() {
	CPauseMapHandler *pToCopy;
	CPauseMapHandler *from;
	CPauseMapHandler *p;
	IUserCommand *from;
}

void CPauseMapHandler::Step() {
	MAv4 vector;
	MAm4 matrix;
	float val[4];
	uint128_t t1;
	uint128_t t2;
	MAreal y;
	int numitems;
	SMapItem item;
	CLifeProgression &life;
	float metresToEdge;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CNumberSlew *this;
	CNumberSlew *this;
	CNumberSlew *this;
	CNumberSlew *this;
	CNumberSlew *this;
	CNumberSlew *this;
	CNumberSlew *this;
	CNumberSlew *this;
	unsigned int n;
}

void CPauseMapHandler::FindItemOfInterest(MAv4ref pos, SMapItem &interest) {
	float radius;
	MAv4 dist;
	MAv4 *this;
	MAreal result;
	int i;
	MAv4 dist;
	SMapItem item;
	MAv4 *this;
	MAreal result;
}

void CPauseMapHandler::ProcessCommand(char *szCommand) {
	UTF16 *pDesc;
	bool bHavePreview;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void CPauseMapHandler::~CPauseMapHandler(int __in_chrg) {
	CPauseMapHandler *pToCopy;
	CPauseMapHandler *from;
	CPauseMapHandler *p;
	IUserCommand *from;
	IUserCommand *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CPauseMapHandler::FindNextItem() {}

void CPauseMapHandler::FindPrevItem() {}
