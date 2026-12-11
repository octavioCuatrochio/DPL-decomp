// STATUS: NOT STARTED

#include "OnBikeStateMachine.h"

enum OnBikeAnimationSlots {
	OnBikeAnimationSlots_FullBody = 0,
	OnBikeAnimationSlots_Arms = 1,
	OnBikeAnimationSlots_Legs = 2,
	OnBikeAnimationSlots_Additive = 3,
	OnBikeAnimationSlots_Max = 4
};

struct sSimpleInstruction<eMsgDriverKilled> : sVehicleMessage {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;

static eAnimType SteerSegmentAnimArray[6][2] = {
	/* [0] = */ {
		/* [0] = */ eAnimType_LeanForwardSteerFast,
		/* [1] = */ eAnimType_LeanForwardSteerRight
	},
	/* [1] = */ {
		/* [0] = */ eAnimType_LeanForwardSteerRight,
		/* [1] = */ eAnimType_LeanBackwardSteerRight
	},
	/* [2] = */ {
		/* [0] = */ eAnimType_LeanBackwardSteerRight,
		/* [1] = */ eAnimType_LeanBackwardSteerFast
	},
	/* [3] = */ {
		/* [0] = */ eAnimType_LeanBackwardSteerFast,
		/* [1] = */ eAnimType_LeanBackwardSteerLeft
	},
	/* [4] = */ {
		/* [0] = */ eAnimType_LeanBackwardSteerLeft,
		/* [1] = */ eAnimType_LeanForwardSteerLeft
	},
	/* [5] = */ {
		/* [0] = */ eAnimType_LeanForwardSteerLeft,
		/* [1] = */ eAnimType_LeanForwardSteerFast
	}
};

static float ChopperVertAimCompensateArray[6][4] = {
	/* [0] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.174532935f,
		/* [2] = */ -0.174532935f,
		/* [3] = */ 0.f
	},
	/* [1] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.174532935f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.f
	},
	/* [2] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.174532935f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.87266469f
	},
	/* [3] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.174532935f,
		/* [2] = */ 0.87266469f,
		/* [3] = */ 0.f
	},
	/* [4] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.174532935f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.f
	},
	/* [5] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.174532935f,
		/* [2] = */ 0.f,
		/* [3] = */ -0.174532935f
	}
};

static float SportsVertAimCompensateArray[6][4] = {
	/* [0] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.122173056f,
		/* [2] = */ -0.34906587f,
		/* [3] = */ 0.f
	},
	/* [1] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.122173056f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.f
	},
	/* [2] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.122173056f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.174532935f
	},
	/* [3] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.122173056f,
		/* [2] = */ 0.174532935f,
		/* [3] = */ 0.f
	},
	/* [4] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.122173056f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.f
	},
	/* [5] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.122173056f,
		/* [2] = */ 0.f,
		/* [3] = */ -0.34906587f
	}
};

static float MotocrossVertAimCompensateArray[6][4] = {
	/* [0] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.f,
		/* [2] = */ -0.610865295f,
		/* [3] = */ 0.f
	},
	/* [1] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.f
	},
	/* [2] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.261799395f
	},
	/* [3] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.f,
		/* [2] = */ 0.261799395f,
		/* [3] = */ 0.f
	},
	/* [4] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.f,
		/* [2] = */ 0.f,
		/* [3] = */ 0.f
	},
	/* [5] = */ {
		/* [0] = */ 0.f,
		/* [1] = */ 0.f,
		/* [2] = */ 0.f,
		/* [3] = */ -0.610865295f
	}
};

static eAnimType ShootAnimArray[15] = {
	/* [0] = */ eAnimType_ShootRightRecoil,
	/* [1] = */ eAnimType_ShootRightRecoil,
	/* [2] = */ eAnimType_ShootRightRecoil,
	/* [3] = */ eAnimType_ShootRightRecoilRapid,
	/* [4] = */ eAnimType_ShootRightRecoilRapid,
	/* [5] = */ eAnimType_ShootRightRecoil,
	/* [6] = */ eAnimType_ShootRightRecoil,
	/* [7] = */ eAnimType_ShootRightRecoil,
	/* [8] = */ eAnimType_ShootRightRecoil,
	/* [9] = */ eAnimType_ShootRightRecoilRapid,
	/* [10] = */ eAnimType_ShootRightRecoilRapid,
	/* [11] = */ eAnimType_ShootRightRecoilRapid,
	/* [12] = */ eAnimType_ShootRightRecoil,
	/* [13] = */ eAnimType_ShootRightRecoil,
	/* [14] = */ eAnimType_ShootRightRecoilRapid
};

static eAnimType ShuntAnimArray[2] = {
	/* [0] = */ eAnimType_Shunt,
	/* [1] = */ eAnimType_ShuntRear
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void OnBikeStateMachine::Initialise(CCharacter *character, CharacterData *data) {
	int i;
}

void OnBikeStateMachine::Step(CCharacter *character, CharacterData *data) {
	EEnterExitVehicleReason r;
}

void OnBikeStateMachine::ExitVehicleImmediate(EVehicleDoor exitDoor, eCharacterOrientation exitOrientation, MAm4 *pExitM) {
	CAutoPtr<IVehicle,int> v;
	SVehicleManipulationPacket packet;
	sSimpleInstruction<eMsgDriverExitVehicle> msg;
	uint128_t t1;
	uint128_t t2;
	int i;
}

static bool ExitVehicleCheck(CAutoPtr<ICharacter,int> piCharacter, CAutoPtr<const IVehicle,int> piVehicle, EVehicleDoor door, MAv4ref vUp, MAv4ref vExitEnd, MAv4 *pvExitUp) {
	MAv4 exitEndPosition;
	MAv4 exitStartPosition;
	MAv3 exitTargetPosition;
	MAm4 vehicleM;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	PHWorlCollisionResult cylinderResult;
	MAv3 cylinderCentre;
	MAv3 *this;
	PHobject *vehiclePhysObj;
	float result;
	int128_t vec1;
}

EVehicleDoor OnBikeStateMachine::ExitVehicleGetDoor(MAv4 &vExitUp) {
	MAv4 vExitTarget;
	MAv4 vExitSeat;
	MAm4 vehicleM;
	MAm4 vehicleUprightM;
	eAnimType exitAnimType;
	EVehicleDoor exitDoor;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void OnBikeStateMachine::ExitVehicle() {
	EVehicleDoor exitDoor;
	MAv4 vExitUp;
	EDetails_GettingOut gettingOutDetails;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 vExitPosition;
	MAv4 v4ExitTeleportPosition;
	MAm4 exitM;
	MAm4 *this;
	MAreal result;
	uint128_t t1;
	SVehicleManipulationPacket packet;
	sSimpleInstruction<eMsgDriverExitVehicle> msg;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	EDetails_GettingOut e;
	int i;
}

void OnBikeStateMachine::EnteredVehicle(bool bNoWeapon) {
	MAm4 vmat;
}

void OnBikeStateMachine::HandleEvents() {
	uint32 events;
}

void OnBikeStateMachine::PlayBindPoseAnimation() {
	static eAnimType bindPose = eAnimType_Bind;
	static uint32 bindHash = 0;
}

float OnBikeStateMachine::PlayOverlayAnim(eAnimType anim, OnBikeAnimationSlots slot, bool terminal, float blendInTime) {
	float duration;
	uint32 hash;
	HAnimClip clip;
	HAnimClip clip;
}

void OnBikeStateMachine::PlayFullBodyAnim(eAnimType anim, float blendInTime) {
	uint32 hash;
}

void OnBikeStateMachine::FootDownMode() {
	OnBikeStateMachine *this;
	float blendInTime;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::ReverseMode() {
	eBikeMovementState bikeState;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	float blendInTime;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::RideMode() {
	eBikeMovementState bikeState;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
}

bool OnBikeStateMachine::IsShunted() {
	MAv4 accel;
	MAreal dummy;
	MAv4 *this;
	MAv4 &rhs;
	MAv4 *this;
	MAreal result;
	MAm4 worldToLocal;
	MAm4 &rhs;
}

void OnBikeStateMachine::DoFastSteer(bool useBlendIn, bool useBlat) {
	sBikeRiderData riderData;
	float forwardsInputFromBike;
	float forwardFactor;
	float backwardFactor;
	float forwardBackwardFactor;
	float speed;
	float fastFactor;
	float fullLeanSpeed;
	float leftFactor;
	float rightFactor;
	eSteerSegment segment;
	float hairBlend;
	MAreal leftRightLeanAngle;
	MAm4 m;
	float leftRightInputFromBike;
	float fDamp;
	float fDeltaLimit;
	float delta;
	MAreal sine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	MAreal x;
	float leftRightInputFromBike;
	HAnimClip clip;
	int i;
	HAnimClip clip;
	OnBikeStateMachine *this;
	float rawInputFromBike;
	float time;
}

void OnBikeStateMachine::CheckShootWeapon() {
	MAv4 basePosition;
	MAv4 direction;
	MAreal result;
	MAreal dummy;
}

void OnBikeStateMachine::HoldOverlayMode() {
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::SetAimOverlayMode() {
	uint32 aimMedHash;
	uint32 aimLowHash;
	HAnimClip aimMedClip;
	HAnimClip aimLowClip;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::AimOverlayMode() {
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::DoAim(bool useBlat) {
	MAv4 toTarget;
	MAm4 worldToLocal;
	MAv4 toTargetWorld;
	float angleLeft;
	float leftRightBlend;
	float angleUp;
	float upDownBlend;
	float *compArray[4];
	float blends[3];
	MAm4 &rhs;
	MAv4 *this;
	MAreal sine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	MAreal sine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	int i;
}

void OnBikeStateMachine::SetHandleBarPosition(OnBikeAnimationSlots slot) {
	sBikeRiderData riderData;
	OnBikeStateMachine *this;
	float rawInputFromBike;
	float time;
	OnBikeStateMachine *this;
	float rawInputFromBike;
	float time;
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

OnBikeStateMachine* OnBikeStateMachine::OnBikeStateMachine() {}

void OnBikeStateMachine::~OnBikeStateMachine(int __in_chrg) {}

void OnBikeStateMachine::Release() {
	int i;
}

float OnBikeStateMachine::HandleBarTimeFromRawInput(float rawInputFromBike) {
	float time;
}

void OnBikeStateMachine::StepFullBodyMode() {}

void OnBikeStateMachine::StepOverlayMode() {}

void OnBikeStateMachine::SetMode(OnBikeFullBodyMode m) {}

void OnBikeStateMachine::SetOverlayMode(OnBikeOverlayMode m) {}

bool OnBikeStateMachine::IsCrouching() {}

bool OnBikeStateMachine::IsStrafing() {}

bool OnBikeStateMachine::IsShooting() {}

bool OnBikeStateMachine::NeedToStepCharacter() {}

void OnBikeStateMachine::SetStoppedMode(bool longBlendIn, bool superLongBlendIn) {
	float blendInTime;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::StoppedMode() {
	eBikeMovementState bikeState;
}

void OnBikeStateMachine::SetFootUpMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::FootUpMode() {}

void OnBikeStateMachine::SetFootDownMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::SetReverseMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::SetRideMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::SetShuntMode(int anim) {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::ShuntMode() {
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::SetDeathMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::DeathMode() {
	sSimpleInstruction<eMsgDriverKilled> msg;
}

void OnBikeStateMachine::SetIdleOverlayMode() {}

void OnBikeStateMachine::IdleOverlayMode() {}

void OnBikeStateMachine::SetDrawOverlayMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::DrawOverlayMode() {}

void OnBikeStateMachine::SetHoldOverlayMode() {
	OnBikeStateMachine *this;
}

bool OnBikeStateMachine::IsAiming() {}

void OnBikeStateMachine::SetReverseOverlayMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::ReverseOverlayMode() {
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::SetHolsterOverlayMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::HolsterOverlayMode() {
	OnBikeStateMachine *this;
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::SetReloadOverlayMode() {
	OnBikeStateMachine *this;
}

void OnBikeStateMachine::ReloadOverlayMode() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_OnBikeStateMachine.cppCxaaaa() {}
