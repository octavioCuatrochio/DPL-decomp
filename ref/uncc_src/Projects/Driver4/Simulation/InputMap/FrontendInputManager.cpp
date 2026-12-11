// STATUS: NOT STARTED

#include "FrontendInputManager.h"

struct FrontendInputManager : impl {
private:
	bool m_bButtonStatus[27];
	
public:
	FrontendInputManager& operator=();
	FrontendInputManager();
	FrontendInputManager();
	/* vtable[1] */ virtual FrontendInputManager(FrontendInputManager*, int, void);
	void Initialise();
	void EnableAction(EInputAction eAction);
	void DisableAction(EInputAction eAction);
	bool IsActionEnabled(EInputAction eAction);
};

struct SHamsterObject_OnHeap<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail> {
	SHamsterObject_OnHeap<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail>,hamster::SHamsterObject_InCage<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail,ECageType_End> > : SHamsterObject_OnHeap<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail> {
};

struct CHamsterObject<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail>,hamster::SHamsterObject_InCage<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail,ECageType_End> > {
};

struct CSingleton<FrontendInputManager,ESingletonType_InputManager_Frontend,ECageType_End> : CHamsterObject<FrontendInputManager,hamster::ESingletonType,ESingletonType_InputManager_Frontend,IInputManager_detail,ECageType_End> {
};

CSingleton<FrontendInputManager,ESingletonType_InputManager_Frontend,ECageType_End> inputmanager_frontend;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type FrontendInputManager virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &FrontendInputManager::~FrontendInputManager,
		/* .__delta2 = */ 22840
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

void FrontendInputManager::Initialise() {
	int32 i;
}

void FrontendInputManager::EnableAction(EInputAction eAction) {}

void FrontendInputManager::DisableAction(EInputAction eAction) {}

bool FrontendInputManager::IsActionEnabled(EInputAction eAction) {}

creator_function_return_type hamster::CHamsterObjectCreator<FrontendInputManager, IInputManager_detail>::Create() {}

void CSIM_detail::impl::Reconnect() {}

void CSIM_detail::impl::Reconnect(CAutoPtr<const Input_impl,int> input) {}

CAutoPtr<const Input_impl,int> CSIM_detail::impl::get_input(EInputAction eAction) {}

void FrontendInputManager::~FrontendInputManager(int __in_chrg) {
	impl *this;
	int __in_chrg;
	int __in_chrg;
	IInputManager_detail *this;
	IInterface *this;
	int __in_chrg;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_FrontendInputManager.cppLKaaaa() {}
