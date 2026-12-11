// STATUS: NOT STARTED

#include "GameCamera.h"

struct crashwipe : IWipe {
	float m_scale;
	float m_alpha;
	float m_EffectTime;
	float m_Speed;
	
	crashwipe& operator=();
	crashwipe();
	crashwipe();
	/* vtable[1] */ virtual crashwipe(crashwipe*, int, void);
	/* vtable[2] */ virtual bool Step();
	/* vtable[3] */ virtual void Draw(WipeDrawHelper &helper);
};

struct ThrillCamDisabler {
	bool &m_bThrillCamOn;
	bool m_bDisableThrillCam;
	
	ThrillCamDisabler& operator=();
	ThrillCamDisabler();
	ThrillCamDisabler();
	void KeepThrillCamEnabled();
	ThrillCamDisabler(ThrillCamDisabler*, int, void);
};

bool wipeactive;
GameCamera *GameCamera::m_GameCameraInstance = NULL;
static bool faroutcheatreset = true;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type wipe::crashwipe virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::crashwipe::~crashwipe,
		/* .__delta2 = */ 18488
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::crashwipe::Step,
		/* .__delta2 = */ 18608
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::crashwipe::Draw,
		/* .__delta2 = */ 18920
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type wipe::fade_from_colour virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::~fade_from_colour,
		/* .__delta2 = */ -10360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Step,
		/* .__delta2 = */ -10312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Draw,
		/* .__delta2 = */ -10248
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
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

GameCamera* GameCamera::GameCamera() {
	MAm4 *this;
	creator_function_return_type p;
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> *this;
	unsigned int n;
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> &val;
	size_t size;
	size_t index;
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> &from;
	ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals> &from;
	size_t size;
	MAm4 *this;
}

void GameCamera::~GameCamera(int __in_chrg) {
	SHamsterDelete d;
	fixed_vector<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<ContiguousActionArray<EInputAction_Camera_Change,EInputAction_Camera_LookLeft,ESingletonType_InputManager_Visuals>,1,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
}

void GameCamera::SetOverrideCamera(CAutoPtr<ICamera,int> piCamera, int blendtime) {
	GameCamera *this;
	MAm4 skymatrix;
	MAm4 matrixToUse;
	float step_fraction;
	MAreal CurrentBlendTime;
	MAreal BlendTime;
}

void GameCamera::Reset(bool _resetblur) {
	SHamsterDelete d;
}

void GameCamera::UpdateMatrix() {
	CAutoPtr<ICamera,int> *this;
	MAm4 matrixToUse;
	float step_fraction;
	MAreal CurrentBlendTime;
	MAreal BlendTime;
}

void GameCamera::Draw(CAutoPtr<IViewport,int> piViewport) {
	float step_fraction;
	SCameraDrawData sCameraDrawData;
	float IGCSFovMultiplierToUse;
	MAm4 NewMatrix;
	CAutoPtr<ICamera,int> *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	MAm4 matrixToUse;
	MAreal CurrentBlendTime;
	MAreal BlendTime;
	GameCamera *this;
	bool safe;
	int r;
	int c;
	MAm4 *this;
	MAint i;
	static float fovadjust = 0.f;
	CAutoPtr<IVehicle,int> playersvehicle;
	MAm4 *this;
	MAreal dummy;
	GameCamera *this;
	MAreal fovAdjust;
	CAutoPtr<IVehicle,int> playersvehicle;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	float result;
	int128_t vec1;
	MAreal dummy;
	float tempval;
	GameCamera *this;
	GameCamera *this;
	float smoothedFovAdjust;
	GameCamera *this;
	MAm4 shakeTransformation;
}

void GameCamera::Step() {
	float fThrillPressure;
	bool switch_thrill_cam;
	ThrillCamDisabler disabler;
	bool bCamChange;
	EDriverEmbarkationState embarkationstate;
	MAreal dummy;
	MAreal dummy;
	bool &bThrillCamOn;
	float &__b;
	unsigned int n;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	GameCamera *this;
	SHamsterDelete d;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	SHamsterDelete d;
	CAutoPtr<const IGetPosition,int> piToTrack;
	creator_function_return_type p;
	MAm4 *this;
	SHamsterDelete d;
	SHamsterDelete d;
	float boundingRadius;
	creator_function_return_type p;
	MAreal result;
	MAreal result;
	SHamsterDelete d;
	uint128_t t1;
	uint128_t t2;
	ICamera *p;
	ICamera *p;
	CAutoPtr<CCharacter,int> character;
	CAutoPtr<IVehicle,int> vehicle;
	sQueryNitroState nitrosMsg;
	CAutoPtr<IVehicle,int> playersvehicle;
	sQueryNitroState nitrosMsg;
	sReturnJoinedVehicleWithoutCrashingCamera msg;
	float speed;
	float scale;
	SHamsterDelete d;
	uint128_t t1;
	uint128_t t2;
	SHamsterDelete d;
	sCustomCar *piMod;
	GameCamera *this;
	SHamsterDelete d;
	creator_function_return_type p;
	creator_function_return_type p;
	creator_function_return_type p;
	MAm4 matOffset;
	MAm4 rotationY180Matrix;
	creator_function_return_type p;
	MAreal result;
	MAreal s;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	GameCamera *this;
	MAreal dummy;
	MAreal x;
	CAutoPtr<IVehicle,int> piVehicle;
	GameCamera *this;
	SHamsterDelete d;
	EVehicleDoor edoor;
	MAm4 tm;
	MAv4 relplayerpos;
	SHamsterDelete d;
	GameCamera *this;
	SHamsterDelete d;
	creator_function_return_type p;
}

bool GameCamera::camera_too_far_from_spool_centre(MAv4ref pos) {
	MAv2 centre_v2;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
}

void GameCamera::ExplosionEffect(bool Flash, MAv4 *position, float violence, bool rumble, float duration) {
	float color;
	float shakeTime;
	float length;
	MAm4 *this;
	MAv4 *this;
	MAreal result;
	float whiteOutTime;
	MAm4 cameraRotation;
	MAm4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	float r;
	float g;
	float b;
	float duration;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void GameCamera::ExplosionNodeEffect(MAv4 *position, float violence, float duration, bool rumble) {
	float shakeTime;
	float finalViolence;
	float length;
	MAm4 *this;
	MAv4 *this;
	MAreal result;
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

fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_from_colour &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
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

crashwipe* hamster::CManualPtrImpl::ptr<wipe::crashwipe>::type CWipeManager::AddWipe<wipe::crashwipe>(crashwipe &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	crashwipe &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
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

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

void wipe::fade_from_colour::~fade_from_colour(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

bool wipe::fade_from_colour::Step() {}

void wipe::fade_from_colour::Draw(WipeDrawHelper &helper) {}

void wipe::crashwipe::~crashwipe(int __in_chrg) {
	IWipe *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool wipe::crashwipe::Step() {
	float scale;
	float scale;
}

void wipe::crashwipe::Draw(WipeDrawHelper &helper) {
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
}

GameCamera* GameCamera::CreateInstance() {}

void GameCamera::DestroyInstance() {}

GameCamera* GameCamera::GetInstance() {}

MAm4 GameCamera::GetCameraMatrix() {}

void GameCamera::SetCameraMatrix(MAm4 *_cammatrix, bool _snap) {}

CAutoPtr<ICamera,int> GameCamera::GetCamera() {
	CAutoPtr<ICamera,int> *this;
}

CAutoPtr<IMovingObject,int> GameCamera::GetInterest() {}

CAutoPtr<ICamera,int> GameCamera::GetOverrideCamera() {}

void GameCamera::EnsureSafeMatrix() {
	bool safe;
	int r;
	int c;
	MAm4 *this;
	MAint i;
}

void GameCamera::ResetLODHint() {}

void GameCamera::CrashEffect(bool Flash, float violence, float _scale, bool rumble) {
	float _scale;
}

void GameCamera::SetIGCSFovMultiplier(float value) {}

void void hamster::SHamsterDelete::operator()<ICamera>(ICamera *pPointer) {
	ECageType eCage;
	ICamera *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<IInputManager_detail>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IInputManager_detail *p;
	IInputManager_detail *pPointer;
	ECageType eCage;
	IInputManager_detail *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_GameCamera.cpppeaaaa() {}
