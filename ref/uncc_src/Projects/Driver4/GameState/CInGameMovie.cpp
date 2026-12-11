// STATUS: NOT STARTED

#include "CInGameMovie.h"

struct SHamsterObject_OnHeap<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie> {
	SHamsterObject_OnHeap<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie>,hamster::SHamsterObject_InCage<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie,ECageType_End> > : SHamsterObject_OnHeap<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie> {
};

struct CHamsterObject<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie>,hamster::SHamsterObject_InCage<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie,ECageType_End> > {
};

struct CSingleton<CInGameMovie,ESingletonType_InGameMovie,ECageType_End> : CHamsterObject<CInGameMovie,hamster::ESingletonType,ESingletonType_InGameMovie,CInGameMovie,ECageType_End> {
};

__vtbl_ptr_type CInGameMovie virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameMovie::~CInGameMovie,
		/* .__delta2 = */ -14728
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInGameMovie::MovieCompleted,
		/* .__delta2 = */ -9520
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CInGameMovie,ESingletonType_InGameMovie,ECageType_End> singleton_InGameMovie;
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

void CInGameMovie::PlayMovie(char *szFilename, bool bLoop, bool bPauseAtEnd, int iTimeToSkippable) {
	CInGameMovie *pToCopy;
	CInGameMovie *from;
	CInGameMovie *p;
	IMovieCompletion *from;
}

void CInGameMovie::MovieCompleted() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CInGameMovie::~CInGameMovie(int __in_chrg) {
	IMovieCompletion *this;
	IInterface *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CInGameMovie, CInGameMovie>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_CInGameMovie.cppxOaaaa() {}
