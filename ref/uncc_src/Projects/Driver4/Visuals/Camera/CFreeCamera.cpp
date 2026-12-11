// STATUS: NOT STARTED

#include "CFreeCamera.h"

struct IFreeCamera : ICamera {
	IFreeCamera& operator=();
	IFreeCamera();
	IFreeCamera();
	/* vtable[1] */ virtual IFreeCamera(IFreeCamera*, int, void);
	/* vtable[5] */ virtual IFreeCamera* Initialise();
};

struct CFreeCamera : IFreeCamera {
private:
	IInputMap *m_piInputMap;
	MAm4 m_m4PreviousMatrix;
	MAm4 m_m4CurrentMatrix;
	
public:
	CFreeCamera& operator=();
	CFreeCamera();
	CFreeCamera();
	/* vtable[1] */ virtual CFreeCamera(CFreeCamera*, int, void);
private:
	/* vtable[5] */ virtual IFreeCamera* Initialise(MAm4 &m4Matrix, GAMEPAD_ID ePadID);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
};

struct SHamsterObject_InCage<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera>,hamster::SHamsterObject_InCage<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera,ECageType_Cameras> > : SHamsterObject_InCage<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera,ECageType_Cameras> {
};

struct CHamsterObject<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera>,hamster::SHamsterObject_InCage<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera,ECageType_Cameras> > {
};

struct CFactory<CFreeCamera,EFactoryType_Camera_Free,ECageType_Cameras> : CHamsterObject<CFreeCamera,hamster::EFactoryType,EFactoryType_Camera_Free,IFreeCamera,ECageType_Cameras> {
};

__vtbl_ptr_type CFreeCamera virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFreeCamera::~CFreeCamera,
		/* .__delta2 = */ -10688
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFreeCamera::GetMatrix,
		/* .__delta2 = */ -10496
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFreeCamera::Step,
		/* .__delta2 = */ -10456
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFreeCamera::Draw,
		/* .__delta2 = */ -10336
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFreeCamera::Initialise,
		/* .__delta2 = */ -10584
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CFreeCamera,EFactoryType_Camera_Free,ECageType_Cameras> factory_FreeCamera;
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

void CFreeCamera::~CFreeCamera(int __in_chrg) {
	IInputMap *piObject;
	IFreeCamera *this;
	int __in_chrg;
	int __in_chrg;
	ICamera *this;
	IInterface *this;
	int __in_chrg;
}

IFreeCamera* CFreeCamera::Initialise(MAm4 &m4Matrix, GAMEPAD_ID ePadID) {}

MAm4 CFreeCamera::GetMatrix() {}

void CFreeCamera::Step() {}

void CFreeCamera::Draw(SCameraDrawData &rDrawData) {}

creator_function_return_type hamster::CCagedObjectCreator<CFreeCamera, IFreeCamera, 25>::Create() {}

void void hamster::SHamsterDelete::operator()<IInputMap>(IInputMap *pPointer) {
	ECageType eCage;
	IInputMap *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFreeCamera.cppYpaaaa() {}
