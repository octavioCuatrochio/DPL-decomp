// STATUS: NOT STARTED

#include "MenuSound.h"

enum EMenuSample {
	EMenuSample_Move = 0,
	EMenuSample_Accept = 1,
	EMenuSample_Cancel = 2,
	EMenuSample_CheatUnlocked = 3
};

struct SMenuSound {
	uint32 headerID;
	int16 iBank;
	int8 iMoveSample;
	int8 iAcceptSample;
	int8 iCancelSample;
	signed char unused[3];
};

struct CMenuSound : IMenuSound, ITaskParam {
private:
	RI_HFILE m_hFile;
	SMenuSound m_info;
	C2DSoundWrapper m_sound[5];
	CMusicSoundWrapper m_music[5];
	
public:
	CMenuSound& operator=();
	CMenuSound();
	CMenuSound();
private:
	void LoadBank(int bank);
	void UnloadBank(int bank);
public:
	/* vtable[1] */ virtual CMenuSound();
	/* vtable[2] */ virtual void Initialise(char *szFilename);
	/* vtable[3] */ virtual void PlaySample(EMenuSample sample, bool bUseMusicVol);
	/* vtable[2] */ virtual bool AreYouDoneYet(int param);
};

struct SHamsterObject_OnHeap<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound> {
	SHamsterObject_OnHeap<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound>,hamster::SHamsterObject_InCage<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound,ECageType_End> > : SHamsterObject_OnHeap<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound> {
};

struct CHamsterObject<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound>,hamster::SHamsterObject_InCage<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound,ECageType_End> > {
};

struct CSingleton<CMenuSound,ESingletonType_MenuSound,ECageType_End> : CHamsterObject<CMenuSound,hamster::ESingletonType,ESingletonType_MenuSound,IMenuSound,ECageType_End> {
};

__vtbl_ptr_type CMenuSound::ITaskParam virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuSound::~CMenuSound,
		/* .__delta2 = */ 31536
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuSound::AreYouDoneYet,
		/* .__delta2 = */ 32456
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMenuSound virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuSound::~CMenuSound,
		/* .__delta2 = */ 31536
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuSound::Initialise,
		/* .__delta2 = */ 32264
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuSound::PlaySample,
		/* .__delta2 = */ 31856
	},
	/* [4] = */ {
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

CSingleton<CMenuSound,ESingletonType_MenuSound,ECageType_End> singleton_MenuSound;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CMenuSound::~CMenuSound(int __in_chrg) {
	int i;
	CMenuSound *this;
	CMusicSoundWrapper *this;
	C2DSoundWrapper *this;
	IMenuSound *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CMenuSound::PlaySample(EMenuSample sample, bool bUseMusicVol) {
	int8 s;
	int i;
	int sample;
	int i;
	int sample;
}

CMenuSound* CMenuSound::CMenuSound() {
	IMenuSound *this;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void C2DSoundWrapper::SoundCallback(ESoundCallbackCause cause, int param) {}

void C2DSoundWrapper::Stop() {
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
}

void CMusicSoundWrapper::SoundCallback(ESoundCallbackCause cause, int param) {}

void CMusicSoundWrapper::Stop() {
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
}

void CMenuSound::LoadBank(int bank) {}

void CMenuSound::UnloadBank(int bank) {}

void CMenuSound::Initialise(char *szFilename) {
	int size;
	void *pData;
	CMenuSound *pToCopy;
	CMenuSound *from;
	CMenuSound *p;
}

bool CMenuSound::AreYouDoneYet(int param) {
	CMenuSound *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CMenuSound, IMenuSound>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuSound.cppKwaaaa() {}
