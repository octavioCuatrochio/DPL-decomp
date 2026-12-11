// STATUS: NOT STARTED

#include "CChaseCameraLookAround.h"

struct IVehicleCamera : ICamera {
	IVehicleCamera& operator=();
	IVehicleCamera();
	IVehicleCamera();
	/* vtable[1] */ virtual IVehicleCamera(IVehicleCamera*, int, void);
	/* vtable[5] */ virtual IVehicleCamera* Initialise();
};

// warning: multiple differing types with the same name (size not equal)
struct sOut {
	MAv4 LAPoffset;
	float Hoffset;
	float Eoffset;
};

struct sGetCameraRotationOffset : sVehicleMessage {
	sOut data;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,320> {
	type x[20];
};

struct CContainedNonHamsterObject<CVehicleChaseCamera> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,320> m_buffer;
	
public:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject(CContainedNonHamsterObject<CVehicleChaseCamera>*, int, void);
	CVehicleChaseCamera& GetReference();
	CVehicleChaseCamera& GetReference();
	CVehicleChaseCamera& operator*();
	CVehicleChaseCamera& operator*();
	CVehicleChaseCamera* operator->();
	CVehicleChaseCamera* operator->();
private:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject<CVehicleChaseCamera>& operator=();
};

struct SCatchUp<float> {
	float m_value;
	float m_target;
	float m_fFactor;
	
	SCatchUp<float>& operator=();
	SCatchUp();
	SCatchUp();
	void Step();
	void Step();
	float& Get();
	float& GetTarget();
};

struct CCatchUp<float> : SCatchUp<float> {
	CCatchUp<float>& operator=();
	CCatchUp();
	CCatchUp();
	void SetTarget();
	void Snap();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,12> {
	type x[3];
};

struct CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<float> > {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,12> m_buffer;
	
public:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject(CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<float> >*, int, void);
	CCatchUp<float>& GetReference();
	CCatchUp<float>& GetReference();
	CCatchUp<float>& operator*();
	CCatchUp<float>& operator*();
	CCatchUp<float>* operator->();
	CCatchUp<float>* operator->();
private:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<float> >& operator=();
};

struct CChaseCamera_LookAround : IVehicleCamera {
private:
	CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<MAv4> > m_thetaCatchUp;
	CContainedNonHamsterObject<CLookAround> m_lookaround;
	CContainedNonHamsterObject<CVehicleChaseCamera> m_chaseCamera;
	MAm4 m_m4PreviousMatrix;
	CContainedNonHamsterObject<CCameraCollision> m_cCollision;
	CAutoPtr<IRegisterInputMap,int> m_piInputMap;
	CAutoPtr<const ICharacter,int> m_piCharacter;
	float m_fRotation;
	float m_fRotationPerFrame;
	float m_fShootBlendH;
	float m_fShootBlendV;
	PHobject *m_ignore;
	CContainedNonHamsterObject<NDriver3Utilities::CCatchUp<float> > m_periscope;
	float m_peridebounce;
	
public:
	CChaseCamera_LookAround& operator=();
	CChaseCamera_LookAround();
	CChaseCamera_LookAround();
	/* vtable[1] */ virtual CChaseCamera_LookAround(CChaseCamera_LookAround*, int, void);
	/* vtable[5] */ virtual IVehicleCamera* Initialise(CAutoPtr<const ICharacter,int> piCharacter, GAMEPAD_ID ePadID, float fRotation);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rCameraDraw);
};

struct SHamsterObject_InCage<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera>,hamster::SHamsterObject_InCage<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera,ECageType_Cameras> > : SHamsterObject_InCage<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera,ECageType_Cameras> {
};

struct CHamsterObject<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera>,hamster::SHamsterObject_InCage<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera,ECageType_Cameras> > {
};

struct CFactory<CChaseCamera_LookAround,EFactoryType_VehicleChaseCamera,ECageType_Cameras> : CHamsterObject<CChaseCamera_LookAround,hamster::EFactoryType,EFactoryType_VehicleChaseCamera,IVehicleCamera,ECageType_Cameras> {
};

__vtbl_ptr_type CChaseCamera_LookAround virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_LookAround::~CChaseCamera_LookAround,
		/* .__delta2 = */ -23640
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_LookAround::GetMatrix,
		/* .__delta2 = */ -19960
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_LookAround::Step,
		/* .__delta2 = */ -23056
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_LookAround::Draw,
		/* .__delta2 = */ -19824
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChaseCamera_LookAround::Initialise,
		/* .__delta2 = */ -23512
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

CFactory<CChaseCamera_LookAround,EFactoryType_VehicleChaseCamera,ECageType_Cameras> factory_vehicleChaseCamera;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CChaseCamera_LookAround::~CChaseCamera_LookAround(int __in_chrg) {
	SHamsterDelete d;
	CContainedNonHamsterObject<CVehicleChaseCamera> *this;
	CContainedNonHamsterObject<CVehicleChaseCamera> *this;
	IVehicleCamera *this;
	int __in_chrg;
	int __in_chrg;
	ICamera *this;
	IInterface *this;
	int __in_chrg;
}

IVehicleCamera* CChaseCamera_LookAround::Initialise(CAutoPtr<const ICharacter,int> piCharacter, GAMEPAD_ID ePadID, float fRotation) {
	CAutoPtr<const IVehicle,int> piConstVehicle;
	CContainedNonHamsterObject<CVehicleChaseCamera> *this;
	void *place;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
	creator_function_return_type p;
}

void CChaseCamera_LookAround::Step() {
	MAm4 m;
	sGetCameraRotationOffset msg;
	MAq QR1;
	MAm4 rotate;
	MAm4 matCam;
	static bool periscopevalid = false;
	static int periscopevalidcounter = 0;
	MAv4 vecVehi;
	MAv4 vecChar;
	MAv4 vecTarget;
	MAm4 matOld;
	float fDist;
	CContainedNonHamsterObject<CVehicleChaseCamera> *this;
	IVehicle *p;
	IVehicle *from;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	uint128_t t2;
	MAm4 result;
	MAreal x;
	MAreal x;
	MAm4 rotateHE;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAm4 result;
	IVehicle *p;
	IVehicle *from;
	PHLineCollisionResult collision_result;
	PHLineCollisionParameters params;
	uint128_t t1;
	uint128_t t2;
	IVehicle *p;
	IVehicle *from;
	MAv4 chasepos;
	MAv4 forward;
	MAreal vspeed;
	MAreal vmul;
	MAreal target;
	MAreal result;
	MAv3 dummy;
	STerrainInformation *pResult;
	MAreal fT;
	MAreal testval;
	MAreal maxheight;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	MAreal x;
	float suspense[8];
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
	MAreal dummy;
	MAv4 *this;
	CContainedNonHamsterObject<CCameraCollision> *this;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAv2 result;
	MAreal dummy;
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

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

bool IsRoad(uint32 material) {}

MAm4 CChaseCamera_LookAround::GetMatrix() {
	MAm4 result;
}

void CChaseCamera_LookAround::Draw(SCameraDrawData &rCameraDraw) {}

void void hamster::SHamsterDelete::operator()<IRegisterInputMap>(IRegisterInputMap *pPointer) {
	ECageType eCage;
	IRegisterInputMap *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CCagedObjectCreator<CChaseCamera_LookAround, IVehicleCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CChaseCameraLookAround.cppQMaaaa() {}
