// STATUS: NOT STARTED

#include "OnFootStateMachine.h"

enum EDetails_InVehicle {
	EDetails_InVehicle_Teleport = -1,
	EDetails_InVehicle_Driving_FinishedGettingIn = 0,
	EDetails_InVehicle_Passenger_FinishedGettingIn = 1,
	EDetails_InVehicle_Driving_AbortedGettingOut = 2,
	EDetails_InVehicle_Passenger_AbortedGettingOut = 3
};

enum EDetails_OutOfVehicle {
	EDetails_OutOfVehicle_Teleport = -1,
	EDetails_OutOfVehicle_FinishedGettingOut = 0,
	EDetails_OutOfVehicle_AbortedGettingIn = 1
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb13027;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

static eVerticalAimType OneHandedSectorPriority[4] = {
	/* [0] = */ eVerticalAimType_StrafingQ1,
	/* [1] = */ eVerticalAimType_StrafingQ2,
	/* [2] = */ eVerticalAimType_StrafingQ4,
	/* [3] = */ eVerticalAimType_StrafingQ3
};

static eVerticalAimType TwoHandedSectorPriority[4] = {
	/* [0] = */ eVerticalAimType_StrafingQ4,
	/* [1] = */ eVerticalAimType_StrafingQ1,
	/* [2] = */ eVerticalAimType_StrafingQ2,
	/* [3] = */ eVerticalAimType_StrafingQ3
};

MAreal g_fVehicleIsStationarySpeedWeight = -3.40282347e+38f;
float g_fOnSideCarRotYDegrees = 0.1f;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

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
static CAutoPtr<CCharacter,int> g_MeleeAttackedCharacter;
static float g_VerticalBlends[2];
float g_AverageSlideVel;
float g_PrevHeight;
int g_SlideTimer;
int g_PlayerFallTimer;
int g_PlayerMeleedTimer;

static eAnimType DeathStartAnims[6] = {
	/* [0] = */ eAnimType_DieOneStart,
	/* [1] = */ eAnimType_DieTwoStart,
	/* [2] = */ eAnimType_DieThreeStart,
	/* [3] = */ eAnimType_DieFourStart,
	/* [4] = */ eAnimType_DieFiveStart,
	/* [5] = */ eAnimType_DieSixStart
};

static eAnimType DeathEndAnims[6] = {
	/* [0] = */ eAnimType_DieOneEnd,
	/* [1] = */ eAnimType_DieTwoEnd,
	/* [2] = */ eAnimType_DieThreeEnd,
	/* [3] = */ eAnimType_DieFourEnd,
	/* [4] = */ eAnimType_DieFiveEnd,
	/* [5] = */ eAnimType_DieSixEnd
};

static eAnimType ReloadAnimArray[15] = {
	/* [0] = */ eAnimType_ReloadRevolver,
	/* [1] = */ eAnimType_ReloadPistol,
	/* [2] = */ eAnimType_ReloadRevolver,
	/* [3] = */ eAnimType_ReloadUzi,
	/* [4] = */ eAnimType_ReloadRifle,
	/* [5] = */ eAnimType_ReloadShotgun,
	/* [6] = */ eAnimType_ReloadGrenadeLauncher,
	/* [7] = */ eAnimType_ReloadPistol,
	/* [8] = */ eAnimType_ReloadPistol,
	/* [9] = */ eAnimType_ReloadUzi,
	/* [10] = */ eAnimType_ReloadRifle,
	/* [11] = */ eAnimType_ReloadRifle,
	/* [12] = */ eAnimType_ReloadShotgun,
	/* [13] = */ eAnimType_ReloadGrenadeLauncher,
	/* [14] = */ eAnimType_ReloadMinigun
};

static eAnimType ShootAnimArray[15] = {
	/* [0] = */ eAnimType_ShootSingleShot,
	/* [1] = */ eAnimType_ShootSingleShot,
	/* [2] = */ eAnimType_ShootSingleShot,
	/* [3] = */ eAnimType_ShootRapid,
	/* [4] = */ eAnimType_ShootRapid,
	/* [5] = */ eAnimType_ShootSingleShot,
	/* [6] = */ eAnimType_ShootSingleShot,
	/* [7] = */ eAnimType_ShootSingleShot,
	/* [8] = */ eAnimType_ShootSingleShot,
	/* [9] = */ eAnimType_ShootRapid,
	/* [10] = */ eAnimType_ShootRapid,
	/* [11] = */ eAnimType_ShootRapid,
	/* [12] = */ eAnimType_ShootSingleShot,
	/* [13] = */ eAnimType_ShootSingleShot,
	/* [14] = */ eAnimType_ShootRapid
};

static eAnimType StrafeUpOverlayAnimArray[8] = {
	/* [0] = */ eAnimType_AimOneStartUpOverlay,
	/* [1] = */ eAnimType_AimOneEndUpOverlay,
	/* [2] = */ eAnimType_AimTwoStartUpOverlay,
	/* [3] = */ eAnimType_AimTwoEndUpOverlay,
	/* [4] = */ eAnimType_AimThreeStartUpOverlay,
	/* [5] = */ eAnimType_AimThreeEndUpOverlay,
	/* [6] = */ eAnimType_AimFourStartUpOverlay,
	/* [7] = */ eAnimType_AimFourEndUpOverlay
};

static eAnimType StrafeDownOverlayAnimArray[8] = {
	/* [0] = */ eAnimType_AimOneStartDownOverlay,
	/* [1] = */ eAnimType_AimOneEndDownOverlay,
	/* [2] = */ eAnimType_AimTwoStartDownOverlay,
	/* [3] = */ eAnimType_AimTwoEndDownOverlay,
	/* [4] = */ eAnimType_AimThreeStartDownOverlay,
	/* [5] = */ eAnimType_AimThreeEndDownOverlay,
	/* [6] = */ eAnimType_AimFourStartDownOverlay,
	/* [7] = */ eAnimType_AimFourEndDownOverlay
};

static eAnimType IdleAnims[9] = {
	/* [0] = */ eAnimType_Idle1Overlay,
	/* [1] = */ eAnimType_Idle2Overlay,
	/* [2] = */ eAnimType_Idle3Overlay,
	/* [3] = */ eAnimType_Idle4Overlay,
	/* [4] = */ eAnimType_Idle5Overlay,
	/* [5] = */ eAnimType_Idle6Overlay,
	/* [6] = */ eAnimType_Idle7Overlay,
	/* [7] = */ eAnimType_Idle8Overlay,
	/* [8] = */ eAnimType_Idle9Overlay
};

static eAnimType HitAnims[3] = {
	/* [0] = */ eAnimType_HitCentre,
	/* [1] = */ eAnimType_HitLeft,
	/* [2] = */ eAnimType_HitRight
};

static eAnimType AudioAnimsThen[6] = {
	/* [0] = */ eAnimType_AudioIdleOverlay1,
	/* [1] = */ eAnimType_AudioIdleOverlay6,
	/* [2] = */ eAnimType_AudioIdleOverlay2,
	/* [3] = */ eAnimType_AudioIdleOverlay3,
	/* [4] = */ eAnimType_AudioIdleOverlay4,
	/* [5] = */ eAnimType_AudioIdleOverlay5
};

static eAnimType AudioAnimsNow[6] = {
	/* [0] = */ eAnimType_AudioIdleOverlay1,
	/* [1] = */ eAnimType_AudioIdleOverlay2,
	/* [2] = */ eAnimType_AudioIdleOverlay6,
	/* [3] = */ eAnimType_AudioIdleOverlay3,
	/* [4] = */ eAnimType_AudioIdleOverlay4,
	/* [5] = */ eAnimType_AudioIdleOverlay5
};

static eAnimType HitByCarAnims[2] = {
	/* [0] = */ eAnimType_HitByCarStart1,
	/* [1] = */ eAnimType_HitByCarStart2
};

static eAnimType ScaredAnims[3] = {
	/* [0] = */ eAnimType_DashScaredOverlay1,
	/* [1] = */ eAnimType_DashScaredOverlay2,
	/* [2] = */ eAnimType_DashScaredOverlay3
};

static int g_ModeFlagTable[44] = {
	/* [0] = */ 0,
	/* [1] = */ 192,
	/* [2] = */ 21,
	/* [3] = */ 21,
	/* [4] = */ 21,
	/* [5] = */ 224,
	/* [6] = */ 128,
	/* [7] = */ 0,
	/* [8] = */ 0,
	/* [9] = */ 160,
	/* [10] = */ 0,
	/* [11] = */ 0,
	/* [12] = */ 128,
	/* [13] = */ 29,
	/* [14] = */ 0,
	/* [15] = */ 0,
	/* [16] = */ 0,
	/* [17] = */ 31,
	/* [18] = */ 29,
	/* [19] = */ 29,
	/* [20] = */ 28,
	/* [21] = */ 29,
	/* [22] = */ 29,
	/* [23] = */ 29,
	/* [24] = */ 29,
	/* [25] = */ 29,
	/* [26] = */ 16,
	/* [27] = */ 21,
	/* [28] = */ 20,
	/* [29] = */ 30,
	/* [30] = */ 31,
	/* [31] = */ 31,
	/* [32] = */ 18,
	/* [33] = */ 22,
	/* [34] = */ 23,
	/* [35] = */ 23,
	/* [36] = */ 18,
	/* [37] = */ 18,
	/* [38] = */ 18,
	/* [39] = */ 30,
	/* [40] = */ 22,
	/* [41] = */ 22,
	/* [42] = */ 4,
	/* [43] = */ 2
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

void OnFootStateMachine::Initialise(CCharacter *character, CharacterData *data) {
	float speed;
	MAreal result;
}

void OnFootStateMachine::InitialiseToBackOfTruck() {
	MAv4 offset;
	uint128_t t1;
	uint128_t t2;
	long int dummy;
}

float OnFootStateMachine::GetAnimSpeed(eAnimType anim) {
	HAnimClip clip;
	MAv4 vel;
	MAreal dummy;
	MAreal result;
}

void OnFootStateMachine::Step(CCharacter *character, CharacterData *data) {
	MAreal result;
}

void OnFootStateMachine::ExitedVehicle(MAm4 *pExitM) {}

void OnFootStateMachine::ExitVehicleDetach(bool bKeepAnimationTypes, EDetails_OutOfVehicle exitDetails) {
	eCharPositionType positionType;
	Type driveType;
	MAm4 *this;
}

void OnFootStateMachine::ExitVehicleDetach(CharacterData *m_data, CCharacter *m_character, EDetails_OutOfVehicle exitDetails) {
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	uint128_t t1;
	uint128_t t2;
}

void OnFootStateMachine::ExitVehicleDone(CharacterData *m_data, CCharacter *m_character, EDetails_OutOfVehicle exitDetails) {
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	uint128_t t1;
	uint128_t t2;
}

void OnFootStateMachine::ExitAnimationDetach(CharacterData *m_data, CCharacter *m_character) {
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	uint128_t t1;
	uint128_t t2;
}

bool OnFootStateMachine::EnterExitVehicleAbort(MAv4 abortVelocity, bool bState) {
	bool bAbortDone;
	EDriverEmbarkationState enterExitState;
	MAreal result;
}

bool OnFootStateMachine::IsEnterExitVehicleStationary(CAutoPtr<IVehicle,int> piVehicle) {
	MAreal vehicleSpeedSq;
	MAreal fWeight;
	MAreal fUpperBoundSpeed;
}

bool OnFootStateMachine::IsEnterVehiclePositionAvailable(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door) {
	MAreal doorPosition;
	ePartSubType doorPart;
	float bIgnoreDoor;
	MAv4 enterPosition;
}

void OnFootStateMachine::EnterExitCloseDoor(CAutoPtr<IVehicle,int> piVehicle, ePartSubType doorPart) {
	int32 doorPartID;
	eState doorDamageState;
	bool dummy;
	sDoorAnimationState doorAnimState;
	MAreal doorAngle;
	sOpenCarDoorInstruction openDoorToFull;
	MAreal fCloseDuration;
	ePartSubType ipid;
	MAreal istart;
	sOpenCarDoorInstruction closeOnBail;
	ePartSubType ipid;
	MAreal itime;
	sOpenCarDoorInstruction closeSlowly0;
	sOpenCarDoorInstruction closeSlowly1;
	sOpenCarDoorInstruction closeSlowly2;
	sOpenCarDoorInstruction closeSlowly3;
	ePartSubType ipid;
	ePartSubType ipid;
	ePartSubType ipid;
	ePartSubType ipid;
}

void OnFootStateMachine::SetupGetInBike(MAv4 &v4AnimationOffset, bool bIsUpsideDownBike) {
	int anims;
	MAreal bikeSinLeanAng;
	MAreal x;
	float result;
	int128_t vec1;
	MAv4 *this;
}

void OnFootStateMachine::SetupGetInUprightBike(MAv4 &v4AnimationOffset, eAnimType animType) {
	MAm4 startM;
	MAm4 endM;
	MAm4 vehicleInvM;
	MAv4 seatedOffset;
	MAv4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void OnFootStateMachine::SetupGetInCar() {
	int anims;
}

void OnFootStateMachine::SetupGetInUprightCar(MAv4 &v4AnimationOffset, EVehicleDoor door, eAnimType animType, eAnimType followAnimType) {
	MAm4 startM;
	MAm4 endM;
	MAm4 vehicleInvM;
	MAv4 seatedOffset;
	MAv4 *this;
	MAv4 *this;
}

void OnFootStateMachine::CloseDoor(CAutoPtr<IVehicle,int> piVehicle, ePartSubType doorPart, bool bHintClosed) {
	MAreal doorAngle;
	bool dummy;
	int32 doorPartID;
	bool bCloseDoor;
	eState doorDamageState;
	sOpenCarDoorInstruction close;
	ePartSubType ipid;
	MAreal istart;
}

void OnFootStateMachine::OpenDoor(CAutoPtr<IVehicle,int> piVehicle, ePartSubType doorPart, bool bHintClosed) {
	int32 doorPartID;
	bool dummy;
	MAreal doorAngle;
	MAreal fDuration;
	sOpenCarDoorInstruction flingOpen;
	ePartSubType ipid;
	MAreal itime;
	MAreal istart;
	sOpenCarDoorInstruction holdOpen;
	ePartSubType ipid;
	sPanelFlagInstruction<eMsgPanelNoLoose> msg;
	ePartSubType iid;
}

void OnFootStateMachine::HandleVehicleEvents(uint32 events) {
	bool bIgnoreDoor;
}

void OnFootStateMachine::HandleBikeCloseDoorEvent() {
	MAreal duration;
	MAreal speed;
	MAreal time;
	MAreal duration;
	MAreal speed;
}

void OnFootStateMachine::HandleBikeOpenDoorEvent() {
	MAreal duration;
	MAreal speed;
	MAreal duration;
	MAreal speed;
	MAreal duration;
	MAreal speed;
}

void OnFootStateMachine::HandleEvents() {
	uint32 events;
}

bool OnFootStateMachine::CancelVehicleEntranceOrExit() {}

void OnFootStateMachine::KickOutPreviousDriver(bool bDoorOpen) {}

void OnFootStateMachine::OpenDoor(EVehicleDoor door) {
	ePartSubType doorPart;
	float doorPosition;
	MAreal doorAngle;
	sOpenCarDoorInstruction flingOpen;
	ePartSubType ipid;
	MAreal istart;
	sOpenCarDoorInstruction holdOpen;
	ePartSubType ipid;
}

void OnFootStateMachine::EnterVehicleImmediate() {
	MAv4 offset;
	EDetails_InVehicle inVehicleDetails;
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	sSimpleInstruction<eMsgDriverEnterVehicle> msg;
}

void OnFootStateMachine::StepFullBodyMode() {}

void OnFootStateMachine::StepAdditiveAnim() {
	float r;
	int i;
}

float OnFootStateMachine::PlayOverlayAnim(eAnimType anim, bool terminal, bool useBlendInTime) {
	float duration;
	float blendInTime;
	uint32 hash;
	HAnimClip clip;
	HAnimClip clip;
}

void OnFootStateMachine::SetVelocityFromAnim(bool bWorld, bool bForward) {
	MAreal dummy;
	MAreal dummy;
}

void OnFootStateMachine::SetRotationFromAnim() {
	MAm3 r;
	float angle;
	float time;
	MAm3 result;
}

void OnFootStateMachine::SetVelocityFromAnimWithOffset(MAv4ref v4Offset, bool bWorld, bool bForward) {
	MAreal fDuration;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
}

float OnFootStateMachine::PlayAdditiveAnim(eAnimType anim) {
	float duration;
	uint32 hash;
	HAnimClip clip;
}

float OnFootStateMachine::PlayTurnAdditiveAnim(eAnimType anim) {
	float duration;
	uint32 hash;
	HAnimClip clip;
}

void OnFootStateMachine::SetIdleMode(bool bReset) {
	float r;
	OnFootStateMachine *this;
	uint32 hash;
	MAreal fBlendInTime;
	OnFootStateMachine *this;
	uint32 hash;
	MAreal fBlendInTime;
	OnFootStateMachine *this;
}

void OnFootStateMachine::IdleMode() {
	bool bodySnatchersCheatEnabled;
	static PARTICLE_EFFECT_HANDLE bodySnatchersParticleEffect;
	OnFootStateMachine *this;
	float r;
	ECharacterType oldCharacterType;
	MAv4 characterVelocity;
	fade_from_colour *this;
	IWipe *this;
	IInterface *this;
	uint128_t t1;
	uint128_t t2;
}

void OnFootStateMachine::ForceUpright() {
	MAm4 *this;
	MAv4 flatZ;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	uint128_t t1;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
}

bool OnFootStateMachine::CheckForMovement() {
	float speed;
	MAreal result;
	MAreal s;
	MAreal dummy;
}

void OnFootStateMachine::SetDeadMode() {
	uint32 specificDeathHash;
	HAnimClip clip;
	OnFootStateMachine *this;
	HAnimClip clip;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::DeadStartMode() {
	uint32 specificDeathHash;
	HAnimClip clip;
	OnFootStateMachine *this;
	HAnimClip clip;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::DeadFinnishedMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	MAreal result;
	MAm4 *this;
	MAm4 *this;
}

void OnFootStateMachine::SetCrouchMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CrouchMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CrouchBreathingMode() {
	float speed;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	MAm4 *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAv4 flatZ;
	MAreal s;
	MAreal dummy;
	MAreal result;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CrouchWalkMode() {
	float speed;
	MAm4 *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	MAreal s;
	MAreal dummy;
}

void OnFootStateMachine::CrouchTurnMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::FaceTarget() {
	MAv4 flatZ;
	MAm4 *this;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
}

void OnFootStateMachine::SetStrafeStandMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::StrafeStandMode() {
	MAreal result;
	OnFootStateMachine *this;
	uint32 hash;
}

void OnFootStateMachine::StrafeMode() {
	MAreal result;
}

void OnFootStateMachine::SetPitchToTarget() {
	MAv4 tpos;
	MAv4 delta;
	MAv4 *this;
	MAv4 &rhs;
	MAv4 *this;
	MAreal result;
	MAm4 worldToLocal;
	float pitch;
	MAreal dummy;
	MAm4 &rhs;
	MAreal x;
	MAreal y;
}

void OnFootStateMachine::DoStrafe() {
	MAm4 worldToLocal;
	MAv4 localWalkVelocity;
	float angle;
	eVerticalAimType newSector;
	float blend;
	bool useBlat;
	float speed;
	MAm4 &rhs;
	eVerticalAimType *sectors;
	int i;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
}

eVerticalAimType OnFootStateMachine::TrySector(eVerticalAimType sector, float angle, float &blend) {}

void OnFootStateMachine::PlaySectorAnims(int sector) {
	float time;
	uint32 additionalAnimHash;
	HAnimClip additionalClip;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
}

void OnFootStateMachine::SetEnterVehicleMode() {
	Type wouldBeAnimDriveType;
	MAv4 worldPosition;
	MAv4 deltaPos;
	MAreal distUp;
	MAreal fGiveUpHeight;
	bool bIsUpsideDownBike;
	MAv4 v4AnimationOffset;
	bool bPullingOut;
	OnFootStateMachine *this;
	MAm4 *this;
	MAv4 *this;
	MAreal x;
	MAv4 vBikeUp;
	float result;
	int128_t vec1;
	MAreal result;
	OnFootStateMachine *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 bikeMatchM;
	MAm4 *this;
	uint128_t t1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 carMatchM;
	uint128_t t1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::EnterVehicleMode() {
	MAreal fEventTime;
	CAutoPtr<ICharacter,int> piDriver;
	bool bCloseDoor;
	bool bShuffle;
	bool bNoWeapon;
	CAutoPtr<IVehicle,int> enteringMissionTruck;
	MAv4 offset;
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	sSimpleInstruction<eMsgDriverEnterVehicle> msg;
	EEnterExitVehicleReason enterExitReason;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	MAm4 vehicleMat;
	MAm4 worldToVehicleLocal;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	MAv4 v4AnimationOffset;
	MAv4 *this;
	EVehicleDoor door;
	eAnimType &__x;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
}

void OnFootStateMachine::EnterWalkMode() {
	bool abort;
	MAv4 worldPosition;
	MAv4 deltaPos;
	MAreal distUp;
	MAreal fGiveUpHeight;
	float distsq;
	float speed;
	float desiredSpeed;
	MAm4 *this;
	MAv4 *this;
	MAreal x;
	MAv4 vBikeUp;
	float result;
	int128_t vec1;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAv4 normDestVec;
	MAreal s;
	MAreal dummy;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
}

void OnFootStateMachine::ForceMatrixUpright() {
	MAv4 flatZ;
	MAm4 *this;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
}

void OnFootStateMachine::SetupForWalk(float startSpeed) {
	uint32 runHash;
	uint32 dashHash;
	uint32 crouchHash;
	HAnimClip runClip;
	HAnimClip dashClip;
	HAnimClip crouchClip;
	OnFootStateMachine *this;
	uint32 hash;
}

void OnFootStateMachine::WalkMode() {
	float desiredSpeed;
	OnFootStateMachine *this;
	MAreal result;
	OnFootStateMachine *this;
	float time;
	OnFootStateMachine *this;
	MAreal result;
	MAreal dummy;
}

void OnFootStateMachine::StepLeanIntoTurn() {
	MAv4 normalisedDestinationVector;
	float speed;
	float dot;
	float turnAngle;
	float amountOfLean;
	MAv4 cross;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAreal cosine;
	MAreal cosine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	MAm4 *this;
	MAreal x;
	MAreal x;
	MAreal x;
}

bool OnFootStateMachine::TurnTowardsVector(MAv4ref normalisedDestinationVector, float turnRate) {
	MAm4 *this;
	MAreal result;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 posrot;
	MAm4 *this;
	MAm4 negrot;
	MAm4 *this;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
}

void OnFootStateMachine::SetDrawWeaponMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetHolsterWeaponMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CheckShootWeapon() {
	MAv4 basePosition;
	MAv4 direction;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	float fInaccuracy;
	float fMovement;
}

bool OnFootStateMachine::CheckToDoMeleeAttack() {
	ECharacterRoles characterRole;
	MAv4 deltaPos;
	IPlayer *piPlayer;
	CAutoPtr<ICharacter,int> player;
	MAm4 *this;
	MAreal result;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	CAutoPtr<ICharacter,int> *other;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> &rPointer;
}

bool OnFootStateMachine::CheckMeleeRequested(bool doMeleeMessage) {
	ECharacterRoles characterRole;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &vp_iCharacters;
	CAutoPtr<ICharacter,int> *other;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> &rPointer;
	CCharacter *rhs;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
}

void OnFootStateMachine::ConvertWalkSpeedToBlendsCoefsAndSetVel(float crouchBlend) {
	float desiredSpeed;
	MAreal result;
	float blend;
	float blend;
	float blend;
	float blend;
	int i;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
}

void OnFootStateMachine::SetExitVehicleMode() {
	bool bIsOnBike;
	bool bDetach;
	MAv4 v4AnimationOffset;
	MAm4 m4Matrix;
	eAnimType getoutSetupAnimType;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 worldToCharacter;
	MAm4 characterToWorld;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
	MAreal fBlendInTime;
	OnFootStateMachine *this;
}

void OnFootStateMachine::ExitVehicleMode() {
	PHobject *vehiclePhysObj;
	CAutoPtr<IVehicle,int> *this;
	MAm4 *this;
	MAv4 v4AnimationOffset;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	EEnterExitVehicleReason copyOfReason;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
}

bool OnFootStateMachine::SetupGetOutCar(MAm4 &m, eAnimType &setupAnimType) {
	bool detach;
}

void OnFootStateMachine::SetupGetOutUprightCar() {
	int anims;
	bool bIgnoreDoor;
	float doorPosition;
	ePartSubType doorPart;
}

void OnFootStateMachine::SetupAnimatedGetOutUprightCar(MAv4 &v4AnimationOffset, MAv4ref endPos, EVehicleDoor door, eAnimType animType, eAnimType offsetAnimType, bool bFollow) {
	MAm4 startM;
	MAm4 endM;
	MAv4 vUp;
	MAm4 vehicleInvM;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 followAnimationOffset;
	MAv4 seatedOffset;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
}

void OnFootStateMachine::SetupAnimatedGetOutShuffle(MAv4 &v4AnimationOffset, MAv4ref endPos, EVehicleDoor startDoor, EVehicleDoor endDoor, eAnimType shuffleAnimType, bool bShuffleIsRightToLeft) {
	MAv4 startSeat;
	MAv4 endSeat;
	MAv4 shuffleOffset;
	bool bReverse;
	MAv4 *this;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
}

void OnFootStateMachine::SetupGetOutOnSideCar() {
	eCharPositionType positionTypeByRequestedDoor;
	MAm4 m4AttachOrientation;
	MAm4 m4DefaultOrientation;
	MAreal fRot;
	MAreal x;
}

eAnimType OnFootStateMachine::SetupGetOutInvertedCar(MAm4 &m) {
	eCharPositionType positionTypeByRequestedDoor;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void OnFootStateMachine::SetupGetOutBike() {
	int anims;
	bool bLeftSide;
}

void OnFootStateMachine::SetBikeCrashedMode() {
	MAreal fClipTime;
	float r;
	MAv4 velocity;
	MAreal result;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
	MAv4 *this;
	MAreal dummy;
	OnFootStateMachine *this;
}

void OnFootStateMachine::BikeCrashWaitLandMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	MAm4 *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetBikeDieMode() {
	MAv4 velocity;
	OnFootStateMachine *this;
	uint32 hash;
	MAreal dummy;
	MAreal dummy;
	OnFootStateMachine *this;
}

void OnFootStateMachine::BikeDieMode() {
	MAreal characterHeight;
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	MAm4 *this;
	MAreal result;
	MAm4 *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetBikeHijackMode() {
	MAv4 velocity;
	OnFootStateMachine *this;
	uint32 hash;
	MAm4 *this;
	MAreal dummy;
	Id hijackId;
	HAnimClip hijackClip;
	MAm4 m4Root;
	MAreal dummy;
	MAreal dummy;
	OnFootStateMachine *this;
}

void OnFootStateMachine::BikeHijackMode() {
	MAreal characterHeight;
	MAm4 *this;
	MAm4 *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::BikeHijackWaitLandMode() {
	MAreal result;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

bool OnFootStateMachine::IsBailFrozen(int &bailtimer) {
	MAreal duration;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
}

void OnFootStateMachine::SetBailMode() {
	float speed;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::BailMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetBailFallMode() {
	eCharPositionType positionType;
	Type driveType;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	OnFootStateMachine *this;
}

void OnFootStateMachine::BailFallMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetBailVerticalMode(MAv4ref vel, bool bBounce) {
	MAv4 animVel;
	MAreal fMaxNormalVelocity;
	MAreal dummy;
	MAreal result;
	MAreal fMinNormalVelocity;
	MAreal fNormalVelocity;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal s;
	MAreal dummy;
	eCharPositionType positionType;
	Type driveType;
}

void OnFootStateMachine::BailWaitLandMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	MAreal result;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 v4Vel;
	MAv4 v4VelDir;
	MAreal fUp;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	OnFootStateMachine *this;
	MAm4 *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::BailWaitTumbleMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	MAreal result;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal dummy;
	MAm4 *this;
	MAreal result;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	MAm4 *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	MAm4 *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::HasBeenNormalised(MAv4 displacement) {
	MAv4 pos;
	PHLineCollisionParameters params;
	PHLineCollisionResult lineResult;
	MAm4 *this;
	MAv4 *this;
	MAm4 *this;
}

bool OnFootStateMachine::HitBySomething(MAv4ref relativeVel, MAv4 *relativePos, PHobject *car, bool explosion) {
	MAv4 displacement;
	float displacementLength;
	float speed;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAv4 relVel;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv3 impulse;
	MAint ud;
	float mass;
	MAv3 where;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv3 *this;
	CAutoPtr<IVehicle,int> piVehicle;
	MAm4 mat;
	MAv4 imp;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAv4 relativeCharacterVel;
	CAutoPtr<IVehicle,int> piVehicle;
	float mass;
	MAint ud;
	IPlayer *piPlayer;
	CAutoPtr<IVehicle,int> pv;
	MAv4 characterImpulse;
	MAreal result;
	MAv4 impulse;
	MAv3 where;
	MAv3 imp;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAv3 impulse;
	MAv3 where;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv3 *this;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	PHbaseObj *list[1];
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	ECharacterRoles role;
	float speed;
	float damage;
	MAint ud;
	CAutoPtr<IVehicle,int> piVehicle;
	MAint ud;
	CAutoPtr<IVehicle,int> piVehicle;
}

void OnFootStateMachine::ApplyFrictionAndGravityToVel(float scaleFriction) {
	float speed;
	MAreal result;
	float friction;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
}

void OnFootStateMachine::SetGroundInfo(GroundInfo &ground_info) {
	bool landHigh;
	bool realGroundFound;
	uint128_t t1;
	uint128_t t2;
	MAreal fCosSlope;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	float amount;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	MAreal result;
	MAm4 *this;
	MAreal dummy;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAm4 m4TurnMatrix;
}

void OnFootStateMachine::PushPlayerOffLedge() {
	float totalHeight;
	int numberOfHeights;
	bool steep;
	int left;
	int right;
	int front;
	int rear;
	float normaliseAmount;
	MAv3 pos;
	PHWorlCollisionResult collisions;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAv3 *this;
	MAm4 *this;
}

int OnFootStateMachine::CastMiniRay(float &totalHeight, bool &steep, float xOffset, float zOffset) {
	MAv4 pos;
	PHLineCollisionParameters params;
	PHLineCollisionResult lineResult;
	MAm4 *this;
	MAv4 *this;
}

bool OnFootStateMachine::ReallyWantToFall(GroundInfo &ground_info) {
	int collided;
	MAv3 pos;
	PHWorlCollisionResult collisions;
	MAm4 *this;
	MAv3 *this;
}

bool OnFootStateMachine::OkayToSnapToGround(GroundInfo &ground_info) {
	MAv3 pos;
	PHWorlCollisionResult collisions;
	MAv3 *this;
}

void OnFootStateMachine::PlayerFallingCheckGround(GroundInfo &ground_info) {
	float amount;
	MAm4 *this;
}

bool OnFootStateMachine::PlayerDontWalkOffEdgeOfWorld(GroundInfo &ground_info) {
	STerrainInformation *terrainInformationPtr;
	MAm4 *this;
	float length;
	float pos;
	MAm4 *this;
}

bool OnFootStateMachine::IsBigSlope(MAv4ref floorNormal) {
	MAv4 flatNormal;
	float len;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAm4 *this;
	MAreal dummy;
}

void OnFootStateMachine::SetVerticalFallMode(bool landHigh, bool novelocity) {
	MAreal dummy;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::VerticalFallWaitLandMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::VerticalFallGetUpMode() {
	OnFootStateMachine *this;
	float r;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetSlideMode() {
	MAm4 *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SlideMode() {
	float speed;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;
	MAm4 *this;
	MAm4 *this;
	float moveDown;
	float speed;
	MAm4 *this;
	MAreal result;
	MAreal s;
	MAreal s;
	MAreal dummy;
	float speed;
	MAreal result;
}

void OnFootStateMachine::SetHitByCarMode(MAv4ref relativeVel, MAv4 *relativePos, PHobject *car) {
	MAm4 carMat;
	MAm4 invCarMat;
	MAv4 offset;
	MAv4 charInCarLocal;
	float rot;
	MAv4 v;
	MAm4 m4TurnMatrix;
	float r;
	OnFootStateMachine *this;
	MAm4 *this;
	MAv4 *this;
	MAreal dummy;
	OnFootStateMachine *this;
	eAnimType anim;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::HitByCarMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::HitByCar2Mode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::HitByCarGetUpMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
}

bool OnFootStateMachine::IsOnFloor() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetMeleeMode() {
	MAv4 flatZ;
	MAm4 *this;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	OnFootStateMachine *this;
	uint32 hash;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

bool OnFootStateMachine::NeedToStepCharacter() {
	OnFootStateMachine *this;
}

CAutoPtr<IVehicle,int> OnFootStateMachine::StandingOnVehicle() {
	MAint ud;
	CAutoPtr<const IVehicle,int> aciv;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
}

bool OnFootStateMachine::CharacterShouldReceiveMelee(CCharacter *other) {
	MAm4 *this;
	MAreal result;
	MAreal result;
}

void OnFootStateMachine::SetReceiveMeleeMode() {
	MAv4 flatZ;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	OnFootStateMachine *this;
}

void OnFootStateMachine::ReceiveMeleeStayDownMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetGetOutWayMode() {
	float r;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::GetOutWayMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	OnFootStateMachine *this;
	float r;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetArrestedMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetExitMissionTruckMode() {
	CAutoPtr<const IVehicle,int> aciv;
	MAm4 mat;
	IGetMatrix *p;
	IGetMatrix *p;
	IVehicle *result;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	long int dummy;
	OnFootStateMachine *this;
	MAv4 pos;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void OnFootStateMachine::ExitMissionTruckMode() {
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

void OnFootStateMachine::ExitMissionTruck2Mode() {
	MAm4 worldToLocal;
	uint128_t t1;
	uint128_t t2;
	long int dummy;
}

void OnFootStateMachine::SetDryOffMode() {
	MAm4 mat;
	OnFootStateMachine *this;
	uint32 hash;
	OnFootStateMachine *this;
}

bool OnFootStateMachine::CheckForOverlayDrawReloadHolster(eOnFootOverlayMode returnMode, bool longReloadBlendOut) {
	float duration;
	float duration;
	OnFootStateMachine *this;
	eCrouchState c;
	float duration;
}

void OnFootStateMachine::CrouchHoldOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CrouchAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CrouchWalkAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::WalkHoldOverlayMode() {
	bool playingScaredAnim;
	bool killScaredAnim;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	int i;
	float r;
}

void OnFootStateMachine::WalkAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::PlayWalkAimAnims() {
	uint32 runOverlayHash;
	uint32 dashOverlayHash;
	uint32 crouchOverlayHash;
	HAnimClip runOverlayClip;
	HAnimClip dashOverlayClip;
	HAnimClip crouchOverlayClip;
}

void OnFootStateMachine::StationaryVerticalAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::PlayStationaryVerticalAimAnimsAndBlend(bool useBlendInTime) {
	float blend;
}

void OnFootStateMachine::SetStrafeVerticalAimOverlayMode() {
	OnFootStateMachine *this;
}

void OnFootStateMachine::StrafeVerticalAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::PlayStrafeVerticalAimAnimsAndBlend(bool useBlendInTime) {
	float blend;
	bool useBlat;
	HAnimClip additionalClip;
	HAnimClip additionalClip;
}

void OnFootStateMachine::ReloadShotGunOverlayMode() {
	OnFootStateMachine *this;
	float duration;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetIdleAnimationOverlayMode() {
	int sample;
	eAnimType anim;
	uint16 idleFlags;
	int animNumber;
	float r;
	OnFootStateMachine *this;
}

void OnFootStateMachine::IdleAnimationOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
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

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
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

OnFootStateMachine* OnFootStateMachine::OnFootStateMachine() {}

void OnFootStateMachine::~OnFootStateMachine(int __in_chrg) {}

void OnFootStateMachine::StepAutoOverlaySlotBlendToOne() {
	float currentBlend;
}

void OnFootStateMachine::Release() {}

eAnimType& OnFootStateMachine::GetFullBodyAnimType() {}

void OnFootStateMachine::ReadyToExitVehicle() {}

bool OnFootStateMachine::IsVehicleEntranceOrExit() {}

eOnFootFullBodyMode OnFootStateMachine::GetFullBodyMode() {}

void OnFootStateMachine::StepOverlayMode() {}

void OnFootStateMachine::SetMode(eOnFootFullBodyMode m) {}

void OnFootStateMachine::SetOverlayMode(eOnFootOverlayMode m) {}

void OnFootStateMachine::SetOverlayReturnMode(eOnFootOverlayMode m) {}

void OnFootStateMachine::ApplyRotationFromAnim() {
	MAm4 m4TurnMatrix;
}

void OnFootStateMachine::PlayFullBodyClip(HAnimClip clip, eAnimType anim) {}

void OnFootStateMachine::PlayFullBodyAnim(eAnimType anim, bool bUseBlendTime) {
	MAreal fBlendInTime;
	uint32 hash;
}

void OnFootStateMachine::ForceIdleMode() {}

void OnFootStateMachine::DeadEndMode() {}

void OnFootStateMachine::SetStayDeadMode() {
	OnFootStateMachine *this;
}

void OnFootStateMachine::CrouchStandMode() {}

bool OnFootStateMachine::IsCrouching() {}

void OnFootStateMachine::SetStrafeMode(bool sync) {
	float time;
	OnFootStateMachine *this;
}

bool OnFootStateMachine::IsStrafing() {}

void OnFootStateMachine::SetWalkMode(float startSpeed, bool sync) {
	float time;
	float r;
	OnFootStateMachine *this;
}

MAv4 OnFootStateMachine::GetDesiredWalkVelocity() {}

void OnFootStateMachine::DrawWeaponMode() {}

void OnFootStateMachine::HolsterWeaponMode() {}

void OnFootStateMachine::CheckAimWeapon() {}

void OnFootStateMachine::SetRememberToShootIfRequired() {}

void OnFootStateMachine::CheckRemeberToShootWeapon() {}

bool OnFootStateMachine::IsShooting() {}

bool OnFootStateMachine::IsReloading() {}

bool OnFootStateMachine::IsWeaponRequested() {}

eCrouchState OnFootStateMachine::GetCrouchState() {
	eCrouchState c;
}

float OnFootStateMachine::GetWalkSpeed() {}

float OnFootStateMachine::GetRunSpeed() {}

float OnFootStateMachine::GetDashSpeed() {}

float OnFootStateMachine::GetStrafeSpeed() {}

EVehicleDoor OnFootStateMachine::GetRequestedVehicleDoor() {}

void OnFootStateMachine::BailWaitGetUpMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
}

float OnFootStateMachine::GetGroundHeight() {}

static float GetHitByDamage(ECharacterRoles role, float speed, float scal) {
	float damage;
}

bool OnFootStateMachine::IsSliding() {}

bool OnFootStateMachine::IsBallistic() {}

bool OnFootStateMachine::IsRecovering() {}

bool OnFootStateMachine::IsBailing() {}

bool OnFootStateMachine::IsTumbling() {}

bool OnFootStateMachine::IsFalling() {}

bool OnFootStateMachine::IsHitByCar() {}

bool OnFootStateMachine::IsFlying() {}

bool OnFootStateMachine::IsHolstering() {}

void OnFootStateMachine::MeleeMode() {}

bool OnFootStateMachine::IsMeleeing() {}

bool OnFootStateMachine::IsMeleed() {}

void OnFootStateMachine::ReceiveMeleeMode() {
	OnFootStateMachine *this;
	MAm4 m4TurnMatrix;
	OnFootStateMachine *this;
}

void OnFootStateMachine::ReceiveMeleeGetUpMode() {}

bool OnFootStateMachine::IsLyingDown() {}

bool OnFootStateMachine::CanMelee() {}

void OnFootStateMachine::ArrestedMode() {}

void OnFootStateMachine::PlayMissionAnimationMode() {}

void OnFootStateMachine::ExitMissionTruckWalkMode() {}

bool OnFootStateMachine::IsExitingMissionVehicle() {}

void OnFootStateMachine::DryOffMode() {}

void OnFootStateMachine::SetIdleOverlayMode() {
	OnFootStateMachine *this;
}

void OnFootStateMachine::IdleOverlayMode() {}

bool OnFootStateMachine::StepOverlayIsBusy() {}

void OnFootStateMachine::SetCrouchHoldOverlayMode() {
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetCrouchAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetCrouchWalkAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetWalkHoldOverlayMode() {
	OnFootStateMachine *this;
}

void OnFootStateMachine::KillScaredAnims() {
	bool playingScaredAnim;
	int i;
}

void OnFootStateMachine::SetWalkAimOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetStationaryVerticalAimOverlayMode() {
	OnFootStateMachine *this;
}

void OnFootStateMachine::SetReloadShotGunOverlayMode(eOnFootOverlayMode returnMode) {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	eOnFootOverlayMode m;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CockShotGunOverlayMode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	eOnFootOverlayMode m;
}

void OnFootStateMachine::SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode returnMode) {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CockShotGunAfterShootOverlayMode() {
	float duration;
	OnFootStateMachine *this;
	OnFootStateMachine *this;
}

void OnFootStateMachine::CockShotGunAfterShootOverlay2Mode() {
	OnFootStateMachine *this;
	OnFootStateMachine *this;
	eOnFootOverlayMode m;
}

void OnFootStateMachine::SetDeadOverlayMode() {
	OnFootStateMachine *this;
}

void OnFootStateMachine::DeadOverlayMode() {}

MAm3& MAm3::operator+=(MAm3 &rhs) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_OnFootStateMachine.cppiLaaaa() {}
