// STATUS: NOT STARTED

#include "CFrontendMusic.h"

struct SMenuMusic {
	uint32 headerID;
	int16 iLeftBank;
	int16 iRightBank;
	int8 iLeftSample;
	int8 iRightSample;
	signed char unused[2];
};

struct SHamsterObject_OnHeap<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic> {
	SHamsterObject_OnHeap<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic>,hamster::SHamsterObject_InCage<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic,ECageType_End> > : SHamsterObject_OnHeap<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic> {
};

struct CHamsterObject<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic>,hamster::SHamsterObject_InCage<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic,ECageType_End> > {
};

struct CSingleton<CFrontendMusic,ESingletonType_FrontendMusic,ECageType_End> : CHamsterObject<CFrontendMusic,hamster::ESingletonType,ESingletonType_FrontendMusic,CFrontendMusic,ECageType_End> {
};

__vtbl_ptr_type CFrontendMusic virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFrontendMusic::~CFrontendMusic,
		/* .__delta2 = */ 29840
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFrontendMusic::AreYouDoneYet,
		/* .__delta2 = */ 30200
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CFrontendMusic,ESingletonType_FrontendMusic,ECageType_End> singleton_FrontendMusic;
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

void CFrontendMusic::Play() {
	CMusicSoundWrapper *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CMusicSoundWrapper *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
}

void CFrontendMusic::LoadBanks() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CMusicSoundWrapper::SoundCallback(ESoundCallbackCause cause, int param) {}

CFrontendMusic* CFrontendMusic::CFrontendMusic() {
	ITaskParam *this;
	IInterface *this;
}

void CFrontendMusic::~CFrontendMusic(int __in_chrg) {
	CMusicSoundWrapper *this;
	ITaskParam *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CFrontendMusic::Initialise(char *szFilename) {
	int size;
	CFrontendMusic *pToCopy;
	CFrontendMusic *from;
	CFrontendMusic *p;
	ITaskParam *from;
}

bool CFrontendMusic::AreYouDoneYet(int param) {}

void CFrontendMusic::Step() {}

void CFrontendMusic::Stop() {}

void CFrontendMusic::UnloadBanks() {}

creator_function_return_type hamster::CHamsterObjectCreator<CFrontendMusic, CFrontendMusic>::Create() {}

void CMusicSoundWrapper::Stop() {
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Frontend_CFrontendMusic.cpp3waaaa() {}
