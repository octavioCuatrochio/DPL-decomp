// STATUS: NOT STARTED

#include "InGameSubtitles.h"

struct SHamsterObject_OnHeap<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles> {
	SHamsterObject_OnHeap<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles>,hamster::SHamsterObject_InCage<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles,ECageType_End> > : SHamsterObject_OnHeap<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles> {
};

struct CHamsterObject<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles>,hamster::SHamsterObject_InCage<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles,ECageType_End> > {
};

struct CSingleton<CInGameSubtitles,ESingletonType_InGameSubtitles,ECageType_End> : CHamsterObject<CInGameSubtitles,hamster::ESingletonType,ESingletonType_InGameSubtitles,CInGameSubtitles,ECageType_End> {
};

__vtbl_ptr_type CInGameSubtitles::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameSubtitles::~CInGameSubtitles,
		/* .__delta2 = */ 29584
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameSubtitles::ProcessCommand,
		/* .__delta2 = */ 30376
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CInGameSubtitles::IDrawToViewport virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameSubtitles::~CInGameSubtitles,
		/* .__delta2 = */ 29584
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameSubtitles::Draw,
		/* .__delta2 = */ 30248
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CInGameSubtitles virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameSubtitles::~CInGameSubtitles,
		/* .__delta2 = */ 29584
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameSubtitles::GetMovieDetails,
		/* .__delta2 = */ 30312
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

CSingleton<CInGameSubtitles,ESingletonType_InGameSubtitles,ECageType_End> singleton_InGameSubtitles;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CInGameSubtitles* CInGameSubtitles::CInGameSubtitles() {
	IGetMovieDetails *this;
	IInterface *this;
	IDrawToViewport *this;
	IInterface *this;
	IUserCommand *this;
	IInterface *this;
	creator_function_return_type p;
	CInGameSubtitles *pToCopy;
	CInGameSubtitles *from;
	CInGameSubtitles *p;
	CInGameSubtitles *pToCopy;
	CInGameSubtitles *from;
	CInGameSubtitles *p;
}

void CInGameSubtitles::~CInGameSubtitles(int __in_chrg) {
	CInGameSubtitles *pToCopy;
	CInGameSubtitles *from;
	CInGameSubtitles *p;
	CInGameSubtitles *pToCopy;
	CInGameSubtitles *from;
	CInGameSubtitles *p;
	SHamsterDelete d;
	IGetMovieDetails *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CInGameSubtitles::Enable(bool bOn) {}

bool CInGameSubtitles::Activate(char *szFilename) {
	char szSBN[64];
	char szTXT[64];
	CInGameSubtitles *pToCopy;
	CInGameSubtitles *from;
	CInGameSubtitles *p;
	IGetMovieDetails *from;
}

bool CInGameSubtitles::ActivateFromMemory(void *pSBN, void *pTXT) {
	CInGameSubtitles *pToCopy;
	CInGameSubtitles *from;
	CInGameSubtitles *p;
	IGetMovieDetails *from;
}

void CInGameSubtitles::Deactivate() {}

void CInGameSubtitles::Step() {}

void CInGameSubtitles::Draw(CAutoPtr<IViewport,int> piViewport) {}

bool CInGameSubtitles::GetMovieDetails(SMovieDetails *pInfo) {}

void CInGameSubtitles::ProcessCommand(char *szCommand) {}

void CInGameSubtitles::Pause() {}

void CInGameSubtitles::UnPause() {}

void void hamster::SHamsterDelete::operator()<CSubtitles>(CSubtitles *pPointer) {
	ECageType eCage;
	CSubtitles *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CInGameSubtitles, CInGameSubtitles>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Overlays_InGameSubtitles.cppyGaaaa() {}
