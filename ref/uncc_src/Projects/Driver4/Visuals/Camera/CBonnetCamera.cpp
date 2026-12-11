// STATUS: NOT STARTED

#include "CBonnetCamera.h"

struct CBonnetCamera : ICamera {
private:
	CContainedNonHamsterObject<CLookAround> m_lookAround;
	IVehicle *m_piVehicle;
	IRegisterInputMap *m_piInputMap;
	MAm4 m_m4PreviousMatrix;
	MAm4 m_m4CurrentMatrix;
	MAv4 m_v4Offset;
	MAv4 m_v4LookBehindOffset;
	bool m_bLookBehind;
	bool m_bBoatHack;
	float m_FOVAdjust;
	
public:
	CBonnetCamera& operator=();
	CBonnetCamera();
	CBonnetCamera();
	/* vtable[1] */ virtual CBonnetCamera(CBonnetCamera*, int, void);
	CBonnetCamera* Initialise(CAutoPtr<const IVehicle,int> piInterest, GAMEPAD_ID ePadID);
	CBonnetCamera* InitialiseRear(CAutoPtr<const IVehicle,int> piInterest);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
private:
	MAm4 GetInterpolatedMatrix(MAreal fStepFraction);
	void SetUpCurrentMatrices();
	void InitialiseCommon(IVehicle *piInterest, bool behind);
	void InitialiseCommon();
};

struct SHamsterObject_InCage<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera>,hamster::SHamsterObject_InCage<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera,ECageType_Cameras> > : SHamsterObject_InCage<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera,ECageType_Cameras> {
};

struct CHamsterObject<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera>,hamster::SHamsterObject_InCage<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera,ECageType_Cameras> > {
};

struct CFactory<CBonnetCamera,EFactoryType_Camera_Bonnet,ECageType_Cameras> : CHamsterObject<CBonnetCamera,hamster::EFactoryType,EFactoryType_Camera_Bonnet,CBonnetCamera,ECageType_Cameras> {
};

float g_fTest = 0.5f;
float g_fExpand;

__vtbl_ptr_type CBonnetCamera virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBonnetCamera::~CBonnetCamera,
		/* .__delta2 = */ -25920
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBonnetCamera::GetMatrix,
		/* .__delta2 = */ -25808
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBonnetCamera::Step,
		/* .__delta2 = */ -27152
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBonnetCamera::Draw,
		/* .__delta2 = */ -25768
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CBonnetCamera,EFactoryType_Camera_Bonnet,ECageType_Cameras> factory_bonnetCamera;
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

CBonnetCamera* CBonnetCamera::Initialise(CAutoPtr<const IVehicle,int> piInterest, GAMEPAD_ID ePadID) {
	creator_function_return_type p;
}

void CBonnetCamera::Step() {
	MAv4 vehicle_pos;
	MAv4 dir;
	MAreal dir_len;
	float dist;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal speed;
	MAreal result;
}

void CBonnetCamera::SetUpCurrentMatrices() {
	MAm4 m4VehicleMatrix;
	bool bLookBehind;
	float heading;
	MAm4 m4Offset;
}

void CBonnetCamera::InitialiseCommon(IVehicle *piInterest) {
	CAutoPtr<const IVehicleSpecification,int> piSpecification;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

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

void CBonnetCamera::~CBonnetCamera(int __in_chrg) {
	IRegisterInputMap *piObject;
	ICamera *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CBonnetCamera* CBonnetCamera::InitialiseRear(CAutoPtr<const IVehicle,int> piInterest) {}

MAm4 CBonnetCamera::GetMatrix() {}

void CBonnetCamera::Draw(SCameraDrawData &rDrawData) {}

MAm4 CBonnetCamera::GetInterpolatedMatrix(MAreal fStepFraction) {}

void CBonnetCamera::InitialiseCommon(IVehicle *piInterest, bool behind) {}

creator_function_return_type hamster::CCagedObjectCreator<CBonnetCamera, CBonnetCamera, 25>::Create() {}

void void hamster::SHamsterDelete::operator()<IRegisterInputMap>(IRegisterInputMap *pPointer) {
	ECageType eCage;
	IRegisterInputMap *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CBonnetCamera.cpp4Caaaa() {}
