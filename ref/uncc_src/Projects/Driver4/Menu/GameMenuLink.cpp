// STATUS: NOT STARTED

#include "GameMenuLink.h"

struct SMenuItemState {
	EMenuState eState;
	SMenuTextPair sText;
	int nValues[4];
	float fValue[2];
};

struct CGameMenuLink : IGameMenuLink_Actions {
private:
	SMenuItemState m_sItemState;
	
public:
	CGameMenuLink& operator=();
	CGameMenuLink();
	/* vtable[1] */ virtual CGameMenuLink(CGameMenuLink*, int, void);
	CGameMenuLink();
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual SMenuTextPair* GetMenuText(char *szMessage);
	/* vtable[4] */ virtual EMenuState GetMenuState(EMenuState currentState, char *szMessage);
	/* vtable[5] */ virtual int32* GetMenuValues(char *szMessage);
	/* vtable[7] */ virtual MAreal* GetMenuFloatValues(char *szMessage);
	/* vtable[8] */ virtual void SetState(EMenuState eState);
	/* vtable[6] */ virtual EMenuState GetState();
	/* vtable[9] */ virtual void SetText(UTF16 *szText);
	/* vtable[10] */ virtual void SetDebugText(char *szText);
	/* vtable[11] */ virtual void SetValue(int32 nValue1, int32 nValue2, int32 nValue3, int32 nValue4);
	/* vtable[12] */ virtual void SetValue();
	/* vtable[13] */ virtual void SetValue();
	/* vtable[14] */ virtual void SetValue();
	/* vtable[15] */ virtual void SetFloatValue(MAreal fValue1, MAreal fValue2);
	/* vtable[16] */ virtual void SetFloatValue();
};

struct SHamsterObject_OnHeap<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink> {
	SHamsterObject_OnHeap<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink>,hamster::SHamsterObject_InCage<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink,ECageType_End> > : SHamsterObject_OnHeap<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink> {
};

struct CHamsterObject<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink>,hamster::SHamsterObject_InCage<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink,ECageType_End> > {
};

struct CSingleton<CGameMenuLink,ESingletonType_GameMenuLink,ECageType_End> : CHamsterObject<CGameMenuLink,hamster::ESingletonType,ESingletonType_GameMenuLink,IGameMenuLink,ECageType_End> {
};

__vtbl_ptr_type CGameMenuLink virtual table[18] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::~CGameMenuLink,
		/* .__delta2 = */ -20008
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::Initialise,
		/* .__delta2 = */ 8792
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::GetMenuText,
		/* .__delta2 = */ 8800
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::GetMenuState,
		/* .__delta2 = */ 8880
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::GetMenuValues,
		/* .__delta2 = */ 8960
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::GetState,
		/* .__delta2 = */ 9056
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::GetMenuFloatValues,
		/* .__delta2 = */ 9160
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetState,
		/* .__delta2 = */ 9048
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetText,
		/* .__delta2 = */ 9064
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetDebugText,
		/* .__delta2 = */ 9080
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetValue,
		/* .__delta2 = */ 9096
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetValue,
		/* .__delta2 = */ 9104
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetValue,
		/* .__delta2 = */ 9120
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetValue,
		/* .__delta2 = */ 9136
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetFloatValue,
		/* .__delta2 = */ 9240
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameMenuLink::SetFloatValue,
		/* .__delta2 = */ 9248
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CGameMenuLink,ESingletonType_GameMenuLink,ECageType_End> singlerton_gameMenuLink;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CGameMenuLink::~CGameMenuLink(int __in_chrg) {
	IGameMenuLink_Actions *this;
	IGameMenuLink *this;
	IInterface *this;
}

CGameMenuLink* CGameMenuLink::CGameMenuLink() {
	IGameMenuLink_Actions *this;
	IGameMenuLink *this;
	IInterface *this;
}

void CGameMenuLink::Initialise() {}

SMenuTextPair* CGameMenuLink::GetMenuText(char *szMessage) {}

EMenuState CGameMenuLink::GetMenuState(EMenuState currentState, char *szMessage) {}

int32* CGameMenuLink::GetMenuValues(char *szMessage) {}

void CGameMenuLink::SetState(EMenuState eState) {}

EMenuState CGameMenuLink::GetState() {}

void CGameMenuLink::SetText(UTF16 *szText) {}

void CGameMenuLink::SetDebugText(char *szText) {}

void CGameMenuLink::SetValue(int32 nValue) {}

void CGameMenuLink::SetValue(int32 nValue1, int32 nValue2) {}

void CGameMenuLink::SetValue(int32 nValue1, int32 nValue2, int32 nValue3) {}

void CGameMenuLink::SetValue(int32 nValue1, int32 nValue2, int32 nValue3, int32 nValue4) {}

MAreal* CGameMenuLink::GetMenuFloatValues(char *szMessage) {}

void CGameMenuLink::SetFloatValue(MAreal fValue) {}

void CGameMenuLink::SetFloatValue(MAreal fValue1, MAreal fValue2) {}

creator_function_return_type hamster::CHamsterObjectCreator<CGameMenuLink, IGameMenuLink>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Menu_GameMenuLink.cpp4Daaaa() {}
