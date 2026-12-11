	// blend between the current and the target camera placement
	float frac = m_Frac;
	float invFrac = 1.0f - frac;
	float distance = m_Z * frac + m_tZ * invFrac;
	float headingAngle = m_HO + (m_H * frac + m_tH * invFrac + 90.0f) * 0.017453294f;
	float elevationAngle = m_EO + (m_E * frac + m_tE * invFrac) * 0.017453294f;
	float offsetX = vu0_cos(headingAngle) * distance;
	float offsetY = vu0_sin(elevationAngle) * distance;
	float offsetZ = vu0_sin(headingAngle) * distance;

	MAv4 target;
	AP_F4(target.m_Vector)[0] = AP_F4(m_Origin.m_Vector)[0] * frac + AP_F4(m_tOrigin.m_Vector)[0] * invFrac;
	AP_F4(target.m_Vector)[1] = AP_F4(m_Origin.m_Vector)[1] * frac + AP_F4(m_tOrigin.m_Vector)[1] * invFrac;
	AP_F4(target.m_Vector)[2] = AP_F4(m_Origin.m_Vector)[2] * frac + AP_F4(m_tOrigin.m_Vector)[2] * invFrac;
	AP_F4(target.m_Vector)[3] = 1.0f;

	// cast a line from the target towards the wanted camera position so the camera does not go through walls
	PHLineCollisionParameters params;
	PHLineCollisionResult intersect;
	params.exclude = nullptr;
	if (m_piVehicle.m_pPointer != nullptr) {
		CAutoPtr_IHandling_int_ handling = m_piVehicle.m_pPointer->GetHandling();
		params.exclude = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
	}
	float wantedX = AP_F4(target.m_Vector)[0] + offsetX;
	float wantedY = AP_F4(target.m_Vector)[1] + offsetY;
	float wantedZ = AP_F4(target.m_Vector)[2] + offsetZ;
	float wantedW = AP_F4(target.m_Vector)[3] + 0.0f;
	float deltaX = wantedX - AP_F4(target.m_Vector)[0];
	float deltaY = wantedY - AP_F4(target.m_Vector)[1];
	float deltaZ = wantedZ - AP_F4(target.m_Vector)[2];
	float deltaW = wantedW - AP_F4(target.m_Vector)[3];
	float length = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ + deltaW * deltaW);
	float invLength = 1.0f / length;
	AP_F4(params.point.m_Vector)[0] = 0.0f + AP_F4(target.m_Vector)[0];
	AP_F4(params.point.m_Vector)[1] = 0.0f + AP_F4(target.m_Vector)[1];
	AP_F4(params.point.m_Vector)[2] = 0.0f + AP_F4(target.m_Vector)[2];
	AP_F4(params.point.m_Vector)[3] = 0.0f;
	params.length = length;
	AP_F4(params.direction.m_Vector)[0] = 0.0f + deltaX * invLength;
	AP_F4(params.direction.m_Vector)[1] = 0.0f + deltaY * invLength;
	AP_F4(params.direction.m_Vector)[2] = 0.0f + deltaZ * invLength;
	AP_F4(params.direction.m_Vector)[3] = 0.0f;
	params.lineCheck = 0x20;
	phLineCollision(g_physics_engine, &params, &intersect, 1, 0.3f, nullptr, nullptr, 4);

	MAv4 from;
	if (intersect.result == 2 && intersect.intercept != 0.0f) {
		AP_F4(from.m_Vector)[0] = AP_F4(target.m_Vector)[0] + deltaX * invLength * intersect.intercept;
		AP_F4(from.m_Vector)[1] = AP_F4(target.m_Vector)[1] + deltaY * invLength * intersect.intercept;
		AP_F4(from.m_Vector)[2] = AP_F4(target.m_Vector)[2] + deltaZ * invLength * intersect.intercept;
		AP_F4(from.m_Vector)[3] = AP_F4(target.m_Vector)[3] + deltaW * invLength * intersect.intercept;
	} else {
		AP_F4(from.m_Vector)[0] = wantedX;
		AP_F4(from.m_Vector)[1] = wantedY;
		AP_F4(from.m_Vector)[2] = wantedZ;
		AP_F4(from.m_Vector)[3] = wantedW;
	}
	MAv4 up;
	AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	m_CacheMat = CreateLookAtMatrix(from, target, up);
