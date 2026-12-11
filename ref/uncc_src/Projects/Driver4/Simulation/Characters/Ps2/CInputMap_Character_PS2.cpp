// STATUS: NOT STARTED

#include "CInputMap_Character_PS2.h"

struct CInputMap_Character : IDefineInputMap {
	CInputMap_Character& operator=();
	CInputMap_Character();
	CInputMap_Character();
	/* vtable[1] */ virtual CInputMap_Character(CInputMap_Character*, int, void);
	/* vtable[2] */ virtual void DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap);
};

struct SHamsterObject_InCage<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap,ECageType_InputMaps> {
	SHamsterObject_InCage<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap,ECageType_InputMaps>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap,ECageType_InputMaps> > : SHamsterObject_InCage<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap,ECageType_InputMaps> {
};

struct CHamsterObject<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap,ECageType_InputMaps> : iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap>,hamster::SHamsterObject_InCage<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap,ECageType_InputMaps> > {
};

struct CFactory<CInputMap_Character,EFactoryType_InputMap_Character,ECageType_InputMaps> : CHamsterObject<CInputMap_Character,hamster::EFactoryType,EFactoryType_InputMap_Character,IDefineInputMap,ECageType_InputMaps> {
};

__vtbl_ptr_type CInputMap_Character virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Character::~CInputMap_Character,
		/* .__delta2 = */ 22504
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap_Character::DefineInputMap,
		/* .__delta2 = */ -17440
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CInputMap_Character,EFactoryType_InputMap_Character,ECageType_InputMaps> factory_InputMap_Character;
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

void CInputMap_Character::DefineInputMap(CAutoPtr<IRegisterInputMap,int> piInputMap) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CInputMap_Character::~CInputMap_Character(int __in_chrg) {
	IDefineInputMap *this;
	IInterface *this;
}

creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Character, IDefineInputMap, 27>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Ps2_CInputMap_Character_PS2.cppbzaaaa() {}
