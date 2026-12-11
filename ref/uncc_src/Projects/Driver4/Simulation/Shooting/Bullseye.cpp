// STATUS: NOT STARTED

#include "Bullseye.h"

struct STargetPriority {
	MAreal m_fDistance;
	MAreal m_fAngle;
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

float CBullseye::GetPriority(MAv4 position, MAv4 direction, MAv4 up, CTarget &targetRef, MAv4ref cameraPosition, MAv4ref cameraDirection, bool bUseCamera, STargetAngleBounds &angleBounds, STargetPriority &anglePriority) {
	STargetAngleBounds &angleBounds;
	STargetPriority &anglePriority;
	MAreal priority;
	MAv4 vTargetPos;
	MAreal fTargetLenSq;
	MAv4 right;
	MAq qRot;
	MAm4 mLower;
	MAm4 mUpper;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAv4 &rhs;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAm4 mCenter;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal halfTheta;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAm4 result;
	MAreal result;
	MAreal x;
	MAreal result;
	MAv4 upper;
	MAreal dist;
	MAv4 vPlaneEq;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAm4 mCentre;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
}

bool CBullseye::LineOfSight(MAv4 myposition, MAv4 targetposition, PHobject *pExclude, Instance *pExcludeStatic, bool bStaticsOnly) {
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	MAreal result;
	MAreal dummy;
	MAint callbackdata;
	CAutoPtr<IVehicle,int> piVehicle;
}

bool CBullseye::GetBestTarget_OnFoot(MAv4 CharacterPos, MAv4 CameraPos, MAv4 CameraDir, CAutoPtr<CTarget,int> &p_targetRef) {
	uint32 uiNumTargets;
	uint32 uiBestTarget;
	float fBestScore;
	MAreal dummy;
	uint32 i;
	CTarget &targetRef;
	MAv4 TargetPos;
	float fDot;
	MAreal result;
	float fScore;
	MAreal result;
	bool bStaticsOnly;
	CTarget *this;
	CTarget *this;
	CAutoPtr<CTarget,int> *this;
}

void CBullseye::GetOptionalTargets_OnFoot(MAv4 CharacterPos, CAutoPtr<CTarget,int> p_targetIgnore, MAv4 CameraPos, MAv4 CameraDir, CAutoPtr<CTarget,int> &p_targetLeftRef, CAutoPtr<CTarget,int> &p_targetRightRef) {
	uint32 uiNumTargets;
	uint32 uiBestTargetLeft;
	uint32 uiBestTargetRight;
	float bestLeftScore;
	float bestRightScore;
	MAv4 vecPlaneEqn;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint32 i;
	CAutoPtr<CTarget,int> p_target;
	MAv4 TargetPos;
	float fDot;
	MAreal result;
	float fScore;
	MAreal result;
	MAreal result;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
}

bool CBullseye::GetBestTarget_InCar(MAv4 position, MAv4 direction, MAv4 up, MAv4 CameraPos, MAv4 CameraDir, STargetAngleBounds &angleBounds, CAutoPtr<CTarget,int> &p_targetRef, CAutoPtr<IVehicle,int> piVehicleIgnore) {
	uint32 uiNumTargets;
	uint32 uiBestTarget;
	MAreal fBestPriority;
	PHobject *phObjIgnore;
	MAreal dummy;
	uint32 i;
	CTarget &targetRef;
	STargetPriority anglePriority;
	float fDot;
	MAreal result;
	float fPriority;
	MAreal result;
	bool bStaticsOnly;
	CTarget *this;
	CTarget *this;
	CAutoPtr<CTarget,int> *this;
}

void CBullseye::GetOptionalTargets_InCar(MAv4 position, CAutoPtr<CTarget,int> p_targetIgnore, MAv4 direction, MAv4 up, MAv4 CameraPos, MAv4 CameraDir, STargetAngleBounds &angleBounds, CAutoPtr<CTarget,int> &p_targetLeftRef, CAutoPtr<CTarget,int> &p_targetRightRef, CAutoPtr<IVehicle,int> piVehicleIgnore) {
	uint32 uiNumTargets;
	uint32 uiBestLeftTarget;
	uint32 uiBestRightTarget;
	MAreal fBestLeftPriority;
	MAreal fBestRightPriority;
	MAv4 vecPlaneEqn;
	PHobject *phObjIgnore;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	uint32 i;
	CTarget &targetRef;
	STargetPriority anglePriority;
	float fDot;
	MAreal result;
	float fPriority;
	MAreal result;
	MAreal result;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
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

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

CBullseye* CBullseye::CBullseye() {}

void CBullseye::~CBullseye(int __in_chrg) {}

void CBullseye::PassengerMode() {}

void CBullseye::Initialise(ECharacterRoles role) {}

bool WillingToShootAt(ECharacterRoles myRole, ECharacterRoles targetRole) {
	static bool table[6][6] = {
		/* [0] = */ {
			/* [0] = */ false,
			/* [1] = */ true,
			/* [2] = */ true,
			/* [3] = */ true,
			/* [4] = */ true,
			/* [5] = */ true
		},
		/* [1] = */ {
			/* [0] = */ true,
			/* [1] = */ false,
			/* [2] = */ true,
			/* [3] = */ false,
			/* [4] = */ false,
			/* [5] = */ false
		},
		/* [2] = */ {
			/* [0] = */ true,
			/* [1] = */ true,
			/* [2] = */ false,
			/* [3] = */ false,
			/* [4] = */ false,
			/* [5] = */ false
		},
		/* [3] = */ {
			/* [0] = */ false,
			/* [1] = */ false,
			/* [2] = */ false,
			/* [3] = */ false,
			/* [4] = */ false,
			/* [5] = */ false
		},
		/* [4] = */ {
			/* [0] = */ false,
			/* [1] = */ false,
			/* [2] = */ false,
			/* [3] = */ false,
			/* [4] = */ false,
			/* [5] = */ false
		},
		/* [5] = */ {
			/* [0] = */ true,
			/* [1] = */ false,
			/* [2] = */ false,
			/* [3] = */ false,
			/* [4] = */ false,
			/* [5] = */ false
		}
	};
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Shooting_Bullseye.cppGAaaaa() {}
