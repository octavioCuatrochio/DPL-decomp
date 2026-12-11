// STATUS: NOT STARTED

#include "CheckForVehicleEntry.h"

static bool s_fVehicleEntryCheckUseExpensiveCylinderCollision = true;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CheckVehicleEntryTargetByCylinder(CAutoPtr<const ICharacter,int> piCharacter, CAutoPtr<const IVehicle,int> piVehicle, MAv4ref targetPosition) {
	PHCylinderCollisionParams cylinderParams;
	PHCylinderCollisionResult cylinderResult;
	PHWorlCollisionResult cylinderCollisionResult[4];
	PHobject *vehiclePhysObj;
	PHWorlCollisionResult *pCheckResult;
	PHWorlCollisionResult *pResult;
	float result;
	int128_t vec1;
	MAv3 cylinderCentre;
	PHWorlCollisionResult cylinderResult;
	MAv3 *this;
	PHobject *vehiclePhysObj;
	float result;
	int128_t vec1;
}

static bool CheckVehicleEntryByCollision(CAutoPtr<const ICharacter,int> piCharacter, CAutoPtr<const IVehicle,int> piClosestVehicle, EVehicleDoor eDoor, bool bIsOnBike) {
	bool sts;
	MAv4 exitEndPosition;
	MAv4 exitStartPosition;
	MAv4 exitDirection;
	MAm4 vehicleM;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAv4 exitTargetPosition;
	MAv4 exitEndPosition2;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	MAreal dummy;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAv3 dummy;
	MAreal result;
	float result;
	int128_t vec1;
	PHobject *vehiclePhysObj;
	MAreal result;
	MAreal result;
}

bool IsVehicleEntryDoorAvailable(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door, bool bCheckEntry, bool bCheckPlayer, CAutoPtr<ICharacter,int> piCharacter) {
	ePartSubType doorPart;
	bool ignore;
	ePartSubType pst;
}

CAutoPtr<IVehicle,int> FindClosestVehicleForEntry(CAutoPtr<const ICharacter,int> piCharacter, EVehicleDoor &eDoor, bool bShyOfPassengers, bool bWillDrive, bool bCheckBack, bool bCheckOrientation) {
	MAreal closestDistance;
	CAutoPtr<IVehicle,int> piClosestVehicle;
	bool bClosestIsTruck;
	MAv4 v4VehicleHeading;
	MAv4 pos;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAm4 vehicleM;
	MAreal vehicleDot;
	uint128_t t1;
	uint128_t t2;
	MAv4 leftVehicleCorner;
	MAv4 rightVehicleCorner;
	MAreal width;
	MAreal length;
	MAm4 vehicleInvM;
	MAv4 charPos;
	MAv4 p;
	MAreal fAngle;
	MAreal fSin;
	MAreal fCos;
	MAv4 leftVehiclePerp;
	MAv4 rightVehiclePerp;
	MAv4 *this;
	MAv4 *this;
	MAreal x;
	int128_t vec1;
	MAreal x;
	int128_t vec1;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	bool bNoEntry;
	CAutoPtr<ICharacter,int> pPassengers[6];
	CAutoPtr<ICharacter,int> *pPassengerPtr;
	CAutoPtr<ICharacter,int> *this;
	EVehicleDoor &__x;
	ePartSubType doorPart;
	bool ignore;
	ePartSubType pst;
	float result;
	int128_t vec1;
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

void CheckForVehicleEntry(CAutoPtr<ICharacter,int> piCharacter, bool bShyOfPassengers, bool bWillDrive, bool bCheckBack) {
	EVehicleDoor closestDoor;
}
