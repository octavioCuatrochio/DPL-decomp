// STATUS: NOT STARTED

#include "AICharacterGetInToVehicle.h"

void AI::Character::GetInToVehicle::wedge(MAv2 &position, float gradient, Enum &returnRelativeToLineA, Enum &returnRelativeToLineB, Enum &returnRelativeToXAxis, Enum &returnRelativeToZAxis, Enum &returnOctant) {
	MAv2 projectedPositionOnToLineA;
	MAv2 projectedPositionOnToLineB;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

float AI::Character::GetInToVehicle::distanceFromBox(MAv2 &position, MAv2 &halfSize) {
	MAv2 positivePosition;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 direction;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

bool AI::Character::GetInToVehicle::intersects(MAv2 &positionA, MAv2 &positionB, MAv2 &size) {
	bool returnValue;
	MAv2 halfSize;
	MAv2 position0;
	MAv2 position1;
	MAv2 position2;
	MAv2 position3;
	MAv2 direction;
	float returnIntersectionParameter;
	float returnOtherIntersectionParameter;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 &rhs;
	MAv2 result;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 result;
}

void AI::Character::GetInToVehicle::Class::step(MAv4 &position, float heading, MAm4 &vehicleMatrix, float vehicleWidth, float vehicleLength, MAv4 &vehicleDoorAnimStartVehicleSpacePosition, bool vehicleBike, float vehicleDoorAnimStartHeading, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, bool &returnVehicle) {
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 inverseVehicleMatrix;
	float halfVehicleWidth;
	float halfVehicleLength;
	float vehicleDoorAnimStartVehicleSpaceDistanceFromVehicle;
	MAv4 targetPosition;
	Enum vehicleDoorAnimStartRelativeToLineA;
	Enum vehicleDoorAnimStartRelativeToLineB;
	Enum vehicleDoorAnimStartRelativeToXAxis;
	Enum vehicleDoorAnimStartRelativeToZAxis;
	Enum vehicleDoorAnimStartOctant;
	Enum vehicleSpacePositionRelativeToLineA;
	Enum vehicleSpacePositionRelativeToLineB;
	Enum vehicleSpacePositionRelativeToXAxis;
	Enum vehicleSpacePositionRelativeToZAxis;
	Enum vehicleSpacePositionOctant;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	uint128_t t1;
	uint128_t t2;
	MAv4 &v0;
	MAv4 result;
	MAm4 *this;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 toDoorAnimStartWorldSpaceDirection;
	MAm4 *this;
	MAv4 &v0;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv2 result;
	float smallestAngleFromHeadingToVehicleDoorAnimStartHeading;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAv4 &v0;
	MAv4 &position;
	float heading;
	MAv4 &returnPositionChangeDirectionUnit;
	Enum &returnPositionChangeSpeed;
	float &returnHeadingChangePerGameStep;
	float smallestAngleFromHeadingToLineHeading;
	MAv4 toTargetDirectionUnit;
	float reciprocalToTargetDistance;
	float toTargetDistance;
	float toTargetDistanceSquared;
	MAv4 toTargetDirection;
	uint128_t t2;
	MAreal x;
	MAv4 extremityPointVehicleSpacePositionArray[4];
	static Enum prioritisedExtremityPointArrayArray[8][4] = {
		/* [0] = */ {
			/* [0] = */ lineAAboveB,
			/* [1] = */ lineBAboveA,
			/* [2] = */ lineABelowB,
			/* [3] = */ lineBBelowA
		},
		/* [1] = */ {
			/* [0] = */ lineBAboveA,
			/* [1] = */ lineABelowB,
			/* [2] = */ lineBBelowA,
			/* [3] = */ lineAAboveB
		},
		/* [2] = */ {
			/* [0] = */ lineBAboveA,
			/* [1] = */ lineABelowB,
			/* [2] = */ lineBBelowA,
			/* [3] = */ lineAAboveB
		},
		/* [3] = */ {
			/* [0] = */ lineABelowB,
			/* [1] = */ lineBBelowA,
			/* [2] = */ lineAAboveB,
			/* [3] = */ lineBAboveA
		},
		/* [4] = */ {
			/* [0] = */ lineABelowB,
			/* [1] = */ lineBBelowA,
			/* [2] = */ lineAAboveB,
			/* [3] = */ lineBAboveA
		},
		/* [5] = */ {
			/* [0] = */ lineBBelowA,
			/* [1] = */ lineAAboveB,
			/* [2] = */ lineBAboveA,
			/* [3] = */ lineABelowB
		},
		/* [6] = */ {
			/* [0] = */ lineBBelowA,
			/* [1] = */ lineAAboveB,
			/* [2] = */ lineBAboveA,
			/* [3] = */ lineABelowB
		},
		/* [7] = */ {
			/* [0] = */ lineAAboveB,
			/* [1] = */ lineBAboveA,
			/* [2] = */ lineABelowB,
			/* [3] = */ lineBBelowA
		}
	};
	Enum vehicleSpacePositionXRegion;
	Enum vehicleSpacePositionZRegion;
	static bool extremityPointVisibleArrayArrayArray[3][3][4] = {
		/* [0] = */ {
			/* [0] = */ {
				/* [0] = */ true,
				/* [1] = */ false,
				/* [2] = */ true,
				/* [3] = */ true
			},
			/* [1] = */ {
				/* [0] = */ true,
				/* [1] = */ false,
				/* [2] = */ true,
				/* [3] = */ false
			},
			/* [2] = */ {
				/* [0] = */ true,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ false
			}
		},
		/* [1] = */ {
			/* [0] = */ {
				/* [0] = */ true,
				/* [1] = */ false,
				/* [2] = */ false,
				/* [3] = */ true
			},
			/* [1] = */ {
				/* [0] = */ true,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ true
			},
			/* [2] = */ {
				/* [0] = */ false,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ false
			}
		},
		/* [2] = */ {
			/* [0] = */ {
				/* [0] = */ true,
				/* [1] = */ true,
				/* [2] = */ false,
				/* [3] = */ true
			},
			/* [1] = */ {
				/* [0] = */ false,
				/* [1] = */ true,
				/* [2] = */ false,
				/* [3] = */ true
			},
			/* [2] = */ {
				/* [0] = */ false,
				/* [1] = */ true,
				/* [2] = */ true,
				/* [3] = */ true
			}
		}
	};
	Enum targetExtremityPoint;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	Enum &returnZRegion;
	MAm4 *this;
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
	MAv4 &position;
	float heading;
	MAv4 &returnPositionChangeDirectionUnit;
	Enum &returnPositionChangeSpeed;
	float &returnHeadingChangePerGameStep;
	float smallestAngleFromHeadingToLineHeading;
	MAv4 toTargetDirectionUnit;
	float reciprocalToTargetDistance;
	float toTargetDistance;
	float toTargetDistanceSquared;
	MAv4 toTargetDirection;
	uint128_t t2;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

Enum AI::Character::GetInToVehicle::Line::fromExtremityPoint(Enum extremityPoint) {}

void AI::Character::GetInToVehicle::region(MAv2 &position, MAv2 &halfSize, Enum &returnXRegion, Enum &returnZRegion) {
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

void AI::Character::GetInToVehicle::translate(MAv4 &targetPosition, MAv4 &position, float heading, MAv4 &returnPositionChangeDirectionUnit, Enum &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep) {
	MAv4 toTargetDirection;
	float toTargetDistanceSquared;
	float toTargetDistance;
	float reciprocalToTargetDistance;
	MAv4 toTargetDirectionUnit;
	float smallestAngleFromHeadingToLineHeading;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
}

Class* AI::Character::GetInToVehicle::Class::Class() {}
