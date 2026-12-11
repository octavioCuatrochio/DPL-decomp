// STATUS: NOT STARTED

#include "CInputMap_Driver3_PS2.h"

struct CInputMap_Driver3 : IDefineInputMap {
	CInputMap_Driver3& operator=();
	CInputMap_Driver3();
	CInputMap_Driver3();
	/* vtable[1] */ virtual CInputMap_Driver3(CInputMap_Driver3*, int, void);
	/* vtable[2] */ virtual void DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap);
};

struct SHamsterObject_InCage<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap,ECageType_InputMaps> {
	SHamsterObject_InCage<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap,ECageType_InputMaps>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap,ECageType_InputMaps> > : SHamsterObject_InCage<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap,ECageType_InputMaps> {
};

struct CHamsterObject<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap,ECageType_InputMaps> : iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap,ECageType_InputMaps> > {
};

struct CFactory<CInputMap_Driver3,EFactoryType_InputMap_Driver3,ECageType_InputMaps> : CHamsterObject<CInputMap_Driver3,hamster::EFactoryType,EFactoryType_InputMap_Driver3,IDefineInputMap,ECageType_InputMaps> {
};

__vtbl_ptr_type CInputMap_Driver3 virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Driver3::~CInputMap_Driver3,
		/* .__delta2 = */ -21360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Driver3::DefineInputMap,
		/* .__delta2 = */ -20960
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CInputMap_Driver3,EFactoryType_InputMap_Driver3,ECageType_InputMaps> factory_inputMap_Driver3;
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

void CInputMap_Driver3::DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CInputMap_Driver3::~CInputMap_Driver3(int __in_chrg) {
	IDefineInputMap *this;
	IInterface *this;
}

creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Driver3, IDefineInputMap, 27>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_MainState_Ps2_CInputMap_Driver3_PS2.cppNmaaaa() {}
