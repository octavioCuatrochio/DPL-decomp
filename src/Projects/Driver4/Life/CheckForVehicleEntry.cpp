// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/CheckForVehicleEntry.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/CheckForVehicleEntry.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x180920 CheckVehicleEntryTargetByCylinder
bool CheckVehicleEntryTargetByCylinder(struct CAutoPtr_const_ICharacter_int_ piCharacter, struct CAutoPtr_const_IVehicle_int_ piVehicle, MAv4ref targetPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHCylinderCollisionParams cylinderParams;
	// struct PHCylinderCollisionResult cylinderResult;
	// struct PHWorlCollisionResult cylinderCollisionResult[4];
	// PHobject *vehiclePhysObj;
	// struct PHWorlCollisionResult *pCheckResult;
	// struct PHWorlCollisionResult *pResult;
	// float result;
	// int128_t vec1;
	// struct MAv3 cylinderCentre;
	// struct PHWorlCollisionResult cylinderResult;
	// Hand-written from the asm (0x180920).
	if (piCharacter.m_pPointer == nullptr || piVehicle.m_pPointer == nullptr)
		return false;
	const float *target = AP_F4(targetPosition.m_Vector);
	const float coneCos = vu0_cos(BITCAST(float, 0x3f490fdbu));   // vcallms 0x530 on pi/4
	if (s_fVehicleEntryCheckUseExpensiveCylinderCollision == 1) {
		struct PHWorlCollisionResult cylinderCollisionResult[4];
		struct PHCylinderCollisionParams cylinderParams;
		struct PHCylinderCollisionResult cylinderResult;
		cylinderParams.m_objects_types = (EPhysicsObjectTypes)7;
		// vadd vf0+ (asm 0x1809a0)
		AP_SET4(cylinderParams.m_position.m_Vector, vu0_add(0.0f, target[0]), vu0_add(0.0f, target[1]), vu0_add(0.0f, target[2]), 0.0f);
		cylinderParams.m_height = BITCAST(float, 0x3f266666u);   // 0.65
		cylinderParams.m_radius = BITCAST(float, 0x3ecccccdu);   // 0.4
		cylinderParams.m_collision = cylinderCollisionResult;
		cylinderParams.m_max_collisions = 4;
		AP_F4(cylinderParams.m_position.m_Vector)[1] = AP_F4(cylinderParams.m_position.m_Vector)[1] + BITCAST(float, 0x3f866666u);   // + 1.05
		BPStaticOverlaps *overlaps = piCharacter.m_pPointer->GetBPStaticOverlaps();
		phCylinderCollisionWithWorld(g_physics_engine, &cylinderParams, &cylinderResult, overlaps, nullptr);
		if (cylinderResult.m_result != 2)
			return true;
		if (cylinderResult.m_num_collisions == 0)
			return true;
		PHobject *vehiclePhysObj = static_cast<IHandlingInternal *>(piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();   // vtable[60]
		struct PHWorlCollisionResult *pCheckResult = nullptr;
		for (struct PHWorlCollisionResult *pResult = cylinderResult.m_collision;
			pResult < cylinderResult.m_collision + cylinderResult.m_num_collisions; pResult++) {
			PHobject *object = pResult->collisionObject;
			if (object != nullptr) {
				if (object != vehiclePhysObj) {
					if (phObjectGetMultiBase(object) != vehiclePhysObj)
						pCheckResult = pResult;
				}
				if (pCheckResult != nullptr) {
					if (!piCharacter.m_pPointer->InsidePhysicsObject(pCheckResult->collisionObject, targetPosition, true))
						pCheckResult = nullptr;
				}
			}
			if (pCheckResult == nullptr) {
				if (pResult->collisionStatic != nullptr)
					pCheckResult = pResult;
				else if (pResult->collisionObject == nullptr && AP_F4(pResult->normal.m_Vector)[1] <= coneCos)
					pCheckResult = pResult;
			}
			if (pCheckResult != nullptr)
				break;
		}
		return pCheckResult == nullptr;
	}
	struct MAv3 cylinderCentre;
	struct PHWorlCollisionResult cylinderResult;
	// vadd vf0+ (asm 0x180b78)
	AP_SET4(cylinderCentre.m_Vector, vu0_add(0.0f, target[0]), vu0_add(0.0f, target[1]), vu0_add(0.0f, target[2]), 0.0f);
	AP_SET4(cylinderResult.position.m_Vector, vu0_add(0.0f, target[0]), vu0_add(0.0f, target[1]), vu0_add(0.0f, target[2]), 0.0f);   // PS2: w lane is stale vf1.w
	AP_F4(cylinderCentre.m_Vector)[1] = AP_F4(cylinderCentre.m_Vector)[1] + BITCAST(float, 0x3f866666u);   // + 1.05
	BPStaticOverlaps *overlaps = piCharacter.m_pPointer->GetBPStaticOverlaps();
	if (phCylinderCollisionWithWorld(g_physics_engine, &cylinderCentre, BITCAST(float, 0x3f266666u), BITCAST(float, 0x3ecccccdu),
			&cylinderResult, (ECollisionQuality)0, (EPhysicsObjectTypes)7, overlaps, nullptr) == 0)
		return true;
	if (cylinderResult.collisionObject != nullptr) {
		PHobject *vehiclePhysObj = static_cast<IHandlingInternal *>(piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();   // vtable[60]
		if (cylinderResult.collisionObject == vehiclePhysObj)
			return true;
		if (phObjectGetMultiBase(cylinderResult.collisionObject) == vehiclePhysObj)
			return true;
		struct MAv4 pos;
		AP_SET4(pos.m_Vector, target[0], target[1], target[2], 1.0f);
		if (piCharacter.m_pPointer->InsidePhysicsObject(cylinderResult.collisionObject, pos, true))
			return false;
	}
	if (cylinderResult.collisionStatic != nullptr)
		return false;
	if (cylinderResult.collisionObject != nullptr)
		return true;
	return coneCos <= AP_F4(cylinderResult.normal.m_Vector)[1];
}

// 0x180d18 CheckVehicleEntryByCollision
bool CheckVehicleEntryByCollision(struct CAutoPtr_const_ICharacter_int_ piCharacter, struct CAutoPtr_const_IVehicle_int_ piClosestVehicle, EVehicleDoor eDoor, bool bIsOnBike) {
	// locals in the PS2 build (incl. inlined callees):
	// bool sts;
	// struct MAv4 exitEndPosition;
	// struct MAv4 exitStartPosition;
	// struct MAv4 exitDirection;
	// struct MAm4 vehicleM;
	// struct PHLineCollisionParameters lineParams;
	// struct PHLineCollisionResult checkResult;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal dummy;
	// struct MAv4 exitTargetPosition;
	// struct MAv4 exitEndPosition2;
	// struct MAv3 dummy;
	// float result;
	// int128_t vec1;
	// PHobject *vehiclePhysObj;
	// Hand-written from the asm (0x180d18).
	struct MAv4 exitStartPosition;
	AP_SET4(exitStartPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	if (piClosestVehicle.m_pPointer == nullptr || (int)eDoor < 0)
		return false;
	struct MAm4 vehicleM = piClosestVehicle.m_pPointer->GetMatrix();
	struct MAv4 exitTargetPosition = getDoorAnimStartWorldSpacePosition(piClosestVehicle, eDoor, &vehicleM, true);
	GetSeatedOffset(piClosestVehicle, eDoor, exitStartPosition);
	{
		// VU0: start = M.c0*x + M.c1*y + M.c2*z + M.c3*w (vmulax/vmadday/vmaddaz/vmaddw)
		const float *c0 = AP_F4(vehicleM.m_Matrix.col[0]), *c1 = AP_F4(vehicleM.m_Matrix.col[1]);
		const float *c2 = AP_F4(vehicleM.m_Matrix.col[2]), *c3 = AP_F4(vehicleM.m_Matrix.col[3]);
		float *v = AP_F4(exitStartPosition.m_Vector);
		float r[4];
		for (int l = 0; l < 4; l++)
			r[l] = c0[l] * v[0] + c1[l] * v[1] + c2[l] * v[2] + c3[l] * v[3];
		AP_SET4(exitStartPosition.m_Vector, r[0], r[1], r[2], r[3]);
	}
	const float *start = AP_F4(exitStartPosition.m_Vector);
	const float *target = AP_F4(exitTargetPosition.m_Vector);
	struct PHLineCollisionParameters lineParams;
	struct PHLineCollisionResult checkResult;
	float dir[4] = {target[0] - start[0], target[1] - start[1], target[2] - start[2], 0.0f};
	lineParams.exclude = static_cast<IHandlingInternal *>(piClosestVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();   // vtable[60]
	AP_SET4(lineParams.point.m_Vector, start[0], start[1], start[2], 0.0f);
	float length = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] + dir[3] * dir[3]);
	lineParams.lineCheck = 0x1fb;
	lineParams.length = length;
	float reciprocal = 1.0f / length;
	AP_SET4(lineParams.direction.m_Vector, dir[0] * reciprocal, dir[1] * reciprocal, dir[2] * reciprocal, 0.0f);
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	if (checkResult.result != 2)
		return CheckVehicleEntryTargetByCylinder(piCharacter, piClosestVehicle, exitTargetPosition);
	if (bIsOnBike) {
		struct MAv4 exitEndPosition2 = exitTargetPosition;
		AP_F4(exitEndPosition2.m_Vector)[1] = AP_F4(exitEndPosition2.m_Vector)[1] + BITCAST(float, 0x3ecccccdu);   // + 0.4
		const float *end2 = AP_F4(exitEndPosition2.m_Vector);
		AP_SET4(lineParams.point.m_Vector, start[0], start[1], start[2], 0.0f);
		float d[4] = {end2[0] - start[0], end2[1] - start[1], end2[2] - start[2], 0.0f};
		float len2 = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
		float rec2 = 1.0f / len2;
		lineParams.length = len2;
		AP_SET4(lineParams.direction.m_Vector, d[0] * rec2, d[1] * rec2, d[2] * rec2, 0.0f);
		phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
		if (checkResult.result == 2)
			return false;
		return CheckVehicleEntryTargetByCylinder(piCharacter, piClosestVehicle, exitTargetPosition);
	}
	const float coneCos = vu0_cos(BITCAST(float, 0x3f490fdbu));   // vcallms 0x530 on pi/4
	bool sts = true;
	float *point = AP_F4(lineParams.point.m_Vector);
	const float *direction = AP_F4(lineParams.direction.m_Vector);
	float intercept = checkResult.intercept;
	struct MAv4 hitPosition;
	AP_SET4(hitPosition.m_Vector, point[0] + direction[0] * intercept, point[1] + direction[1] * intercept,
		point[2] + direction[2] * intercept, 1.0f);
	bool steep = true;
	if (checkResult.hitObj == nullptr) {
		const float *n = AP_F4(checkResult.normal.m_Vector);
		float dot = n[0] * 0.0f + n[1] * 1.0f + n[2] * 0.0f;
		steep = dot < coneCos;
	}
	if (!steep) {
		// ground-like hit: accept it if it is close to the target
		const float *h = AP_F4(hitPosition.m_Vector);
		float dx = h[0] - target[0], dy = h[1] - target[1], dz = h[2] - target[2];
		if (BITCAST(float, 0x3eb851ecu) < dx * dx + dy * dy + dz * dz)   // 0.36
			return false;
		return CheckVehicleEntryTargetByCylinder(piCharacter, piClosestVehicle, hitPosition);
	}
	if (!(intercept < lineParams.length))
		return false;
	lineParams.length = (lineParams.length - intercept) + BITCAST(float, 0x3ecccccdu);   // + 0.4
	point[0] = point[0] + direction[0] * intercept;
	point[1] = point[1] + direction[1] * intercept;
	point[2] = point[2] + direction[2] * intercept;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	if (checkResult.result != 2)
		return CheckVehicleEntryTargetByCylinder(piCharacter, piClosestVehicle, hitPosition);
	intercept = checkResult.intercept;
	struct MAv4 hitPosition2;
	AP_SET4(hitPosition2.m_Vector, point[0] + direction[0] * intercept, point[1] + direction[1] * intercept,
		point[2] + direction[2] * intercept, 0.0f);
	if (checkResult.hitObj == nullptr) {
		const float *n = AP_F4(checkResult.normal.m_Vector);
		float dot = n[0] * 0.0f + n[1] * 1.0f + n[2] * 0.0f;
		sts = coneCos <= dot;
	} else {
		PHobject *vehiclePhysObj = static_cast<IHandlingInternal *>(piClosestVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
		if (checkResult.hitObj == vehiclePhysObj)
			sts = true;
		else
			sts = phObjectGetMultiBase(checkResult.hitObj) == vehiclePhysObj;
	}
	if (!sts) {
		const float *h = AP_F4(hitPosition2.m_Vector);
		float dx = h[0] - target[0], dy = h[1] - target[1], dz = h[2] - target[2];
		if (!(dx * dx + dy * dy + dz * dz < BITCAST(float, 0x3eb851ecu)))   // 0.36
			return false;
	}
	return CheckVehicleEntryTargetByCylinder(piCharacter, piClosestVehicle, hitPosition2);
}

// 0x1812b8 IsVehicleEntryDoorAvailable
bool IsVehicleEntryDoorAvailable(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor door, bool bCheckEntry, bool bCheckPlayer, struct CAutoPtr_ICharacter_int_ piCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// ePartSubType doorPart;
	// bool ignore;
	// ePartSubType pst;
	if ((int)door < 0 || piVehicle.m_pPointer == nullptr)
		return false;
	ePartSubType doorPart;
	bool ignore = false;
	switch ((int)door) {   // jump table 0x430f10
	case EVehicleDoor_FrontLeft:   doorPart = PST_FLDOOR; break;
	case EVehicleDoor_FrontRight:  doorPart = PST_FRDOOR; break;
	case EVehicleDoor_MiddleLeft:  doorPart = PST_MLDOOR; ignore = true; break;
	case EVehicleDoor_MiddleRight: doorPart = PST_MRDOOR; ignore = true; break;
	case EVehicleDoor_BackLeft:    doorPart = PST_BLDOOR; ignore = true; break;
	case EVehicleDoor_BackRight:   doorPart = PST_BRDOOR; ignore = true; break;
	default:                       doorPart = PST_NONE; break;
	}
	if (bCheckEntry) {
		int32 index = ((CVehicleSpecification *)piVehicle.m_pPointer->GetSpecification().m_pPointer)->GetPartIndex(PT_PANEL, doorPart);
		if (index == -1)
			return false;
	}
	if (doorPart == PST_NONE || ignore)
		return false;
	if (piVehicle.m_pPointer->IsDoorBlocked(doorPart, BITCAST(float, 0x3f4ccccdu)))   // 0.8
		return false;
	if (piVehicle.m_pPointer->IsDoorBlocked(doorPart, BITCAST(float, 0x3f266666u)))   // 0.65
		return false;
	if (!bCheckPlayer)
		return true;
	if (piCharacter.m_pPointer == nullptr)
		return true;
	piCharacter.m_pPointer->IsValidEnterVehicleByPosition(piVehicle, door);
	return true;
}

// 0x181460 FindClosestVehicleForEntry
struct CAutoPtr_IVehicle_int_ FindClosestVehicleForEntry(struct CAutoPtr_const_ICharacter_int_ piCharacter, EVehicleDoor &eDoor, bool bShyOfPassengers, bool bWillDrive, bool bCheckBack, bool bCheckOrientation) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal closestDistance;
	// struct CAutoPtr_IVehicle_int_ piClosestVehicle;
	// bool bClosestIsTruck;
	// struct MAv4 v4VehicleHeading;
	// struct MAv4 pos;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAm4 vehicleM;
	// MAreal vehicleDot;
	// struct MAv4 leftVehicleCorner;
	// struct MAv4 rightVehicleCorner;
	// MAreal width;
	// MAreal length;
	// struct MAm4 vehicleInvM;
	// struct MAv4 charPos;
	// struct MAv4 p;
	// MAreal fAngle;
	// MAreal fSin;
	// MAreal fCos;
	// struct MAv4 leftVehiclePerp;
	// struct MAv4 rightVehiclePerp;
	// MAreal x;
	// int128_t vec1;
	// bool bNoEntry;
	// struct CAutoPtr_ICharacter_int_ pPassengers[6];
	// struct CAutoPtr_ICharacter_int_ *pPassengerPtr;
	// EVehicleDoor &__x;
	// ePartSubType doorPart;
	// bool ignore;
	// ePartSubType pst;
	// float result;
	// Hand-written from the asm (0x181460).
	VehicleAcquisitionAutoPtrClass vehicleAcquisition = vehicleAcquisitionGetSingleton();
	float maximumDistance = vehicleAcquisition->acquirableVehicleManagerMaximumDistance();
	vehicleAcquisition = vehicleAcquisitionGetSingleton();
	struct CAutoPtr_IVehicle_int_ piVehicle = vehicleAcquisition->acquirableVehicleManagerClosestVehicle(piCharacter, maximumDistance, 1.0f);
	struct CAutoPtr_IVehicle_int_ none;
	none.m_pPointer = nullptr;
	IVehicle *vehicle = piVehicle.m_pPointer;
	if (vehicle == nullptr)
		return piVehicle;
	const bool notState8 = (int)vehicle->GetHandling().m_pPointer->BikeGetState() != 8;
	const bool driveType4 = (int)vehicle->GetSpecification().m_pPointer->GetDriveType() == 4;
	if (driveType4)
		bCheckBack = true;
	bool dead = false;
	if ((int)vehicle->QueryVehicleDeathState() != 0) {
		if (1.0f <= vehicle->QueryVehicleDamage(true))
			dead = true;
	}
	if (dead)
		return none;
	if (vehicle->GetHandling().m_pPointer->IsSunk())
		return none;
	struct MAm4 vehicleM;
	if (!notState8) {
		vehicleM = vehicle->GetMatrix();
		if (AP_F4(vehicleM.m_Matrix.col[1])[1] < 0.5f) {
			if (bCheckOrientation)
				return none;
			eDoor = EVehicleDoor_FrontLeft;
			return piVehicle;
		}
	}
	struct MAv4 v4VehicleHeading = vehicle->GetHeadingVector();
	const float *heading = AP_F4(v4VehicleHeading.m_Vector);
	float perp[4] = {-heading[2], 0.0f, heading[0], 0.0f};
	struct MAv4 charPos = piCharacter.m_pPointer->GetPosition();
	{
		struct MAv4 vehiclePos = vehicle->GetPosition();
		const float *vp = AP_F4(vehiclePos.m_Vector), *cp = AP_F4(charPos.m_Vector);
		float dot = perp[0] * (vp[0] - cp[0]) + perp[1] * (vp[1] - cp[1]) + perp[2] * (vp[2] - cp[2]) + perp[3] * (vp[3] - cp[3]);
		eDoor = (EVehicleDoor)(dot < 0.0f ? 1 : 0);
	}
	const float epsilon = BITCAST(float, 0x3727c5acu);   // 1e-5
	AP_SET4(vehicleM.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	{
		struct MAv4 h = vehicle->GetHeadingVector();
		const float *hv = AP_F4(h.m_Vector);
		AP_SET4(vehicleM.m_Matrix.col[2], hv[0], hv[1], hv[2], hv[3]);
		// right = up x heading (vopmula/vopmsub), normalised with vrsqrt (w = 0)
		float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		float right[4] = {up[1] * hv[2] - hv[1] * up[2], up[2] * hv[0] - hv[2] * up[0], up[0] * hv[1] - hv[0] * up[1], 0.0f};
		float lengthSquared = right[0] * right[0] + right[1] * right[1] + right[2] * right[2] + right[3] * right[3];
		float q = 1.0f / sqrtf(lengthSquared);
		for (int l = 0; l < 4; l++)
			right[l] = right[l] * q;
		float up2[4] = {hv[1] * right[2] - right[1] * hv[2], hv[2] * right[0] - right[2] * hv[0], hv[0] * right[1] - right[0] * hv[1], 0.0f};
		AP_SET4(vehicleM.m_Matrix.col[0], right[0], right[1], right[2], right[3]);
		AP_SET4(vehicleM.m_Matrix.col[1], up2[0], up2[1], up2[2], up2[3]);
	}
	{
		struct MAv4 p = vehicle->GetPosition();
		const float *pv = AP_F4(p.m_Vector);
		AP_SET4(vehicleM.m_Matrix.col[3], pv[0], pv[1], pv[2], pv[3]);
	}
	const float *r = AP_F4(vehicleM.m_Matrix.col[0]);
	if (epsilon < fabsf(r[0] * r[0] + r[1] * r[1] + r[2] * r[2] + r[3] * r[3])) {
		float width = vehicle->movingObjectWidth();
		float length = vehicle->movingObjectLength();
		float cornerA[4] = {width * 0.5f, 0.0f, length * 0.5f, 0.0f};
		float cornerB[4] = {-width * 0.5f, 0.0f, length * 0.5f, 0.0f};
		struct MAm4 vehicleInvM;
		vehicleInvM.invertRotateTranslate(vehicleM);
		float local[4];
		{
			const float *c0 = AP_F4(vehicleInvM.m_Matrix.col[0]), *c1 = AP_F4(vehicleInvM.m_Matrix.col[1]);
			const float *c2 = AP_F4(vehicleInvM.m_Matrix.col[2]), *c3 = AP_F4(vehicleInvM.m_Matrix.col[3]);
			const float *cp = AP_F4(charPos.m_Vector);
			for (int l = 0; l < 4; l++)
				local[l] = c0[l] * cp[0] + c1[l] * cp[1] + c2[l] * cp[2] + c3[l] * cp[3];
			local[1] = 0.0f;
		}
		const float sn = vu0_sin(BITCAST(float, 0x3f490fdbu));   // vcallms 0x478 on pi/4
		const float cs = vu0_cos(BITCAST(float, 0x3f490fdbu));   // vcallms 0x530 on pi/4
		auto dot4 = [](const float *a, const float *b, const float *c) {
			return a[0] * (b[0] - c[0]) + a[1] * (b[1] - c[1]) + a[2] * (b[2] - c[2]) + a[3] * (b[3] - c[3]);
		};
		float n1[4] = {sn, 0.0f, cs, 0.0f};
		float n2[4] = {-cs, 0.0f, sn, 0.0f};
		if (epsilon < dot4(n1, local, cornerB) && epsilon < dot4(n2, local, cornerA))
			return none;
		if (!notState8) {
			float n3[4] = {sn, 0.0f, -cs, 0.0f};
			float n4[4] = {-cs, 0.0f, -sn, 0.0f};
			cornerB[2] = -length * 0.5f;
			cornerA[2] = -length * 0.5f;
			if (epsilon < dot4(n3, local, cornerB) && epsilon < dot4(n4, local, cornerA)) {
				if (!bCheckBack)
					return none;
				eDoor = (int)eDoor == 0 ? EVehicleDoor_BackLeft : EVehicleDoor_BackRight;
			}
		}
	} else if (!notState8) {
		return none;
	}
	if (bShyOfPassengers) {
		struct CAutoPtr_ICharacter_int_ passengers[6];
		uint numPassengers = vehicle->GetPassengers(passengers, 6);
		bool found = false;
		for (uint i = 0; i < numPassengers; i++) {
			found = eDoor == passengers[i].m_pPointer->GetVehicleDoor();
			if (found)
				break;
		}
		if (found) {
			if ((int)eDoor != 0)
				return none;
			if (bWillDrive)
				return none;
		}
	}
	bool collisionOk;
	if (!notState8) {
		ePartSubType doorPart;
		bool ignore = false;
		switch ((int)eDoor) {   // jump table 0x430f40
		case EVehicleDoor_FrontRight:  doorPart = PST_FRDOOR; break;
		case EVehicleDoor_MiddleLeft:  doorPart = PST_MLDOOR; ignore = true; break;
		case EVehicleDoor_MiddleRight: doorPart = PST_MRDOOR; ignore = true; break;
		case EVehicleDoor_BackLeft:    doorPart = PST_BLDOOR; ignore = true; break;
		case EVehicleDoor_BackRight:   doorPart = PST_BRDOOR; ignore = true; break;
		default:                       doorPart = PST_FLDOOR; break;
		}
		if (((CVehicleSpecification *)vehicle->GetSpecification().m_pPointer)->GetPartIndex(PT_PANEL, doorPart) == -1) {
			if (!driveType4)
				return none;
			if (doorPart != PST_BLDOOR)
				return none;
			if (((CVehicleSpecification *)vehicle->GetSpecification().m_pPointer)->GetPartIndex(PT_PANEL, (ePartSubType)0x3b) != -1) {
				if (((CVehicleSpecification *)vehicle->GetSpecification().m_pPointer)->GetPartIndex(PT_PANEL, (ePartSubType)0x3b) != -1)
					return piVehicle;
				return none;
			}
		}
		if (ignore)
			return none;
		struct CAutoPtr_ICharacter_int_ noCharacter;
		noCharacter.m_pPointer = nullptr;
		if (!IsVehicleEntryDoorAvailable(piVehicle, eDoor, false, true, noCharacter))
			return none;
		struct CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = vehicle;
		collisionOk = CheckVehicleEntryByCollision(piCharacter, constVehicle, eDoor, false);
	} else {
		struct CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = vehicle;
		collisionOk = CheckVehicleEntryByCollision(piCharacter, constVehicle, eDoor, true);
	}
	if (!collisionOk)
		return none;
	if (!notState8) {
		if (piCharacter.m_pPointer->StandingOnVehicle().m_pPointer != vehicle)
			return piVehicle;
		return none;
	}
	if (piCharacter.m_pPointer->StandingOnVehicle().m_pPointer != vehicle)
		return piVehicle;
	vehicleM = vehicle->GetMatrix();
	if (AP_F4(vehicleM.m_Matrix.col[1])[1] < vu0_cos(BITCAST(float, 0x4016cbe4u)))   // vcallms 0x530 on 3pi/4
		return none;
	return piVehicle;
}

