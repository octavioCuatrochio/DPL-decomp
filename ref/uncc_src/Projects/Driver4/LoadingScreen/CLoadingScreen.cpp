// STATUS: NOT STARTED

#include "CLoadingScreen.h"

struct SHamsterObject_OnHeap<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen> {
	SHamsterObject_OnHeap<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen>,hamster::SHamsterObject_InCage<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen,ECageType_End> > : SHamsterObject_OnHeap<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen> {
};

struct CHamsterObject<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen>,hamster::SHamsterObject_InCage<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen,ECageType_End> > {
};

struct CSingleton<CLoadingScreen,ESingletonType_LoadingScreen,ECageType_End> : CHamsterObject<CLoadingScreen,hamster::ESingletonType,ESingletonType_LoadingScreen,CLoadingScreen,ECageType_End> {
};

short int CLoadingScreen::m_ballPositions[16][2] = {
	/* [0] = */ {
		/* [0] = */ 319,
		/* [1] = */ 50
	},
	/* [1] = */ {
		/* [0] = */ 372,
		/* [1] = */ 64
	},
	/* [2] = */ {
		/* [0] = */ 417,
		/* [1] = */ 104
	},
	/* [3] = */ {
		/* [0] = */ 447,
		/* [1] = */ 163
	},
	/* [4] = */ {
		/* [0] = */ 458,
		/* [1] = */ 234
	},
	/* [5] = */ {
		/* [0] = */ 447,
		/* [1] = */ 304
	},
	/* [6] = */ {
		/* [0] = */ 417,
		/* [1] = */ 363
	},
	/* [7] = */ {
		/* [0] = */ 372,
		/* [1] = */ 403
	},
	/* [8] = */ {
		/* [0] = */ 319,
		/* [1] = */ 417
	},
	/* [9] = */ {
		/* [0] = */ 267,
		/* [1] = */ 403
	},
	/* [10] = */ {
		/* [0] = */ 222,
		/* [1] = */ 363
	},
	/* [11] = */ {
		/* [0] = */ 192,
		/* [1] = */ 304
	},
	/* [12] = */ {
		/* [0] = */ 181,
		/* [1] = */ 234
	},
	/* [13] = */ {
		/* [0] = */ 192,
		/* [1] = */ 163
	},
	/* [14] = */ {
		/* [0] = */ 222,
		/* [1] = */ 104
	},
	/* [15] = */ {
		/* [0] = */ 267,
		/* [1] = */ 64
	}
};

__vtbl_ptr_type CLoadingScreen::ITask virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLoadingScreen::~CLoadingScreen,
		/* .__delta2 = */ 31376
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLoadingScreen::AreYouDoneYet,
		/* .__delta2 = */ 32728
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLoadingScreen virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLoadingScreen::~CLoadingScreen,
		/* .__delta2 = */ 31376
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLoadingScreen::Draw,
		/* .__delta2 = */ 32256
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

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

CSingleton<CLoadingScreen,ESingletonType_LoadingScreen,ECageType_End> singleton_LoadingScreen;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CLoadingScreen* CLoadingScreen::CLoadingScreen() {
	IDrawToViewport *this;
	IInterface *this;
	uint128_t t2;
	uint128_t t1;
}

void CLoadingScreen::~CLoadingScreen(int __in_chrg) {
	SHamsterDelete d;
	IDrawToViewport *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CLoadingScreen::Initialise(char *szFilename) {
	CAutoPtr<IChunkDataManager,int> aManager;
	creator_function_return_type p;
	CLoadingScreen *pToCopy;
	CLoadingScreen *from;
	CLoadingScreen *p;
	uint128_t t1;
	uint128_t t2;
	uint i;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void CLoadingScreen::Draw(CAutoPtr<IViewport,int> piViewport) {
	float scale;
	uint i;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool CLoadingScreen::IsActive() {}

bool CLoadingScreen::AreYouDoneYet() {}

void CLoadingScreen::Activate(bool bRelocating) {
	CLoadingScreen *pToCopy;
	CLoadingScreen *from;
	CLoadingScreen *p;
	IDrawToViewport *from;
}

void CLoadingScreen::Deactivate() {
	CLoadingScreen *pToCopy;
	CLoadingScreen *from;
	CLoadingScreen *p;
	IDrawToViewport *from;
}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLoadingScreen, CLoadingScreen>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_LoadingScreen_CLoadingScreen.cppMCaaaa() {}
