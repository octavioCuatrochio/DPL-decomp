// STATUS: NOT STARTED

#include "CState_GameAssets.h"

enum EGameAsset {
	EGameAsset_Legal = 0,
	EGameAsset_Filename = 1
};

struct IGameAssets : CStateImpl<IState>, IMovieCompletion {
	IGameAssets& operator=();
	IGameAssets();
	IGameAssets();
	/* vtable[1] */ virtual IGameAssets(IGameAssets*, int, void);
	/* vtable[8] */ virtual void SetAssetToShow();
	/* vtable[9] */ virtual void SetAssetFilename();
};

struct CState_GameAssets : IGameAssets {
private:
	EGameAsset m_asset;
	char m_szFilename[64];
	
public:
	CState_GameAssets& operator=();
	CState_GameAssets();
	CState_GameAssets();
	/* vtable[1] */ virtual CState_GameAssets(CState_GameAssets*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[8] */ virtual void SetAssetToShow(EGameAsset asset);
	/* vtable[9] */ virtual void SetAssetFilename(char *szFilename);
	/* vtable[2] */ virtual void MovieCompleted();
};

struct SHamsterObject_OnHeap<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState> {
	SHamsterObject_OnHeap<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState>,hamster::SHamsterObject_InCage<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState> {
};

struct CHamsterObject<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState>,hamster::SHamsterObject_InCage<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState,ECageType_End> > {
};

struct CSingleton<CState_GameAssets,EStateType_GameAssets,ECageType_End> : CHamsterObject<CState_GameAssets,hamster::ESingletonType,EStateType_GameAssets,IState,ECageType_End> {
};

__vtbl_ptr_type CState_GameAssets::IMovieCompletion virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameAssets::~CState_GameAssets,
		/* .__delta2 = */ -26816
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameAssets::MovieCompleted,
		/* .__delta2 = */ -25256
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CState_GameAssets virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameAssets::~CState_GameAssets,
		/* .__delta2 = */ -26816
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::GetParentStateHandler,
		/* .__delta2 = */ -12880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::SetParentStateHandler,
		/* .__delta2 = */ -12544
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::Step,
		/* .__delta2 = */ -26720
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameAssets::OnEnterState,
		/* .__delta2 = */ -25640
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameAssets::OnLeaveState,
		/* .__delta2 = */ -25312
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStateImpl<IState>::CheckForStateChange,
		/* .__delta2 = */ -12536
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameAssets::SetAssetToShow,
		/* .__delta2 = */ -26760
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_GameAssets::SetAssetFilename,
		/* .__delta2 = */ -26752
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_GameAssets,EStateType_GameAssets,ECageType_End> singleton_State_GameAssets;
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

void CState_GameAssets::OnEnterState() {
	CState_GameAssets *pToCopy;
	CState_GameAssets *from;
	CState_GameAssets *p;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_GameAssets::~CState_GameAssets(int __in_chrg) {
	IGameAssets *this;
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

void CState_GameAssets::SetAssetToShow(EGameAsset asset) {}

void CState_GameAssets::SetAssetFilename(char *szFilename) {}

void CState_GameAssets::OnLeaveState() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CState_GameAssets::MovieCompleted() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

void CStateImpl<IState>::Step() {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_GameAssets, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_GameAssets.cppUBaaaa() {}
