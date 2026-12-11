// STATUS: NOT STARTED

#include "CChaseCamera.h"

struct IChaseCamera : ICamera {
	IChaseCamera& operator=();
	IChaseCamera();
	IChaseCamera();
	/* vtable[1] */ virtual IChaseCamera(IChaseCamera*, int, void);
	/* vtable[5] */ virtual CAutoPtr<IChaseCamera,int> Initialise();
};

struct CContainedNonHamsterObject<CChaseCamera> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,144> m_buffer;
	
public:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject(CContainedNonHamsterObject<CChaseCamera>*, int, void);
	CChaseCamera& GetReference();
	CChaseCamera& GetReference();
	CChaseCamera& operator*();
	CChaseCamera& operator*();
	CChaseCamera* operator->();
	CChaseCamera* operator->();
private:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject<CChaseCamera>& operator=();
};

struct CChaseCamera_WithOffset : IChaseCamera {
private:
	CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<MAv4> > m_thetaCatchUp;
	CContainedNonHamsterObject<CChaseCamera> m_chaseCamera;
	CContainedNonHamsterObject<CCameraCollision> m_cCollision;
	CAutoPtr<const IVehicle,int> m_piVehicle;
	MAm4 m_m4PreviousMatrix;
	float m_fRotation;
	float m_fRotationPerFrame;
	float m_fOffsetDistance;
	PHobject *m_ignore;
	
public:
	CChaseCamera_WithOffset& operator=();
	CChaseCamera_WithOffset();
	CChaseCamera_WithOffset();
	/* vtable[1] */ virtual CChaseCamera_WithOffset(CChaseCamera_WithOffset*, int, void);
	/* vtable[5] */ virtual CAutoPtr<IChaseCamera,int> Initialise(CAutoPtr<const IVehicle,int> piInterest, MAv4 &v4Offset, float fFocusHeight, float fRotationPerFrame);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rCameraDraw);
};

struct SHamsterObject_InCage<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera>,hamster::SHamsterObject_InCage<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera,ECageType_Cameras> > : SHamsterObject_InCage<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera,ECageType_Cameras> {
};

struct CHamsterObject<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera>,hamster::SHamsterObject_InCage<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera,ECageType_Cameras> > {
};

struct CFactory<CChaseCamera_WithOffset,EFactoryType_Camera_Chase,ECageType_Cameras> : CHamsterObject<CChaseCamera_WithOffset,hamster::EFactoryType,EFactoryType_Camera_Chase,IChaseCamera,ECageType_Cameras> {
};

struct CAutoPtr<IChaseCamera,int> {
	IChaseCamera *m_pPointer;
	
	CAutoPtr<IChaseCamera,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IChaseCamera,int>& operator=();
	IChaseCamera* operator->();
	IChaseCamera* operator IChaseCamera *();
	bool operator<();
};

__vtbl_ptr_type CChaseCamera_WithOffset virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_WithOffset::~CChaseCamera_WithOffset,
		/* .__delta2 = */ 11448
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_WithOffset::GetMatrix,
		/* .__delta2 = */ -23856
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_WithOffset::Step,
		/* .__delta2 = */ -24936
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_WithOffset::Draw,
		/* .__delta2 = */ -23984
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_WithOffset::Initialise,
		/* .__delta2 = */ -25464
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CChaseCamera_WithOffset,EFactoryType_Camera_Chase,ECageType_Cameras> factory_ChaseCamera;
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

CAutoPtr<IChaseCamera,int> CChaseCamera_WithOffset::Initialise(CAutoPtr<const IVehicle,int> piInterest, MAv4 &v4Offset, float fFocusHeight, float fRotationPerFrame) {
	SChaseCameraSettings settings;
	MAv4 *this;
	MAv4 &rhs;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	CChaseCamera_WithOffset *pToCopy;
	CChaseCamera_WithOffset *from;
	CChaseCamera_WithOffset *p;
	IChaseCamera *from;
}

void CChaseCamera_WithOffset::Step() {
	MAm4 matRotate;
	CContainedNonHamsterObject<CChaseCamera> *this;
	MAreal dummy;
}

void CChaseCamera::SetupCurrentCameraMatrix(MAv4ref position, MAv4ref heading_in) {
	MAv4 heading;
	MAm4 trans;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal y;
	MAreal y;
	uint128_t t1;
}

void CChaseCamera::ApplyPitchLimit(MAv4 &heading) {
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 &rhs;
	MAv4 *this;
	MAv4 *this;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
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

void CChaseCamera_WithOffset::~CChaseCamera_WithOffset(int __in_chrg) {
	IChaseCamera *this;
	ICamera *this;
	IInterface *this;
}

void CChaseCamera_WithOffset::Draw(SCameraDrawData &rCameraDraw) {}

MAm4 CChaseCamera_WithOffset::GetMatrix() {
	MAm4 result;
}

void CChaseCamera::Step(MAv4ref new_position, MAv4ref new_heading) {}

creator_function_return_type hamster::CCagedObjectCreator<CChaseCamera_WithOffset, IChaseCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CChaseCamera.cppvNaaaa() {}
