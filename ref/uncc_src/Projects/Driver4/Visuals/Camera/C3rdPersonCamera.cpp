// STATUS: NOT STARTED

#include "C3rdPersonCamera.h"

struct C3rdPersonCamera : ICharacterCamera {
private:
	ICharacter *m_piCharacter;
	CContainedNonHamsterObject<CCameraCollision> m_cCollision;
	MAm4 m_m4PreviousMatrix;
	float m_worldAngleY;
	MAm4 m_camMatrix;
	MAv4 m_prevPlayerPos;
	float m_fFOVModulate;
	float m_fUpwardShift;
	float m_fDistance;
	float m_fDistanceFactor;
	float m_fCurrentDistance;
	float m_fMoveUpSmooth;
	bool m_prevFreeAim;
	bool m_prevStrafe;
	
public:
	C3rdPersonCamera& operator=();
	C3rdPersonCamera();
	C3rdPersonCamera();
	/* vtable[1] */ virtual C3rdPersonCamera(C3rdPersonCamera*, int, void);
	/* vtable[5] */ virtual ICharacterCamera* Initialise(CAutoPtr<const ICharacter,int> piCharacter, bool bReset);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
};

struct SHamsterObject_InCage<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera,ECageType_Cameras> {
	SHamsterObject_InCage<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera>,hamster::SHamsterObject_InCage<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera,ECageType_Cameras> > : SHamsterObject_InCage<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera,ECageType_Cameras> {
};

struct CHamsterObject<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera>,hamster::SHamsterObject_InCage<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera,ECageType_Cameras> > {
};

struct CFactory<C3rdPersonCamera,EFactoryType_Camera_Character_3rdPerson,ECageType_Cameras> : CHamsterObject<C3rdPersonCamera,hamster::EFactoryType,EFactoryType_Camera_Character_3rdPerson,ICharacterCamera,ECageType_Cameras> {
};

static float g_fCamColAbsoluteClosest = 0.2f;
static float g_fCamColLength = 4.f;
static float g_fMoveUpLock = -0.1f;

__vtbl_ptr_type C3rdPersonCamera virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &C3rdPersonCamera::~C3rdPersonCamera,
		/* .__delta2 = */ 11168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &C3rdPersonCamera::GetMatrix,
		/* .__delta2 = */ -30792
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &C3rdPersonCamera::Step,
		/* .__delta2 = */ 31744
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &C3rdPersonCamera::Draw,
		/* .__delta2 = */ -30752
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &C3rdPersonCamera::Initialise,
		/* .__delta2 = */ 31400
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<C3rdPersonCamera,EFactoryType_Camera_Character_3rdPerson,ECageType_Cameras> factory_camera_character_3rdPerson;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

ICharacterCamera* C3rdPersonCamera::Initialise(CAutoPtr<const ICharacter,int> piCharacter, bool bReset) {
	MAv4 v4;
}

void C3rdPersonCamera::Step() {
	float rawRightX;
	float rawRightY;
	bool strafing;
	bool centreCamera;
	bool freeAim;
	bool validTarget;
	bool originalFreeAim;
	IPlayer *piPlayer;
	MAv4 newPlayerPos;
	MAv4 vecLOS;
	MAv4 vecLOSlocal;
	MAv4 offsetFromPlayer;
	MAm4 someMat;
	MAv4 vecTarget;
	float playerWorldAngleY;
	float diff;
	float absDiff;
	float vel;
	float amount;
	MAm4 matOld;
	float fDist;
	float fOriginalDist;
	PHobject *phIgnore;
	CAutoPtr<const IVehicle,int> piVehicle;
	float fFactor;
	MAv3 shifttest;
	float shiftdist;
	float testdist;
	float range;
	float heightshift;
	MAv4 *this;
	MAv4 *this;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAreal x;
	MAreal result;
	MAreal x;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	int128_t vec1;
	MAreal result;
	CContainedNonHamsterObject<CCameraCollision> *this;
	MAreal dummy;
	MAreal result;
	MAv3 dummy;
	MAv4 lookatvec;
	MAv4 lookattarget;
	float from;
	float to;
	MAv4 *this;
	MAreal dummy;
	MAreal result;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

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

void C3rdPersonCamera::~C3rdPersonCamera(int __in_chrg) {
	ICharacterCamera *this;
	ICamera *this;
	IInterface *this;
}

MAm4 C3rdPersonCamera::GetMatrix() {}

void C3rdPersonCamera::Draw(SCameraDrawData &rDrawData) {}

creator_function_return_type hamster::CCagedObjectCreator<C3rdPersonCamera, ICharacterCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_C3rdPersonCamera.cppFNaaaa() {}
