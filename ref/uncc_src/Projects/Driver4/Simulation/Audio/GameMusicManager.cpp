// STATUS: NOT STARTED

#include "GameMusicManager.h"

struct SHamsterObject_OnHeap<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager> {
	SHamsterObject_OnHeap<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager>,hamster::SHamsterObject_InCage<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager,ECageType_End> > : SHamsterObject_OnHeap<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager> {
};

struct CHamsterObject<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager>,hamster::SHamsterObject_InCage<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager,ECageType_End> > {
};

struct CSingleton<CGameMusicManager,ESingletonType_GameMusicManager,ECageType_End> : CHamsterObject<CGameMusicManager,hamster::ESingletonType,ESingletonType_GameMusicManager,CGameMusicManager,ECageType_End> {
};

__vtbl_ptr_type CGameMusicManager virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMusicManager::~CGameMusicManager,
		/* .__delta2 = */ -7880
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMusicManager::Step,
		/* .__delta2 = */ -8536
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CGameMusicManager,ESingletonType_GameMusicManager,ECageType_End> singleton_GameMusicManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

__vtbl_ptr_type ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::~ITimeFrame,
		/* .__delta2 = */ -13088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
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

CGameMusicManager* CGameMusicManager::CGameMusicManager() {
	ITimeFrame *this;
	IInterface *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
}

void CGameMusicManager::Activate(EPlayList eList, int flags) {}

void CGameMusicManager::Step() {}

void CGameMusicManager::SetMasterVolume(EPlayList eList) {
	float vol;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void ITimeFrame::TimeUpdate() {}

bool CGameMusicManager::IsPlaying() {}

bool CGameMusicManager::IsPaused() {}

EPlayList CGameMusicManager::GetActivePlayList() {}

int CGameMusicManager::GetActivePlayListFlags() {}

void CGameMusicManager::~CGameMusicManager(int __in_chrg) {
	ITimeFrame *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CGameMusicManager::SetPlayList(EPlayList eList, SPlayList *pList) {}

void CGameMusicManager::Deactivate() {}

void CGameMusicManager::Pause() {}

void CGameMusicManager::UnPause() {}

void CGameMusicManager::SetVolume(float volume) {}

bool CGameMusicManager::AdjustVolume() {
	float tvol;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGameMusicManager, CGameMusicManager>::Create() {}

void ITimeFrame::~ITimeFrame(int __in_chrg) {
	IInterface *this;
	int __in_chrg;
}

void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_GameMusicManager.cppiHaaaa() {}
