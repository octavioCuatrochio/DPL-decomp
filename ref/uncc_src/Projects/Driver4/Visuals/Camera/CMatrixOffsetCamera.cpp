// STATUS: NOT STARTED

#include "CMatrixOffsetCamera.h"

struct IMatrixOffsetCamera : ICamera {
	IMatrixOffsetCamera& operator=();
	IMatrixOffsetCamera();
	IMatrixOffsetCamera();
	/* vtable[1] */ virtual IMatrixOffsetCamera(IMatrixOffsetCamera*, int, void);
	/* vtable[5] */ virtual IMatrixOffsetCamera* Initialise();
	/* vtable[6] */ virtual IMatrixOffsetCamera* Initialise();
};

struct CMatrixOffsetCamera : IMatrixOffsetCamera {
private:
	MAm4 m_matCamera;
	IGetMatrix *m_piAttach;
	IGetPosition *m_piInterest;
	MAm4 m_matOffset;
	MAm4 m_matPrevious;
	
public:
	CMatrixOffsetCamera& operator=();
	CMatrixOffsetCamera();
	CMatrixOffsetCamera();
	/* vtable[1] */ virtual CMatrixOffsetCamera(CMatrixOffsetCamera*, int, void);
	/* vtable[5] */ virtual IMatrixOffsetCamera* Initialise(IGetMatrix *piAttach, MAm4 &matOffset);
	/* vtable[6] */ virtual IMatrixOffsetCamera* Initialise();
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
};

struct SHamsterObject_InCage<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera>,hamster::SHamsterObject_InCage<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera,ECageType_Cameras> > : SHamsterObject_InCage<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera,ECageType_Cameras> {
};

struct CHamsterObject<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera>,hamster::SHamsterObject_InCage<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera,ECageType_Cameras> > {
};

struct CFactory<CMatrixOffsetCamera,EFactoryType_Camera_MatrixOffset,ECageType_Cameras> : CHamsterObject<CMatrixOffsetCamera,hamster::EFactoryType,EFactoryType_Camera_MatrixOffset,IMatrixOffsetCamera,ECageType_Cameras> {
};

__vtbl_ptr_type CMatrixOffsetCamera virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMatrixOffsetCamera::~CMatrixOffsetCamera,
		/* .__delta2 = */ 13152
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMatrixOffsetCamera::GetMatrix,
		/* .__delta2 = */ -8904
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMatrixOffsetCamera::Step,
		/* .__delta2 = */ -9472
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMatrixOffsetCamera::Draw,
		/* .__delta2 = */ -8864
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMatrixOffsetCamera::Initialise,
		/* .__delta2 = */ -9096
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMatrixOffsetCamera::Initialise,
		/* .__delta2 = */ -9736
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CMatrixOffsetCamera,EFactoryType_Camera_MatrixOffset,ECageType_Cameras> g_cMatrixOffsetCamera;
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

IMatrixOffsetCamera* CMatrixOffsetCamera::Initialise(IGetMatrix *piAttach, MAv4 &vecOffset, IGetPosition *piInterest) {
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
}

void CMatrixOffsetCamera::Step() {
	uint128_t t1;
	uint128_t t2;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void CMatrixOffsetCamera::~CMatrixOffsetCamera(int __in_chrg) {
	IMatrixOffsetCamera *this;
	ICamera *this;
	IInterface *this;
}

IMatrixOffsetCamera* CMatrixOffsetCamera::Initialise(IGetMatrix *piAttach, MAm4 &matOffset) {}

MAm4 CMatrixOffsetCamera::GetMatrix() {}

void CMatrixOffsetCamera::Draw(SCameraDrawData &rDrawData) {}

creator_function_return_type hamster::CCagedObjectCreator<CMatrixOffsetCamera, IMatrixOffsetCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CMatrixOffsetCamera.cppquaaaa() {}
