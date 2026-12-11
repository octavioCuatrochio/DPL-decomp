	if (piVehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft) {
		return false;
	}
	MAm4 vehicleM = piVehicle.m_pPointer->GetMatrix();
	MAv3 vehicleSize = piVehicle.m_pPointer->GetVehicleSize();
	float *size = AP_F4(vehicleSize.m_Vector);
	float exitReach = (size[1] > size[0] ? size[1] : size[0]) * 1.732051f;

	// the exit frame: the heading offset, turned to the vehicle's side and made upright
	MAm4 exitM;
	AP_SET4(exitM.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(exitM.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(exitM.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(exitM.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	if (1e-05f < (fExitRelativeHeading < 0.0f ? -fExitRelativeHeading : fExitRelativeHeading)) {
		exitM.setYRotation(fExitRelativeHeading);
		const float *v = AP_F4(vehicleM.m_Matrix.col[2]);
		float row[4];
		for (int i = 0; i < 4; i++) {
			row[i] = AP_F4(exitM.m_Matrix.col[0])[i] * v[0];
			row[i] += AP_F4(exitM.m_Matrix.col[1])[i] * v[1];
			row[i] += AP_F4(exitM.m_Matrix.col[2])[i] * v[2];
			row[i] += AP_F4(exitM.m_Matrix.col[3])[i] * v[3];
		}
		AP_SET4(exitM.m_Matrix.col[2], row[0], row[1], row[2], row[3]);
	} else {
		exitM.m_Matrix.col[2] = vehicleM.m_Matrix.col[2];
	}
	MAm4 upright = this->m_character->GetMatrixByUpWithHeading(exitM, vVehicleUp);
	exitM.m_Matrix.col[0] = upright.m_Matrix.col[0];
	exitM.m_Matrix.col[1] = upright.m_Matrix.col[1];
	exitM.m_Matrix.col[2] = upright.m_Matrix.col[2];
	exitM.m_Matrix.col[3] = vehicleM.m_Matrix.col[3];

	float halfReach = exitReach * 0.5f;
	MAv4 exitStartPosition;
	CAutoPtr_const_IVehicleSpecification_int_ spec = piVehicle.m_pPointer->GetSpecification();
	GetSeatedOffset(spec, exitM, door, exitStartPosition);
	MAv4 exitDoorPosition = getDoorAnimStartWorldSpacePosition(piVehicle, door, &exitM, true);
	AP_F4(exitDoorPosition.m_Vector)[1] = AP_F4(exitStartPosition.m_Vector)[1];

	// first line: straight down from the door position
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	memset(&lineParams, 0, sizeof(lineParams));
	memset(&checkResult, 0, sizeof(checkResult));
	lineParams.exclude = ((IHandlingInternal *)piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	AP_SET4(lineParams.point.m_Vector, AP_F4(exitDoorPosition.m_Vector)[0], AP_F4(exitDoorPosition.m_Vector)[1],
	        AP_F4(exitDoorPosition.m_Vector)[2], 0.0f);
	AP_SET4(lineParams.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
	lineParams.length = halfReach + 1.3f + 0.3f;
	lineParams.lineCheck = 0x20;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);
	if (checkResult.result != 2) {
		return checkResult.result != 2;
	}
	if (pvExitUp != nullptr) {
		float *normal = AP_F4(checkResult.normal.m_Vector);
		AP_SET4(pvExitUp->m_Vector, normal[0], normal[1], normal[2], 0.0f);
	}
	// where the line hit the floor
	float *point = AP_F4(lineParams.point.m_Vector);
	float *direction = AP_F4(lineParams.direction.m_Vector);
	float floorHit[4];
	for (int i = 0; i < 3; i++) {
		floorHit[i] = point[i] + direction[i] * checkResult.intercept;
	}
	floorHit[3] = 1.0f;
	float toFloor[4];
	for (int i = 0; i < 4; i++) {
		toFloor[i] = floorHit[i] - AP_F4(exitStartPosition.m_Vector)[i];
	}
	float toFloorLength = sqrtf(toFloor[0] * toFloor[0] + toFloor[1] * toFloor[1] + toFloor[2] * toFloor[2]);

	// second line: from the seat to the floor point, to see whether something is in the way
	lineParams.exclude = ((IHandlingInternal *)piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	float inverseToFloor = 1.0f / toFloorLength;
	AP_SET4(lineParams.point.m_Vector, AP_F4(exitStartPosition.m_Vector)[0], AP_F4(exitStartPosition.m_Vector)[1],
	        AP_F4(exitStartPosition.m_Vector)[2], 0.0f);
	AP_SET4(lineParams.direction.m_Vector, toFloor[0] * inverseToFloor, toFloor[1] * inverseToFloor,
	        toFloor[2] * inverseToFloor, 0.0f);
	lineParams.length = halfReach + 0.4f + 0.02f;
	lineParams.lineCheck = 0x1ff;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);

	if (checkResult.result != 2) {
		// nothing in the way
		if (pvExitEnd != nullptr) {
			AP_SET4(pvExitEnd->m_Vector, floorHit[0], floorHit[1], floorHit[2], 1.0f);
		}
		if (pvExitHeading != nullptr) {
			toFloor[1] = 0.0f;
			float inverseHorizontal = 1.0f / sqrtf(toFloor[0] * toFloor[0] + toFloor[2] * toFloor[2]);
			AP_SET4(pvExitHeading->m_Vector, toFloor[0] * inverseHorizontal, toFloor[1] * inverseHorizontal,
			        toFloor[2] * inverseHorizontal, toFloor[3] * inverseHorizontal);
		}
		checkResult.result = 0;
		return checkResult.result != 2;
	}
	if (checkResult.hitObj != nullptr) {
		return checkResult.result != 2;
	}

	// the line hit static geometry: where, in the vehicle's frame?
	float exitPosition[4];
	float *point2 = AP_F4(lineParams.point.m_Vector);
	float *direction2 = AP_F4(lineParams.direction.m_Vector);
	for (int i = 0; i < 3; i++) {
		exitPosition[i] = point2[i] + direction2[i] * checkResult.intercept;
	}
	exitPosition[3] = 1.0f;
	MAm4 vehicleInvM;
	vehicleInvM.invertRotateTranslate(vehicleM);
	float local[4];
	for (int i = 0; i < 4; i++) {
		local[i] = AP_F4(vehicleInvM.m_Matrix.col[0])[i] * exitPosition[0];
		local[i] += AP_F4(vehicleInvM.m_Matrix.col[1])[i] * exitPosition[1];
		local[i] += AP_F4(vehicleInvM.m_Matrix.col[2])[i] * exitPosition[2];
		local[i] += AP_F4(vehicleInvM.m_Matrix.col[3])[i] * exitPosition[3];
	}
	bool outsideVehicle = true;
	float limitX = size[0] * 0.5f - (local[0] < 0.0f ? -local[0] : local[0]);
	if (1e-05f < limitX) {
		float limitY = size[1] * 0.5f - (local[1] < 0.0f ? -local[1] : local[1]);
		if (1e-05f < limitY) {
			float limitZ = size[2] * 0.5f - (local[2] < 0.0f ? -local[2] : local[2]);
			if (1e-05f < limitZ) {
				outsideVehicle = false;
			}
		}
	}
	if (!outsideVehicle) {
		return checkResult.result != 2;
	}
	if (checkResult.hitObj == nullptr) {
		// a slope the character can stand on is not an obstacle
		float *up = AP_F4(vUp.m_Vector);
		float *normal = AP_F4(checkResult.normal.m_Vector);
		float dot = normal[0] * up[0] + normal[1] * up[1] + normal[2] * up[2];
		if (vu0_cos(0.78539824f) <= dot) {
			checkResult.result = 0;
		}
	} else {
		checkResult.result = 2;
	}
	if (pvExitEnd != nullptr) {
		AP_SET4(pvExitEnd->m_Vector, exitPosition[0], exitPosition[1], exitPosition[2], 1.0f);
	}
	if (pvExitHeading != nullptr) {
		float heading[4];
		for (int i = 0; i < 4; i++) {
			heading[i] = exitPosition[i] - AP_F4(exitStartPosition.m_Vector)[i];
		}
		heading[1] = 0.0f;
		float inverseHorizontal = 1.0f / sqrtf(heading[0] * heading[0] + heading[2] * heading[2]);
		AP_SET4(pvExitHeading->m_Vector, heading[0] * inverseHorizontal, heading[1] * inverseHorizontal,
		        heading[2] * inverseHorizontal, heading[3] * inverseHorizontal);
	}
	return checkResult.result != 2;
