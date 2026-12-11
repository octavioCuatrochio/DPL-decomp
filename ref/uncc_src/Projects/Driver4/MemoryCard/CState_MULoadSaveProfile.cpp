// STATUS: NOT STARTED

#include "CState_MULoadSaveProfile.h"

struct CState_MULoadSaveProfile : CStateImpl<IState> {
private:
	CAutoPtr<IMemoryUnitFlow,int> m_piFlow;
	char *m_szPrevScreenTag;
	
public:
	CState_MULoadSaveProfile& operator=();
	CState_MULoadSaveProfile();
	CState_MULoadSaveProfile();
	/* vtable[1] */ virtual CState_MULoadSaveProfile(CState_MULoadSaveProfile*, int, void);
	/* vtable[5] */ virtual void OnEnterState();
	/* vtable[6] */ virtual void OnLeaveState();
	/* vtable[4] */ virtual void Step();
};

struct SHamsterObject_OnHeap<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState> {
	SHamsterObject_OnHeap<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState>,hamster::SHamsterObject_InCage<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState,ECageType_End> > : SHamsterObject_OnHeap<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState> {
};

struct CHamsterObject<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState>,hamster::SHamsterObject_InCage<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState,ECageType_End> > {
};

struct CSingleton<CState_MULoadSaveProfile,EStateType_MULoadSaveProfile,ECageType_End> : CHamsterObject<CState_MULoadSaveProfile,hamster::ESingletonType,EStateType_MULoadSaveProfile,IState,ECageType_End> {
};

__vtbl_ptr_type CState_MULoadSaveProfile virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MULoadSaveProfile::~CState_MULoadSaveProfile,
		/* .__delta2 = */ -19960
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
		/* .__pfn = */ &CState_MULoadSaveProfile::Step,
		/* .__delta2 = */ -20416
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MULoadSaveProfile::OnEnterState,
		/* .__delta2 = */ -20592
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CState_MULoadSaveProfile::OnLeaveState,
		/* .__delta2 = */ -19864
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

CSingleton<CState_MULoadSaveProfile,EStateType_MULoadSaveProfile,ECageType_End> singleton_State_MULoadSaveProfile;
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

void CState_MULoadSaveProfile::OnEnterState() {}

void CState_MULoadSaveProfile::Step() {}

creator_function_return_type hamster::CHamsterObjectCreator<CState_MULoadSaveProfile, IState>::Create() {
	creator_function_return_type p;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CState_MULoadSaveProfile* CState_MULoadSaveProfile::CState_MULoadSaveProfile() {
	CStateImpl<IState> *this;
	IState *this;
	IInterface *this;
	creator_function_return_type p;
}

void CState_MULoadSaveProfile::~CState_MULoadSaveProfile(int __in_chrg) {
	CStateImpl<IState> *this;
	int __in_chrg;
	int __in_chrg;
	IState *this;
	IInterface *this;
	int __in_chrg;
}

void CState_MULoadSaveProfile::OnLeaveState() {}

IStateHandler* CStateImpl<IState>::GetParentStateHandler() {}

void CStateImpl<IState>::SetParentStateHandler(CAutoPtr<IStateHandler,int> piParentStateHandler) {}

bool CStateImpl<IState>::CheckForStateChange() {}

void void hamster::DeleteSingletonObjectVar<IMemoryUnitFlow>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IMemoryUnitFlow *p;
	IMemoryUnitFlow *pPointer;
	ECageType eCage;
	IMemoryUnitFlow *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_MemoryCard_CState_MULoadSaveProfile.cpprxaaaa() {}
