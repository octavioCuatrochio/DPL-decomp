// STATUS: NOT STARTED

#include "CMoviePlayer.h"

struct CMoviePlayer : IMoviePlayer {
private:
	CAutoPtr<IMovie,int> m_piMovie;
	CAutoPtr<IMovieDecoder,int> m_piDecoder;
	CAutoPtr<ISubtitles,int> m_piSubtitles;
	SMovieDetails m_sMovieDetails;
	float m_fOrigMasterVolume;
	float m_fOrigMusicVolume;
	float m_fAlpha;
	float m_fMinTimeToPlay;
	bool m_bLooping;
	bool m_bHoldLastFrame;
	bool m_bSubState;
	enum { // 0x4
		EPreInitialise = 0,
		EInitialise = 1,
		EPlaying = 2,
		EFadingOut = 3,
		EFadedOut = 4,
		ERelease = 5,
		EOkToDelete = 6
	} m_eState;
	
public:
	CMoviePlayer& operator=();
	CMoviePlayer();
	CMoviePlayer();
	/* vtable[1] */ virtual CMoviePlayer(CMoviePlayer*, int, void);
	/* vtable[3] */ virtual void Initialise(char *szMovieFilename, char *szSubTitleFilename, bool bLoop, bool bHoldLastFrame, float fMinTimeToPlay, bool bShowTextBox);
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void SkipMovie();
	/* vtable[6] */ virtual bool AreYouDoneYet();
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
private:
	void CheckForSubtitleHack(char *szFilename);
};

struct SHamsterObject_InCage<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer,ECageType_MoviePlayer> {
	SHamsterObject_InCage<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer,ECageType_MoviePlayer>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer>,hamster::SHamsterObject_InCage<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer,ECageType_MoviePlayer> > : SHamsterObject_InCage<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer,ECageType_MoviePlayer> {
};

struct CHamsterObject<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer,ECageType_MoviePlayer> : iif_c<false,hamster::SHamsterObject_OnHeap<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer>,hamster::SHamsterObject_InCage<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer,ECageType_MoviePlayer> > {
};

struct CFactory<CMoviePlayer,EFactoryType_MoviePlayer,ECageType_MoviePlayer> : CHamsterObject<CMoviePlayer,hamster::EFactoryType,EFactoryType_MoviePlayer,IMoviePlayer,ECageType_MoviePlayer> {
};

__vtbl_ptr_type CMoviePlayer virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMoviePlayer::~CMoviePlayer,
		/* .__delta2 = */ -31384
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMoviePlayer::Draw,
		/* .__delta2 = */ -30000
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMoviePlayer::Initialise,
		/* .__delta2 = */ -31192
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMoviePlayer::Step,
		/* .__delta2 = */ -29584
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMoviePlayer::SkipMovie,
		/* .__delta2 = */ -29504
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMoviePlayer::AreYouDoneYet,
		/* .__delta2 = */ -30680
	},
	/* [7] = */ {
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

CFactory<CMoviePlayer,EFactoryType_MoviePlayer,ECageType_MoviePlayer> factory_moviePlayer;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CMoviePlayer::~CMoviePlayer(int __in_chrg) {
	CAutoPtr<IMovieDecoder,int> *this;
	SHamsterDelete d;
	SHamsterDelete d;
	IMoviePlayer *this;
	int __in_chrg;
	int __in_chrg;
	IDrawToViewport *this;
	IInterface *this;
	int __in_chrg;
}

void CMoviePlayer::Initialise(char *szMovieFilename, char *szSubTitleFilename, bool bLoop, bool bHoldLastFrame, float fMinTimeToPlay, bool bShowTextBox) {
	creator_function_return_type p;
	char txt[64];
	creator_function_return_type p;
	CMovie *p;
	bool bDrawBox;
}

bool CMoviePlayer::AreYouDoneYet() {
	bool bDone;
	SHamsterDelete d;
}

void CMoviePlayer::Draw(CAutoPtr<IViewport,int> piViewport) {
	SSpriteInstance si;
	Sprite spr;
	float fY;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CMoviePlayer::Step() {}

void CMoviePlayer::SkipMovie() {}

void CMoviePlayer::CheckForSubtitleHack(char *szFilename) {}

void void hamster::SHamsterDelete::operator()<CSubtitles>(CSubtitles *pPointer) {
	ECageType eCage;
	CSubtitles *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CMovie>(CMovie *pPointer) {
	ECageType eCage;
	CMovie *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CCagedObjectCreator<CMoviePlayer, IMoviePlayer, 26>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CMoviePlayer.cppjDaaaa() {}
