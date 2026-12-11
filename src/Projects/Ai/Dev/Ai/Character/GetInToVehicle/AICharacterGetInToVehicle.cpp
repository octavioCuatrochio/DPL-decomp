// STATUS: PORTED (out-of-bounds garbage-index trials skipped by the tester, user decision 2026-12-11)
// bucket: manual   PS2 file: Projects/Ai/Dev/Ai/Character/GetInToVehicle/AICharacterGetInToVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Character/GetInToVehicle/AICharacterGetInToVehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x314338 AI::Character::GetInToVehicle::wedge
void AI__Character__GetInToVehicle__wedge(struct MAv2 &position, float gradient, Enum__232_18817 &returnRelativeToLineA, Enum__232_18817 &returnRelativeToLineB, Enum__232_18817 &returnRelativeToXAxis, Enum__232_18817 &returnRelativeToZAxis, Enum__232_18819 &returnOctant) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 projectedPositionOnToLineA;
	// struct MAv2 projectedPositionOnToLineB;
	// struct MAv2 result;
	// Hand-written from the asm (0x314338). Relative: 0 / 1 = the c.ole.s result, 2 = numberOf; Octant 8 = numberOf.
	returnRelativeToLineA = (Enum__232_18817)2;
	returnRelativeToLineB = (Enum__232_18817)2;
	returnRelativeToXAxis = (Enum__232_18817)2;
	returnRelativeToZAxis = (Enum__232_18817)2;
	returnOctant = (Enum__232_18819)8;
	returnRelativeToLineA = (Enum__232_18817)(position.m_Vector.v[0] <= gradient * position.m_Vector.v[1] ? 1 : 0);
	returnRelativeToLineB = (Enum__232_18817)(position.m_Vector.v[0] <= -gradient * position.m_Vector.v[1] ? 1 : 0);
	returnRelativeToXAxis = (Enum__232_18817)(position.m_Vector.v[0] <= 0.0f ? 1 : 0);
	int relativeToZAxis = position.m_Vector.v[1] <= 0.0f ? 1 : 0;
	returnRelativeToZAxis = (Enum__232_18817)relativeToZAxis;
	int octant;
	if (returnRelativeToXAxis == 0) {
		if (relativeToZAxis != 0)
			octant = (returnRelativeToLineB != 0) ? 3 : 2;
		else
			octant = (returnRelativeToLineA != 0) ? 0 : 1;
	} else {
		if (relativeToZAxis != 0)
			octant = (returnRelativeToLineA != 0) ? 5 : 4;
		else
			octant = (returnRelativeToLineB != 0) ? 6 : 7;
	}
	returnOctant = (Enum__232_18819)octant;
}

// 0x314480 AI::Character::GetInToVehicle::distanceFromBox
float AI__Character__GetInToVehicle__distanceFromBox(struct MAv2 &position, struct MAv2 &halfSize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 positivePosition;
	// struct MAv2 result;
	// struct MAv2 direction;
  float fVar1;
  float fVar2;
  float halfSize_x;
  float fVar4;
  
  fVar2 = ABS((position.m_Vector).v[1]);
  halfSize_x = (halfSize.m_Vector).v[0];
  fVar1 = ABS((position.m_Vector).v[0]);
  if (halfSize_x < fVar1) {
    fVar4 = (halfSize.m_Vector).v[1];
    if (fVar4 < fVar2) {
      fVar4 = fVar4 - fVar2;
      fVar1 = (halfSize_x - fVar1) * (halfSize_x - fVar1) + fVar4 * fVar4;
      fVar2 = 0.0f;
      if (1e-05f < fVar1) {
        fVar2 = SQRT(fVar1);
      }
    }
    else {
      fVar2 = fVar1 - halfSize_x;
    }
  }
  else {
    fVar1 = (halfSize.m_Vector).v[1];
    if (fVar2 <= fVar1) {
      fVar2 = 0.0f;
    }
    else {
      fVar2 = fVar2 - fVar1;
    }
  }
  return fVar2;
}

// 0x314558 AI::Character::GetInToVehicle::intersects
bool AI__Character__GetInToVehicle__intersects(struct MAv2 &positionA, struct MAv2 &positionB, struct MAv2 &size) {
	// locals in the PS2 build (incl. inlined callees):
	// bool returnValue;
	// struct MAv2 halfSize;
	// struct MAv2 position0;
	// struct MAv2 position1;
	// struct MAv2 position2;
	// struct MAv2 position3;
	// struct MAv2 direction;
	// float returnIntersectionParameter;
	// float returnOtherIntersectionParameter;
	// struct MAv2 result;
	// struct MAv2 &rhs;
	// Hand-written from the asm (0x314558).
	struct MAv2 halfSize;
	halfSize.m_Vector.v[0] = size.m_Vector.v[0] * 0.5f;
	halfSize.m_Vector.v[1] = size.m_Vector.v[1] * 0.5f;
	float hx = halfSize.m_Vector.v[0];
	float hy = halfSize.m_Vector.v[1];
	struct MAv2 position0, position1, position2, position3, direction;
	position0.m_Vector.v[0] = hx;  position0.m_Vector.v[1] = hy;
	position1.m_Vector.v[0] = hx;  position1.m_Vector.v[1] = -hy;
	position2.m_Vector.v[0] = -hx; position2.m_Vector.v[1] = hy;
	position3.m_Vector.v[0] = -hx; position3.m_Vector.v[1] = -hy;
	direction.m_Vector.v[0] = positionB.m_Vector.v[0] - positionA.m_Vector.v[0];
	direction.m_Vector.v[1] = positionB.m_Vector.v[1] - positionA.m_Vector.v[1];
	if (fabsf(positionA.m_Vector.v[0]) < hx && fabsf(positionA.m_Vector.v[1]) < hy)
		return true;
	bool returnValue = false;
	if (fabsf(positionB.m_Vector.v[0]) < hx && fabsf(positionB.m_Vector.v[1]) < hy)
		returnValue = true;
	float returnIntersectionParameter = 0.0f;
	float returnOtherIntersectionParameter = 0.0f;
	struct MAv2 *edgeStart[4] = {&position0, &position2, &position0, &position1};
	struct MAv2 *edgeEnd[4] = {&position1, &position3, &position2, &position3};
	for (int edge = 0; edge < 4; edge++) {
		struct MAv2 edgeDirection;
		edgeDirection.m_Vector.v[0] = edgeEnd[edge]->m_Vector.v[0] - edgeStart[edge]->m_Vector.v[0];
		edgeDirection.m_Vector.v[1] = edgeEnd[edge]->m_Vector.v[1] - edgeStart[edge]->m_Vector.v[1];
		if (AI__parallel(direction, edgeDirection))
			continue;
		struct MAv2 relative, otherDirection;
		relative.m_Vector.v[0] = positionA.m_Vector.v[0] - edgeStart[edge]->m_Vector.v[0];
		relative.m_Vector.v[1] = positionA.m_Vector.v[1] - edgeStart[edge]->m_Vector.v[1];
		otherDirection.m_Vector.v[0] = edgeEnd[edge]->m_Vector.v[0] - edgeStart[edge]->m_Vector.v[0];
		otherDirection.m_Vector.v[1] = edgeEnd[edge]->m_Vector.v[1] - edgeStart[edge]->m_Vector.v[1];
		AI__intersectNonParallelLines(relative, direction, otherDirection, returnIntersectionParameter, returnOtherIntersectionParameter);
		if (returnIntersectionParameter < 1.0f && 0.0f < returnIntersectionParameter &&
			returnOtherIntersectionParameter < 1.0f && 0.0f < returnOtherIntersectionParameter)
			return true;
	}
	return returnValue;
}

// (0, 0, 1, 0): the "no movement" direction the PS2 code stores with one sq.
static inline void setUnitZ(struct MAv4 &v) { AP_SET4(v.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f); }

// VU0 matrix * vector: ACC = col0*x + col1*y + col2*z, then + col3*w.
static inline void transformVU0(struct MAm4 &m, const float *v, float *out) {
	const float *c0 = AP_F4(m.m_Matrix.col[0]);
	const float *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]);
	const float *c3 = AP_F4(m.m_Matrix.col[3]);
	for (int l = 0; l < 4; l++)
		out[l] = c0[l] * v[0] + c1[l] * v[1] + c2[l] * v[2] + c3[l] * v[3];
}

// 0x314a98 AI::Character::GetInToVehicle::Class::step
void AI__Character__GetInToVehicle__Class::step(struct MAv4 &position, float heading, struct MAm4 &vehicleMatrix, float vehicleWidth, float vehicleLength, struct MAv4 &vehicleDoorAnimStartVehicleSpacePosition, bool vehicleBike, float vehicleDoorAnimStartHeading, struct MAv4 &returnPositionChangeDirectionUnit, Enum__8_28228 &returnPositionChangeSpeed, float &returnHeadingChangePerGameStep, bool &returnVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 inverseVehicleMatrix;
	// float halfVehicleWidth;
	// float halfVehicleLength;
	// float vehicleDoorAnimStartVehicleSpaceDistanceFromVehicle;
	// struct MAv4 targetPosition;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToLineA;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToLineB;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToXAxis;
	// Enum__232_18817 vehicleDoorAnimStartRelativeToZAxis;
	// Enum__232_18819 vehicleDoorAnimStartOctant;
	// Enum__232_18817 vehicleSpacePositionRelativeToLineA;
	// Enum__232_18817 vehicleSpacePositionRelativeToLineB;
	// Enum__232_18817 vehicleSpacePositionRelativeToXAxis;
	// Enum__232_18817 vehicleSpacePositionRelativeToZAxis;
	// Enum__232_18819 vehicleSpacePositionOctant;
	// MAreal result;
	// struct MAv2 result;
	// MAreal x;
	// MAreal y;
	// struct MAv4 &v0;
	// struct MAv4 result;
	// struct MAv2 toDoorAnimStartWorldSpaceDirection;
	// float smallestAngleFromHeadingToVehicleDoorAnimStartHeading;
	// struct MAv4 &position;
	// float heading;
	// struct MAv4 &returnPositionChangeDirectionUnit;
	// Enum__8_28228 &returnPositionChangeSpeed;
	// float &returnHeadingChangePerGameStep;
	// float smallestAngleFromHeadingToLineHeading;
	// struct MAv4 toTargetDirectionUnit;
	// float reciprocalToTargetDistance;
	// float toTargetDistance;
	// float toTargetDistanceSquared;
	// struct MAv4 toTargetDirection;
	// struct MAv4 extremityPointVehicleSpacePositionArray[4];
	// Enum__232_18820 prioritisedExtremityPointArrayArray[8][4];
	// Enum__232_18818 vehicleSpacePositionXRegion;
	// Enum__232_18818 vehicleSpacePositionZRegion;
	// bool extremityPointVisibleArrayArrayArray[3][3][4];
	// Enum__232_18820 targetExtremityPoint;
	// Enum__232_18818 &returnZRegion;
	// Hand-written from the asm (0x314a98).
	// state: 0 translate, 1 headToDoor, 2 enter. Speed: 0 none, 4 dash.
	setUnitZ(returnPositionChangeDirectionUnit);
	returnPositionChangeSpeed = (Enum__8_28228)0;
	returnHeadingChangePerGameStep = 0.0f;
	returnVehicle = false;
	if (this->m_directToDoorCount != 0)
		this->m_directToDoorCount = this->m_directToDoorCount - 1;
	else if ((int)this->m_state != 2)
		this->m_state = (Enum__45_35649)1;
	if ((int)this->m_state < 0 || !((int)this->m_state < 2)) {
		setUnitZ(returnPositionChangeDirectionUnit);
		returnPositionChangeSpeed = (Enum__8_28228)0;
		returnHeadingChangePerGameStep = 0.0f;
		returnVehicle = true;
		return;
	}
	const float *matrixCol0 = AP_F4(vehicleMatrix.m_Matrix.col[0]);
	const float *matrixCol1 = AP_F4(vehicleMatrix.m_Matrix.col[1]);
	const float *matrixCol2 = AP_F4(vehicleMatrix.m_Matrix.col[2]);
	const float *matrixCol3 = AP_F4(vehicleMatrix.m_Matrix.col[3]);
	bool vehicleUpright = BITCAST(float, 0x3e99999au) < matrixCol1[1];   // 0.3f
	if (!vehicleUpright && !vehicleBike) {
		setUnitZ(returnPositionChangeDirectionUnit);
		returnPositionChangeSpeed = (Enum__8_28228)0;
		returnHeadingChangePerGameStep = 0.0f;
		returnVehicle = false;
		return;
	}
	struct MAm4 inverseVehicleMatrix = AI__inverseMatrix(vehicleMatrix);
	float halfWidth = vehicleWidth * 0.5f;
	float halfLength = vehicleLength * 0.5f;
	float widthOverLength = 0.0f;
	if (1e-05f < vehicleLength)
		widthOverLength = vehicleWidth / vehicleLength;
	float lengthOverWidth = 0.0f;
	if (1e-05f < vehicleWidth)
		lengthOverWidth = vehicleLength / vehicleWidth;
	const float *door = AP_F4(vehicleDoorAnimStartVehicleSpacePosition.m_Vector);
	struct MAv2 doorPosition2D, halfSize;
	doorPosition2D.m_Vector.v[0] = door[0];
	doorPosition2D.m_Vector.v[1] = door[2];
	halfSize.m_Vector.v[0] = halfWidth;
	halfSize.m_Vector.v[1] = halfLength;
	float doorDistance = AI__Character__GetInToVehicle__distanceFromBox(doorPosition2D, halfSize);
	const float k09 = BITCAST(float, 0x3f666666u);   // 0.9f
	float extraX = doorDistance * k09;
	if (1.0f < widthOverLength)
		extraX = extraX * lengthOverWidth;
	float extremityX = halfWidth + extraX;
	float extraZ = doorDistance * k09;
	if (widthOverLength <= 1.0f)
		extraZ = extraZ * lengthOverWidth;
	float extremityZ = halfLength + extraZ;
	// vehicle space position = inverseVehicleMatrix * position (VU0: ACC = c0*x + c1*y + c2*z, + c3*w)
	float vehicleSpacePosition[4];
	{
		const float *p = AP_F4(position.m_Vector);
		const float *c0 = AP_F4(inverseVehicleMatrix.m_Matrix.col[0]);
		const float *c1 = AP_F4(inverseVehicleMatrix.m_Matrix.col[1]);
		const float *c2 = AP_F4(inverseVehicleMatrix.m_Matrix.col[2]);
		const float *c3 = AP_F4(inverseVehicleMatrix.m_Matrix.col[3]);
		for (int l = 0; l < 4; l++)
			vehicleSpacePosition[l] = c0[l] * p[0] + c1[l] * p[1] + c2[l] * p[2] + c3[l] * p[3];
	}
	Enum__232_18817 vehicleDoorAnimStartRelativeToLineA = (Enum__232_18817)2;
	Enum__232_18817 vehicleDoorAnimStartRelativeToLineB = (Enum__232_18817)2;
	Enum__232_18817 vehicleDoorAnimStartRelativeToXAxis = (Enum__232_18817)2;
	Enum__232_18817 vehicleDoorAnimStartRelativeToZAxis = (Enum__232_18817)2;
	Enum__232_18819 vehicleDoorAnimStartOctant = (Enum__232_18819)8;
	AI__Character__GetInToVehicle__wedge(doorPosition2D, widthOverLength, vehicleDoorAnimStartRelativeToLineA,
		vehicleDoorAnimStartRelativeToLineB, vehicleDoorAnimStartRelativeToXAxis, vehicleDoorAnimStartRelativeToZAxis,
		vehicleDoorAnimStartOctant);
	struct MAv2 vehicleSpacePosition2D;
	vehicleSpacePosition2D.m_Vector.v[0] = vehicleSpacePosition[0];
	vehicleSpacePosition2D.m_Vector.v[1] = vehicleSpacePosition[2];
	Enum__232_18817 vehicleSpacePositionRelativeToLineA = (Enum__232_18817)2;
	Enum__232_18817 vehicleSpacePositionRelativeToLineB = (Enum__232_18817)2;
	Enum__232_18817 vehicleSpacePositionRelativeToXAxis = (Enum__232_18817)2;
	Enum__232_18817 vehicleSpacePositionRelativeToZAxis = (Enum__232_18817)2;
	Enum__232_18819 vehicleSpacePositionOctant = (Enum__232_18819)8;
	AI__Character__GetInToVehicle__wedge(vehicleSpacePosition2D, widthOverLength, vehicleSpacePositionRelativeToLineA,
		vehicleSpacePositionRelativeToLineB, vehicleSpacePositionRelativeToXAxis, vehicleSpacePositionRelativeToZAxis,
		vehicleSpacePositionOctant);
	struct MAv2 intersectA, intersectB, extremitySize;
	intersectA.m_Vector.v[0] = vehicleSpacePosition[0];
	intersectA.m_Vector.v[1] = vehicleSpacePosition[2];
	intersectB.m_Vector.v[0] = door[0];
	intersectB.m_Vector.v[1] = door[2];
	extremitySize.m_Vector.v[0] = extremityX + extremityX;
	extremitySize.m_Vector.v[1] = extremityZ + extremityZ;
	bool directToDoor;
	if (!AI__Character__GetInToVehicle__intersects(intersectA, intersectB, extremitySize))
		directToDoor = true;
	else if (vehicleBike && !vehicleUpright)
		directToDoor = true;
	else if (vehicleDoorAnimStartRelativeToLineA == vehicleSpacePositionRelativeToLineA &&
			 vehicleDoorAnimStartRelativeToLineB == vehicleSpacePositionRelativeToLineB)
		directToDoor = true;
	else
		directToDoor = (int)this->m_state == 1;
	struct MAv4 targetPosition;
	float headingChange;
	if (directToDoor) {
		this->m_state = (Enum__45_35649)1;
		float doorWorld[4];
		transformVU0(vehicleMatrix, door, doorWorld);
		const float *p = AP_F4(position.m_Vector);
		float dx = doorWorld[0] - p[0];
		float dz = doorWorld[2] - p[2];
		if (dx * dx + dz * dz < BITCAST(float, 0x3e23d70bu)) {   // 0.16f
			float angle = AI__smallestAngleFromAToB(heading, vehicleDoorAnimStartHeading);
			if (fabsf(angle) < BITCAST(float, 0x3dc90fdbu)) {      // pi / 32
				setUnitZ(returnPositionChangeDirectionUnit);
				returnPositionChangeSpeed = (Enum__8_28228)0;
				returnHeadingChangePerGameStep = 0.0f;
				returnVehicle = true;
				this->m_state = (Enum__45_35649)2;
				return;
			}
			float sign = 1.0f;
			setUnitZ(returnPositionChangeDirectionUnit);
			returnPositionChangeSpeed = (Enum__8_28228)0;
			returnHeadingChangePerGameStep = 0.0f;
			returnVehicle = false;
			if (angle < 0.0f)
				sign = -1.0f;
			if (BITCAST(float, 0x3e8f5c29u) < fabsf(angle))       // 0.28f
				returnHeadingChangePerGameStep = sign * BITCAST(float, 0x3d8f5c29u);   // 0.07f
			else
				returnHeadingChangePerGameStep = angle * 0.25f;
			return;
		}
		setUnitZ(returnPositionChangeDirectionUnit);
		returnPositionChangeSpeed = (Enum__8_28228)0;
		returnHeadingChangePerGameStep = 0.0f;
		returnVehicle = false;
		AP_SET4(targetPosition.m_Vector, doorWorld[0], doorWorld[1], doorWorld[2], doorWorld[3]);
	} else {
		float extremityPointVehicleSpacePositionArray[4][4] = {
			{extremityX, 0.0f, extremityZ, 1.0f},
			{-extremityX, 0.0f, -extremityZ, 1.0f},
			{extremityX, 0.0f, -extremityZ, 1.0f},
			{-extremityX, 0.0f, extremityZ, 1.0f},
		};
		int vehicleSpacePositionXRegion;
		if (halfWidth < vehicleSpacePosition[0])
			vehicleSpacePositionXRegion = 0;
		else if (-halfWidth < vehicleSpacePosition[0])
			vehicleSpacePositionXRegion = 1;
		else
			vehicleSpacePositionXRegion = 2;
		int vehicleSpacePositionZRegion;
		if (halfLength < vehicleSpacePosition[2])
			vehicleSpacePositionZRegion = 0;
		else if (-halfLength < vehicleSpacePosition[2])
			vehicleSpacePositionZRegion = 1;
		else
			vehicleSpacePositionZRegion = 2;
		// No bound: the original scans until a visible point is found.
		const Enum__232_18820 *prioritised = AI__Character__GetInToVehicle__Class__step__prioritisedExtremityPointArrayArray[(int)vehicleDoorAnimStartOctant];
		int extremityPoint;
		do {
			extremityPoint = (int)*prioritised++;
		} while (!(&AI__Character__GetInToVehicle__Class__step__extremityPointVisibleArrayArrayArray[vehicleSpacePositionXRegion][vehicleSpacePositionZRegion][0])[extremityPoint]);
		float targetWorld[4];
		transformVU0(vehicleMatrix, extremityPointVehicleSpacePositionArray[extremityPoint], targetWorld);
		setUnitZ(returnPositionChangeDirectionUnit);
		returnPositionChangeSpeed = (Enum__8_28228)0;
		returnHeadingChangePerGameStep = 0.0f;
		returnVehicle = false;
		AP_SET4(targetPosition.m_Vector, targetWorld[0], targetWorld[1], targetWorld[2], targetWorld[3]);
	}
	struct MAv4 toTargetDirection;
	AP_SET4(toTargetDirection.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	float toTargetDistanceSquared = 0.0f;
	float toTargetDistance = 0.0f;
	float reciprocalToTargetDistance = 0.0f;
	struct MAv4 directionUnit = AI__directionUnit(position, targetPosition, toTargetDirection, toTargetDistanceSquared,
		toTargetDistance, reciprocalToTargetDistance);
	returnPositionChangeDirectionUnit.m_Vector = directionUnit.m_Vector;
	float angle = AI__smallestAngleFromAToB(heading, maATan2(AP_F4(directionUnit.m_Vector)[0], AP_F4(directionUnit.m_Vector)[2]));
	float sign = 1.0f;
	if (angle < 0.0f)
		sign = -1.0f;
	returnHeadingChangePerGameStep = 0.0f;
	if (BITCAST(float, 0x3e8f5c29u) < fabsf(angle))
		headingChange = sign * BITCAST(float, 0x3d8f5c29u);
	else
		headingChange = angle * 0.25f;
	returnHeadingChangePerGameStep = headingChange;
	if (BITCAST(float, 0x3f490fdbu) < fabsf(angle)) {   // pi / 4
		returnPositionChangeSpeed = (Enum__8_28228)0;
		return;
	}
	returnPositionChangeSpeed = (Enum__8_28228)4;
}

// 0x315598 AI::Character::GetInToVehicle::Class::Class
AI__Character__GetInToVehicle__Class::AI__Character__GetInToVehicle__Class() {
  this->m_state = translate;
  this->m_directToDoorCount = 0xd2;
}

