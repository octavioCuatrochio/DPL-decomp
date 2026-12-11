	MAv4 vUp;
	AP_SET4(vUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	if (piVehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft) {
		AP_SET4(vVehicleUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		return false;
	}
	MAm4 vehicleM = piVehicle.m_pPointer->GetMatrix();
	MAv3 vehicleSize = piVehicle.m_pPointer->GetVehicleSize();
	MAv4 doorPosition = getDoorAnimStartWorldSpacePosition(piVehicle, door, &vehicleM, true);
	CAutoPtr_IHandling_int_ handling = ((IVehicle *)piVehicle.m_pPointer)->GetHandling();

	PHLineCollisionParameters lineParams;
	PHLineCollisionResult checkResult;
	memset(&lineParams, 0, sizeof(lineParams));
	memset(&checkResult, 0, sizeof(checkResult));
	lineParams.exclude = ((IHandlingInternal *)handling.m_pPointer)->GetPhysicsObject();
	lineParams.length = AP_F4(vehicleSize.m_Vector)[1] + 0.3f;
	AP_SET4(lineParams.point.m_Vector, AP_F4(doorPosition.m_Vector)[0], AP_F4(doorPosition.m_Vector)[1] + 0.15f,
	        AP_F4(doorPosition.m_Vector)[2], 0.0f);
	lineParams.lineCheck = 0xcf;
	AP_F4(lineParams.direction.m_Vector)[0] = 0.0f;
	AP_F4(lineParams.direction.m_Vector)[1] = -1.0f;
	AP_F4(lineParams.direction.m_Vector)[2] = 0.0f;
	phLineCollision(g_physics_engine, &lineParams, &checkResult, 1, 0.0f, nullptr, nullptr, 4);

	if (checkResult.result != 2) {
		AP_SET4(vVehicleUp.m_Vector, AP_F4(vUp.m_Vector)[0], AP_F4(vUp.m_Vector)[1], AP_F4(vUp.m_Vector)[2], AP_F4(vUp.m_Vector)[3]);
		return false;
	}
	if (checkResult.hitStatic != nullptr) {
		MAm4 staticM;
		if ((int)checkResult.hitStatic->m_position_x < 0) {
			staticM = checkResult.hitStatic->GetRotationOnlyTransform();
		} else {
			float *transform = phInstanceTransform(checkResult.hitStatic);
			memcpy(&staticM, transform, sizeof(staticM));
		}
		MAm3 staticRot = MAm3::construct(staticM);
		for (int i = 0; i < 3; i++) {
			AP_F4(vVehicleUp.m_Vector)[i] = staticRot.m_Matrix.f[1][0] * AP_F4(vehicleM.m_Matrix.col[i])[0] +
			                                 staticRot.m_Matrix.f[1][1] * AP_F4(vehicleM.m_Matrix.col[i])[1] +
			                                 staticRot.m_Matrix.f[1][2] * AP_F4(vehicleM.m_Matrix.col[i])[2];
		}
		AP_F4(vVehicleUp.m_Vector)[3] = AP_F4(vUp.m_Vector)[3];
		return true;
	}
	for (int i = 0; i < 3; i++) {
		AP_F4(vUp.m_Vector)[i] = AP_F4(checkResult.normal.m_Vector)[0] * AP_F4(vehicleM.m_Matrix.col[i])[0] +
		                         AP_F4(checkResult.normal.m_Vector)[1] * AP_F4(vehicleM.m_Matrix.col[i])[1] +
		                         AP_F4(checkResult.normal.m_Vector)[2] * AP_F4(vehicleM.m_Matrix.col[i])[2];
	}
	AP_SET4(vVehicleUp.m_Vector, AP_F4(vUp.m_Vector)[0], AP_F4(vUp.m_Vector)[1], AP_F4(vUp.m_Vector)[2], AP_F4(vUp.m_Vector)[3]);
	return true;
