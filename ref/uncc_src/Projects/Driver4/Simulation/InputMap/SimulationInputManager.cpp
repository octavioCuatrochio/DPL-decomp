// STATUS: NOT STARTED

#include "SimulationInputManager.h"

struct SimulationInputManager : impl {
private:
	bool m_bButtonStatus[51];
	
public:
	SimulationInputManager& operator=();
	SimulationInputManager();
	SimulationInputManager();
	/* vtable[1] */ virtual SimulationInputManager(SimulationInputManager*, int, void);
	void Initialise();
	void EnableAction(EInputAction eAction);
	void DisableAction(EInputAction eAction);
	bool IsActionEnabled(EInputAction eAction);
};

struct SHamsterObject_OnHeap<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail> {
	SHamsterObject_OnHeap<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail>,hamster::SHamsterObject_InCage<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail,ECageType_End> > : SHamsterObject_OnHeap<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail> {
};

struct CHamsterObject<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail>,hamster::SHamsterObject_InCage<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail,ECageType_End> > {
};

struct CSingleton<SimulationInputManager,ESingletonType_InputManager_Simulation,ECageType_End> : CHamsterObject<SimulationInputManager,hamster::ESingletonType,ESingletonType_InputManager_Simulation,IInputManager_detail,ECageType_End> {
};

CSingleton<SimulationInputManager,ESingletonType_InputManager_Simulation,ECageType_End> inputmanager_simulation;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type SimulationInputManager virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SimulationInputManager::~SimulationInputManager,
		/* .__delta2 = */ 22976
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSIM_detail::impl::get_input,
		/* .__delta2 = */ 22808
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSIM_detail::impl::Reconnect,
		/* .__delta2 = */ 22744
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSIM_detail::impl::Reconnect,
		/* .__delta2 = */ 22776
	},
	/* [5] = */ {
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void SimulationInputManager::Initialise() {
	int32 i;
}

void SimulationInputManager::EnableAction(EInputAction eAction) {}

void SimulationInputManager::DisableAction(EInputAction eAction) {}

bool SimulationInputManager::IsActionEnabled(EInputAction eAction) {}

creator_function_return_type hamster::CHamsterObjectCreator<SimulationInputManager, IInputManager_detail>::Create() {}

void CSIM_detail::impl::Reconnect() {}

void CSIM_detail::impl::Reconnect(CAutoPtr<const Input_impl,int> input) {}

CAutoPtr<const Input_impl,int> CSIM_detail::impl::get_input(EInputAction eAction) {}

void SimulationInputManager::~SimulationInputManager(int __in_chrg) {
	impl *this;
	int __in_chrg;
	int __in_chrg;
	IInputManager_detail *this;
	IInterface *this;
	int __in_chrg;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_SimulationInputManager.cpp0Laaaa() {}
