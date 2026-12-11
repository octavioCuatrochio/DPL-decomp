// STATUS: NOT STARTED

#include "CPlayerVehicleBehaviour.h"

struct CAutoPtr<IInputMap,int> {
	IInputMap *m_pPointer;
	
	CAutoPtr<IInputMap,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IInputMap,int>& operator=();
	IInputMap* operator->();
	IInputMap* operator IInputMap *();
	bool operator<();
};

struct CPlayerVehicleBehaviour : IPlayerVehicleBehaviour {
private:
	CAutoPtr<IInputMap,int> m_piInputMap;
	CAutoPtr<IVehicleBehaviour_InputMap,int> m_piBehaviour;
	
public:
	CPlayerVehicleBehaviour& operator=();
	CPlayerVehicleBehaviour();
	CPlayerVehicleBehaviour();
	/* vtable[1] */ virtual CPlayerVehicleBehaviour(CPlayerVehicleBehaviour*, int, void);
	/* vtable[3] */ virtual void Initialise(CVehicleManipulator piVehicle, CAutoPtr<const CCharacter,int> characterPtr, GAMEPAD_ID ePadIndex);
	/* vtable[2] */ virtual void Step();
};

struct SHamsterObject_InCage<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> {
	SHamsterObject_InCage<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour>,hamster::SHamsterObject_InCage<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> > : SHamsterObject_InCage<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> {
};

struct CHamsterObject<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> : iif_c<false,hamster::SHamsterObject_OnHeap<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour>,hamster::SHamsterObject_InCage<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> > {
};

struct CFactory<CPlayerVehicleBehaviour,EFactoryType_PlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> : CHamsterObject<CPlayerVehicleBehaviour,hamster::EFactoryType,EFactoryType_PlayerVehicleBehaviour,IPlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> {
};

CFactory<CPlayerVehicleBehaviour,EFactoryType_PlayerVehicleBehaviour,ECageType_PlayerVehicleBehaviour> factory_playerVehicleBehaviour;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CPlayerVehicleBehaviour virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerVehicleBehaviour::~CPlayerVehicleBehaviour,
		/* .__delta2 = */ 25928
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerVehicleBehaviour::Step,
		/* .__delta2 = */ 26264
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPlayerVehicleBehaviour::Initialise,
		/* .__delta2 = */ 26048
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

creator_function_return_type hamster::CCagedObjectCreator<CPlayerVehicleBehaviour, IPlayerVehicleBehaviour, 24>::Create() {
	creator_function_return_type p;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CPlayerVehicleBehaviour::~CPlayerVehicleBehaviour(int __in_chrg) {
	SHamsterDelete d;
	SHamsterDelete d;
	IPlayerVehicleBehaviour *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CPlayerVehicleBehaviour::Initialise(CVehicleManipulator piVehicle, CAutoPtr<const CCharacter,int> characterPtr, GAMEPAD_ID ePadIndex) {
	CAutoPtr<const IVehicleSpecification,int> piSpecification;
	EFactoryType vbt;
	IInputMap *p;
	IInputMap *p;
	EFactoryType eFactoryType;
	creator_function_return_type p;
}

void CPlayerVehicleBehaviour::Step() {}

void void hamster::SHamsterDelete::operator()<IVehicleBehaviour_InputMap>(IVehicleBehaviour_InputMap *pPointer) {
	ECageType eCage;
	IVehicleBehaviour_InputMap *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<IInputMap>(IInputMap *pPointer) {
	ECageType eCage;
	IInputMap *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Vehicle_CPlayerVehicleBehaviour.cpp7Aaaaa() {}
