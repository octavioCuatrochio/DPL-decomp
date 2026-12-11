// STATUS: NOT STARTED

#include "CTrackingCharacterCamera.h"

struct CTrackingCharacterCamera : ICamera {
private:
	MAm4 m_matCurrentMatrix;
	MAm4 m_matPreviousMatrix;
	float m_fOffset;
	CAutoPtr<const ICharacter,int> m_piCharacter;
	float m_fCurrentFOV;
	float m_fPreviousFOV;
	float m_fBlur;
	float m_fSpeedMultiplier;
	float m_fZoomScale;
	CAutoPtr<const ILodHint,int> m_piLodHint;
	ELodHint m_eLodHint;
	int m_steps_per_update;
	int m_current_step;
	
public:
	CTrackingCharacterCamera& operator=();
	CTrackingCharacterCamera();
	CTrackingCharacterCamera();
	/* vtable[1] */ virtual CTrackingCharacterCamera(CTrackingCharacterCamera*, int, void);
	CTrackingCharacterCamera* Initialise(MAv4ref v4Position, CAutoPtr<const ICharacter,int> piInterest, float zoom, float blur, float speed_multiplier, float offset, CAutoPtr<const ILodHint,int> piLOD, ELodHint eLOD, int steps_per_update);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
private:
	void UpdateFOV();
	MAv4 GetInterestPosition();
};

struct SHamsterObject_InCage<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera>,hamster::SHamsterObject_InCage<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera,ECageType_Cameras> > : SHamsterObject_InCage<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera,ECageType_Cameras> {
};

struct CHamsterObject<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera>,hamster::SHamsterObject_InCage<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera,ECageType_Cameras> > {
};

struct CFactory<CTrackingCharacterCamera,EFactoryType_Camera_Tracking_Character,ECageType_Cameras> : CHamsterObject<CTrackingCharacterCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking_Character,CTrackingCharacterCamera,ECageType_Cameras> {
};

__vtbl_ptr_type CTrackingCharacterCamera virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCharacterCamera::~CTrackingCharacterCamera,
		/* .__delta2 = */ 13392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCharacterCamera::GetMatrix,
		/* .__delta2 = */ -5392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCharacterCamera::Step,
		/* .__delta2 = */ -6384
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCharacterCamera::Draw,
		/* .__delta2 = */ -6128
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CTrackingCharacterCamera,EFactoryType_Camera_Tracking_Character,ECageType_Cameras> factory_TrackingCharacterCamera;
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

void CTrackingCharacterCamera::Step() {
	MAv4 interest;
	MAv4 rad;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

void CTrackingCharacterCamera::Draw(SCameraDrawData &rDrawData) {
	float fStepFraction;
}

void CTrackingCharacterCamera::UpdateFOV() {
	float scr_z;
	MAreal result;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CTrackingCharacterCamera::~CTrackingCharacterCamera(int __in_chrg) {
	ICamera *this;
	IInterface *this;
}

CTrackingCharacterCamera* CTrackingCharacterCamera::Initialise(MAv4ref v4Position, CAutoPtr<const ICharacter,int> piInterest, float zoom, float blur, float speed_multiplier, float offset, CAutoPtr<const ILodHint,int> piLOD, ELodHint eLOD, int steps_per_update) {
	uint128_t t1;
	uint128_t t2;
}

MAm4 CTrackingCharacterCamera::GetMatrix() {}

MAv4 CTrackingCharacterCamera::GetInterestPosition() {
	MAv4 interest;
}

creator_function_return_type hamster::CCagedObjectCreator<CTrackingCharacterCamera, CTrackingCharacterCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CTrackingCharacterCamera.cppEyaaaa() {}
