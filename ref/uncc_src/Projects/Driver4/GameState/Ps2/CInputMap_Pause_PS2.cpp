// STATUS: NOT STARTED

#include "CInputMap_Pause_PS2.h"

struct CInputMap_Pause : IDefineInputMap {
	CInputMap_Pause& operator=();
	CInputMap_Pause();
	CInputMap_Pause();
	/* vtable[1] */ virtual CInputMap_Pause(CInputMap_Pause*, int, void);
	/* vtable[2] */ virtual void DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap);
};

struct SHamsterObject_InCage<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap,ECageType_InputMaps> {
	SHamsterObject_InCage<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap,ECageType_InputMaps>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap,ECageType_InputMaps> > : SHamsterObject_InCage<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap,ECageType_InputMaps> {
};

struct CHamsterObject<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap,ECageType_InputMaps> : iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap,ECageType_InputMaps> > {
};

struct CFactory<CInputMap_Pause,EFactoryType_InputMap_Pause,ECageType_InputMaps> : CHamsterObject<CInputMap_Pause,hamster::EFactoryType,EFactoryType_InputMap_Pause,IDefineInputMap,ECageType_InputMaps> {
};

__vtbl_ptr_type CInputMap_Pause virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Pause::~CInputMap_Pause,
		/* .__delta2 = */ -4016
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Pause::DefineInputMap,
		/* .__delta2 = */ -4040
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CInputMap_Pause,EFactoryType_InputMap_Pause,ECageType_InputMaps> factory_InputMap_Pause;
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

void CInputMap_Pause::~CInputMap_Pause(int __in_chrg) {
	IDefineInputMap *this;
	IInterface *this;
}

void CInputMap_Pause::DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap) {}

creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Pause, IDefineInputMap, 27>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_GameState_Ps2_CInputMap_Pause_PS2.cppOOaaaa() {}
