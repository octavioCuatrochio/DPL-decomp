// STATUS: NOT STARTED

#include "CState_LoadMission.h"

struct CState_LoadMission : CStateImpl<IState> {
private:
	EMS_MissionID m_eMission;
	bool m_bMissionLoaded;
	
public:
	CState_LoadMission& operator=();
	CState_LoadMission();
	/* vtable[1] */ virtual CState_LoadMission(CState_LoadMission*, int, void);
	CState_LoadMission();
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
};

struct SHamsterObject_OnHeap<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState> {
	SHamsterObject_OnHeap<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState>,hamster::SHamsterObject_InCage<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState> {
};

struct CHamsterObject<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState>,hamster::SHamsterObject_InCage<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState,ECageType_End> > {
};

struct CSingleton<CState_LoadMission,EStateType_LoadMission,ECageType_End> : CHamsterObject<CState_LoadMission,hamster::ESingletonType,EStateType_LoadMission,IState,ECageType_End> {
};

__vtbl_ptr_type CState_LoadMission virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LoadMission::~CState_LoadMission,
		/* .__delta2 = */ -12296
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
		/* .__pfn = */ &CState_LoadMission::Step,
		/* .__delta2 = */ -224
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LoadMission::OnEnterState,
		/* .__delta2 = */ -744
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_LoadMission::OnLeaveState,
		/* .__delta2 = */ 80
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CState_LoadMission,EStateType_LoadMission,ECageType_End> state_LoadMission;
uint playerAvatar;
type copSkinAsset;
type copAsset;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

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

void CState_LoadMission::OnEnterState() {
	EType era;
	SpooledEntryID uiCharacter;
	uint128_t t2;
	uint128_t t1;
	creator_function_return_type p;
}

void CState_LoadMission::Step() {
	SpoolStatus status;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CState_LoadMission::~CState_LoadMission(int __in_chrg) {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

CState_LoadMission* CState_LoadMission::CState_LoadMission() {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
}

void CState_LoadMission::OnLeaveState() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_LoadMission, IState>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_LoadMission.cppwEaaaa() {}
