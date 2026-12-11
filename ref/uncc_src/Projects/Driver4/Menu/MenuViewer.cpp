// STATUS: NOT STARTED

#include "MenuViewer.h"

struct CMenuViewer : IMenuViewer {
private:
	CAutoPtr<IMenuGUI,int> m_piMenuGUI;
	CAutoPtr<IViewport,int> m_piViewport;
	MenuInputs m_inputs;
	
public:
	CMenuViewer& operator=();
	CMenuViewer();
	CMenuViewer();
	/* vtable[1] */ virtual CMenuViewer(CMenuViewer*, int, void);
	/* vtable[3] */ virtual void SetDataPtr(CAutoPtr<IMenuGUI,int> piData);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void StepInputMaps();
};

struct SHamsterObject_OnHeap<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer> {
	SHamsterObject_OnHeap<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer>,hamster::SHamsterObject_InCage<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer,ECageType_End> > : SHamsterObject_OnHeap<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer> {
};

struct CHamsterObject<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer>,hamster::SHamsterObject_InCage<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer,ECageType_End> > {
};

struct CFactory<CMenuViewer,EFactoryType_MenuViewer,ECageType_End> : CHamsterObject<CMenuViewer,hamster::EFactoryType,EFactoryType_MenuViewer,IMenuViewer,ECageType_End> {
};

__vtbl_ptr_type CMenuViewer virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuViewer::~CMenuViewer,
		/* .__delta2 = */ -32592
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuViewer::Draw,
		/* .__delta2 = */ -31976
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuViewer::SetDataPtr,
		/* .__delta2 = */ -32072
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuViewer::Step,
		/* .__delta2 = */ -32416
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuViewer::StepInputMaps,
		/* .__delta2 = */ -31920
	},
	/* [6] = */ {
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

CFactory<CMenuViewer,EFactoryType_MenuViewer,ECageType_End> factory_menu_viewer;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CMenuViewer* CMenuViewer::CMenuViewer() {
	IMenuViewer *this;
	IDrawToViewport *this;
	IInterface *this;
	CMenuViewer *pToCopy;
	CMenuViewer *from;
	CMenuViewer *p;
	IDrawToViewport *from;
}

void CMenuViewer::~CMenuViewer(int __in_chrg) {
	CAutoPtr<IViewport,int> &rcpToCopy;
	CAutoPtr<IViewport,int> &from;
	IMenuViewer *this;
	int __in_chrg;
	int __in_chrg;
	IDrawToViewport *this;
	IInterface *this;
	int __in_chrg;
}

void CMenuViewer::Step() {
	SGetMenuNavigationHelper navHelper;
	MenuInputs &ri;
	unsigned int n;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MenuInputs* MenuInputs::MenuInputs() {
	ContiguousActionArray<EInputAction_Menu_Up,EInputAction_Pause_MapOrientation,ESingletonType_InputManager_Frontend> *this;
	unsigned int n;
}

void CMenuViewer::SetDataPtr(CAutoPtr<IMenuGUI,int> piData) {
	CMenuViewer *pToCopy;
	CMenuViewer *from;
	CMenuViewer *p;
	IDrawToViewport *from;
}

void CMenuViewer::Draw(CAutoPtr<IViewport,int> piViewport) {}

void CMenuViewer::StepInputMaps() {}

creator_function_return_type hamster::CHamsterObjectCreator<CMenuViewer, IMenuViewer>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuViewer.cppBsaaaa() {}
