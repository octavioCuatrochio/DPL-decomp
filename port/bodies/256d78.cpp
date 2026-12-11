	CharacterData *data = this->m_data;
	MAv4 worldPosition;
	GetDoorAnimStartPosition(CAutoPtr_const_IVehicle_int_{data->m_requestedVehicle.m_pPointer}, data->m_door,
						(bool)(this->m_ignoreDoor ^ 1), worldPosition);
	data = this->m_data;
	float delta[4];
	for (int i = 0; i < 4; i++) {
		delta[i] = AP_F4(worldPosition.m_Vector)[i] - AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i];
	}
	float vertical = ABS(delta[1]);
	CAutoPtr_const_IVehicleSpecification_int_ spec = (data->m_requestedVehicle.m_pPointer)->GetSpecification();
	EFactoryType handling = ((CVehicleSpecification *)spec.m_pPointer)->CVehicleSpecification::GetHandlingType();
	if (handling == EFactoryType_Bike_Handling) {
		float cosLimit = vu0_cos(vu0_from_bits(0x4016cbe4));
		MAm4 bikeMatrix = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
		if (AP_F4(bikeMatrix.m_Matrix.col[1])[1] < cosLimit) {
			vertical = 0.0f;
		}
	}
	data = this->m_data;
	float *walk = AP_F4(data->m_requestedWalkVelocity.m_Vector);
	bool blocked;
	// PS2: VU0 four-lane dot products, ((x + y) + z) + w
	if (1e-05f < sqrtf(((walk[0] * walk[0] + walk[1] * walk[1]) + walk[2] * walk[2]) + walk[3] * walk[3])) {
		blocked = true;
	}
	else {
		MAv4 position;
		for (int i = 0; i < 4; i++) {
			AP_F4(position.m_Vector)[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] + walk[i] * 0.033333335f;
		}
		CAutoPtr_ICharacter_int_ other = this->m_character->CCharacter::GetCharacterByCollision(position, 1e-05f);
		blocked = other.m_pPointer != (ICharacter *)nullptr;
	}
	delta[1] = 0.0f;
	float distSq = ((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]) + delta[3] * delta[3];
	if (distSq < 0.010000001f && vertical <= 0.325f) {
		this->SetEnterVehicleMode();
		return;
	}
	if (100.0f < distSq || 0.325f < vertical || blocked) {
		this->m_bEnterExitIsBike = false;
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_eReason = eChangeVehicle_Undef;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_character->ReleaseEnteringVehicle(true);
		this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
		this->m_data->m_enterExitReason = eChangeVehicle_Undef;
		this->m_data->m_willEnter.m_drive = 0;
		this->m_data->m_willEnter.m_sit = 1;
		this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_requestedWalkVelocity.m_Vector)[i] = 0.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
		}
		this->m_data->m_animLinearRotationY = 0.0f;
		this->SetIdleMode(true);
		this->SetIdleOverlayMode();
		return;
	}
	data = this->m_data;
	walk = AP_F4(data->m_requestedWalkVelocity.m_Vector);
	for (int i = 0; i < 4; i++) {
		walk[i] = delta[i] * 30.0f;
	}
	float scale = sqrtf(((walk[0] * walk[0] + walk[1] * walk[1]) + walk[2] * walk[2]) + walk[3] * walk[3]);
	if (this->m_dashSpeed < scale) {
		float inv = 1.0f / scale;
		for (int i = 0; i < 4; i++) {
			walk[i] = walk[i] * inv;
		}
		float dash = this->m_dashSpeed;
		for (int i = 0; i < 4; i++) {
			walk[i] = walk[i] * dash;
		}
		scale = this->m_dashSpeed;
	}
	float current = this->m_desiredCurrentWalkSpeed;
	float speed = sqrtf(((walk[0] * walk[0] + walk[1] * walk[1]) + walk[2] * walk[2]) + walk[3] * walk[3]);
	float next;
	bool overshoot;
	if (current < speed) {
		next = current + this->m_dashSpeed * 0.06666667f;
		overshoot = speed < next;
	}
	else {
		next = current - this->m_dashSpeed;
		overshoot = next < speed;
	}
	this->m_desiredCurrentWalkSpeed = next;
	if (overshoot) {
		this->m_desiredCurrentWalkSpeed = speed;
	}
	data = this->m_data;
	float inv = 1.0f / scale;
	float dir[4];
	for (int i = 0; i < 4; i++) {
		dir[i] = AP_F4(data->m_requestedWalkVelocity.m_Vector)[i] * inv;
	}
	dir[1] = 0.0f;
	// PS2: vrsqrt Q = 1 / sqrt(dot), then vmulq
	float q = 1.0f / sqrtf(((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]) + dir[3] * dir[3]);
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] = dir[i] * q;
	}
	data = this->m_data;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[1] = 1.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[2] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[3] = 0.0f;
	data = this->m_data;
	// side = up x forward (VU0 outer product), w = 0
	const float *up = AP_F4(data->m_m4Matrix.m_Matrix.col[1]);
	const float *fw = AP_F4(data->m_m4Matrix.m_Matrix.col[2]);
	float side[4];
	side[0] = up[1] * fw[2] - fw[1] * up[2];
	side[1] = up[2] * fw[0] - fw[2] * up[0];
	side[2] = up[0] * fw[1] - fw[0] * up[1];
	side[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] = side[i];
	}
	this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
