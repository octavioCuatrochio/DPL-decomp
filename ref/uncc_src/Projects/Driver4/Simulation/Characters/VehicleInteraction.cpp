// STATUS: NOT STARTED

#include "VehicleInteraction.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

Type VerifyVehicleDriveType(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr) {
	Type vehicleType;
	Type carType;
	Type bikeType;
}

static MAm4 GetUprightMatrix(MAm4ref m, MAv4ref vUp) {
	MAm4 uprightM;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

static MAv4 CrashedBike(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAm4 *vehicleMatrixPtr) {
	MAm4 vehicleMatrix;
	bool leftDoor;
	MAv4 pos;
	MAm4 vehicleInvM;
	MAv4 seat;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	static MAv4 crashOffset[4][2];
	static MAv4 crashSeatOffset[4];
	static MAv4 crashFudgeOffset[4];
	MAint type;
	MAreal restHeight;
	MAm4 vehicleUprightM;
	MAm4 vehicleRotateM;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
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
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	MAv4 *this;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv4 &rhs;
	MAv4 &rhs;
}

static MAv4 LeaningBike(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAm4 *vehicleMatrixPtr) {
	static MAv4 v4LeanMountOffset[4];
	MAm4 vehicleM;
	bool leftDoor;
	MAv4 pos;
	MAm4 vehicleInvM;
	MAint type;
	MAv4 seat;
	MAv4 offset;
	MAreal restHeight;
	MAm4 vehicleUprightM;
	MAm4 vehicleRotateM;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

MAv4 getSideStandVehicleSpacePosition(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor) {
	MAv4 returnValue;
	ePartSubType eAccessPoint;
	sCosmeticInfo cosmeticInfo;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

MAq getSideStandVehicleSpaceOrientation(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor) {
	MAq returnValue;
	ePartSubType eAccessPoint;
	sCosmeticInfo markerInfo;
	long int dummy;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
}

MAv4 getSeatVehicleSpacePosition(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor) {
	MAv4 returnValue;
	sCosmeticInfo cosmeticInfo[2];
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

MAv4 getDoorAnimStartVehicleSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor) {
	MAm4 vehicleMatrix;
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr;
	MAv4 doorAnimStartVehicleSpacePosition;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	float result;
	int128_t vec1;
	static MAv3 v3classSize[14];
	MAv4 doorAnimStartVehicleSpacePositionByClass;
	MAv4 boundOffset;
	MAv3 v3VehicleSize;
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
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
}

MAv4 getSideStandWorldSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor) {
	MAm4 vehicleMatrix;
	uint128_t t1;
	uint128_t t2;
	EVehicleDoor vehicleDoor;
}

MAv4 getDoorAnimStartVehicleSpacePositionByVehicleClass(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor, bool bDoor) {
	static MAv4 v4VehicleOffsetPositions[14][2];
	static MAv4 v4VehicleNoDoorOffsetPosition[14][2];
	static MAv4 v4VehicleBackOffsetPositions[1][2];
	Type driveType;
	uint32 val;
	MAv4 v4AnimationStartOffset;
	MAv4 theDoorAnimStartVehicleSpacePosition;
	MAv4 seatVehicleSpacePosition;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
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
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

MAv4 getDoorAnimStartVehicleSpacePositionByVehicleClass(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor) {
	MAm4 vehicleMatrix;
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr;
	uint128_t t1;
	uint128_t t2;
}

MAv2* getDoorAnimAimSpaceBounds(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor) {
	static MAv2 s_defaultAimBounds[2];
	static MAv2 s_noAimBounds[2];
	static MAv2 s_unknownBounds[1][2];
	static MAv2 s_antilliBounds[1][2];
	static MAv2 s_landRoamerBounds[4][2];
	static aimBound s_vehicleAimBounds[3];
	char vehicleName[32];
	MAint found;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAint i;
}

void GetDoorAnimStartPosition(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, bool bDoor, MAv4 &worldPosition) {
	EVehicleDoor vehicleDoor;
	bool bDoor;
	MAm4 vehicleMatrix;
	uint128_t t2;
	uint128_t t1;
}

bool IgnoreDoorOpen(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, float &doorPosition, ePartSubType &doorPart, float doorOpenPosition) {
	bool ignoreDoor;
	EVehicleDoor door;
	ePartSubType doorPart;
}

bool HasSeatAtDoor(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor vehicleDoor) {
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr;
	sCosmeticInfo cosmeticInfo[2];
	uint128_t t2;
	uint128_t t1;
}

bool NoStaticCollisionsBetweenPoints(MAv4 &startPos, MAv4 &attemptPos) {
	MAv4 delta;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;
	MAv4 *this;
	MAv4 &rhs;
	MAv4 *this;
	MAreal result;
}

static bool ValidPositionToTeleportTo(MAv4 &startPos, MAv4 &attemptPos) {
	MAv3 pos;
	PHWorlCollisionResult collisions;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;
	MAv3 *this;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 highStartPos;
	MAv4 highAttemptPos;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
}

bool FindSafeTeleportPosition(MAv4 &startPos) {
	int radius;
	int z;
	int x;
	MAv4 attemptPos;
	MAv4 *this;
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

MAv4 getDoorAnimStartVehicleSpacePosition(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr, EVehicleDoor vehicleDoor, bool bDoor) {}

MAv4 getDoorAnimStartWorldSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor) {
	MAm4 vehicleMatrix;
	uint128_t t1;
	uint128_t t2;
}

MAv4 getSideStandVehicleSpacePosition(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor) {
	uint128_t t1;
	uint128_t t2;
}

MAv4 getDoorAnimStartWorldSpacePositionByVehicleClass(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor, MAm4 *vehicleMatrixPtr, bool bDoor) {
	MAm4 vehicleMatrix;
	uint128_t t1;
	uint128_t t2;
}

float getDoorAnimStartVehicleSpaceHeading() {}

float getDoorAnimStartWorldSpaceHeading(CAutoPtr<const IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor) {
	float vehicleHeading;
}

void GetSeatedOffset(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAv4 &offset) {
	uint128_t t1;
	uint128_t t2;
}

void GetSeatedOffset(CAutoPtr<const IVehicleSpecification,int> vehiclePtr, MAm4ref vehicleMatrix, EVehicleDoor door, MAv4 &offset) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAv4 &v0;
}

void GetSideStandingOffset(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAv4 &offset) {
	uint128_t t1;
	uint128_t t2;
}

void GetSideStandingOrientationOffset(CAutoPtr<const IVehicle,int> vehicle, EVehicleDoor door, MAq &offset) {
	MAq *this;
	long int dummy;
	uint128_t t1;
	uint128_t t2;
	MAq *this;
}

ePartSubType DoorToDoorPart(EVehicleDoor door) {
	ePartSubType doorPart;
}
