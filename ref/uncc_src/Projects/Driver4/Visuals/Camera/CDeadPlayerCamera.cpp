// STATUS: NOT STARTED

#include "CDeadPlayerCamera.h"

struct deathwipe : IWipe {
	float m_fTime;
	float m_fBlur;
	float m_fAlpha;
	bool m_bComplete;
	bool m_bDead;
	static int static_instancecount;
	
	deathwipe& operator=();
	deathwipe();
	deathwipe();
	/* vtable[1] */ virtual deathwipe(deathwipe*, int, void);
	/* vtable[2] */ virtual bool Step();
	/* vtable[3] */ virtual void Draw(WipeDrawHelper &helper);
};

struct CDeadPlayerCamera : ICharacterCamera {
private:
	ICharacter *m_piCharacter;
	CContainedNonHamsterObject<CCameraCollision> m_cCollision;
	MAm4 m_m4PreviousMatrix;
	float m_worldAngleY;
	MAm4 m_camMatrix;
	float m_fFOVModulate;
	float m_fUpwardShift;
	float m_fDistance;
	float m_fDistanceFactor;
	float m_fCurrentDistance;
	float m_fCamDistModulate;
	bool m_firstStep;
	bool m_bActuallyDead;
	float m_fDuration;
	
public:
	CDeadPlayerCamera& operator=();
	CDeadPlayerCamera();
	CDeadPlayerCamera();
	/* vtable[1] */ virtual CDeadPlayerCamera(CDeadPlayerCamera*, int, void);
	/* vtable[5] */ virtual ICharacterCamera* Initialise(CAutoPtr<const ICharacter,int> piCharacter, float fIgnoreMe, bool bActuallyDead);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw(SCameraDrawData &rDrawData);
};

struct SHamsterObject_InCage<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera,ECageType_Cameras> {
	SHamsterObject_InCage<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera,ECageType_Cameras>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera>,hamster::SHamsterObject_InCage<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera,ECageType_Cameras> > : SHamsterObject_InCage<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera,ECageType_Cameras> {
};

struct CHamsterObject<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera,ECageType_Cameras> : iif_c<false,hamster::SHamsterObject_OnHeap<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera>,hamster::SHamsterObject_InCage<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera,ECageType_Cameras> > {
};

struct CFactory<CDeadPlayerCamera,EFactoryType_Camera_Character_Dead_Player,ECageType_Cameras> : CHamsterObject<CDeadPlayerCamera,hamster::EFactoryType,EFactoryType_Camera_Character_Dead_Player,ICharacterCamera,ECageType_Cameras> {
};

int wipe::deathwipe::static_instancecount = 0;
static float g_fCamColShiftUpDist = 0.7f;
static float g_fCamColShiftUpAmount = 0.4f;
static float g_fCamColAbsoluteClosest = 0.2f;
static float g_fCamColLength = 4.f;
bool CDeadPlayerCamera_bAllowStep = false;
float CDeadPlayerCamera_fSpeed = 1.f;
float CDeadPlayerCamera_fMotionBlur = 0.f;

__vtbl_ptr_type CDeadPlayerCamera virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeadPlayerCamera::~CDeadPlayerCamera,
		/* .__delta2 = */ 12680
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeadPlayerCamera::GetMatrix,
		/* .__delta2 = */ -17344
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeadPlayerCamera::Step,
		/* .__delta2 = */ -19168
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeadPlayerCamera::Draw,
		/* .__delta2 = */ -17304
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeadPlayerCamera::Initialise,
		/* .__delta2 = */ -19720
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type wipe::deathwipe virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::deathwipe::~deathwipe,
		/* .__delta2 = */ 11920
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::deathwipe::Step,
		/* .__delta2 = */ 12104
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::deathwipe::Draw,
		/* .__delta2 = */ 12600
	},
	/* [4] = */ {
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
CFactory<CDeadPlayerCamera,EFactoryType_Camera_Character_Dead_Player,ECageType_Cameras> factory_camera_character_dead_player;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

ICharacterCamera* CDeadPlayerCamera::Initialise(CAutoPtr<const ICharacter,int> piCharacter, float fIgnoreMe, bool bActuallyDead) {
	bool bDead;
	deathwipe *this;
	IWipe *this;
	IInterface *this;
}

void CDeadPlayerCamera::Step() {
	float s;
	MAv4 offsetFromPlayer;
	MAm4 someMat;
	MAv4 vecTarget;
	MAm4 matOld;
	float fDist;
	float fOriginalDist;
	PHobject *phIgnore;
	CAutoPtr<const IVehicle,int> piVehicle;
	float length;
	bool bCollide;
	float fFactor;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	CContainedNonHamsterObject<CCameraCollision> *this;
	MAreal dummy;
	MAm4 cameraToYAboveCharacter;
	uint128_t t1;
	uint128_t t2;
}

deathwipe* hamster::CManualPtrImpl::ptr<wipe::deathwipe>::type CWipeManager::AddWipe<wipe::deathwipe>(deathwipe &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	deathwipe &other;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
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

void wipe::deathwipe::~deathwipe(int __in_chrg) {
	IWipe *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool wipe::deathwipe::Step() {}

void wipe::deathwipe::Draw(WipeDrawHelper &helper) {
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
}

void CDeadPlayerCamera::~CDeadPlayerCamera(int __in_chrg) {
	ICharacterCamera *this;
	ICamera *this;
	IInterface *this;
}

MAm4 CDeadPlayerCamera::GetMatrix() {}

void CDeadPlayerCamera::Draw(SCameraDrawData &rDrawData) {}

creator_function_return_type hamster::CCagedObjectCreator<CDeadPlayerCamera, ICharacterCamera, 25>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_CDeadPlayerCamera.cppxEaaaa() {}
