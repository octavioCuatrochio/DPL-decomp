// STATUS: NOT STARTED

#include "MenuMovie.h"

struct IMenuMovie : IInterface {
	IMenuMovie& operator=();
	IMenuMovie();
	IMenuMovie();
	/* vtable[1] */ virtual IMenuMovie(IMenuMovie*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual bool Release();
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void SetActiveMovie();
	/* vtable[6] */ virtual bool GetMovieDetails();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	eState_Idle = 0,
	eState_StartMovie = 1,
	eState_ToMovieMode = 2,
	eState_Playing = 3,
	eState_MovieEnd = 4,
	eState_MovieEnding = 5
};

struct CMenuMovie : IMenuMovie {
private:
	CAutoPtr<IMovie,int> m_piMovie;
	CAutoPtr<IMovieDecoder,int> m_piDecoder;
	EState m_state;
	char m_szFilename[64];
	bool m_bWantNewMovie;
	
public:
	CMenuMovie& operator=();
	CMenuMovie();
	CMenuMovie();
	/* vtable[1] */ virtual CMenuMovie(CMenuMovie*, int, void);
private:
	void StartMovie();
public:
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual bool Release();
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void SetActiveMovie(char *szFilename);
	/* vtable[6] */ virtual bool GetMovieDetails(SMovieDetails &details);
};

struct SHamsterObject_OnHeap<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie> {
	SHamsterObject_OnHeap<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie>,hamster::SHamsterObject_InCage<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie,ECageType_End> > : SHamsterObject_OnHeap<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie> {
};

struct CHamsterObject<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie>,hamster::SHamsterObject_InCage<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie,ECageType_End> > {
};

struct CSingleton<CMenuMovie,ESingletonType_MenuMovie,ECageType_End> : CHamsterObject<CMenuMovie,hamster::ESingletonType,ESingletonType_MenuMovie,IMenuMovie,ECageType_End> {
};

struct CMenuMovieReleaser : ITask {
	CMenuMovieReleaser& operator=();
	CMenuMovieReleaser();
	CMenuMovieReleaser();
	/* vtable[1] */ virtual CMenuMovieReleaser(CMenuMovieReleaser*, int, void);
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct SHamsterObject_OnHeap<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask> {
	SHamsterObject_OnHeap<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask>,hamster::SHamsterObject_InCage<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask,ECageType_End> > : SHamsterObject_OnHeap<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask> {
};

struct CHamsterObject<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask>,hamster::SHamsterObject_InCage<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask,ECageType_End> > {
};

struct CFactory<CMenuMovieReleaser,EFactoryType_MenuMovieReleaser,ECageType_End> : CHamsterObject<CMenuMovieReleaser,hamster::EFactoryType,EFactoryType_MenuMovieReleaser,ITask,ECageType_End> {
};

__vtbl_ptr_type CMenuMovie virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovie::~CMenuMovie,
		/* .__delta2 = */ -15304
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovie::Initialise,
		/* .__delta2 = */ 23576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovie::Release,
		/* .__delta2 = */ 23656
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovie::Step,
		/* .__delta2 = */ 23032
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovie::SetActiveMovie,
		/* .__delta2 = */ 23768
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovie::GetMovieDetails,
		/* .__delta2 = */ 23856
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CMenuMovie,ESingletonType_MenuMovie,ECageType_End> singleton_MenuMovie;
CFactory<CMenuMovieReleaser,EFactoryType_MenuMovieReleaser,ECageType_End> factory_MenuMovieReleaser;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CMenuMovieReleaser virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovieReleaser::~CMenuMovieReleaser,
		/* .__delta2 = */ -15160
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuMovieReleaser::AreYouDoneYet,
		/* .__delta2 = */ -15112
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

void CMenuMovie::Step() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CMenuMovie::~CMenuMovie(int __in_chrg) {
	IMenuMovie *this;
	IInterface *this;
}

void CMenuMovie::Initialise() {
	creator_function_return_type p;
}

bool CMenuMovie::Release() {
	SHamsterDelete d;
}

void CMenuMovie::SetActiveMovie(char *szFilename) {}

bool CMenuMovie::GetMovieDetails(SMovieDetails &details) {}

creator_function_return_type hamster::CHamsterObjectCreator<CMenuMovie, IMenuMovie>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CMenuMovieReleaser, ITask>::Create() {}

void CMenuMovieReleaser::~CMenuMovieReleaser(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CMenuMovieReleaser::AreYouDoneYet() {}

void void hamster::SHamsterDelete::operator()<CMovie>(CMovie *pPointer) {
	ECageType eCage;
	CMovie *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IMenuMovie>(ESingletonType eSingletonType) {
	void *&r;
	IMenuMovie *p;
	IMenuMovie *pPointer;
	ECageType eCage;
	IMenuMovie *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuMovie.cppDqaaaa() {}
