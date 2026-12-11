// STATUS: NOT STARTED

#include "CFPSCamera.h"

struct IFPSCamera : ICamera {
	IFPSCamera& operator=();
	IFPSCamera();
	IFPSCamera();
	/* vtable[1] */ virtual IFPSCamera(IFPSCamera*, int, void);
	/* vtable[5] */ virtual bool Initialise();
	/* vtable[6] */ virtual void BuildMatrix();
};

struct CFPSCamera : IFPSCamera {
	MAm4 m_current_matrix;
	MAm4 m_previous_matrix;
	MAq m_lastVehicleRotation;
	CAutoPtr<CCharacter,int> piCharacter;
	CAutoPtr<IPlayer,int> piPlayer;
	IRegisterInputMap *m_piInputMap;
	MAv4 m_cameraOffset;
	float m_cameraXRotation;
	float m_cameraYRotation;
	float m_targetXRotation;
	float m_targetYRotation;
	float m_targetSpeed;
	CTarget m_target;
	bool m_hadWeaponAtStart[15];
	unsigned int m_weaponAmmoAtStart[15];
	
	CFPSCamera& operator=();
	CFPSCamera();
	CFPSCamera();
	/* vtable[5] */ virtual bool Initialise();
	/* vtable[1] */ virtual CFPSCamera(CFPSCamera*, int, void);
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[6] */ virtual void BuildMatrix(MAv4 p_Pos, MAv4 p_Target);
};

struct SHamsterObject_OnHeap<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera> {
	SHamsterObject_OnHeap<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera>,hamster::SHamsterObject_InCage<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera,ECageType_End> > : SHamsterObject_OnHeap<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera> {
};

struct CHamsterObject<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera>,hamster::SHamsterObject_InCage<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera,ECageType_End> > {
};

struct CFactory<CFPSCamera,EFactoryType_Camera_FPS,ECageType_End> : CHamsterObject<CFPSCamera,hamster::EFactoryType,EFactoryType_Camera_FPS,IFPSCamera,ECageType_End> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CFPSCamera virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCamera::~CFPSCamera,
		/* .__delta2 = */ -16752
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCamera::GetMatrix,
		/* .__delta2 = */ -10960
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCamera::Step,
		/* .__delta2 = */ -14824
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCamera::Draw,
		/* .__delta2 = */ -11096
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCamera::Initialise,
		/* .__delta2 = */ -15784
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCamera::BuildMatrix,
		/* .__delta2 = */ -10920
	},
	/* [7] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
MAv4 g_previousCameraPosition;
MAv4 g_backOfTruckCursorPosition;
CFactory<CFPSCamera,EFactoryType_Camera_FPS,ECageType_End> factory_FPSCamera;
bool g_drawBackOfTruckCursor;
float g_truckCharacterPitch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CFPSCamera::~CFPSCamera(int __in_chrg) {
	CAutoPtr<CCharacterWeapons,int> gunBelt;
	uint32 noOfGrenades;
	uint32 noOfRockets;
	MAv4 characterVelocity;
	IRegisterInputMap *piObject;
	CAutoPtr<IWeapon,int> aWeapon;
	CAutoPtr<IWeapon,int> aWeapon;
	int i;
	IFPSCamera *this;
	int __in_chrg;
	int __in_chrg;
	ICamera *this;
	IInterface *this;
	int __in_chrg;
}

bool CFPSCamera::Initialise() {
	MAm4 vehicleMatrix;
	CAutoPtr<CCharacterWeapons,int> gunBelt;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAq result;
	uint128_t t1;
	uint128_t t2;
	creator_function_return_type p;
	int i;
	CAutoPtr<IWeapon,int> aWeapon;
}

void CFPSCamera::Step() {
	float centredX;
	MAm4 vehicleMatrix;
	MAq currentVehicleRotation;
	MAq vtq;
	float rad_yRotation;
	float rad_xRotation;
	float rad_yTargetRotation;
	float rad_xTargetRotation;
	MAq cq;
	MAq ctq;
	MAm3 cm;
	MAm3 ctm;
	MAv4 tempCameraOffset;
	MAv4 tempLookVector;
	MAv4 tempTargetPos;
	PHLineCollisionParameters checkParams;
	PHLineCollisionResult checkResult;
	CAutoPtr<const IVehicle,int> myVehicle;
	MAm4 charMatrix;
	MAreal yDeflection;
	MAreal xDeflection;
	float pullin;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAq result;
	MAm4 result;
	uint128_t t1;
	uint128_t t2;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	uint128_t t1;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAm3 result;
	MAm3 result;
	uint128_t t1;
	uint128_t t2;
	IVehicle *result;
	MAreal dummy;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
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

MAq MAq::slerp(MAq &end, MAreal t) {
	MAq to1;
	MAq result;
	MAreal omega;
	MAreal cosom;
	MAreal sinom;
	MAreal scale0;
	MAreal scale1;
	MAreal dummy;
	MAreal &out1;
	MAreal &out2;
	MAreal &out3;
	MAreal &out4;
	MAreal in1;
	long128 vec1;
	MAreal in1;
	MAreal dummy;
	long128 dummyVec;
	long128 result;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAq *this;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
}

MAm3 MAm3::construct(MAm4 &m) {
	MAm3 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAm3& MAm3::operator=(MAq &q) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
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

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq& MAq::operator=(MAm3 m) {
	MAreal trace;
	MAreal s;
	MAq result;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAq *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	int i;
	int j;
	int k;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAq *this;
	MAint i;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
}

void CFPSCamera::Draw(SCameraDrawData &rDrawData) {
	MAv4 test;
	MAm4 *this;
	MAm4 *this;
}

MAm4 CFPSCamera::GetMatrix() {}

void CFPSCamera::BuildMatrix(MAv4 p_Pos, MAv4 p_Target) {
	uint128_t t1;
	uint128_t t2;
}

void void hamster::SHamsterDelete::operator()<IRegisterInputMap>(IRegisterInputMap *pPointer) {
	ECageType eCage;
	IRegisterInputMap *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CFPSCamera, IFPSCamera>::Create() {}

MAm3& MAm3::operator+=(MAm3 &rhs) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CFPSCamera.cppjDaaaa() {}
