// STATUS: NOT STARTED

#include "CTrackingCamera.h"

struct CTrackingCamera : ICamera {
private:
	MAm4 m_matCurrentMatrix;
	MAm4 m_matPreviousMatrix;
	float m_fOffset;
	CAutoPtr<const IGetPosition,int> m_piInterest;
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
	CTrackingCamera& operator=();
	CTrackingCamera();
	CTrackingCamera();
	/* vtable[1] */ virtual CTrackingCamera(CTrackingCamera*, int, void);
	CTrackingCamera* Initialise(MAv4ref v4Position, CAutoPtr<const IGetPosition,int> piInterest, float zoom, float blur, float speed_multiplier, float offset, CAutoPtr<const ILodHint,int> piLOD, ELodHint eLOD, int steps_per_update);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
private:
	void UpdateFOV();
	MAv4 GetInterestPosition();
};

struct SHamsterObject_InCage<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera>,hamster::SHamsterObject_InCage<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera,ECageType_Cameras> > : SHamsterObject_InCage<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera,ECageType_Cameras> {
};

struct CHamsterObject<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera>,hamster::SHamsterObject_InCage<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera,ECageType_Cameras> > {
};

struct CFactory<CTrackingCamera,EFactoryType_Camera_Tracking,ECageType_Cameras> : CHamsterObject<CTrackingCamera,hamster::EFactoryType,EFactoryType_Camera_Tracking,CTrackingCamera,ECageType_Cameras> {
};

__vtbl_ptr_type CTrackingCamera virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCamera::~CTrackingCamera,
		/* .__delta2 = */ 13296
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCamera::GetMatrix,
		/* .__delta2 = */ -6536
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCamera::Step,
		/* .__delta2 = */ -7528
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTrackingCamera::Draw,
		/* .__delta2 = */ -7272
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CTrackingCamera,EFactoryType_Camera_Tracking,ECageType_Cameras> factory_TrackingCamera;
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

void CTrackingCamera::Step() {
	MAv4 interest;
	MAv4 rad;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

void CTrackingCamera::Draw(SCameraDrawData &rDrawData) {
	float fStepFraction;
}

void CTrackingCamera::UpdateFOV() {
	float scr_z;
	MAreal result;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CTrackingCamera::~CTrackingCamera(int __in_chrg) {
	ICamera *this;
	IInterface *this;
}

CTrackingCamera* CTrackingCamera::Initialise(MAv4ref v4Position, CAutoPtr<const IGetPosition,int> piInterest, float zoom, float blur, float speed_multiplier, float offset, CAutoPtr<const ILodHint,int> piLOD, ELodHint eLOD, int steps_per_update) {
	uint128_t t1;
	uint128_t t2;
}

MAm4 CTrackingCamera::GetMatrix() {}

MAv4 CTrackingCamera::GetInterestPosition() {
	MAv4 interest;
}

creator_function_return_type hamster::CCagedObjectCreator<CTrackingCamera, CTrackingCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CTrackingCamera.cpprDaaaa() {}
