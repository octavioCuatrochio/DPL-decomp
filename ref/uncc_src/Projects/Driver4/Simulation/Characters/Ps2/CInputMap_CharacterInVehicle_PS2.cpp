// STATUS: NOT STARTED

#include "CInputMap_CharacterInVehicle_PS2.h"

struct CInputMap_CharacterInVehicle : IDefineInputMap {
	CInputMap_CharacterInVehicle& operator=();
	CInputMap_CharacterInVehicle();
	CInputMap_CharacterInVehicle();
	/* vtable[1] */ virtual CInputMap_CharacterInVehicle(CInputMap_CharacterInVehicle*, int, void);
	/* vtable[2] */ virtual void DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap);
};

struct SHamsterObject_InCage<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap,ECageType_InputMaps> {
	SHamsterObject_InCage<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap,ECageType_InputMaps>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap,ECageType_InputMaps> > : SHamsterObject_InCage<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap,ECageType_InputMaps> {
};

struct CHamsterObject<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap,ECageType_InputMaps> : iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap,ECageType_InputMaps> > {
};

struct CFactory<CInputMap_CharacterInVehicle,EFactoryType_InputMap_CharacterInVehicle,ECageType_InputMaps> : CHamsterObject<CInputMap_CharacterInVehicle,hamster::EFactoryType,EFactoryType_InputMap_CharacterInVehicle,IDefineInputMap,ECageType_InputMaps> {
};

__vtbl_ptr_type CInputMap_CharacterInVehicle virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_CharacterInVehicle::~CInputMap_CharacterInVehicle,
		/* .__delta2 = */ 22600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_CharacterInVehicle::DefineInputMap,
		/* .__delta2 = */ -16904
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CInputMap_CharacterInVehicle,EFactoryType_InputMap_CharacterInVehicle,ECageType_InputMaps> factor_InputMap_CharacterInVehicle;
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

void CInputMap_CharacterInVehicle::DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CInputMap_CharacterInVehicle::~CInputMap_CharacterInVehicle(int __in_chrg) {
	IDefineInputMap *this;
	IInterface *this;
}

creator_function_return_type hamster::CCagedObjectCreator<CInputMap_CharacterInVehicle, IDefineInputMap, 27>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Ps2_CInputMap_CharacterInVehicle_PS2.cppYOaaaa() {}
