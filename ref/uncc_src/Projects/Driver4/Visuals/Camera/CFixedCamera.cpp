// STATUS: NOT STARTED

#include "CFixedCamera.h"

struct CFixedCamera : ICamera {
private:
	MAm4 m_matrix;
	float m_zoom_factor;
	float m_blur;
	float m_speed_multiplier;
	
public:
	CFixedCamera& operator=();
	CFixedCamera();
	CFixedCamera();
	/* vtable[1] */ virtual CFixedCamera(CFixedCamera*, int, void);
	CFixedCamera* Initialise(MAm4ref matMatrix, float fZoomMultiplier, float blur, float speed_multiplier);
	CFixedCamera* Initialise();
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
};

struct SHamsterObject_InCage<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera>,hamster::SHamsterObject_InCage<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera,ECageType_Cameras> > : SHamsterObject_InCage<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera,ECageType_Cameras> {
};

struct CHamsterObject<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera>,hamster::SHamsterObject_InCage<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera,ECageType_Cameras> > {
};

struct CFactory<CFixedCamera,EFactoryType_Camera_Fixed,ECageType_Cameras> : CHamsterObject<CFixedCamera,hamster::EFactoryType,EFactoryType_Camera_Fixed,CFixedCamera,ECageType_Cameras> {
};

__vtbl_ptr_type CFixedCamera virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFixedCamera::~CFixedCamera,
		/* .__delta2 = */ 12776
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFixedCamera::GetMatrix,
		/* .__delta2 = */ -16920
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFixedCamera::Step,
		/* .__delta2 = */ -16880
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFixedCamera::Draw,
		/* .__delta2 = */ -16872
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CFixedCamera,EFactoryType_Camera_Fixed,ECageType_Cameras> g_cFixedCamera;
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

void CFixedCamera::~CFixedCamera(int __in_chrg) {
	ICamera *this;
	IInterface *this;
}

CFixedCamera* CFixedCamera::Initialise(MAv4ref vecPosition, MAv4ref vecLookAt, float fZoomMultiplier, float blur, float speed_multiplier) {
	uint128_t t1;
	uint128_t t2;
}

CFixedCamera* CFixedCamera::Initialise(MAm4ref matMatrix, float fZoomMultiplier, float blur, float speed_multiplier) {}

MAm4 CFixedCamera::GetMatrix() {}

void CFixedCamera::Step() {}

void CFixedCamera::Draw(SCameraDrawData &rDrawData) {}

creator_function_return_type hamster::CCagedObjectCreator<CFixedCamera, CFixedCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFixedCamera.cpp8Aaaaa() {}
