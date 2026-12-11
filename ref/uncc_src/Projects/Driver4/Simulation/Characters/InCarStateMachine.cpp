// STATUS: NOT STARTED

#include "InCarStateMachine.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum eWindowState {
	eNormal = 0,
	eFrosted = 1,
	eSmashed = 2
};

// warning: multiple differing types with the same name (size not equal)
struct sParams {
	ePartSubType panel;
	eWindowState state;
};

struct sSmashWindowMessage : sVehicleMessage {
	sParams data;
};

static bool s_fVehicleEntryCheckUseExpensiveCylinderCollision = true;
static eAnimType s_eInitialFullBodyAnim = eAnimType_Undef;
static eAnimType s_eInitialOverlayAnim = eAnimType_Undef;
static MAreal s_fDriveMaxWheelAngle = 0.52359885f;
MAreal g_fMaxAimTime = 1.25f;
MAreal g_fMaxDrawTime;
MAreal g_fMaxDoorTime = 3.f;
MAreal g_fMinAimPitchAngle = -0.610865295f;
MAreal g_fMaxAimPitchAngle = 0.610865295f;
static MAreal s_fMinAimHeadingAngle = -2.0943954f;
static MAreal s_fMaxAimHeadingAngle = 0.52359885f;
MAreal g_fZeroAimHeadTime = 0.8f;
MAint InCarStateMachine::s_fullSlot = 0;
MAint InCarStateMachine::s_overlaySlot = 1;
MAint InCarStateMachine::s_additiveSlot = 2;
MAint InCarStateMachine::s_breatheAdditiveSlot = 3;
MAint InCarStateMachine::s_nAdditiveSlots = 2;
MAuint InCarStateMachine::s_nAdditiveModes = 2;
MAint InCarStateMachine::s_nAdditiveAnims = 1;
MAreal g_fInCarExitAngle = -3.40282347e+38f;
MAreal g_fInCarExitVehicleCollisionRadiusEpsilon = 0.2f;
MAreal g_fInCarStateMachineMaxExitAngularVelocityDegrees = -3.40282347e+38f;
MAreal g_fInCarStateMachineShuntG = 1.f;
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
static float s_fPosMinAimHeadingAngle[7];
static float s_fPosMaxAimHeadingAngle[7];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void InCarStateMachine::Initialise(CCharacter *character, CharacterData *data) {
	MAv2 result;
	MAv2 result;
	InCarStateMachine *this;
	InCarStateMachine *this;
	bool bBaseInitialise;
	MAv4 v4vel;
	MAm4 *this;
	MAm4 m4InvM;
	Id baseId;
	HAnimClip baseClip;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	eMode &__x;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::Step(CCharacter *character, CharacterData *data, MAreal dt) {
	MAv4 v4Vel;
	MAm4 m4InvM;
	MAreal s;
	MAreal dummy;
	eMode &__x;
	eMode &__x;
	eMode &__x;
	eMode &__x;
	eMode &__x;
}

void InCarStateMachine::StepWeapon() {}

void InCarStateMachine::StepAdditiveModes() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::Release() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::SetIdleMode(bool bReset) {
	InCarStateMachine *this;
}

void InCarStateMachine::IdleMode() {
	IHandling *p;
	IQueryHandling *from;
	MAreal fAnimSpeed;
	InCarStateMachine *this;
	InCarStateMachine *this;
	MAreal fShuntAnimSpeed;
}

void InCarStateMachine::DriveMode() {
	MAreal Pct;
	MAreal oldPct;
	MAreal fAnimSpeed;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::SetMissionMode() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::CancelDrawWeapon() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::DrawWeapon() {
	InCarStateMachine *this;
	tVSCTEntry *pVSCT;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::DrawWeaponMode() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

bool InCarStateMachine::IsWeaponDrawn(bool bWait) {
	bool bWeaponDrawn;
	eMode &__x;
	eMode &__x;
}

void InCarStateMachine::HolsterWeapon() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::HolsterWeaponMode() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

bool InCarStateMachine::CanTargetWeapon() {}

void InCarStateMachine::SwapWeapon() {
	eAnimType eChangeWeapon;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::ReloadWeapon() {
	CWeapon *rhs;
	CWeapon *from;
	CWeapon *p;
	IWeapon *from;
	InCarStateMachine *this;
	InCarStateMachine *this;
	CWeapon *rhs;
	CWeapon *from;
	CWeapon *p;
	IWeapon *from;
}

void InCarStateMachine::ReloadWeaponMode() {
	InCarStateMachine *this;
	CWeapon *p;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

bool InCarStateMachine::IsReloadRequested() {
	CWeapon *p;
	CWeapon *p;
	CWeapon *p;
}

void InCarStateMachine::Die() {
	eAnimType eDieAnimType;
	Id deathId;
	HAnimClip deathClip;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	eMode &__x;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::DeathMode() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::HandleEvents() {
	uint32 events;
}

void InCarStateMachine::SmashWindow(bool bDoor) {
	ePartSubType doorPart;
	eCharPositionType ePosition;
	ePartSubType doorPanel;
	sSmashWindowMessage msg;
}

void InCarStateMachine::LockDoor() {
	eCharPositionType ePosition;
	ePartSubType doorPanel;
	int32 doorPartID;
	eState doorDamageState;
	sPanelFlagInstruction<eMsgPanelNoLoose> msg;
	sPanelFlagInstruction<eMsgPanelNoDetach> msgDetach;
	bool bIgnore;
	MAreal doorAngle;
	sPanelFlagInstruction<eMsgPanelNoDetach> msgDetach;
	sOpenCarDoorInstruction closeSwinging;
	MAreal istart;
	sPanelFlagInstruction<eMsgPanelNoLoose> msg;
	sPanelFlagInstruction<eMsgPanelNoDetach> msgDetach;
}

void InCarStateMachine::UnlockDoor() {
	eCharPositionType ePosition;
	ePartSubType doorPanel;
	sPanelFlagInstruction<eMsgPanelNoLoose> msg;
	sPanelFlagInstruction<eMsgPanelNoDetach> msgDetach;
}

void InCarStateMachine::CloseAllDoors(bool bIgnoreSeatDoor, bool bIgnoreDoorState) {
	EVehicleDoor doorSeat;
	EVehicleDoor doorDriving;
	int32 doorIndex;
	EVehicleDoor door;
	CAutoPtr<ICharacter,int> pEnterExitCharacter;
	int32 doorPartID;
	ePartSubType doorPanel;
	eState doorDamageState;
	bool bIgnore;
	sDoorAnimationState doorAnimationState;
	MAreal doorAngle;
	MAreal fCloseDuration;
	sOpenCarDoorInstruction closeDoor;
	MAreal itime;
	MAreal istart;
}

bool InCarStateMachine::CloseDoor(EVehicleDoor door) {
	CCharacter *p;
}

void InCarStateMachine::SetCloseDoorMode(bool bEnforce) {
	int32 doorPartID;
	bool dummy;
	eState doorDamageState;
	MAreal closeTime;
	sOpenCarDoorInstruction closeOpen;
	InCarStateMachine *this;
	ePartSubType ipid;
	MAreal itime;
	MAreal istart;
	MAreal closeTime;
	sOpenCarDoorInstruction closeOpen;
	ePartSubType ipid;
	MAreal itime;
	InCarStateMachine *this;
}

void InCarStateMachine::CloseDoorMode() {
	bool dummy;
	MAreal angleDuration;
	MAreal closeTime;
	sOpenCarDoorInstruction closeOpen;
	ePartSubType ipid;
	MAreal itime;
	MAreal istart;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::EnteredVehicle(bool bCloseDoor, bool bNoWeapon) {
	eCharPositionType ePosition;
	ePartSubType doorPanel;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::ExitVehicleImmediate(EVehicleDoor exitDoor, eCharacterOrientation exitOrientation, MAm4 *pExitM) {
	CAutoPtr<IVehicle,int> v;
	SVehicleManipulationPacket packet;
	sSimpleInstruction<eMsgDriverExitVehicle> msg;
	uint128_t t1;
	uint128_t t2;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

static bool ExitVehicleCheck(CAutoPtr<const IVehicle,int> piVehicle, CAutoPtr<CCharacter,int> pCharacter, EVehicleDoor door, MAv4ref vUp, MAv4ref vExitEnd, MAv4 *pvExitUp, MAv4 *pvExitHeading, MAv4 *pvExitEnd, eCharacterOrientation *pOrientType, MAv4 *pvVehicleUp) {
	MAv4 exitEndPosition;
	MAv4 exitStartPosition;
	MAv4 exitDirection;
	MAm4 vehicleM;
	MAv3 v3VehicleSize;
	MAm4 vehicleTerrainM;
	MAv4 vehicleTerrainUp;
	MAv4 v4AnimationStartWorldPosition;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	MAreal fUpCos;
	MAreal fVehicleBound;
	MAm4 vehicleInvM;
	eCharacterOrientation &__x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	int128_t vec1;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal result;
	bool bNoDoor;
	int32 doorPartID;
	eCharPositionType ePosition;
	ePartSubType doorPanel;
	MAm4 vehicleRelM;
	uint128_t t1;
	uint128_t t2;
	MAm4 vehicleOffsetM;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	float result;
	int128_t vec1;
	MAreal result;
	float result;
	int128_t vec1;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAreal result;
	int128_t vec1;
	MAv4 exitEndInVehicle;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAv4 exitTopInVehicle;
	MAv4 exitBottomInVehicle;
	MAv4 exitUpInVehicle;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	MAreal dummy;
	float result;
	int128_t vec1;
	MAv4 *this;
	float result;
	int128_t vec1;
	MAv4 *this;
	float result;
	int128_t vec1;
	PHCylinderCollisionParams cylinderParams;
	PHCylinderCollisionResult cylinderResult;
	PHWorlCollisionResult cylinderCollisionResult[4];
	PHobject *vehiclePhysObj;
	PHWorlCollisionResult *pCheckResult;
	PHWorlCollisionResult *pResult;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	MAv3 cylinderPosition;
	PHWorlCollisionResult cylinderResult;
	MAv3 *this;
	PHobject *vehiclePhysObj;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	MAv4 exitObjectPosition;
	PHobject *vehiclePhysObj;
	MAreal dummy;
	MAreal fExitExpectedObjectEpsilon;
	MAv4 exitEndToObjectPosition;
	MAv4 *this;
	MAreal result;
	MAreal x;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAv4 endPosition;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAv4 endPosition;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAv4 endPosition;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAv3 cylinderPosition;
	PHWorlCollisionResult cylinderResult;
	MAv3 *this;
	PHobject *vehiclePhysObj;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	MAv4 vehicleStartPosition;
	MAv4 vehicleEndPosition;
	MAreal dummy;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv4 *this;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	bool bOutOfVehicle;
	MAm4 vehicleInvM;
	MAv4 v4Result;
	MAreal dummy;
	MAv4 *this;
	MAreal x;
	MAreal x;
	MAreal x;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAv4 *this;
	MAv4 *this;
	uint128_t t1;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	MAreal result;
	MAv4 seatedPosition;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	MAreal fVehicleUpBound;
	MAreal x;
	MAreal y;
}

EVehicleDoor InCarStateMachine::ExitVehicleGetDoor(MAv4 &vExitUp, MAv4 &vExitHeading, MAv4 &vExitEnd, eCharacterOrientation &orientType, MAv4 &vVehicleUp) {
	MAv4 vExitTarget;
	MAv4 vExitSeat;
	EVehicleDoor exitDoor;
	ePartSubType exitDoorPart;
	eAnimType exitAnimType;
	bool bDoorBlocked;
	uint128_t t1;
	uint128_t t2;
	IVehicle *p;
	IVehicle *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
	uint128_t t1;
	uint128_t t2;
	IVehicle *p;
	IVehicle *from;
	CCharacter *pToCopy;
	CCharacter *from;
	CCharacter *p;
	CCharacter *from;
	uint128_t t1;
	uint128_t t2;
}

bool InCarStateMachine::SeatVacant(EVehicleDoor door) {
	bool bVacant;
	CAutoPtr<ICharacter,int> pPassengers[6];
	CAutoPtr<ICharacter,int> *pPassengerPtr;
	CAutoPtr<ICharacter,int> *this;
}

bool InCarStateMachine::ExitVehicleDoorGetUpRelative(CAutoPtr<const IVehicle,int> piVehicle, EVehicleDoor door, MAv4 &vVehicleUp) {
	MAv4 vUp;
	MAv4 exitEndPosition;
	MAm4 vehicleM;
	MAreal fVehicleBound;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm3 staticM;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAv3 dummy;
	MAreal result;
}

bool InCarStateMachine::ExitVehicleDoorGetFloor(CAutoPtr<const IVehicle,int> piVehicle, EVehicleDoor door, MAv4ref vUp, MAv4ref vVehicleUp, MAreal fExitRelativeHeading, MAv4 *pvExitUp, MAv4 *pvExitHeading, MAv4 *pvExitEnd) {
	MAv4 exitEndPosition;
	MAv4 exitStartPosition;
	MAv4 exitDirection;
	MAreal exitLength;
	MAm4 exitM;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	MAm4 vehicleM;
	MAv3 v3VehicleSize;
	MAreal fVehicleBound;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal x;
	MAv4 *this;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal dummy;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	bool bOutOfVehicle;
	MAv4 v4WResult;
	MAm4 vehicleInvM;
	MAv4 v4Result;
	MAreal dummy;
	MAv4 *this;
	MAreal x;
	MAreal x;
	MAreal x;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAv4 *this;
	MAv4 *this;
}

static bool ExitVehicleIsLowSlungVehicle(CAutoPtr<IVehicle,int> piVehicle) {
	static char *s_lowSlungVehicleNames[1] = {
		/* [0] = */ 0x440d90
	};
	static MAint s_nLowSlungVehicleNames = 1;
	char vehicleName[32];
	MAint nIsLowSlung;
	MAint i;
}

static bool ExitVehicleNoWheels(CAutoPtr<IVehicle,int> piVehicle, bool bShotWheels, bool bDetachedWheels) {
	CAutoPtr<const IVehicleSpecification,int> piVehicleSpecification;
	uint16 wheel;
	uint i;
	eWheelIndex i;
}

void InCarStateMachine::ExitVehicle() {
	CAutoPtr<IVehicle,int> v;
	EVehicleDoor exitDoor;
	MAv4 vExitUp;
	MAv4 vExitFacing;
	MAv4 vExitHeading;
	MAv4 vExitPosition;
	eCharacterOrientation eExitOrientation;
	MAv4 vExitVehicleUp;
	bool bExitImmediate;
	bool bExitSmash;
	MAm4 exitM;
	EDetails_GettingOut gettingOutDetails;
	uint128_t t1;
	uint128_t t2;
	MAv4 v4Velocity;
	bool bNoExit;
	MAreal bailSpeedSq;
	MAreal result;
	MAreal bailSpeedSq;
	MAreal result;
	MAv4 v4ExitTeleportPosition;
	MAreal bailSpeedSq;
	MAreal result;
	MAreal fHeadingOffset;
	uint128_t t1;
	uint128_t t2;
	float result;
	int128_t vec1;
	MAreal idleSpeedSq;
	MAreal result;
	PHobject *PHvehicleObj;
	MAv3 v3AngularVelocity;
	MAreal fAngularVelocityMax;
	MAreal result;
	MAv3 dummy;
	MAreal result;
	MAq qExit;
	uint128_t t1;
	uint128_t t2;
	MAq *this;
	long int dummy;
	MAreal result;
	MAm3 exitM3;
	MAm3 result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	SVehicleManipulationPacket packet;
	sSimpleInstruction<eMsgDriverExitVehicle> msg;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 vehicleInvM;
	MAq qExit;
	uint128_t t1;
	uint128_t t2;
	MAq *this;
	long int dummy;
	MAreal result;
	MAm3 exitM3;
	MAm3 result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	EDetails_GettingOut e;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::OverlayIdleMode() {}

void InCarStateMachine::BreatheMode() {
	Id breatheId;
	HAnimClip breatheClip;
}

void InCarStateMachine::OverlayShuntMode() {
	MAreal fDoIdle;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

bool InCarStateMachine::IsCrashAcceleration(MAreal &fCrash, CAutoPtr<const IQueryHandling,int> piQH, bool bAiming) {
	MAreal fAccelSq;
	MAreal fShuntG;
	MAreal fDot;
	MAreal fHeadingDot;
	MAreal fAccel;
	MAreal fPrevLen;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal result;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	int128_t vec1;
}

void InCarStateMachine::ShootWeapon() {
	MAv4 basePosition;
	MAv4 direction;
	MAreal result;
	MAreal dummy;
	InCarStateMachine *this;
	InCarStateMachine *this;
	eAnimType eRecoilAnim;
	MAreal fDuration;
	InCarStateMachine *this;
	InCarStateMachine *this;
	eMode &__x;
	eMode &__x;
	eMode &__x;
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

MAreal InCarStateMachine::GetClipTimeFromDirection(MAm4 &m, MAv4ref dir) {
	MAreal fTime;
	MAm4 m4WorldToCharacter;
	MAv4 vCharDir;
	MAm4 &rhs;
	MAreal result;
	MAreal fHeading;
}

MAreal InCarStateMachine::GetClipTimeFromTarget(MAm4 &m, MAv4ref target, MAv4ref off) {
	MAreal fTime;
	MAm4 m4WorldToCharacter;
	MAv4 vLineOfSight;
	MAm4 &rhs;
	MAm4 *this;
	MAreal result;
	MAreal fHeading;
	MAv2 vDir;
	MAreal x;
	MAreal x;
	MAv2 result;
	MAv2 result;
	MAreal x;
	MAreal x;
	MAv2 result;
	MAv2 result;
	MAv2 result;
}

MAreal InCarStateMachine::GetClipBlendFromDirection(MAm4 &m, MAv4ref dir) {
	MAreal fPitch;
	MAm4 m4WorldToCharacter;
	MAreal result;
	MAv4 vDir;
	MAreal x;
	MAreal fResult;
	MAreal fResult;
}

MAreal InCarStateMachine::GetClipBlendFromTarget(MAm4 &m, MAv4ref target, MAv4ref off) {
	MAreal fPitch;
	MAm4 m4WorldToCharacter;
	MAreal result;
	MAv4 vDir;
	MAreal x;
	MAreal fResult;
	MAreal fResult;
}

void InCarStateMachine::AimWeapon() {
	Id low;
	Id high;
	HAnimClip lowClip;
	HAnimClip highClip;
	InCarStateMachine *this;
	MAreal fPitch;
	MAreal fTime;
	InCarStateMachine *this;
	MAreal &fTime;
	float fBlend[2];
	MAreal fAlpha;
	InCarStateMachine *this;
}

void InCarStateMachine::AimWeaponMode() {
	MAreal fPitch;
	MAreal fTime;
	InCarStateMachine *this;
	MAreal &fBlend;
	MAreal &fTime;
	float fBlend[2];
	MAreal fAlpha;
}

void InCarStateMachine::PlayBindPoseAnim() {
	static eAnimType bindPose = eAnimType_Bind;
	uint32 bindHash;
}

void InCarStateMachine::PlayFullBodyAnim(eAnimType anim, bool bReset) {
	Id id;
	InCarStateMachine *this;
	eAnimType animType;
	eCharPositionType positionType;
	eWeaponAnimType weaponAnimType;
	eCharAnimType characterAnimationType;
}

void InCarStateMachine::PlayFullBodyAnimAtAlpha(eAnimType anim, MAreal alpha, MAreal blendDuration) {
	Id id;
	InCarStateMachine *this;
	eAnimType animType;
	eCharPositionType positionType;
	eWeaponAnimType weaponAnimType;
	eCharAnimType characterAnimationType;
	HAnimClip clip;
	HAnimClip newClip;
	HAnimClip newClip;
}

void InCarStateMachine::PlayOverlayAnim(eAnimType anim, bool bTerminal, MAreal fBlendOut, MAreal fSpeed, MAreal fStart) {
	Id id;
	InCarStateMachine *this;
	eAnimType animType;
	eCharPositionType positionType;
	eWeaponAnimType weaponAnimType;
	eCharAnimType characterAnimationType;
}

void InCarStateMachine::PlayOverlayAnimAtAlpha(eAnimType anim, MAreal alpha) {
	Id id;
	InCarStateMachine *this;
	eAnimType animType;
	eCharPositionType positionType;
	eWeaponAnimType weaponAnimType;
	eCharAnimType characterAnimationType;
	HAnimClip clip;
	HAnimClip newClip;
	HAnimClip newClip;
}

MAreal InCarStateMachine::ResetOverlayAnim() {
	MAreal duration;
	HAnimClip clip;
}

MAreal InCarStateMachine::PlayAdditiveAnim(eAnimType anim, bool bTerminal, MAint additiveSlot, MAreal fSpeed, MAreal fStart) {
	MAreal duration;
	Id id;
	InCarStateMachine *this;
	eAnimType animType;
	eCharPositionType positionType;
	eWeaponAnimType weaponAnimType;
	eCharAnimType characterAnimationType;
	HAnimClip clip;
}

MAreal InCarStateMachine::PlayBreatheAdditiveAnim(eAnimType anim, bool bTerminal, MAint additiveSlot, MAreal fSpeed, MAreal fStart) {
	MAreal duration;
	Id id;
	InCarStateMachine *this;
	eAnimType animType;
	eCharPositionType positionType;
	eWeaponAnimType weaponAnimType;
	eCharAnimType characterAnimationType;
	HAnimClip clip;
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

bool MAm4::rotationIsOrthonormal(MAreal tolerance) {
	MAv3 tmpVec;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAv3 *this;
	MAreal tolerance;
	MAreal result;
	MAv3 dummy;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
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

void MAm4::getTranspose(MAm4 &rhs) {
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

MAm4 static_inst::Instance::GetRotationOnlyTransform() {
	float cos_a;
	float sin_a;
	MAv4 position;
	Instance *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal col0_0;
	MAreal col0_2;
	MAreal col2_2;
	MAm4 result;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void InCarStateMachine::SetMode(eMode m) {}

void InCarStateMachine::SetOverlayMode(eOverlayMode m, bool bTimerReset) {}

void InCarStateMachine::SetAdditiveMode(eAdditiveMode m, MAint additiveMode) {}

InCarStateMachine* InCarStateMachine::InCarStateMachine() {}

void InCarStateMachine::~InCarStateMachine(int __in_chrg) {}

void InCarStateMachine::StepMode(eMode m) {}

void InCarStateMachine::StepOverlayMode(eOverlayMode o) {}

void InCarStateMachine::StepAdditiveMode(eAdditiveMode a, MAint additiveMode) {
	InCarStateMachine *this;
	MAint additiveMode;
	InCarStateMachine *this;
	MAint additiveMode;
}

void InCarStateMachine::ResetAdditiveModes() {}

bool InCarStateMachine::NeedToStepCharacter() {}

bool InCarStateMachine::IsShooting() {}

bool InCarStateMachine::IsStrafing() {}

bool InCarStateMachine::IsAiming() {}

bool InCarStateMachine::CanTargetPosition(MAm4 &m, MAv4ref position, MAv4ref offset, bool bState) {
	MAreal fTarget;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

bool InCarStateMachine::CanTargetDirection(MAm4 &m, MAv4ref direction, bool bState) {
	MAreal fDirection;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::SetDriveMode(bool bReset) {
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::MissionMode() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::OverlayMissionMode() {}

bool InCarStateMachine::CanDrawWeapon() {}

bool InCarStateMachine::IsWeaponRequested() {}

bool InCarStateMachine::CanUseWeapon() {
	bool bUsingWeapon;
}

bool InCarStateMachine::IsWeaponChanging() {}

void InCarStateMachine::HoldWeapon() {}

void InCarStateMachine::HoldWeaponMode() {}

void InCarStateMachine::CancelTargetWeapon() {
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::TargetWeapon() {
	InCarStateMachine *this;
}

void InCarStateMachine::TargetWeaponMode() {}

void InCarStateMachine::ResetTargetWeapon() {}

void InCarStateMachine::SwapWeaponMode() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

bool InCarStateMachine::IsReloading() {
	CWeapon *p;
}

bool InCarStateMachine::IsHolstering() {}

void InCarStateMachine::DeadMode() {}

static ePartSubType DoorPanelFromPosition(eCharPositionType ePosition) {
	ePartSubType doorPanel;
}

void InCarStateMachine::SetOverlayIdleMode() {
	InCarStateMachine *this;
}

void InCarStateMachine::SetBreatheMode() {
	MAreal fClipStart;
	InCarStateMachine *this;
}

void InCarStateMachine::ResetBreatheMode(bool bFull) {
	InCarStateMachine *this;
}

void InCarStateMachine::SetOverlayShuntMode(MAreal fAnimSpeed, bool bAiming) {
	InCarStateMachine *this;
}

void InCarStateMachine::ShootWeaponMode() {
	InCarStateMachine *this;
}

void InCarStateMachine::GetSpecificClipBlendAndTime(MAreal &fBlend, MAreal &fTime) {}

void InCarStateMachine::CancelAimWeapon() {
	InCarStateMachine *this;
	InCarStateMachine *this;
	InCarStateMachine *this;
}

void InCarStateMachine::ResetTimer() {}

void InCarStateMachine::ResetOverlayTimer() {}

void InCarStateMachine::ResetAdditiveTimer() {}

void InCarStateMachine::ResetDoorTimer() {}

void InCarStateMachine::SetDoorTimer(MAreal fTimerTarget) {
	InCarStateMachine *this;
}

Id InCarStateMachine::GetIDForAnim(eAnimType animType, bool overlay) {
	eCharAnimType characterAnimationType;
	eWeaponAnimType weaponAnimType;
	eCharPositionType positionType;
}

void InCarStateMachine::ResetFullBodyAnim() {}

void InCarStateMachine::StopFullBodyAnim() {}

void InCarStateMachine::StopOverlayAnim() {}

void InCarStateMachine::StopAdditiveAnim(MAint additiveSlot) {}

void InCarStateMachine::ResetAdditiveAnim() {}

void InCarStateMachine::StopBreatheAdditiveAnim(MAint additiveSlot) {}

void InCarStateMachine::ResetBreatheAdditiveAnim() {}

MAm3& MAm3::operator+=(MAm3 &rhs) {
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_InCarStateMachine.cppBDaaaa() {}
